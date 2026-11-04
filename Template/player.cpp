//#include "player.h"
//#include "lane.h"
//
//#include <glad/glad.h>
//#include <GLFW/glfw3.h>
//
//#include <glm/gtc/matrix_transform.hpp>
//#include <glm/gtc/type_ptr.hpp>
//
//#include <cmath>
//#include <iostream>
//#include <vector>
//
//// All player data is owned by this file.
//std::vector<Player> players;
//int selectedLane = 0;
//
//static int nextPlayerId = 1;
//
//static GLuint playerShaderProgram = 0;
//static GLuint playerVAO = 0;
//static GLuint playerVBO = 0;
//
//static GLint transformLocation = -1;
//static GLint tintLocation = -1;
//
//static const char* playerVertexShaderSource = R"(
//    #version 430 core
//
//    layout (location = 0) in vec3 aPos;
//    layout (location = 1) in vec3 aColor;
//
//    uniform mat4 u_Transform;
//
//    out vec3 vColor;
//
//    void main()
//    {
//        gl_Position = u_Transform * vec4(aPos, 1.0);
//        vColor = aColor;
//    }
//)";
//
//static const char* playerFragmentShaderSource = R"(
//    #version 430 core
//
//    in vec3 vColor;
//
//    uniform vec4 u_Tint;
//
//    out vec4 FragColor;
//
//    void main()
//    {
//        FragColor = vec4(vColor, 1.0) * u_Tint;
//    }
//)";
//
//static GLuint compilePlayerShader(GLenum type, const char* source)
//{
//    GLuint shader = glCreateShader(type);
//    glShaderSource(shader, 1, &source, nullptr);
//    glCompileShader(shader);
//
//    GLint success = GL_FALSE;
//    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
//
//    if (!success)
//    {
//        char infoLog[1024];
//        glGetShaderInfoLog(shader, sizeof(infoLog), nullptr, infoLog);
//
//        std::cerr << "Player shader compilation failed:\n"
//            << infoLog << '\n';
//
//        glDeleteShader(shader);
//        return 0;
//    }
//
//    return shader;
//}
//
//static GLuint createPlayerShaderProgram()
//{
//    GLuint vertexShader =
//        compilePlayerShader(GL_VERTEX_SHADER, playerVertexShaderSource);
//
//    GLuint fragmentShader =
//        compilePlayerShader(GL_FRAGMENT_SHADER, playerFragmentShaderSource);
//
//    if (vertexShader == 0 || fragmentShader == 0)
//    {
//        if (vertexShader != 0)
//            glDeleteShader(vertexShader);
//
//        if (fragmentShader != 0)
//            glDeleteShader(fragmentShader);
//
//        return 0;
//    }
//
//    GLuint program = glCreateProgram();
//
//    glAttachShader(program, vertexShader);
//    glAttachShader(program, fragmentShader);
//    glLinkProgram(program);
//
//    GLint success = GL_FALSE;
//    glGetProgramiv(program, GL_LINK_STATUS, &success);
//
//    if (!success)
//    {
//        char infoLog[1024];
//        glGetProgramInfoLog(program, sizeof(infoLog), nullptr, infoLog);
//
//        std::cerr << "Player shader linking failed:\n"
//            << infoLog << '\n';
//
//        glDeleteProgram(program);
//        program = 0;
//    }
//
//    glDeleteShader(vertexShader);
//    glDeleteShader(fragmentShader);
//
//    return program;
//}
//
//// Vertex data: x, y, z, red, green, blue.
//// All vertices are defined near the origin and moved with GLM matrices.
//constexpr int HEAD_SEGMENTS = 24;
//constexpr float PI = 3.14159265f;
//constexpr float HEAD_RADIUS = 0.025f;
//
//// Vertex ranges inside one VBO, measured in vertices (not floats).
//static GLint headStart = 0, headCount = 0;
//static GLint standingStart = 0, standingCount = 0;
//static GLint duckingStart = 0, duckingCount = 0;
//static GLint healthStart = 0, healthCount = 0;
//
//static void addVertex(std::vector<float>& data, float x, float y,
//    float r, float g, float b)
//{
//    data.insert(data.end(), { x, y, 0.0f, r, g, b });
//}
//
//static void addLine(std::vector<float>& data,
//    float x1, float y1, float x2, float y2,
//    float r, float g, float b)
//{
//    addVertex(data, x1, y1, r, g, b);
//    addVertex(data, x2, y2, r, g, b);
//}
//
//// Create the player vertices once, then upload them to the VBO.
//static std::vector<float> createPlayerVertices()
//{
//    std::vector<float> vertices;
//    headStart = static_cast<GLint>(vertices.size() / 6);
//    addVertex(vertices, 0.0f, 0.105f, 1.0f, 0.82f, 0.65f);
//    for (int i = 0; i <= HEAD_SEGMENTS; ++i)
//    {
//        float angle = 2.0f * PI * i / HEAD_SEGMENTS;
//        addVertex(vertices, std::cos(angle) * HEAD_RADIUS,
//            0.105f + std::sin(angle) * HEAD_RADIUS,
//            1.0f, 0.82f, 0.65f);
//    }
//    headCount = static_cast<GLint>(vertices.size() / 6) - headStart;
//
//    standingStart = static_cast<GLint>(vertices.size() / 6);
//    addLine(vertices, 0, .075f, 0, .015f, 1, 1, 1); // body
//    addLine(vertices, 0, .055f, -.035f, .025f, 1, 1, 1); // left arm
//    addLine(vertices, 0, .055f, .035f, .025f, 1, 1, 1); // right arm
//    addLine(vertices, 0, .015f, -.025f, -.025f, 1, 1, 1); // left leg
//    addLine(vertices, 0, .015f, .025f, -.025f, 1, 1, 1); // right leg
//    standingCount = static_cast<GLint>(vertices.size() / 6) - standingStart;
//
//    duckingStart = static_cast<GLint>(vertices.size() / 6);
//    addLine(vertices, 0, .08f, 0, .025f, 1, 1, 1);
//    addLine(vertices, 0, .065f, -.035f, .025f, 1, 1, 1);
//    addLine(vertices, 0, .065f, .035f, .025f, 1, 1, 1);
//    addLine(vertices, 0, .025f, -.025f, -.005f, 1, 1, 1);
//    addLine(vertices, 0, .025f, .025f, -.005f, 1, 1, 1);
//    duckingCount = static_cast<GLint>(vertices.size() / 6) - duckingStart;
//
//    // White line from x=0 to x=1, scaled into a health bar at draw time.
//    healthStart = static_cast<GLint>(vertices.size() / 6);
//    addLine(vertices, 0, 0, 1, 0, 1, 1, 1);
//    healthCount = static_cast<GLint>(vertices.size() / 6) - healthStart;
//    return vertices;
//}
//
//static void drawPart(GLenum mode, GLint first, GLint count,
//    const glm::mat4& transform,
//    float r = 1.0f, float g = 1.0f, float b = 1.0f)
//{
//    glUniformMatrix4fv(transformLocation, 1, GL_FALSE,
//        glm::value_ptr(transform));
//    glUniform4f(tintLocation, r, g, b, 1.0f);
//    glDrawArrays(mode, first, count);
//}
//
//static void drawOnePlayer(const Player& player)
//{
//    float x = player.position.x;
//    float y = player.position.y;
//    if (player.state == PlayerState::Jumping)
//        y += 0.12f;
//
//    // Move the player using a transformation matrix.
//    glm::mat4 transform = glm::mat4(1.0f);
//    transform = glm::translate(transform, glm::vec3(x, y, 0.0f));
//
//    float red = 0.20f, green = 0.75f, blue = 0.35f;
//    if (player.type == PlayerType::Ranged)
//    {
//        red = 0.25f; green = 0.55f; blue = 1.0f;
//    }
//    else if (player.type == PlayerType::Defense)
//    {
//        red = 0.95f; green = 0.70f; blue = 0.20f;
//    }
//
//    // Head uses its original vertex colors; body uses a color tint.
//    drawPart(GL_TRIANGLE_FAN, headStart, headCount, transform);
//    if (player.state == PlayerState::Ducking)
//        drawPart(GL_LINES, duckingStart, duckingCount, transform,
//            red, green, blue);
//    else
//        drawPart(GL_LINES, standingStart, standingCount, transform,
//            red, green, blue);
//
//    float healthFraction = player.health / 5.0f;
//    if (healthFraction < 0.0f) healthFraction = 0.0f;
//    if (healthFraction > 1.0f) healthFraction = 1.0f;
//    glm::mat4 barTransform = glm::translate(transform,
//        glm::vec3(-0.035f, 0.15f, 0.0f));
//    glm::mat4 backgroundTransform = glm::scale(barTransform,
//        glm::vec3(0.07f, 1.0f, 1.0f));
//    glm::mat4 foregroundTransform = glm::scale(barTransform,
//        glm::vec3(0.07f * healthFraction, 1.0f, 1.0f));
//    glLineWidth(5.0f);
//    drawPart(GL_LINES, healthStart, healthCount, backgroundTransform,
//        0.8f, 0.15f, 0.15f);
//    drawPart(GL_LINES, healthStart, healthCount, foregroundTransform,
//        0.2f, 0.9f, 0.25f);
//    glLineWidth(1.0f);
//}
//
//static bool anyMouseSelectedLane()
//{
//    for (int i = 0; i < LANES; ++i)
//    {
//        if (lanes[i].isSelected)
//            return true;
//    }
//
//    return false;
//}
//
//static bool laneIsActive(int lane)
//{
//    // If the mouse has selected lanes, use those selections.
//    // Otherwise, use the keyboard-selected lane.
//    if (anyMouseSelectedLane())
//        return lane >= 0 && lane < LANES && lanes[lane].isSelected;
//
//    return lane == selectedLane;
//}
//
//static void applyMovementAction(PlayerState actionState, float duration)
//{
//    for (Player& player : players)
//    {
//        if (!laneIsActive(player.lane))
//            continue;
//
//        // Defense players cannot jump or duck.
//        if (player.type == PlayerType::Defense)
//            continue;
//
//        player.state = actionState;
//        player.actionTimer = duration;
//    }
//}
//
//void spawnMelee(int lane)
//{
//    if (lane < 0 || lane >= LANES)
//    {
//        std::cout << "Invalid lane.\n";
//        return;
//    }
//
//    Player player{};
//
//    player.id = nextPlayerId++;
//    player.type = PlayerType::Melee;
//    player.lane = lane;
//    player.position = glm::vec2(lanes[lane].xStart + 0.08f, laneY(lane));
//    player.health = 5;
//    player.speed = 0.19f;
//    player.state = PlayerState::Moving;
//    player.attackTimer = 0.0f;
//    player.animationTime = 0.0f;
//    player.actionTimer = 0.0f;
//
//    players.push_back(player);
//
//    std::cout << "Spawned Melee player " << player.id
//        << " in lane " << lanes[lane].id << ".\n";
//}
//
//bool initializePlayerGraphics()
//{
//    playerShaderProgram = createPlayerShaderProgram();
//
//    if (playerShaderProgram == 0)
//        return false;
//
//    transformLocation =
//        glGetUniformLocation(playerShaderProgram, "u_Transform");
//
//    tintLocation =
//        glGetUniformLocation(playerShaderProgram, "u_Tint");
//
//    glGenVertexArrays(1, &playerVAO);
//    glGenBuffers(1, &playerVBO);
//
//    glBindVertexArray(playerVAO);
//    glBindBuffer(GL_ARRAY_BUFFER, playerVBO);
//
//    // Upload vertices and configure their attributes.
//    std::vector<float> vertices = createPlayerVertices();
//    glBufferData(GL_ARRAY_BUFFER,
//        vertices.size() * sizeof(float),
//        vertices.data(), GL_STATIC_DRAW);
//
//    // Each vertex: 3 position floats + 3 color floats.
//    GLsizei stride = 6 * sizeof(float);
//    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);
//    glEnableVertexAttribArray(0);
//    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride,
//        (void*)(3 * sizeof(float)));
//    glEnableVertexAttribArray(1);
//
//    glBindBuffer(GL_ARRAY_BUFFER, 0);
//    glBindVertexArray(0);
//
//    return true;
//}
//
//void update(float dt)
//{
//    // Avoid huge movement jumps if a frame takes too long.
//    if (dt < 0.0f) dt = 0.0f;
//    if (dt > 0.05f) dt = 0.05f;
//
//    for (Player& player : players)
//    {
//        player.animationTime += dt;
//
//        if (player.state == PlayerState::Jumping ||
//            player.state == PlayerState::Ducking)
//        {
//            player.actionTimer -= dt;
//
//            if (player.actionTimer <= 0.0f)
//            {
//                player.actionTimer = 0.0f;
//                player.state = PlayerState::Moving;
//            }
//        }
//
//        if (player.state == PlayerState::Moving ||
//            player.state == PlayerState::Jumping ||
//            player.state == PlayerState::Ducking)
//        {
//            player.position.x += player.speed * dt;
//
//            // Keep the player within the right side of their lane.
//            float rightLimit = lanes[player.lane].xEnd - 0.05f;
//
//            if (player.position.x > rightLimit)
//                player.position.x = rightLimit;
//        }
//    }
//}
//
//void render()
//{
//    if (playerShaderProgram == 0)
//        return;
//
//    glUseProgram(playerShaderProgram);
//    glBindVertexArray(playerVAO);
//
//    for (const Player& player : players)
//        drawOnePlayer(player);
//
//    glBindVertexArray(0);
//}
//
//void cleanupPlayerGraphics()
//{
//    if (playerVBO != 0)
//        glDeleteBuffers(1, &playerVBO);
//
//    if (playerVAO != 0)
//        glDeleteVertexArrays(1, &playerVAO);
//
//    if (playerShaderProgram != 0)
//        glDeleteProgram(playerShaderProgram);
//
//    playerVBO = 0;
//    playerVAO = 0;
//    playerShaderProgram = 0;
//}
//
//void keyCallback(
//    GLFWwindow* window,
//    int key,
//    int scancode,
//    int action,
//    int mods)
//{
//    (void)scancode;
//    (void)mods;
//
//    if (action != GLFW_PRESS)
//        return;
//
//    if (key == GLFW_KEY_ESCAPE)
//    {
//        glfwSetWindowShouldClose(window, true);
//        return;
//    }
//
//    // Keyboard lane selection uses zero-based lane indices internally.
//    if (key == GLFW_KEY_1)
//        selectedLane = 0;
//    else if (key == GLFW_KEY_2)
//        selectedLane = 1;
//    else if (key == GLFW_KEY_3)
//        selectedLane = 2;
//
//    // Space places one Melee player in every mouse-selected lane.
//    // If no lane is mouse-selected, it uses the keyboard-selected lane.
//    if (key == GLFW_KEY_SPACE)
//    {
//        bool foundSelectedLane = false;
//
//        for (int i = 0; i < LANES; ++i)
//        {
//            if (lanes[i].isSelected)
//            {
//                spawnMelee(i);
//                foundSelectedLane = true;
//            }
//        }
//
//        if (!foundSelectedLane)
//            spawnMelee(selectedLane);
//    }
//
//
//    if (key == GLFW_KEY_W || key == GLFW_KEY_UP)
//    {
//        applyMovementAction(PlayerState::Jumping, 0.55f);
//        std::cout << "Jump command pressed.\n";
//    }
//
//    if (key == GLFW_KEY_S || key == GLFW_KEY_DOWN)
//    {
//        applyMovementAction(PlayerState::Ducking, 0.45f);
//        std::cout << "Duck command pressed.\n";
//    }
//
//}


