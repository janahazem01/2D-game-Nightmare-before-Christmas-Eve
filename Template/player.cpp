#include "player.h"
#include "lane.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/gtc/type_ptr.hpp>

#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

// All player data is owned by this file.
std::vector<Player> players;
int selectedLane = 0;

namespace
{
    int nextPlayerId = 1;

    GLuint playerShaderProgram = 0;
    GLuint playerVAO = 0;
    GLuint playerVBO = 0;

    GLint transformLocation = -1;
    GLint tintLocation = -1;

    const char* playerVertexShaderSource = R"(
        #version 430 core

        layout (location = 0) in vec2 aPos;
        layout (location = 1) in vec3 aColor;

        uniform mat4 u_Transform;

        out vec3 vertexColor;

        void main()
        {
            gl_Position = u_Transform * vec4(aPos, 0.0, 1.0);
            vertexColor = aColor;
        }
    )";

    const char* playerFragmentShaderSource = R"(
        #version 430 core

        in vec3 vertexColor;

        uniform vec4 u_Tint;

        out vec4 FragColor;

        void main()
        {
            FragColor = vec4(vertexColor, 1.0) * u_Tint;
        }
    )";

    GLuint compilePlayerShader(GLenum type, const char* source)
    {
        GLuint shader = glCreateShader(type);
        glShaderSource(shader, 1, &source, nullptr);
        glCompileShader(shader);

        GLint success = GL_FALSE;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

        if (!success)
        {
            char infoLog[1024];
            glGetShaderInfoLog(shader, sizeof(infoLog), nullptr, infoLog);

            std::cerr << "Player shader compilation failed:\n"
                << infoLog << '\n';

            glDeleteShader(shader);
            return 0;
        }

        return shader;
    }

    GLuint createPlayerShaderProgram()
    {
        GLuint vertexShader =
            compilePlayerShader(GL_VERTEX_SHADER, playerVertexShaderSource);

        GLuint fragmentShader =
            compilePlayerShader(GL_FRAGMENT_SHADER, playerFragmentShaderSource);

        if (vertexShader == 0 || fragmentShader == 0)
        {
            if (vertexShader != 0)
                glDeleteShader(vertexShader);

            if (fragmentShader != 0)
                glDeleteShader(fragmentShader);

            return 0;
        }

        GLuint program = glCreateProgram();

        glAttachShader(program, vertexShader);
        glAttachShader(program, fragmentShader);
        glLinkProgram(program);

        GLint success = GL_FALSE;
        glGetProgramiv(program, GL_LINK_STATUS, &success);

        if (!success)
        {
            char infoLog[1024];
            glGetProgramInfoLog(program, sizeof(infoLog), nullptr, infoLog);

            std::cerr << "Player shader linking failed:\n"
                << infoLog << '\n';

            glDeleteProgram(program);
            program = 0;
        }

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);

        return program;
    }

    // Each vertex contains: x, y, red, green, blue.
    void drawPlayerVertices(
        const std::vector<float>& vertices,
        GLenum drawingMode,
        float tintR = 1.0f,
        float tintG = 1.0f,
        float tintB = 1.0f,
        float tintA = 1.0f)
    {
        if (vertices.empty() || playerShaderProgram == 0)
            return;

        glUseProgram(playerShaderProgram);

        glm::mat4 transform(1.0f);
        glUniformMatrix4fv(
            transformLocation, 1, GL_FALSE, glm::value_ptr(transform));

        glUniform4f(tintLocation, tintR, tintG, tintB, tintA);

        glBindVertexArray(playerVAO);
        glBindBuffer(GL_ARRAY_BUFFER, playerVBO);

        glBufferData(
            GL_ARRAY_BUFFER,
            static_cast<GLsizeiptr>(vertices.size() * sizeof(float)),
            vertices.data(),
            GL_DYNAMIC_DRAW);

        glDrawArrays(
            drawingMode, 0, static_cast<GLsizei>(vertices.size() / 5));

        glBindVertexArray(0);
    }

    void addVertex(
        std::vector<float>& vertices,
        float x, float y,
        float r, float g, float b)
    {
        vertices.push_back(x);
        vertices.push_back(y);
        vertices.push_back(r);
        vertices.push_back(g);
        vertices.push_back(b);
    }

    // Draws one line segment using two vertices.
    void addLine(
        std::vector<float>& vertices,
        float x1, float y1,
        float x2, float y2,
        float r, float g, float b)
    {
        addVertex(vertices, x1, y1, r, g, b);
        addVertex(vertices, x2, y2, r, g, b);
    }

    void drawOnePlayer(const Player& player)
    {
        float x = player.position.x;
        float y = player.position.y;

        // Jumping raises the character visually.
        if (player.state == PlayerState::Jumping)
            y += 0.12f;

        // Simple stylized character colors.
        float red = 0.20f;
        float green = 0.75f;
        float blue = 0.35f;

        if (player.type == PlayerType::Ranged)
        {
            red = 0.25f;
            green = 0.55f;
            blue = 1.0f;
        }
        else if (player.type == PlayerType::Defense)
        {
            red = 0.95f;
            green = 0.70f;
            blue = 0.20f;
        }

        // Head: a small triangle fan approximating a circle.
        std::vector<float> head;
        constexpr int segments = 12;
        constexpr float pi = 3.14159265f;
        constexpr float headRadius = 0.025f;

        addVertex(head, x, y + 0.105f, 1.0f, 0.82f, 0.65f);

        for (int i = 0; i <= segments; ++i)
        {
            float angle = (2.0f * pi * i) / segments;

            addVertex(
                head,
                x + std::cos(angle) * headRadius,
                y + 0.105f + std::sin(angle) * headRadius,
                1.0f, 0.82f, 0.65f);
        }

        drawPlayerVertices(head, GL_TRIANGLE_FAN);

        // Body, arms, and legs.
        std::vector<float> body;

        if (player.state == PlayerState::Ducking)
        {
            addLine(body,
                x, y + 0.08f, x, y + 0.025f,
                red, green, blue);

            addLine(body,
                x, y + 0.065f, x - 0.035f, y + 0.025f,
                red, green, blue);

            addLine(body,
                x, y + 0.065f, x + 0.035f, y + 0.025f,
                red, green, blue);

            addLine(body,
                x, y + 0.025f, x - 0.025f, y - 0.005f,
                red, green, blue);

            addLine(body,
                x, y + 0.025f, x + 0.025f, y - 0.005f,
                red, green, blue);
        }
        else
        {
            addLine(body,
                x, y + 0.075f, x, y + 0.015f,
                red, green, blue);

            addLine(body,
                x, y + 0.055f, x - 0.035f, y + 0.025f,
                red, green, blue);

            addLine(body,
                x, y + 0.055f, x + 0.035f, y + 0.025f,
                red, green, blue);

            addLine(body,
                x, y + 0.015f, x - 0.025f, y - 0.025f,
                red, green, blue);

            addLine(body,
                x, y + 0.015f, x + 0.025f, y - 0.025f,
                red, green, blue);
        }

        drawPlayerVertices(body, GL_LINES);

        // Small health bar above the character.
        float healthFraction =
            std::clamp(player.health / 5.0f, 0.0f, 1.0f);

        std::vector<float> healthBackground;
        addLine(healthBackground,
            x - 0.035f, y + 0.15f,
            x + 0.035f, y + 0.15f,
            0.8f, 0.15f, 0.15f);

        glLineWidth(5.0f);
        drawPlayerVertices(healthBackground, GL_LINES);

        std::vector<float> healthForeground;
        addLine(healthForeground,
            x - 0.035f, y + 0.15f,
            x - 0.035f + 0.07f * healthFraction, y + 0.15f,
            0.2f, 0.9f, 0.25f);

        drawPlayerVertices(healthForeground, GL_LINES);
        glLineWidth(1.0f);
    }

    bool anyMouseSelectedLane()
    {
        for (int i = 0; i < LANES; ++i)
        {
            if (lanes[i].isSelected)
                return true;
        }

        return false;
    }

    bool laneIsActive(int lane)
    {
        // If the mouse has selected lanes, use those selections.
        // Otherwise, use the keyboard-selected lane.
        if (anyMouseSelectedLane())
            return lane >= 0 && lane < LANES && lanes[lane].isSelected;

        return lane == selectedLane;
    }

    void applyMovementAction(PlayerState actionState, float duration)
    {
        for (Player& player : players)
        {
            if (!laneIsActive(player.lane))
                continue;

            // Defense players cannot jump or duck.
            if (player.type == PlayerType::Defense)
                continue;

            player.state = actionState;
            player.actionTimer = duration;
        }
    }
}



