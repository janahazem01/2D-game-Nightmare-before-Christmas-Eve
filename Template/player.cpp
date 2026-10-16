#include "player.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <cmath>
#include <algorithm>
#include <iostream>
#include <vector>

// --------------------------------------
// Constants
// --------------------------------------

constexpr float PI = 3.14159265359f;

constexpr float MELEE_SPEED = 0.19f;
constexpr float MELEE_RANGE = 0.115f;
constexpr float ATTACK_INTERVAL = 0.65f;

// --------------------------------------
// Global player/enemy data
// --------------------------------------

std::vector<Player> players;
std::vector<Enemy> enemies;

int nextPlayerId = 1;
int selectedLane = 0;

// OpenGL resources
static GLuint playerVAO = 0;
static GLuint playerVBO = 0;
static GLuint playerShader = 0;

static GLint transformLocation = -1;
static GLint tintLocation = -1;

// --------------------------------------
// Lane positioning
// --------------------------------------

float laneY(int lane)
{
    return 0.48f - lane * 0.46f;
}

// --------------------------------------
// Tasks 2.3-2.4: Create Melee Player
// --------------------------------------

void spawnMelee(int lane)
{
    if (lane < 0 || lane >= LANES)
        return;

    Player p;

    p.id = nextPlayerId++;
    p.type = PlayerType::Melee;
    p.lane = lane;

    p.position = glm::vec2(
        LEFT + 0.055f,
        laneY(lane)
    );

    p.health = 5;
    p.speed = MELEE_SPEED;
    p.state = PlayerState::Moving;

    p.attackTimer = 0.0f;
    p.animationTime = 0.0f;
    p.actionTimer = 0.0f;

    players.push_back(p);
}



// --------------------------------------
// Tasks 2.5-2.10: Melee Player Logic
// --------------------------------------

void update(float dt)
{
    dt = std::clamp(dt, 0.0f, 0.05f);

    for (Player& p : players)
    {
        if (p.state == PlayerState::Dead)
            continue;

        p.animationTime += dt;
        p.attackTimer += dt;

        // Update jump/duck duration
        if (p.actionTimer > 0.0f)
        {
            p.actionTimer -= dt;

            if (p.actionTimer <= 0.0f)
            {
                p.actionTimer = 0.0f;
                p.state = PlayerState::Moving;
            }
        }

        // Find closest living enemy ahead
        // in the SAME lane.
        Enemy* target = nullptr;
        float closest = 1000.0f;

       

        // Task 2.6: Detect enemy in melee range
        if (target != nullptr &&
            closest <= MELEE_RANGE)
        {
            // Task 2.7: Stop movement
            p.state = PlayerState::Attacking;

            // Tasks 2.8-2.9: Melee attack
            if (p.attackTimer >= ATTACK_INTERVAL)
            {
                p.attackTimer = 0.0f;

                // Exactly 1 damage per attack
                target->health -= 1;

                std::cout
                    << "Player " << p.id
                    << " attacked Enemy "
                    << target->id
                    << ". Enemy health: "
                    << target->health
                    << std::endl;

                // Task 2.10: Enemy defeated
                if (target->health <= 0)
                {
                    target->health = 0;
                    target->alive = false;

                    p.state = PlayerState::Moving;

                    std::cout
                        << "Enemy defeated!"
                        << std::endl;
                }
            }
        }
        else
        {
            // Resume normal movement
            if (p.state != PlayerState::Jumping &&
                p.state != PlayerState::Ducking)
            {
                p.state = PlayerState::Moving;
            }
        }

        // Task 2.5: Move automatically right
        if (p.state == PlayerState::Moving ||
            p.state == PlayerState::Jumping ||
            p.state == PlayerState::Ducking)
        {
            p.position.x += p.speed * dt;

            p.position.x = std::min(
                RIGHT,
                p.position.x
            );
        }
    }

    // ----------------------------------
    // Temporary enemy movement
    // ----------------------------------

    for (Enemy& e : enemies)
    {
        if (!e.alive)
            continue;

        bool blocked = false;

        for (const Player& p : players)
        {
            if (p.state == PlayerState::Dead)
                continue;

            if (p.lane != e.lane)
                continue;

            float distance = std::abs(
                p.position.x - e.position.x
            );

            if (distance <= MELEE_RANGE)
            {
                blocked = true;
                break;
            }
        }

        if (!blocked)
        {
            e.position.x -= e.speed * dt;

            e.position.x = std::max(
                LEFT,
                e.position.x
            );
        }
    }
}

