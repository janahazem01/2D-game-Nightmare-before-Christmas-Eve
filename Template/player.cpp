#include "player.h"
#include "Enemy.h"
#include "Collision.h"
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
#include <string>
#include "TextRenderer.h"
#include <ft2build.h>
#include FT_FREETYPE_H
#include <map>

std::vector<Player> players;
int selectedLane = 0;
static int nextPlayerId = 1;
extern TextRenderer textRenderer;
static GLuint playerShaderProgram = 0;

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

    int success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetShaderInfoLog(shader, 512, nullptr, infoLog);
        std::cerr << "Shader compile error ("
            << (type == GL_VERTEX_SHADER ? "vertex" : "fragment")
            << "):\n" << infoLog << std::endl;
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

    int success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);

    if (!success) {
        char message[512];
        glGetProgramInfoLog(program, 512, nullptr, message);
        std::cerr << "Program link error:\n" << message << std::endl;
    }
    return program;
}

GLuint healthVAO;
GLuint healthVBO;

static void initializeHealth()
{
    glGenVertexArrays(1, &healthVAO);
    glGenBuffers(1, &healthVBO);

    glBindVertexArray(healthVAO);
    glBindBuffer(GL_ARRAY_BUFFER, healthVBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        sizeof(float) * 6 * 4,
        NULL,
        GL_DYNAMIC_DRAW
    );

    glVertexAttribPointer(
        0,
        4,
        GL_FLOAT,
        GL_FALSE,
        4 * sizeof(float),
        (void*)0
    );

    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}


static void drawHealthNumber(
    TextRenderer& textRenderer,
    int health,
    float x,
    float y)
{
    std::string text = std::to_string(health);

    float screenX = (x + 1.0f) * WIDTH / 2.0f;
    float screenY = (y + 1.0f) * HEIGHT / 2.0f;

    textRenderer.renderText(
        text,
        screenX,
        screenY,
        0.5f,
        glm::vec3(1.0f, 1.0f, 0.0f)
    );
}

static void drawHealthBar(
    const Player& player,
    TextRenderer& textRenderer)
{
    drawHealthNumber(
        textRenderer,
        player.health,
        player.position.x,
        player.position.y + 0.20f
    );
}//static void drawHealthBar(const Player& player)
//{
//    glUseProgram(playerShaderProgram);
//
//    drawHealthNumber(
//        player.health,
//        player.position.x - 0.0175f,
//        player.position.y + 0.18f
//    );
//}

void spawnPlayer(PlayerType type, int lane)
{
    //if (lane < 0 || lane >= LANES) return;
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

//void spawnMelee(int lane)
//{
//    spawnPlayer(PlayerType::Melee, lane);
//}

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
    initializeHealth();
    return true;
}
// 1. Update jumping and ducking timers
void updatePlayerAction(Player& player, float dt)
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
}


// 2. Check whether a player is touching an enemy
bool playerTouchesEnemy(const Player& player, const Enemy& enemy,glm::vec2 position)
{
    if (enemy.health <= 0 || enemy.state == EnemyState::Dead)
        return false;

   /* if (player.lane != enemy.lane)
        return false;*/

    float x = position.x;
    float y = position.y;

    glm::vec2 bottomLeft(x - 0.075f, y - 0.025f);
    glm::vec2 bottomRight(x + 0.075f, y - 0.025f);
    glm::vec2 topRight(x + 0.075f, y + 0.165f);
    glm::vec2 topLeft(x - 0.075f, y + 0.165f);

    return pointInTriangle(enemy.position, bottomLeft, bottomRight, topRight) ||
        pointInTriangle(enemy.position, bottomLeft, topRight, topLeft);
}


// 3. Check collision with all enemies
bool isTouchingAnyEnemy(const Player& player,
    const std::vector<Enemy>& enemies,
    glm::vec2 position)
{
    for (const Enemy& enemy : enemies)
    {
        if (playerTouchesEnemy(player, enemy, position))
        {
            return true;
        }
    }

    return false;
}


// 4. Check whether a player is allowed to move
bool canPlayerMove(const Player& player)
{
    return player.state == PlayerState::Moving ||
        player.state == PlayerState::Jumping ||
        player.state == PlayerState::Ducking;
}


// 5. Move the player while checking for collisions
void movePlayer(Player& player, float dt,
    const std::vector<Enemy>& enemies)
{
    float rightLimit = lanes[player.lane].xEnd - 0.05f;

    float nextX = player.position.x + player.speed * dt;

    if (nextX > rightLimit)
        nextX = rightLimit;

    float step = 0.001f;

    while (player.position.x < nextX)
    {
        float testX = player.position.x + step;

        if (testX > nextX)
            testX = nextX;

        glm::vec2 testPosition(testX, player.position.y);

        bool hit = isTouchingAnyEnemy(player, enemies, testPosition);

        player.position.x = testX;

        if (hit)
            break;
    }
}


// 6. Update one player
void updateOnePlayer(Player& player, float dt,
    const std::vector<Enemy>& enemies)
{
    if (player.health <= 0)
    {
        player.state = PlayerState::Dead;
        return;
    }

    if (player.state == PlayerState::Dead)
        return;

   /* if (player.lane < 0 || player.lane >= LANES)
        return;*/

    updatePlayerAction(player, dt);

    if (isTouchingAnyEnemy(player, enemies, player.position))
        return;

    if (player.type == PlayerType::Melee &&
        player.state == PlayerState::Attacking)
    {
        player.state = PlayerState::Moving;
    }

    if (!canPlayerMove(player))
        return;

    movePlayer(player, dt, enemies);
}


// 7. Remove players that reach the end of their lane
void removePlayersAtEnd()
{
    for (int i = 0; i < (int)players.size(); i++)
    {
        if (players[i].lane < 0 || players[i].lane >= LANES)
            continue;

        float rightLimit = lanes[players[i].lane].xEnd - 0.05f;

        if (players[i].position.x >= rightLimit)
        {
            players.erase(players.begin() + i);
            i--;
        }
    }
}


// MAIN UPDATE FUNCTION
void update(float dt, const std::vector<Enemy>& enemies)
{
    if (dt < 0.0f)
        dt = 0.0f;

    if (dt > 0.05f)
        dt = 0.05f;

    for (Player& player : players)
    {
        updateOnePlayer(player, dt, enemies);
    }

    removePlayersAtEnd();
}
void update(float dt)
{
    const std::vector<Enemy> noEnemies;
    update(dt, noEnemies);
}


// Draw only a preview. This player is not added to the game or combat system.

float getPlayerDamage(const Player& player)
{
    float maxHealth = 5.0f;

    if (player.type == PlayerType::Defense)
    {
        maxHealth = 7.0f;
    }

    float damage = (maxHealth - player.health) / maxHealth;

    return damage;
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

        drawHealthBar(player, textRenderer);
    }

    // Draw arrows after drawing all players
    drawRangedArrows(playerShaderProgram);

    glUseProgram(0);
}
void cleanupPlayerGraphics()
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