//#include "player.h"
//#include "lane.h"
//#include "Enemy.h" // Enemy data and damageEnemy()
//
//#include <glad/glad.h>
//#include <GLFW/glfw3.h>
//
//#include <glm/gtc/matrix_transform.hpp>
//#include <glm/gtc/type_ptr.hpp>
//
//#include <cmath>
//#include <iostream>
//#include <vector>
//
//// All player data is owned by this file.
//std::vector<Player> players;
//int selectedLane = 0;
//
//static int nextPlayerId = 1;
//
//static GLuint playerShaderProgram = 0;
//static GLuint playerVAO = 0;
//static GLuint playerVBO = 0;
//
//static GLint transformLocation = -1;
//static GLint tintLocation = -1;
//
//static const char* playerVertexShaderSource = R"(
//    #version 430 core
//
//    layout (location = 0) in vec3 aPos;
//    layout (location = 1) in vec3 aColor;
//
//    uniform mat4 u_Transform;
//
//    out vec3 vColor;
//
//    void main()
//    {
//        gl_Position = u_Transform * vec4(aPos, 1.0);
//        vColor = aColor;
//    }
//)";
//
//static const char* playerFragmentShaderSource = R"(
//    #version 430 core
//
//    in vec3 vColor;
//
//    uniform vec4 u_Tint;
//
//    out vec4 FragColor;
//
//    void main()
//    {
//        FragColor = vec4(vColor, 1.0) * u_Tint;
//    }
//)";
//
//static GLuint compilePlayerShader(GLenum type, const char* source)
//{
//    GLuint shader = glCreateShader(type);
//    glShaderSource(shader, 1, &source, nullptr);
//    glCompileShader(shader);
//
//    GLint success = GL_FALSE;
//    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
//
//    if (!success)
//    {
//        char infoLog[1024];
//        glGetShaderInfoLog(shader, sizeof(infoLog), nullptr, infoLog);
//
//        std::cerr << "Player shader compilation failed:\n"
//            << infoLog << '\n';
//
//        glDeleteShader(shader);
//        return 0;
//    }
//
//    return shader;
//}
//
//static GLuint createPlayerShaderProgram()
//{
//    GLuint vertexShader =
//        compilePlayerShader(GL_VERTEX_SHADER, playerVertexShaderSource);
//
//    GLuint fragmentShader =
//        compilePlayerShader(GL_FRAGMENT_SHADER, playerFragmentShaderSource);
//
//    if (vertexShader == 0 || fragmentShader == 0)
//    {
//        if (vertexShader != 0)
//            glDeleteShader(vertexShader);
//
//        if (fragmentShader != 0)
//            glDeleteShader(fragmentShader);
//
//        return 0;
//    }
//
//    GLuint program = glCreateProgram();
//
//    glAttachShader(program, vertexShader);
//    glAttachShader(program, fragmentShader);
//    glLinkProgram(program);
//
//    GLint success = GL_FALSE;
//    glGetProgramiv(program, GL_LINK_STATUS, &success);
//
//    if (!success)
//    {
//        char infoLog[1024];
//        glGetProgramInfoLog(program, sizeof(infoLog), nullptr, infoLog);
//
//        std::cerr << "Player shader linking failed:\n"
//            << infoLog << '\n';
//
//        glDeleteProgram(program);
//        program = 0;
//    }
//
//    glDeleteShader(vertexShader);
//    glDeleteShader(fragmentShader);
//
//    return program;
//}
//
//// Vertex data: x, y, z, red, green, blue.
//// All vertices are defined near the origin and moved with GLM matrices.
//constexpr int HEAD_SEGMENTS = 24;
//constexpr float PI = 3.14159265f;
//constexpr float HEAD_RADIUS = 0.025f;
//
//// Vertex ranges inside one VBO, measured in vertices (not floats).
//static GLint headStart = 0, headCount = 0;
//static GLint standingStart = 0, standingCount = 0;
//static GLint duckingStart = 0, duckingCount = 0;
//static GLint healthStart = 0, healthCount = 0;
//
//static void addVertex(std::vector<float>& data, float x, float y,
//    float r, float g, float b)
//{
//    data.insert(data.end(), { x, y, 0.0f, r, g, b });
//}
//
//static void addLine(std::vector<float>& data,
//    float x1, float y1, float x2, float y2,
//    float r, float g, float b)
//{
//    addVertex(data, x1, y1, r, g, b);
//    addVertex(data, x2, y2, r, g, b);
//}
//
//// Create the player vertices once, then upload them to the VBO.
//static std::vector<float> createPlayerVertices()
//{
//    std::vector<float> vertices;
//    headStart = static_cast<GLint>(vertices.size() / 6);
//    addVertex(vertices, 0.0f, 0.105f, 1.0f, 0.82f, 0.65f);
//    for (int i = 0; i <= HEAD_SEGMENTS; ++i)
//    {
//        float angle = 2.0f * PI * i / HEAD_SEGMENTS;
//        addVertex(vertices, std::cos(angle) * HEAD_RADIUS,
//            0.105f + std::sin(angle) * HEAD_RADIUS,
//            1.0f, 0.82f, 0.65f);
//    }
//    headCount = static_cast<GLint>(vertices.size() / 6) - headStart;
//
//    standingStart = static_cast<GLint>(vertices.size() / 6);
//    addLine(vertices, 0, .075f, 0, .015f, 1, 1, 1); // body
//    addLine(vertices, 0, .055f, -.035f, .025f, 1, 1, 1); // left arm
//    addLine(vertices, 0, .055f, .035f, .025f, 1, 1, 1); // right arm
//    addLine(vertices, 0, .015f, -.025f, -.025f, 1, 1, 1); // left leg
//    addLine(vertices, 0, .015f, .025f, -.025f, 1, 1, 1); // right leg
//    standingCount = static_cast<GLint>(vertices.size() / 6) - standingStart;
//
//    duckingStart = static_cast<GLint>(vertices.size() / 6);
//    addLine(vertices, 0, .08f, 0, .025f, 1, 1, 1);
//    addLine(vertices, 0, .065f, -.035f, .025f, 1, 1, 1);
//    addLine(vertices, 0, .065f, .035f, .025f, 1, 1, 1);
//    addLine(vertices, 0, .025f, -.025f, -.005f, 1, 1, 1);
//    addLine(vertices, 0, .025f, .025f, -.005f, 1, 1, 1);
//    duckingCount = static_cast<GLint>(vertices.size() / 6) - duckingStart;
//
//    // White line from x=0 to x=1, scaled into a health bar at draw time.
//    healthStart = static_cast<GLint>(vertices.size() / 6);
//    addLine(vertices, 0, 0, 1, 0, 1, 1, 1);
//    healthCount = static_cast<GLint>(vertices.size() / 6) - healthStart;
//    return vertices;
//}
//
//static void drawPart(GLenum mode, GLint first, GLint count,
//    const glm::mat4& transform,
//    float r = 1.0f, float g = 1.0f, float b = 1.0f)
//{
//    glUniformMatrix4fv(transformLocation, 1, GL_FALSE,
//        glm::value_ptr(transform));
//    glUniform4f(tintLocation, r, g, b, 1.0f);
//    glDrawArrays(mode, first, count);
//}
//
//static void drawOnePlayer(const Player& player)
//{
//    float x = player.position.x;
//    float y = player.position.y;
//    if (player.state == PlayerState::Jumping)
//        y += 0.12f;
//
//    // Move the player using a transformation matrix.
//    glm::mat4 transform = glm::mat4(1.0f);
//    transform = glm::translate(transform, glm::vec3(x, y, 0.0f));
//
//    float red = 0.20f, green = 0.75f, blue = 0.35f;
//    if (player.type == PlayerType::Ranged)
//    {
//        red = 0.25f; green = 0.55f; blue = 1.0f;
//    }
//    else if (player.type == PlayerType::Defense)
//    {
//        red = 0.95f; green = 0.70f; blue = 0.20f;
//    }
//
//    // Head uses its original vertex colors; body uses a color tint.
//    drawPart(GL_TRIANGLE_FAN, headStart, headCount, transform);
//    if (player.state == PlayerState::Ducking)
//        drawPart(GL_LINES, duckingStart, duckingCount, transform,
//            red, green, blue);
//    else
//        drawPart(GL_LINES, standingStart, standingCount, transform,
//            red, green, blue);
//
//    float healthFraction = player.health / 5.0f;
//    if (healthFraction < 0.0f) healthFraction = 0.0f;
//    if (healthFraction > 1.0f) healthFraction = 1.0f;
//    glm::mat4 barTransform = glm::translate(transform,
//        glm::vec3(-0.035f, 0.15f, 0.0f));
//    glm::mat4 backgroundTransform = glm::scale(barTransform,
//        glm::vec3(0.07f, 1.0f, 1.0f));
//    glm::mat4 foregroundTransform = glm::scale(barTransform,
//        glm::vec3(0.07f * healthFraction, 1.0f, 1.0f));
//    glLineWidth(5.0f);
//    drawPart(GL_LINES, healthStart, healthCount, backgroundTransform,
//        0.8f, 0.15f, 0.15f);
//    drawPart(GL_LINES, healthStart, healthCount, foregroundTransform,
//        0.2f, 0.9f, 0.25f);
//    glLineWidth(1.0f);
//}
//
//static bool anyMouseSelectedLane()
//{
//    for (int i = 0; i < LANES; ++i)
//    {
//        if (lanes[i].isSelected)
//            return true;
//    }
//
//    return false;
//}
//
//static bool laneIsActive(int lane)
//{
//    // If the mouse has selected lanes, use those selections.
//    // Otherwise, use the keyboard-selected lane.
//    if (anyMouseSelectedLane())
//        return lane >= 0 && lane < LANES && lanes[lane].isSelected;
//
//    return lane == selectedLane;
//}
//
//static void applyMovementAction(PlayerState actionState, float duration)
//{
//    for (Player& player : players)
//    {
//        if (!laneIsActive(player.lane))
//            continue;
//
//        // Defense players cannot jump or duck.
//        if (player.type == PlayerType::Defense)
//            continue;
//
//        player.state = actionState;
//        player.actionTimer = duration;
//    }
//}
//
//void spawnMelee(int lane)
//{
//    if (lane < 0 || lane >= LANES)
//    {
//        std::cout << "Invalid lane.\n";
//        return;
//    }
//
//    Player player{};
//
//    player.id = nextPlayerId++;
//    player.type = PlayerType::Melee;
//    player.lane = lane;
//    player.position = glm::vec2(lanes[lane].xStart + 0.08f, laneY(lane));
//    player.health = 5;
//    player.speed = 0.19f;
//    player.state = PlayerState::Moving;
//    player.attackTimer = 0.0f;
//    player.animationTime = 0.0f;
//    player.actionTimer = 0.0f;
//
//    players.push_back(player);
//
//    std::cout << "Spawned Melee player " << player.id
//        << " in lane " << lanes[lane].id << ".\n";
//}
//
//bool initializePlayerGraphics()
//{
//    playerShaderProgram = createPlayerShaderProgram();
//
//    if (playerShaderProgram == 0)
//        return false;
//
//    transformLocation =
//        glGetUniformLocation(playerShaderProgram, "u_Transform");
//
//    tintLocation =
//        glGetUniformLocation(playerShaderProgram, "u_Tint");
//
//    glGenVertexArrays(1, &playerVAO);
//    glGenBuffers(1, &playerVBO);
//
//    glBindVertexArray(playerVAO);
//    glBindBuffer(GL_ARRAY_BUFFER, playerVBO);
//
//    // Upload vertices and configure their attributes.
//    std::vector<float> vertices = createPlayerVertices();
//    glBufferData(GL_ARRAY_BUFFER,
//        vertices.size() * sizeof(float),
//        vertices.data(), GL_STATIC_DRAW);
//
//    // Each vertex: 3 position floats + 3 color floats.
//    GLsizei stride = 6 * sizeof(float);
//    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);
//    glEnableVertexAttribArray(0);
//    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride,
//        (void*)(3 * sizeof(float)));
//    glEnableVertexAttribArray(1);
//
//    glBindBuffer(GL_ARRAY_BUFFER, 0);
//    glBindVertexArray(0);
//
//    return true;
//}
//
//// Tasks 2.8 and 2.9: melee attacks are owned by the player system.
//// Call this once per frame, before update(dt), with the real enemy vector.
//void updatePlayerMeleeAttacks(std::vector<Enemy>& enemies, float dt)
//{
//    const float meleeRange = 0.105f;
//    const float attackCooldown = 0.70f;
//
//    if (dt < 0.0f) dt = 0.0f;
//    if (dt > 0.05f) dt = 0.05f;
//
//    for (Player& player : players)
//    {
//        if (player.type != PlayerType::Melee ||
//            player.state == PlayerState::Dead || player.health <= 0)
//            continue;
//
//        Enemy* target = nullptr;
//        float closestDistance = meleeRange;
//
//        for (Enemy& enemy : enemies)
//        {
//            if (enemy.state == EnemyState::Dead || enemy.health <= 0 ||
//                enemy.lane != player.lane)
//                continue;
//
//            // The player advances right, so only attack enemies ahead.
//            float distance = enemy.position.x - player.position.x;
//            if (distance >= 0.0f && distance <= closestDistance)
//            {
//                closestDistance = distance;
//                target = &enemy;
//            }
//        }
//
//        if (target == nullptr)
//        {
//            if (player.state == PlayerState::Attacking)
//                player.state = PlayerState::Moving;
//            player.attackTimer = 0.0f;
//            continue;
//        }
//
//        player.state = PlayerState::Attacking; // update(dt) will stop movement.
//        player.attackTimer -= dt;
//
//        if (player.attackTimer <= 0.0f)
//        {
//            damageEnemy(*target, 1); // Exactly one damage per attack.
//            player.attackTimer = attackCooldown;
//        }
//
//        if (target->state == EnemyState::Dead || target->health <= 0)
//        {
//            player.state = PlayerState::Moving;
//            player.attackTimer = 0.0f;
//        }
//    }
//}
//
//void update(float dt)
//{
//    // Avoid huge movement jumps if a frame takes too long.
//    if (dt < 0.0f) dt = 0.0f;
//    if (dt > 0.05f) dt = 0.05f;
//
//    for (Player& player : players)
//    {
//        player.animationTime += dt;
//
//        if (player.state == PlayerState::Jumping ||
//            player.state == PlayerState::Ducking)
//        {
//            player.actionTimer -= dt;
//
//            if (player.actionTimer <= 0.0f)
//            {
//                player.actionTimer = 0.0f;
//                player.state = PlayerState::Moving;
//            }
//        }
//
//        if (player.state == PlayerState::Moving ||
//            player.state == PlayerState::Jumping ||
//            player.state == PlayerState::Ducking)
//        {
//            player.position.x += player.speed * dt;
//
//            // Keep the player within the right side of their lane.
//            float rightLimit = lanes[player.lane].xEnd - 0.05f;
//
//            if (player.position.x > rightLimit)
//                player.position.x = rightLimit;
//        }
//    }
//}
//
//void render()
//{
//    if (playerShaderProgram == 0)
//        return;
//
//    glUseProgram(playerShaderProgram);
//    glBindVertexArray(playerVAO);
//
//    for (const Player& player : players)
//        drawOnePlayer(player);
//
//    glBindVertexArray(0);
//}
//
//void cleanupPlayerGraphics()
//{
//    if (playerVBO != 0)
//        glDeleteBuffers(1, &playerVBO);
//
//    if (playerVAO != 0)
//        glDeleteVertexArrays(1, &playerVAO);
//
//    if (playerShaderProgram != 0)
//        glDeleteProgram(playerShaderProgram);
//
//    playerVBO = 0;
//    playerVAO = 0;
//    playerShaderProgram = 0;
//}
//
//void keyCallback(
//    GLFWwindow* window,
//    int key,
//    int scancode,
//    int action,
//    int mods)
//{
//    (void)scancode;
//    (void)mods;
//
//    if (action != GLFW_PRESS)
//        return;
//
//    if (key == GLFW_KEY_ESCAPE)
//    {
//        glfwSetWindowShouldClose(window, true);
//        return;
//    }
//
//    // Keyboard lane selection uses zero-based lane indices internally.
//    if (key == GLFW_KEY_1)
//        selectedLane = 0;
//    else if (key == GLFW_KEY_2)
//        selectedLane = 1;
//    else if (key == GLFW_KEY_3)
//        selectedLane = 2;
//
//    // Space places one Melee player in every mouse-selected lane.
//    // If no lane is mouse-selected, it uses the keyboard-selected lane.
//    if (key == GLFW_KEY_SPACE)
//    {
//        bool foundSelectedLane = false;
//
//        for (int i = 0; i < LANES; ++i)
//        {
//            if (lanes[i].isSelected)
//            {
//                spawnMelee(i);
//                foundSelectedLane = true;
//            }
//        }
//
//        if (!foundSelectedLane)
//            spawnMelee(selectedLane);
//    }
//
//
//    if (key == GLFW_KEY_W || key == GLFW_KEY_UP)
//    {
//        applyMovementAction(PlayerState::Jumping, 0.55f);
//        std::cout << "Jump command pressed.\n";
//    }
//
//    if (key == GLFW_KEY_S || key == GLFW_KEY_DOWN)
//    {
//        applyMovementAction(PlayerState::Ducking, 0.45f);
//        std::cout << "Duck command pressed.\n";
//    }
//
//}