void spawnMelee(int lane)
{
    if (lane < 0 || lane >= LANES)
    {
        std::cout << "Invalid lane.\n";
        return;
    }

    Player player{};

    player.id = nextPlayerId++;
    player.type = PlayerType::Melee;
    player.lane = lane;
    player.position = glm::vec2(lanes[lane].xStart + 0.08f, laneY(lane));
    player.health = 5;
    player.speed = 0.19f;
    player.state = PlayerState::Moving;
    player.attackTimer = 0.0f;
    player.animationTime = 0.0f;
    player.actionTimer = 0.0f;

    players.push_back(player);

    std::cout << "Spawned Melee player " << player.id
        << " in lane " << lanes[lane].id << ".\n";
}

bool initializePlayerGraphics()
{
    playerShaderProgram = createPlayerShaderProgram();

    if (playerShaderProgram == 0)
        return false;

    transformLocation =
        glGetUniformLocation(playerShaderProgram, "u_Transform");

    tintLocation =
        glGetUniformLocation(playerShaderProgram, "u_Tint");

    glGenVertexArrays(1, &playerVAO);
    glGenBuffers(1, &playerVBO);

    glBindVertexArray(playerVAO);
    glBindBuffer(GL_ARRAY_BUFFER, playerVBO);

    // Vertex layout: vec2 position + vec3 color.
    GLsizei stride = 5 * sizeof(float);

    glVertexAttribPointer(
        0, 2, GL_FLOAT, GL_FALSE, stride, (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(
        1, 3, GL_FLOAT, GL_FALSE, stride,
        (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    return true;
}

void update(float dt)
{
    // Avoid huge movement jumps if a frame takes too long.
    dt = std::clamp(dt, 0.0f, 0.05f);

    for (Player& player : players)
    {
        player.animationTime += dt;

        if (player.state == PlayerState::Jumping ||
            player.state == PlayerState::Ducking)
        {
            player.actionTimer -= dt;

            if (player.actionTimer <= 0.0f)
            {
                player.actionTimer = 0.0f;
                player.state = PlayerState::Moving;
            }
        }

        if (player.state == PlayerState::Moving ||
            player.state == PlayerState::Jumping ||
            player.state == PlayerState::Ducking)
        {
            player.position.x += player.speed * dt;

            // Keep the player within the right side of their lane.
            float rightLimit = lanes[player.lane].xEnd - 0.05f;

            if (player.position.x > rightLimit)
                player.position.x = rightLimit;
        }
    }
}

void render()
{
    if (playerShaderProgram == 0)
        return;

    for (const Player& player : players)
        drawOnePlayer(player);
}

void cleanupPlayerGraphics()
{
    if (playerVBO != 0)
        glDeleteBuffers(1, &playerVBO);

    if (playerVAO != 0)
        glDeleteVertexArrays(1, &playerVAO);

    if (playerShaderProgram != 0)
        glDeleteProgram(playerShaderProgram);

    playerVBO = 0;
    playerVAO = 0;
    playerShaderProgram = 0;
}

void keyCallback(
    GLFWwindow* window,
    int key,
    int scancode,
    int action,
    int mods)
{
    (void)scancode;
    (void)mods;

    if (action != GLFW_PRESS)
        return;

    if (key == GLFW_KEY_ESCAPE)
    {
        glfwSetWindowShouldClose(window, true);
        return;
    }

    // Keyboard lane selection uses zero-based lane indices internally.
    if (key == GLFW_KEY_1)
        selectedLane = 0;
    else if (key == GLFW_KEY_2)
        selectedLane = 1;
    else if (key == GLFW_KEY_3)
        selectedLane = 2;

    // Space places one Melee player in every mouse-selected lane.
    // If no lane is mouse-selected, it uses the keyboard-selected lane.
    if (key == GLFW_KEY_SPACE)
    {
        bool foundSelectedLane = false;

        for (int i = 0; i < LANES; ++i)
        {
            if (lanes[i].isSelected)
            {
                spawnMelee(i);
                foundSelectedLane = true;
            }
        }

        if (!foundSelectedLane)
            spawnMelee(selectedLane);
    }


    if (key == GLFW_KEY_W || key == GLFW_KEY_UP)
    {
        applyMovementAction(PlayerState::Jumping, 0.55f);
        std::cout << "Jump command pressed.\n";
    }

    if (key == GLFW_KEY_S || key == GLFW_KEY_DOWN)
    {
        applyMovementAction(PlayerState::Ducking, 0.45f);
        std::cout << "Duck command pressed.\n";
    }

}