// --------------------------------------
// Vertex shader
// --------------------------------------

static const char* VS = R"(
#version 430 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aColor;

out vec3 vColor;

uniform mat4 u_Transform;

void main()
{
    gl_Position =
        u_Transform * vec4(aPos, 1.0);

    vColor = aColor;
}
)";

// --------------------------------------
// Fragment shader
// --------------------------------------

static const char* FS = R"(
#version 430 core

in vec3 vColor;

out vec4 FragColor;

uniform vec4 u_Tint;

void main()
{
    FragColor =
        vec4(vColor, 1.0) * u_Tint;
}
)";

// --------------------------------------
// Shader compilation
// --------------------------------------

static GLuint compile(
    GLenum type,
    const char* src
)
{
    GLuint shader = glCreateShader(type);

    glShaderSource(
        shader,
        1,
        &src,
        nullptr
    );

    glCompileShader(shader);

    GLint success = GL_FALSE;

    glGetShaderiv(
        shader,
        GL_COMPILE_STATUS,
        &success
    );

    if (!success)
    {
        char infoLog[512] = {};

        glGetShaderInfoLog(
            shader,
            512,
            nullptr,
            infoLog
        );

        std::cerr
            << "Shader compilation failed:\n"
            << infoLog
            << std::endl;

        glDeleteShader(shader);

        return 0;
    }

    return shader;
}

// --------------------------------------
// Initialize graphics
// --------------------------------------

bool initializePlayerGraphics()
{
    GLuint vertexShader =
        compile(GL_VERTEX_SHADER, VS);

    GLuint fragmentShader =
        compile(GL_FRAGMENT_SHADER, FS);

    if (!vertexShader || !fragmentShader)
    {
        if (vertexShader)
            glDeleteShader(vertexShader);

        if (fragmentShader)
            glDeleteShader(fragmentShader);

        return false;
    }

    playerShader = glCreateProgram();

    glAttachShader(
        playerShader,
        vertexShader
    );

    glAttachShader(
        playerShader,
        fragmentShader
    );

    glLinkProgram(playerShader);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    GLint success = GL_FALSE;

    glGetProgramiv(
        playerShader,
        GL_LINK_STATUS,
        &success
    );

    if (!success)
    {
        char infoLog[512] = {};

        glGetProgramInfoLog(
            playerShader,
            512,
            nullptr,
            infoLog
        );

        std::cerr
            << "Shader linking failed:\n"
            << infoLog
            << std::endl;

        glDeleteProgram(playerShader);
        playerShader = 0;

        return false;
    }

    transformLocation = glGetUniformLocation(
        playerShader,
        "u_Transform"
    );

    tintLocation = glGetUniformLocation(
        playerShader,
        "u_Tint"
    );

    glGenVertexArrays(1, &playerVAO);
    glGenBuffers(1, &playerVBO);

    glBindVertexArray(playerVAO);
    glBindBuffer(GL_ARRAY_BUFFER, playerVBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        6 * 6 * sizeof(float),
        nullptr,
        GL_DYNAMIC_DRAW
    );

    glVertexAttribPointer(
        0, 3, GL_FLOAT, GL_FALSE,
        6 * sizeof(float),
        (void*)0
    );

    glEnableVertexAttribArray(0);

    glVertexAttribPointer(
        1, 3, GL_FLOAT, GL_FALSE,
        6 * sizeof(float),
        (void*)(3 * sizeof(float))
    );

    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    return true;
}

// --------------------------------------
// Draw a colored rectangle
// --------------------------------------

static void drawRect(
    float x,
    float y,
    float width,
    float height,
    float r,
    float g,
    float b
)
{
    float vertices[] = {
        x, y, 0, r,g,b,
        x + width, y, 0, r,g,b,
        x + width, y + height, 0, r,g,b,

        x, y, 0, r,g,b,
        x + width, y + height, 0, r,g,b,
        x, y + height, 0, r,g,b
    };

    glm::mat4 transform(1.0f);

    glUniformMatrix4fv(
        transformLocation,
        1,
        GL_FALSE,
        glm::value_ptr(transform)
    );

    glUniform4f(
        tintLocation,
        1.0f, 1.0f, 1.0f, 1.0f
    );

    glBindVertexArray(playerVAO);
    glBindBuffer(GL_ARRAY_BUFFER, playerVBO);

    glBufferSubData(
        GL_ARRAY_BUFFER,
        0,
        sizeof(vertices),
        vertices
    );

    glDrawArrays(GL_TRIANGLES, 0, 6);
}