#include "player.h"
#include "lane.h"
#include "Enemy.h" // Enemy data and damageEnemy()

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <cmath>
#include <iostream>
#include <vector>

// All player data is owned by this file.
std::vector<Player> players;
int selectedLane = 0;

static int nextPlayerId = 1;

static GLuint playerShaderProgram = 0;
static GLuint playerVAO = 0;
static GLuint playerVBO = 0;

static GLint transformLocation = -1;
static GLint tintLocation = -1;

static const char* playerVertexShaderSource = R"(
    #version 430 core

    layout (location = 0) in vec3 aPos;
    layout (location = 1) in vec3 aColor;

    uniform mat4 u_Transform;

    out vec3 vColor;

    void main()
    {
        gl_Position = u_Transform * vec4(aPos, 1.0);
        vColor = aColor;
    }
)";

static const char* playerFragmentShaderSource = R"(
    #version 430 core

    in vec3 vColor;

    uniform vec4 u_Tint;

    out vec4 FragColor;

    void main()
    {
        FragColor = vec4(vColor, 1.0) * u_Tint;
    }
)";

static GLuint compilePlayerShader(GLenum type, const char* source)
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

static GLuint createPlayerShaderProgram()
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

// Vertex data: x, y, z, red, green, blue.
// All vertices are defined near the origin and moved with GLM matrices.
constexpr int HEAD_SEGMENTS = 24;
constexpr float PI = 3.14159265f;
constexpr float HEAD_RADIUS = 0.025f;

