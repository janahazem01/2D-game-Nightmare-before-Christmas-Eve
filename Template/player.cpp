#include "player.h"
#include "lane.h"
#include "melee.h"
#include "Ranged.h"
#include "Defense.h"
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <vector>

std::vector<Player> players;
int selectedLane = 0;
static int nextPlayerId = 1;
static GLuint playerShaderProgram = 0;
static GLuint healthVAO = 0;
static GLuint healthVBO = 0;

static const char* vertexShaderSource = R"(
#version 430 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;
out vec3 vColor;
uniform mat4 u_Transform;
void main()
{
    gl_Position = u_Transform * vec4(aPos, 1.0);
    vColor = aColor;
}
)";

static const char* fragmentShaderSource = R"(
#version 430 core
in vec3 vColor;
out vec4 FragColor;
uniform vec4 u_Tint;
uniform float u_Damage;
void main()
{
    vec3 color = mix(vColor, vec3(1.0, 0.0, 0.0), u_Damage);
    FragColor = vec4(color, 1.0) * u_Tint;
}
)";

static GLuint compilePlayerShader(GLenum type, const char* source)
{
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    int success = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (success == 0)
    {
        char message[512];
        glGetShaderInfoLog(shader, 512, nullptr, message);
        std::cout << "Shader error: " << message << "\n";
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

static GLuint createPlayerShaderProgram()
{
    GLuint vertexShader = compilePlayerShader(GL_VERTEX_SHADER, vertexShaderSource);
    GLuint fragmentShader = compilePlayerShader(GL_FRAGMENT_SHADER, fragmentShaderSource);
    if (vertexShader == 0 || fragmentShader == 0)
    {
        if (vertexShader != 0) glDeleteShader(vertexShader);
        if (fragmentShader != 0) glDeleteShader(fragmentShader);
        return 0;
    }

    GLuint program = glCreateProgram();
    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    int success = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (success == 0)
    {
        char message[512];
        glGetProgramInfoLog(program, 512, nullptr, message);
        std::cout << "Program error: " << message << "\n";
        glDeleteProgram(program);
        return 0;
    }
    return program;
}

static void initializeHealthBar()
{
    // A rectangle made from two triangles. Each vertex has XYZ and RGB.
    float vertices[] = {
        0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
        1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
        1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f,
        0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
        1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f,
        0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f
    };

    glGenVertexArrays(1, &healthVAO);
    glGenBuffers(1, &healthVBO);
    glBindVertexArray(healthVAO);
    glBindBuffer(GL_ARRAY_BUFFER, healthVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);
}
static void drawHealthNumber(int health, float x, float y)
{
    // 7 lines that can form any digit
    float lines[] = {
        0, 1, 0, 1,1,1,   1, 1, 0, 1,1,1, // top
        1, 1, 0, 1,1,1,   1, 0.5f, 0, 1,1,1, // upper right
        1, 0.5f, 0, 1,1,1,  1, 0, 0, 1,1,1, // lower right
        0, 0, 0, 1,1,1,   1, 0, 0, 1,1,1, // bottom
        0, 0, 0, 1,1,1,   0, 0.5f, 0, 1,1,1, // lower left
        0, 0.5f, 0, 1,1,1,  0, 1, 0, 1,1,1, // upper left
        0, 0.5f, 0, 1,1,1,  1, 0.5f, 0, 1,1,1 // middle
    };

    // Which lines each number needs
    int numbers[8][7] = {
        {1,1,1,1,1,1,0}, // 0
        {0,1,1,0,0,0,0}, // 1
        {1,1,0,1,1,0,1}, // 2
        {1,1,1,1,0,0,1}, // 3
        {0,1,1,0,0,1,1}, // 4
        {1,0,1,1,0,1,1}, // 5
        {1,0,1,1,1,1,1}, // 6
        {1,1,1,0,0,0,0}  // 7
    };

    if (health < 0) health = 0;
    if (health > 7) health = 7;

    glBindVertexArray(healthVAO);
    glBindBuffer(GL_ARRAY_BUFFER, healthVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(lines), lines, GL_DYNAMIC_DRAW);

    glm::mat4 transform(1.0f);
    transform = glm::translate(transform, glm::vec3(x, y, 0));
    transform = glm::scale(transform, glm::vec3(0.012f, 0.02f, 1));

    glUniformMatrix4fv(
        glGetUniformLocation(playerShaderProgram, "u_Transform"),
        1, GL_FALSE, glm::value_ptr(transform)
    );

    glUniform4f(
        glGetUniformLocation(playerShaderProgram, "u_Tint"),
        1, 1, 1, 1
    );

    glUniform1f(
        glGetUniformLocation(playerShaderProgram, "u_Damage"), 0
    );

    for (int i = 0; i < 7; i++)
    {
        if (numbers[health][i] == 1)
            glDrawArrays(GL_LINES, i * 2, 2);
    }

    glBindVertexArray(0);
}
static void drawHealthBar(const Player& player)
{
    int maxHealth = 5;
    if (player.type == PlayerType::Defense) maxHealth = 7;
    float remaining = (float)player.health / (float)maxHealth;
    if (remaining < 0.0f) remaining = 0.0f;
    if (remaining > 1.0f) remaining = 1.0f;

    glUseProgram(playerShaderProgram);
    glBindVertexArray(healthVAO);
    GLint transformLocation = glGetUniformLocation(playerShaderProgram, "u_Transform");
    GLint tintLocation = glGetUniformLocation(playerShaderProgram, "u_Tint");
    GLint damageLocation = glGetUniformLocation(playerShaderProgram, "u_Damage");
    glUniform1f(damageLocation, 0.0f);

    glm::mat4 transform(1.0f);
    transform = glm::translate(transform, glm::vec3(player.position.x - 0.035f, player.position.y + 0.15f, 0.0f));
    transform = glm::scale(transform, glm::vec3(0.07f, 0.012f, 1.0f));
    glUniformMatrix4fv(transformLocation, 1, GL_FALSE, glm::value_ptr(transform));
    glUniform4f(tintLocation, 1.0f, 0.0f, 0.0f, 1.0f);
    glDrawArrays(GL_TRIANGLES, 0, 6);

    glm::mat4 greenTransform(1.0f);
    greenTransform = glm::translate(greenTransform, glm::vec3(player.position.x - 0.035f, player.position.y + 0.15f, 0.0f));
    greenTransform = glm::scale(greenTransform, glm::vec3(0.07f * remaining, 0.012f, 1.0f));
    glUniformMatrix4fv(transformLocation, 1, GL_FALSE, glm::value_ptr(greenTransform));
    glUniform4f(tintLocation, 0.0f, 1.0f, 0.0f, 1.0f);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
}

void spawnPlayer(PlayerType type, int lane)
{
    if (lane < 0 || lane >= LANES) return;
    Player player{};
    player.id = nextPlayerId++;
    player.type = type;
    player.lane = lane;
    player.position = glm::vec2(lanes[lane].xStart + 0.08f, laneY(lane));
    if (type == PlayerType::Melee)
    {
        player.health = 5;
        player.speed = 0.19f;
    }
    else if (type == PlayerType::Ranged)
    {
        player.health = 5;
        player.speed = 0.15f;
    }
    else
    {
        player.health = 7;
        player.speed = 0.0f;
    }
    player.state = PlayerState::Moving;
    player.attackTimer = 0.0f;
    player.animationTime = 0.0f;
    player.actionTimer = 0.0f;
    players.push_back(player);
    std::cout << "Spawned player " << player.id << " in lane " << lane + 1 << "\n";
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

    if (!initializeMeleeGraphics())
    {
        glDeleteProgram(playerShaderProgram);
        playerShaderProgram = 0;
        return false;
    }

    if (!initializeRangedGraphics())
    {
        cleanupMeleeGraphics();
        glDeleteProgram(playerShaderProgram);
        playerShaderProgram = 0;
        return false;
    }
    if (!initializeDefenseGraphics())
    {
        return false;
    }
    initializeHealthBar();

    return true;
}
void update(float dt)
{
    if (dt < 0.0f) dt = 0.0f;
    if (dt > 0.05f) dt = 0.05f;
    for (Player& player : players)
    {
        if (player.health <= 0)
        {
            player.state = PlayerState::Dead;
            continue;
        }
        if (player.state == PlayerState::Dead) continue;
        if (player.lane < 0 || player.lane >= LANES) continue;
        player.animationTime += dt;
        if (player.state == PlayerState::Jumping || player.state == PlayerState::Ducking)
        {
            player.actionTimer -= dt;
            if (player.actionTimer <= 0.0f)
            {
                player.actionTimer = 0.0f;
                player.state = PlayerState::Moving;
            }
        }
        if (player.state == PlayerState::Moving || player.state == PlayerState::Jumping || player.state == PlayerState::Ducking)
        {
            player.position.x += player.speed * dt;
            float rightLimit = lanes[player.lane].xEnd - 0.05f;
            if (player.position.x > rightLimit) player.position.x = rightLimit;
        }
    }
    // Remove players that reached the right border.
    for (int i = 0; i < (int)players.size(); i++)
    {
        if (players[i].position.x >= lanes[players[i].lane].xEnd - 0.05f)
        {
            players.erase(players.begin() + i);
            i--;
        }
    }
}

void render()
{
    if (playerShaderProgram == 0)
        return;

    glUseProgram(playerShaderProgram);

    for (const Player& player : players)
    {
        if (player.health <= 0 ||
            player.state == PlayerState::Dead)
            continue;

        if (player.type == PlayerType::Melee)
        {
            drawMelee(player, playerShaderProgram);
        }

        if (player.type == PlayerType::Ranged)
        {
            drawRanged(player, playerShaderProgram);
        }
        if (player.type == PlayerType::Defense)
        {
            drawDefense(player, playerShaderProgram);
        }

        drawHealthBar(player);
    }

    // Draw the arrows AFTER drawing the players
    drawRangedArrows(playerShaderProgram);

    glUseProgram(0);
}void cleanupPlayerGraphics()
{
    cleanupMeleeGraphics();
    cleanupRangedGraphics();
    cleanupDefenseGraphics();

    if (healthVBO != 0)
        glDeleteBuffers(1, &healthVBO);

    if (healthVAO != 0)
        glDeleteVertexArrays(1, &healthVAO);

    if (playerShaderProgram != 0)
        glDeleteProgram(playerShaderProgram);


    healthVBO = 0;
    healthVAO = 0;
    playerShaderProgram = 0;
}