// --------------------------------------
// Render players and enemies
// --------------------------------------

void render()
{
    if (!playerShader)
        return;

    glUseProgram(playerShader);

    // Draw horizontal lanes
    for (int lane = 0; lane < LANES; lane++)
    {
        float y = laneY(lane);

        drawRect(
            LEFT, y - 0.17f,
            RIGHT - LEFT, 0.34f,
            0.17f, 0.22f, 0.25f
        );

        // Highlight selected lane
        if (lane == selectedLane)
        {
            drawRect(
                LEFT, y - 0.17f,
                RIGHT - LEFT, 0.015f,
                0.95f, 0.80f, 0.20f
            );
        }
    }

    // Draw melee players
    for (const Player& p : players)
    {
        if (p.state == PlayerState::Dead)
            continue;

        float x = p.position.x;
        float y = p.position.y;

        float verticalOffset = 0.0f;

        if (p.state == PlayerState::Jumping)
            verticalOffset = 0.08f;

        float bodyHeight = 0.10f;

        if (p.state == PlayerState::Ducking)
            bodyHeight = 0.055f;

        y += verticalOffset;

        // Legs
        drawRect(
            x - 0.035f, y - 0.075f,
            0.025f, 0.055f,
            0.18f, 0.25f, 0.55f
        );

        drawRect(
            x + 0.010f, y - 0.075f,
            0.025f, 0.055f,
            0.18f, 0.25f, 0.55f
        );

        // Body
        drawRect(
            x - 0.045f, y - 0.025f,
            0.09f, bodyHeight,
            0.20f, 0.45f, 0.85f
        );

        // Head
        drawRect(
            x - 0.025f,
            y + bodyHeight - 0.020f,
            0.05f, 0.05f,
            0.95f, 0.78f, 0.55f
        );

        // Animated melee weapon
        float weaponAngle = 0.0f;

        if (p.state == PlayerState::Attacking)
        {
            weaponAngle =
                std::sin(
                    p.animationTime * 14.0f
                ) * 0.04f;
        }

        drawRect(
            x + 0.045f,
            y + weaponAngle,
            0.07f,
            0.018f,
            0.85f, 0.85f, 0.90f
        );

        // Health bar background
        drawRect(
            x - 0.05f,
            y + 0.16f,
            0.10f,
            0.015f,
            0.40f, 0.05f, 0.05f
        );

        // Remaining health
        float healthRatio =
            std::clamp(p.health / 5.0f, 0.0f, 1.0f);

        drawRect(
            x - 0.05f,
            y + 0.16f,
            0.10f * healthRatio,
            0.015f,
            0.10f, 0.90f, 0.20f
        );
    }

    

    glBindVertexArray(0);
}

// --------------------------------------
// Keyboard input
// --------------------------------------

void keyCallback(
    GLFWwindow* window,
    int key,
    int scancode,
    int action,
    int mods
)
{
    if (action != GLFW_PRESS)
        return;

    // Select lane
    if (key == GLFW_KEY_1)
        selectedLane = 0;

    if (key == GLFW_KEY_2)
        selectedLane = 1;

    if (key == GLFW_KEY_3)
        selectedLane = 2;

    // Spawn melee player
    if (key == GLFW_KEY_SPACE)
        spawnMelee(selectedLane);

    // Jump
    if (key == GLFW_KEY_W ||
        key == GLFW_KEY_UP)
    {
        for (Player& p : players)
        {
            if (p.lane == selectedLane &&
                p.state != PlayerState::Dead)
            {
                p.state = PlayerState::Jumping;
                p.actionTimer = 0.55f;
            }
        }
    }

    // Duck
    if (key == GLFW_KEY_S ||
        key == GLFW_KEY_DOWN)
    {
        for (Player& p : players)
        {
            if (p.lane == selectedLane &&
                p.state != PlayerState::Dead)
            {
                p.state = PlayerState::Ducking;
                p.actionTimer = 0.55f;
            }
        }
    }

    if (key == GLFW_KEY_ESCAPE)
        glfwSetWindowShouldClose(window, true);
}

// --------------------------------------
// Cleanup graphics
// --------------------------------------

void cleanupPlayerGraphics()
{
    if (playerVAO)
    {
        glDeleteVertexArrays(1, &playerVAO);
        playerVAO = 0;
    }

    if (playerVBO)
    {
        glDeleteBuffers(1, &playerVBO);
        playerVBO = 0;
    }

    if (playerShader)
    {
        glDeleteProgram(playerShader);
        playerShader = 0;
    }
}