// Vertex ranges inside one VBO, measured in vertices (not floats).
static GLint headStart = 0, headCount = 0;
static GLint standingStart = 0, standingCount = 0;
static GLint duckingStart = 0, duckingCount = 0;
static GLint healthStart = 0, healthCount = 0;
static GLint weaponStart = 0, weaponCount = 0;

static void addVertex(std::vector<float>& data, float x, float y,
    float r, float g, float b)
{
    data.insert(data.end(), { x, y, 0.0f, r, g, b });
}

static void addLine(std::vector<float>& data,
    float x1, float y1, float x2, float y2,
    float r, float g, float b)
{
    addVertex(data, x1, y1, r, g, b);
    addVertex(data, x2, y2, r, g, b);
}

// Create the player vertices once, then upload them to the VBO.
static std::vector<float> createPlayerVertices()
{
    std::vector<float> vertices;
    headStart = static_cast<GLint>(vertices.size() / 6);
    addVertex(vertices, 0.0f, 0.105f, 1.0f, 0.82f, 0.65f);
    for (int i = 0; i <= HEAD_SEGMENTS; ++i)
    {
        float angle = 2.0f * PI * i / HEAD_SEGMENTS;
        addVertex(vertices, std::cos(angle) * HEAD_RADIUS,
            0.105f + std::sin(angle) * HEAD_RADIUS,
            1.0f, 0.82f, 0.65f);
    }
    headCount = static_cast<GLint>(vertices.size() / 6) - headStart;

    standingStart = static_cast<GLint>(vertices.size() / 6);
    addLine(vertices, 0, .075f, 0, .015f, 1, 1, 1); // body
    addLine(vertices, 0, .055f, -.035f, .025f, 1, 1, 1); // left arm
    addLine(vertices, 0, .055f, .035f, .025f, 1, 1, 1); // right arm
    addLine(vertices, 0, .015f, -.025f, -.025f, 1, 1, 1); // left leg
    addLine(vertices, 0, .015f, .025f, -.025f, 1, 1, 1); // right leg
    standingCount = static_cast<GLint>(vertices.size() / 6) - standingStart;

    duckingStart = static_cast<GLint>(vertices.size() / 6);
    addLine(vertices, 0, .08f, 0, .025f, 1, 1, 1);
    addLine(vertices, 0, .065f, -.035f, .025f, 1, 1, 1);
    addLine(vertices, 0, .065f, .035f, .025f, 1, 1, 1);
    addLine(vertices, 0, .025f, -.025f, -.005f, 1, 1, 1);
    addLine(vertices, 0, .025f, .025f, -.005f, 1, 1, 1);
    duckingCount = static_cast<GLint>(vertices.size() / 6) - duckingStart;

    // White line from x=0 to x=1, scaled into a health bar at draw time.
    healthStart = static_cast<GLint>(vertices.size() / 6);
    addLine(vertices, 0, 0, 1, 0, 1, 1, 1);
    healthCount = static_cast<GLint>(vertices.size() / 6) - healthStart;

    // Melee weapon: handle and blade, positioned relative to the hand.
    // Geometry is static; animation uses GLM rotation in drawOnePlayer().
    weaponStart = static_cast<GLint>(vertices.size() / 6);
    addLine(vertices, 0.0f, 0.0f, 0.040f, 0.0f, 0.45f, 0.28f, 0.12f); // handle
    addLine(vertices, 0.040f, 0.0f, 0.095f, 0.0f, 0.80f, 0.85f, 0.95f); // blade
    addLine(vertices, 0.040f, -0.012f, 0.040f, 0.012f, 0.80f, 0.85f, 0.95f); // guard
    weaponCount = static_cast<GLint>(vertices.size() / 6) - weaponStart;
    return vertices;
}

static void drawPart(GLenum mode, GLint first, GLint count,
    const glm::mat4& transform,
    float r = 1.0f, float g = 1.0f, float b = 1.0f)
{
    glUniformMatrix4fv(transformLocation, 1, GL_FALSE,
        glm::value_ptr(transform));
    glUniform4f(tintLocation, r, g, b, 1.0f);
    glDrawArrays(mode, first, count);
}

static void drawOnePlayer(const Player& player)
{
    float x = player.position.x;
    float y = player.position.y;
    if (player.state == PlayerState::Jumping)
        y += 0.12f;

    // Move the player using a transformation matrix.
    glm::mat4 transform = glm::mat4(1.0f);
    transform = glm::translate(transform, glm::vec3(x, y, 0.0f));

    float red = 0.20f, green = 0.75f, blue = 0.35f;
    if (player.type == PlayerType::Ranged)
    {
        red = 0.25f; green = 0.55f; blue = 1.0f;
    }
    else if (player.type == PlayerType::Defense)
    {
        red = 0.95f; green = 0.70f; blue = 0.20f;
    }

    // Head uses its original vertex colors; body uses a color tint.
    drawPart(GL_TRIANGLE_FAN, headStart, headCount, transform);
    if (player.state == PlayerState::Ducking)
        drawPart(GL_LINES, duckingStart, duckingCount, transform,
            red, green, blue);
    else
        drawPart(GL_LINES, standingStart, standingCount, transform,
            red, green, blue);

    if (player.type == PlayerType::Melee)
    {
        glm::mat4 weaponTransform = glm::translate(transform,
            glm::vec3(0.035f, 0.025f, 0.0f));

        // Swing the weapon while attacking, around the character's hand.
        if (player.state == PlayerState::Attacking)
        {
            float swing = std::sin(player.animationTime * 18.0f) * 55.0f;
            weaponTransform = glm::rotate(weaponTransform,
                glm::radians(swing), glm::vec3(0.0f, 0.0f, 1.0f));
        }
        drawPart(GL_LINES, weaponStart, weaponCount, weaponTransform);
    }

    float healthFraction = player.health / 5.0f;
    if (healthFraction < 0.0f) healthFraction = 0.0f;
    if (healthFraction > 1.0f) healthFraction = 1.0f;
    glm::mat4 barTransform = glm::translate(transform,
        glm::vec3(-0.035f, 0.15f, 0.0f));
    glm::mat4 backgroundTransform = glm::scale(barTransform,
        glm::vec3(0.07f, 1.0f, 1.0f));
    glm::mat4 foregroundTransform = glm::scale(barTransform,
        glm::vec3(0.07f * healthFraction, 1.0f, 1.0f));
    glLineWidth(5.0f);
    drawPart(GL_LINES, healthStart, healthCount, backgroundTransform,
        0.8f, 0.15f, 0.15f);
    drawPart(GL_LINES, healthStart, healthCount, foregroundTransform,
        0.2f, 0.9f, 0.25f);
    glLineWidth(1.0f);
}

/*static bool anyMouseSelectedLane()
{
    for (int i = 0; i < LANES; ++i)
    {
        if (lanes[i].isSelected)
            return true;
    }

    return false;
}

static bool laneIsActive(int lane)
{
    // If the mouse has selected lanes, use those selections.
    // Otherwise, use the keyboard-selected lane.
    if (anyMouseSelectedLane())
        return lane >= 0 && lane < LANES && lanes[lane].isSelected;

    return lane == selectedLane;
}

static void applyMovementAction(PlayerState actionState, float duration)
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
}*/

void spawnPlayer(PlayerType type, int lane)
{
    if (lane < 0 || lane >= LANES)
    {
        std::cout << "Invalid lane.\n";
        return;
    }

    Player player{};

    player.id = nextPlayerId++;
    player.type = type;
    player.lane = lane;
    player.position = glm::vec2(lanes[lane].xStart + 0.08f, laneY(lane));
    player.health = type == PlayerType::Defense ? 7 : 5;
    player.speed = type == PlayerType::Melee ? 0.19f :
        type == PlayerType::Ranged ? 0.15f : 0.0f;
    player.state = PlayerState::Moving;
    player.attackTimer = 0.0f;
    player.animationTime = 0.0f;
    player.actionTimer = 0.0f;

    players.push_back(player);

    std::cout << "Spawned player " << player.id
        << " in lane " << lanes[lane].id << ".\n";
}

void spawnMelee(int lane)
{
    spawnPlayer(PlayerType::Melee, lane);
}

void resetPlayers()
{
    players.clear();
    nextPlayerId = 1;
    selectedLane = 0;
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

    // Upload vertices and configure their attributes.
    std::vector<float> vertices = createPlayerVertices();
    glBufferData(GL_ARRAY_BUFFER,
        vertices.size() * sizeof(float),
        vertices.data(), GL_STATIC_DRAW);

    // Each vertex: 3 position floats + 3 color floats.
    GLsizei stride = 6 * sizeof(float);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride,
        (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    return true;
}

// Tasks 2.8 and 2.9: melee attacks are owned by the player system.
// Call this once per frame, before update(dt), with the real enemy vector.
void updatePlayerMeleeAttacks(std::vector<Enemy>& enemies, float dt)
{
    const float meleeRange = 0.105f;
    const float attackCooldown = 0.70f;

    if (dt < 0.0f) dt = 0.0f;
    if (dt > 0.05f) dt = 0.05f;

    for (Player& player : players)
    {
        if (player.type != PlayerType::Melee ||
            player.state == PlayerState::Dead || player.health <= 0)
            continue;

        Enemy* target = nullptr;
        float closestDistance = meleeRange;

        for (Enemy& enemy : enemies)
        {
            if (enemy.state == EnemyState::Dead || enemy.health <= 0 ||
                enemy.lane != player.lane)
                continue;

            // The player advances right, so only attack enemies ahead.
            float distance = enemy.position.x - player.position.x;
            if (distance >= 0.0f && distance <= closestDistance)
            {
                closestDistance = distance;
                target = &enemy;
            }
        }

        if (target == nullptr)
        {
            if (player.state == PlayerState::Attacking)
                player.state = PlayerState::Moving;
            player.attackTimer = 0.0f;
            continue;
        }

        // Stop the player when close enough to hit the enemy.
        // Do not interrupt a jump or duck currently in progress.
        if (player.state != PlayerState::Jumping &&
            player.state != PlayerState::Ducking)
            player.state = PlayerState::Attacking;

        player.attackTimer -= dt;

        if (player.attackTimer <= 0.0f)
        {
            damageEnemy(*target, 1); // Exactly one damage per attack.
            player.attackTimer = attackCooldown;
        }

        if (target->state == EnemyState::Dead || target->health <= 0)
        {
            if (player.state == PlayerState::Attacking)
                player.state = PlayerState::Moving;
            player.attackTimer = 0.0f;
        }
    }
}

void update(float dt)
{
    // Avoid huge movement jumps if a frame takes too long.
    if (dt < 0.0f) dt = 0.0f;
    if (dt > 0.05f) dt = 0.05f;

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

        if (player.type != PlayerType::Defense &&
            (player.state == PlayerState::Moving ||
            player.state == PlayerState::Jumping ||
            player.state == PlayerState::Ducking))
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

    glUseProgram(playerShaderProgram);
    glBindVertexArray(playerVAO);

    for (const Player& player : players)
        drawOnePlayer(player);

    glBindVertexArray(0);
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

/*void keyCallback(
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

}*/
