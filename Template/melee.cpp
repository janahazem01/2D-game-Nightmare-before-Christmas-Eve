//#include "melee.h"
//#include "Enemy.h"
//#include "Collision.h"
//#include <glad/glad.h>
//#include <glm/glm.hpp>
//#include <glm/gtc/matrix_transform.hpp>
//#include <glm/gtc/type_ptr.hpp>
//#include <cmath>
//#include <vector>
//
//static GLuint meleeVAO = 0;
//static GLuint meleeVBO = 0;
//
//// Each part's first vertex and number of vertices in the array.
//static GLint headStart = 0;
//static GLint headCount = 26;
//static GLint hairStart = 26;
//static GLint hairCount = 6;
//static GLint bodyStart = 32;
//static GLint bodyCount = 12;
//static GLint armsStart = 44;
//static GLint armsCount = 4;
//static GLint leftLegStart = 48;
//static GLint leftLegCount = 2;
//static GLint rightLegStart = 50;
//static GLint rightLegCount = 2;
//static GLint swordStart = 52;
//static GLint swordCount = 9;
//
//bool initializeMeleeGraphics()
//{
//    // x, y, z, red, green, blue
//    float vertices[] = {
//        // HEAD
//        0.0f, 0.075f, 0.0f, 1.0f, 0.78f, 0.6f,
//        0.028f, 0.075f, 0.0f, 1.0f, 0.78f, 0.6f,
//        0.027046f, 0.082247f, 0.0f, 1.0f, 0.78f, 0.6f,
//        0.024249f, 0.089f, 0.0f, 1.0f, 0.78f, 0.6f,
//        0.019799f, 0.094799f, 0.0f, 1.0f, 0.78f, 0.6f,
//        0.014f, 0.099249f, 0.0f, 1.0f, 0.78f, 0.6f,
//        0.007247f, 0.102046f, 0.0f, 1.0f, 0.78f, 0.6f,
//        0.0f, 0.103f, 0.0f, 1.0f, 0.78f, 0.6f,
//        -0.007247f, 0.102046f, 0.0f, 1.0f, 0.78f, 0.6f,
//        -0.014f, 0.099249f, 0.0f, 1.0f, 0.78f, 0.6f,
//        -0.019799f, 0.094799f, 0.0f, 1.0f, 0.78f, 0.6f,
//        -0.024249f, 0.089f, 0.0f, 1.0f, 0.78f, 0.6f,
//        -0.027046f, 0.082247f, 0.0f, 1.0f, 0.78f, 0.6f,
//        -0.028f, 0.075f, 0.0f, 1.0f, 0.78f, 0.6f,
//        -0.027046f, 0.067753f, 0.0f, 1.0f, 0.78f, 0.6f,
//        -0.024249f, 0.061f, 0.0f, 1.0f, 0.78f, 0.6f,
//        -0.019799f, 0.055201f, 0.0f, 1.0f, 0.78f, 0.6f,
//        -0.014f, 0.050751f, 0.0f, 1.0f, 0.78f, 0.6f,
//        -0.007247f, 0.047954f, 0.0f, 1.0f, 0.78f, 0.6f,
//        0.0f, 0.047f, 0.0f, 1.0f, 0.78f, 0.6f,
//        0.007247f, 0.047954f, 0.0f, 1.0f, 0.78f, 0.6f,
//        0.014f, 0.050751f, 0.0f, 1.0f, 0.78f, 0.6f,
//        0.019799f, 0.055201f, 0.0f, 1.0f, 0.78f, 0.6f,
//        0.024249f, 0.061f, 0.0f, 1.0f, 0.78f, 0.6f,
//        0.027046f, 0.067753f, 0.0f, 1.0f, 0.78f, 0.6f,
//        0.028f, 0.075f, 0.0f, 1.0f, 0.78f, 0.6f,
//
//        // HAIR
//        -0.03f, 0.092f, 0.0f, 0.3f, 0.17f, 0.1f,
//        0.025f, 0.092f, 0.0f, 0.3f, 0.17f, 0.1f,
//        0.0f, 0.12f, 0.0f, 0.3f, 0.17f, 0.1f,
//        -0.03f, 0.092f, 0.0f, 0.3f, 0.17f, 0.1f,
//        -0.038f, 0.108f, 0.0f, 0.3f, 0.17f, 0.1f,
//        -0.01f, 0.102f, 0.0f, 0.3f, 0.17f, 0.1f,
//
//        // BODY
//        -0.022f, -0.015f, 0.0f, 0.25f, 0.23f, 0.24f,
//        0.022f, -0.015f, 0.0f, 0.25f, 0.23f, 0.24f,
//        0.022f, 0.05f, 0.0f, 0.25f, 0.23f, 0.24f,
//        -0.022f, -0.015f, 0.0f, 0.25f, 0.23f, 0.24f,
//        0.022f, 0.05f, 0.0f, 0.25f, 0.23f, 0.24f,
//        -0.022f, 0.05f, 0.0f, 0.25f, 0.23f, 0.24f,
//
//        -0.018f, -0.025f, 0.0f, 0.42f, 0.27f, 0.18f,
//        0.018f, -0.025f, 0.0f, 0.42f, 0.27f, 0.18f,
//        0.018f, 0.005f, 0.0f, 0.42f, 0.27f, 0.18f,
//        -0.018f, -0.025f, 0.0f, 0.42f, 0.27f, 0.18f,
//        0.018f, 0.005f, 0.0f, 0.42f, 0.27f, 0.18f,
//        -0.018f, 0.005f, 0.0f, 0.42f, 0.27f, 0.18f,
//
//        // ARMS
//        -0.02f, 0.035f, 0.0f, 1.0f, 0.78f, 0.6f,
//        -0.055f, 0.01f, 0.0f, 1.0f, 0.78f, 0.6f,
//        0.02f, 0.035f, 0.0f, 1.0f, 0.78f, 0.6f,
//        0.065f, 0.01f, 0.0f, 1.0f, 0.78f, 0.6f,
//
//        // LEFT LEG
//        0.0f, 0.0f, 0.0f, 0.2f, 0.19f, 0.2f,
//        0.0f, -0.05f, 0.0f, 0.2f, 0.19f, 0.2f,
//
//        // RIGHT LEG
//        0.0f, 0.0f, 0.0f, 0.2f, 0.19f, 0.2f,
//        0.0f, -0.05f, 0.0f, 0.2f, 0.19f, 0.2f,
//
//        // SWORD
//        -0.06f, 0.005f, 0.0f, 0.45f, 0.27f, 0.12f,
//        -0.052f, 0.005f, 0.0f, 0.45f, 0.27f, 0.12f,
//        -0.052f, 0.035f, 0.0f, 0.45f, 0.27f, 0.12f,
//        -0.06f, 0.005f, 0.0f, 0.45f, 0.27f, 0.12f,
//        -0.052f, 0.035f, 0.0f, 0.45f, 0.27f, 0.12f,
//        -0.06f, 0.035f, 0.0f, 0.45f, 0.27f, 0.12f,
//
//        -0.062f, 0.035f, 0.0f, 0.75f, 0.75f, 0.78f,
//        -0.05f, 0.035f, 0.0f, 0.75f, 0.75f, 0.78f,
//        -0.025f, 0.155f, 0.0f, 0.75f, 0.75f, 0.78f,
//    };
//
//
//    glGenVertexArrays(1, &meleeVAO);
//    glGenBuffers(1, &meleeVBO);
//    glBindVertexArray(meleeVAO);
//    glBindBuffer(GL_ARRAY_BUFFER, meleeVBO);
//    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
//
//    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
//    glEnableVertexAttribArray(0);
//
//    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
//    glEnableVertexAttribArray(1);
//
//    glBindBuffer(GL_ARRAY_BUFFER, 0);
//    glBindVertexArray(0);
//    return true;
//}
//
//void drawMelee(const Player& player, GLuint shaderProgram)
//{
//    glUseProgram(shaderProgram);
//    glBindVertexArray(meleeVAO);
//
//    GLint transformLocation =glGetUniformLocation(shaderProgram, "u_Transform");
//
//    GLint tintLocation =glGetUniformLocation(shaderProgram, "u_Tint");
//
//    GLint damageLocation =glGetUniformLocation(shaderProgram, "u_Damage");
//
//
//    // --------------------------------
//    // DAMAGE COLOR
//    // --------------------------------
//
//    float damage = (5.0f - player.health) / 5.0f;
//
//    if (damage < 0.0f)
//        damage = 0.0f;
//
//    if (damage > 1.0f)
//        damage = 1.0f;
//
//    glUniform1f(damageLocation, damage);
//
//    glUniform4f(tintLocation, 1.0f, 1.0f, 1.0f, 1.0f);
//
//
//    // --------------------------------
//    // PLAYER POSITION
//    // --------------------------------
//
//
//    glm::mat4 transform(1.0f);
//
//    // Move the player to its lane.
//    transform = glm::translate(transform, glm::vec3(player.position.x, player.position.y, 0.0f));
//
//    // JUMP: move the character upward.
//    if (player.state == PlayerState::Jumping)
//    {
//        transform = glm::translate(transform,glm::vec3(0.0f, 0.12f, 0.0f));
//    }
//
//    // DUCK: make the character shorter.
//    if (player.state == PlayerState::Ducking)
//    {
//        transform = glm::translate(transform, glm::vec3(0.0f, -0.04f, 0.0f));
//
//        transform = glm::scale(transform, glm::vec3(1.0f, 0.5f, 1.0f));
//    }
//
//    // Send the position to the shader.
//    glUniformMatrix4fv(transformLocation, 1, GL_FALSE,glm::value_ptr(transform));
//
//
//    // HEAD, HAIR, BODY, ARMS
//    glDrawArrays(GL_TRIANGLE_FAN, headStart, headCount);
//    glDrawArrays(GL_TRIANGLES, hairStart, hairCount);
//    glDrawArrays(GL_TRIANGLES, bodyStart, bodyCount);
//
//    glLineWidth(5.0f);
//    glDrawArrays(GL_LINES, armsStart, armsCount);
//
//
//    // --------------------------------
//    // WALKING LEGS
//    // --------------------------------
//
//    float legAngle = 0.0f;
//
//    if (player.state == PlayerState::Moving)
//    {
//        legAngle = std::sin(player.animationTime * 10.0f) * 25.0f;
//    }
//
//    // Left leg
//    glm::mat4 leftLegTransform = transform;
//
//    leftLegTransform = glm::translate(leftLegTransform,glm::vec3(-0.010f, -0.025f, 0.0f));
//
//    leftLegTransform = glm::rotate(leftLegTransform,glm::radians(legAngle),glm::vec3(0.0f, 0.0f, 1.0f));
//
//    glUniformMatrix4fv(transformLocation, 1, GL_FALSE,glm::value_ptr(leftLegTransform));
//
//    glDrawArrays(GL_LINES, leftLegStart, leftLegCount);
//
//
//    // Right leg
//    glm::mat4 rightLegTransform = transform;
//
//    rightLegTransform = glm::translate(rightLegTransform,glm::vec3(0.010f, -0.025f, 0.0f));
//
//    rightLegTransform = glm::rotate(rightLegTransform,glm::radians(-legAngle),glm::vec3(0.0f, 0.0f, 1.0f));
//
//    glUniformMatrix4fv(transformLocation, 1, GL_FALSE,glm::value_ptr(rightLegTransform));
//
//    glDrawArrays(GL_LINES, rightLegStart, rightLegCount);
//
//
//    // --------------------------------
//    // SWORD ATTACK ANIMATION
//    // --------------------------------
//
//    float swordAngle = 0.0f;
//
//    if (player.state == PlayerState::Attacking)
//    {
//        float progress = player.attackTimer / 0.5f;
//        if (progress < 0.0f) progress = 0.0f;
//        if (progress > 1.0f) progress = 1.0f;
//
//        if (progress < 0.5f)
//        {
//            swordAngle = -130.0f * (progress * 2.0f);
//        }
//        else
//        {
//            swordAngle = -130.0f * (2.0f - progress * 2.0f);
//        }
//    }
//
//    glm::mat4 swordTransform = transform;
//
//    swordTransform = glm::translate(swordTransform,glm::vec3(-0.055f, 0.020f, 0.0f));
//
//    swordTransform = glm::rotate(swordTransform,glm::radians(swordAngle),glm::vec3(0.0f, 0.0f, 1.0f));
//
//    swordTransform = glm::translate(swordTransform,glm::vec3(0.055f, -0.020f, 0.0f));
//
//    glUniformMatrix4fv(transformLocation, 1, GL_FALSE,glm::value_ptr(swordTransform));
//
//    glDrawArrays(GL_TRIANGLES, swordStart, swordCount);
//
//    glBindVertexArray(0);
//}
//
//
//// ------------------------------------
//// CLEANUP
//// ------------------------------------
//
//void cleanupMeleeGraphics()
//{
//    if (meleeVBO != 0)
//        glDeleteBuffers(1, &meleeVBO);
//
//    if (meleeVAO != 0)
//        glDeleteVertexArrays(1, &meleeVAO);
//
//    meleeVBO = 0;
//    meleeVAO = 0;
//}
//
//// ------------------------------------
//// MELEE ATTACK LOGIC
//// ------------------------------------
//
//
//
//
//void updatePlayerMeleeAttacks(std::vector<Enemy>& enemies, float dt)
//{
//    if (dt <= 0.0f)
//        return;
//
//    for (int i = 0; i < players.size(); i++)
//    {
//        Player& player = players[i];
//
//        // Only living melee players can attack
//        if (player.type != PlayerType::Melee ||
//            player.health <= 0 ||
//            player.state == PlayerState::Dead)
//        {
//            continue;
//        }
//
//        Enemy* target = nullptr;
//
//        // Find an enemy colliding with this player
//        for (int j = 0; j < enemies.size(); j++)
//        {
//            Enemy& enemy = enemies[j];
//
//            // Ignore dead enemies
//            if (enemy.health <= 0 ||
//                enemy.state == EnemyState::Dead)
//            {
//                continue;
//            }
//
//            // Both must be in the same lane
//            if (player.lane != enemy.lane)
//            {
//                continue;
//            }
//
//            // Triangle collision from Collision.h
//            if (charactersCollide(player.position, enemy.position))
//            {
//                target = &enemy;
//                break;
//            }
//        }
//
//        // No collision: continue moving
//        if (target == nullptr)
//        {
//            if (player.state == PlayerState::Attacking)
//            {
//                player.state = PlayerState::Moving;
//            }
//
//            player.attackTimer = 0.0f;
//            continue;
//        }
//
//        // Collision detected: stop and attack
//        player.state = PlayerState::Attacking;
//
//        // Count time between attacks
//        player.attackTimer += dt;
//
//        // Attack every 0.5 seconds
//        if (player.attackTimer >= 0.5f)
//        {
//            player.attackTimer -= 0.5f;
//
//            // Enemy loses 1 health
//            damageEnemy(*target, 1);
//        }
//    }
//}
#include "melee.h"
#include "Enemy.h"
#include "Collision.h"
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <cmath>
#include <vector>

static GLuint meleeVAO = 0;
static GLuint meleeVBO = 0;

// Each part's first vertex and number of vertices in the array.
static GLint headStart = 0;
static GLint headCount = 26;
static GLint hairStart = 26;
static GLint hairCount = 6;
static GLint bodyStart = 32;
static GLint bodyCount = 12;
static GLint armsStart = 44;
static GLint armsCount = 4;
static GLint leftLegStart = 48;
static GLint leftLegCount = 2;
static GLint rightLegStart = 50;
static GLint rightLegCount = 2;
static GLint swordStart = 52;
static GLint swordCount = 9;

bool initializeMeleeGraphics()
{
    // x, y, z, red, green, blue
    float vertices[] = {
        // HEAD
        0.0f, 0.075f, 0.0f, 1.0f, 0.78f, 0.6f,
        0.028f, 0.075f, 0.0f, 1.0f, 0.78f, 0.6f,
        0.027046f, 0.082247f, 0.0f, 1.0f, 0.78f, 0.6f,
        0.024249f, 0.089f, 0.0f, 1.0f, 0.78f, 0.6f,
        0.019799f, 0.094799f, 0.0f, 1.0f, 0.78f, 0.6f,
        0.014f, 0.099249f, 0.0f, 1.0f, 0.78f, 0.6f,
        0.007247f, 0.102046f, 0.0f, 1.0f, 0.78f, 0.6f,
        0.0f, 0.103f, 0.0f, 1.0f, 0.78f, 0.6f,
        -0.007247f, 0.102046f, 0.0f, 1.0f, 0.78f, 0.6f,
        -0.014f, 0.099249f, 0.0f, 1.0f, 0.78f, 0.6f,
        -0.019799f, 0.094799f, 0.0f, 1.0f, 0.78f, 0.6f,
        -0.024249f, 0.089f, 0.0f, 1.0f, 0.78f, 0.6f,
        -0.027046f, 0.082247f, 0.0f, 1.0f, 0.78f, 0.6f,
        -0.028f, 0.075f, 0.0f, 1.0f, 0.78f, 0.6f,
        -0.027046f, 0.067753f, 0.0f, 1.0f, 0.78f, 0.6f,
        -0.024249f, 0.061f, 0.0f, 1.0f, 0.78f, 0.6f,
        -0.019799f, 0.055201f, 0.0f, 1.0f, 0.78f, 0.6f,
        -0.014f, 0.050751f, 0.0f, 1.0f, 0.78f, 0.6f,
        -0.007247f, 0.047954f, 0.0f, 1.0f, 0.78f, 0.6f,
        0.0f, 0.047f, 0.0f, 1.0f, 0.78f, 0.6f,
        0.007247f, 0.047954f, 0.0f, 1.0f, 0.78f, 0.6f,
        0.014f, 0.050751f, 0.0f, 1.0f, 0.78f, 0.6f,
        0.019799f, 0.055201f, 0.0f, 1.0f, 0.78f, 0.6f,
        0.024249f, 0.061f, 0.0f, 1.0f, 0.78f, 0.6f,
        0.027046f, 0.067753f, 0.0f, 1.0f, 0.78f, 0.6f,
        0.028f, 0.075f, 0.0f, 1.0f, 0.78f, 0.6f,

        // HAIR
        -0.03f, 0.092f, 0.0f, 0.3f, 0.17f, 0.1f,
        0.025f, 0.092f, 0.0f, 0.3f, 0.17f, 0.1f,
        0.0f, 0.12f, 0.0f, 0.3f, 0.17f, 0.1f,
        -0.03f, 0.092f, 0.0f, 0.3f, 0.17f, 0.1f,
        -0.038f, 0.108f, 0.0f, 0.3f, 0.17f, 0.1f,
        -0.01f, 0.102f, 0.0f, 0.3f, 0.17f, 0.1f,

        // BODY
        -0.022f, -0.015f, 0.0f, 0.25f, 0.23f, 0.24f,
        0.022f, -0.015f, 0.0f, 0.25f, 0.23f, 0.24f,
        0.022f, 0.05f, 0.0f, 0.25f, 0.23f, 0.24f,
        -0.022f, -0.015f, 0.0f, 0.25f, 0.23f, 0.24f,
        0.022f, 0.05f, 0.0f, 0.25f, 0.23f, 0.24f,
        -0.022f, 0.05f, 0.0f, 0.25f, 0.23f, 0.24f,

        -0.018f, -0.025f, 0.0f, 0.42f, 0.27f, 0.18f,
        0.018f, -0.025f, 0.0f, 0.42f, 0.27f, 0.18f,
        0.018f, 0.005f, 0.0f, 0.42f, 0.27f, 0.18f,
        -0.018f, -0.025f, 0.0f, 0.42f, 0.27f, 0.18f,
        0.018f, 0.005f, 0.0f, 0.42f, 0.27f, 0.18f,
        -0.018f, 0.005f, 0.0f, 0.42f, 0.27f, 0.18f,

        // ARMS
        -0.02f, 0.035f, 0.0f, 1.0f, 0.78f, 0.6f,
        -0.055f, 0.01f, 0.0f, 1.0f, 0.78f, 0.6f,
        0.02f, 0.035f, 0.0f, 1.0f, 0.78f, 0.6f,
        0.065f, 0.01f, 0.0f, 1.0f, 0.78f, 0.6f,

        // LEFT LEG
        0.0f, 0.0f, 0.0f, 0.2f, 0.19f, 0.2f,
        0.0f, -0.05f, 0.0f, 0.2f, 0.19f, 0.2f,

        // RIGHT LEG
        0.0f, 0.0f, 0.0f, 0.2f, 0.19f, 0.2f,
        0.0f, -0.05f, 0.0f, 0.2f, 0.19f, 0.2f,

        // SWORD
        -0.06f, 0.005f, 0.0f, 0.45f, 0.27f, 0.12f,
        -0.052f, 0.005f, 0.0f, 0.45f, 0.27f, 0.12f,
        -0.052f, 0.035f, 0.0f, 0.45f, 0.27f, 0.12f,
        -0.06f, 0.005f, 0.0f, 0.45f, 0.27f, 0.12f,
        -0.052f, 0.035f, 0.0f, 0.45f, 0.27f, 0.12f,
        -0.06f, 0.035f, 0.0f, 0.45f, 0.27f, 0.12f,

        -0.062f, 0.035f, 0.0f, 0.75f, 0.75f, 0.78f,
        -0.05f, 0.035f, 0.0f, 0.75f, 0.75f, 0.78f,
        -0.025f, 0.155f, 0.0f, 0.75f, 0.75f, 0.78f,
    };


    glGenVertexArrays(1, &meleeVAO);
    glGenBuffers(1, &meleeVBO);
    glBindVertexArray(meleeVAO);
    glBindBuffer(GL_ARRAY_BUFFER, meleeVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
    return true;
}

void drawMelee(const Player& player, GLuint shaderProgram)
{
    glUseProgram(shaderProgram);
    glBindVertexArray(meleeVAO);

    GLint transformLocation = glGetUniformLocation(shaderProgram, "u_Transform");

    GLint tintLocation = glGetUniformLocation(shaderProgram, "u_Tint");

    GLint damageLocation = glGetUniformLocation(shaderProgram, "u_Damage");


    // --------------------------------
    // DAMAGE COLOR
    // --------------------------------

    float damage = (5.0f - player.health) / 5.0f;

    if (damage < 0.0f)
        damage = 0.0f;

    if (damage > 1.0f)
        damage = 1.0f;

    glUniform1f(damageLocation, damage);

    glUniform4f(tintLocation, 1.0f, 1.0f, 1.0f, 1.0f);


    // --------------------------------
    // PLAYER POSITION
    // --------------------------------


    glm::mat4 transform(1.0f);

    // Move the player to its lane.
    transform = glm::translate(transform, glm::vec3(player.position.x, player.position.y, 0.0f));

    // JUMP: move the character upward.
    if (player.state == PlayerState::Jumping)
    {
        transform = glm::translate(transform, glm::vec3(0.0f, 0.12f, 0.0f));
    }

    // DUCK: make the character shorter.
    if (player.state == PlayerState::Ducking)
    {
        transform = glm::translate(transform, glm::vec3(0.0f, -0.04f, 0.0f));

        transform = glm::scale(transform, glm::vec3(1.0f, 0.5f, 1.0f));
    }

    // Send the position to the shader.
    glUniformMatrix4fv(transformLocation, 1, GL_FALSE, glm::value_ptr(transform));


    // HEAD, HAIR, BODY, ARMS
    glDrawArrays(GL_TRIANGLE_FAN, headStart, headCount);
    glDrawArrays(GL_TRIANGLES, hairStart, hairCount);
    glDrawArrays(GL_TRIANGLES, bodyStart, bodyCount);

    glLineWidth(5.0f);
    glDrawArrays(GL_LINES, armsStart, armsCount);


    // --------------------------------
    // WALKING LEGS
    // --------------------------------

    float legAngle = 0.0f;

    if (player.state == PlayerState::Moving)
    {
        legAngle = std::sin(player.animationTime * 10.0f) * 25.0f;
    }

    // Left leg
    glm::mat4 leftLegTransform = transform;

    leftLegTransform = glm::translate(leftLegTransform, glm::vec3(-0.010f, -0.025f, 0.0f));

    leftLegTransform = glm::rotate(leftLegTransform, glm::radians(legAngle), glm::vec3(0.0f, 0.0f, 1.0f));

    glUniformMatrix4fv(transformLocation, 1, GL_FALSE, glm::value_ptr(leftLegTransform));

    glDrawArrays(GL_LINES, leftLegStart, leftLegCount);


    // Right leg
    glm::mat4 rightLegTransform = transform;

    rightLegTransform = glm::translate(rightLegTransform, glm::vec3(0.010f, -0.025f, 0.0f));

    rightLegTransform = glm::rotate(rightLegTransform, glm::radians(-legAngle), glm::vec3(0.0f, 0.0f, 1.0f));

    glUniformMatrix4fv(transformLocation, 1, GL_FALSE, glm::value_ptr(rightLegTransform));

    glDrawArrays(GL_LINES, rightLegStart, rightLegCount);


    // --------------------------------
    // SWORD ATTACK ANIMATION
    // --------------------------------

    float swordAngle = 0.0f;

    if (player.state == PlayerState::Attacking)
    {
        float progress = player.attackTimer / 0.5f;
        if (progress < 0.0f) progress = 0.0f;
        if (progress > 1.0f) progress = 1.0f;

        if (progress < 0.5f)
        {
            swordAngle = -130.0f * (progress * 2.0f);
        }
        else
        {
            swordAngle = -130.0f * (2.0f - progress * 2.0f);
        }
    }

    glm::mat4 swordTransform = transform;

    swordTransform = glm::translate(swordTransform, glm::vec3(-0.055f, 0.020f, 0.0f));

    swordTransform = glm::rotate(swordTransform, glm::radians(swordAngle), glm::vec3(0.0f, 0.0f, 1.0f));

    swordTransform = glm::translate(swordTransform, glm::vec3(0.055f, -0.020f, 0.0f));

    glUniformMatrix4fv(transformLocation, 1, GL_FALSE, glm::value_ptr(swordTransform));

    glDrawArrays(GL_TRIANGLES, swordStart, swordCount);

    glBindVertexArray(0);
}


// ------------------------------------
// CLEANUP
// ------------------------------------

void cleanupMeleeGraphics()
{
    if (meleeVBO != 0)
        glDeleteBuffers(1, &meleeVBO);

    if (meleeVAO != 0)
        glDeleteVertexArrays(1, &meleeVAO);

    meleeVBO = 0;
    meleeVAO = 0;
}

// ------------------------------------
// MELEE ATTACK LOGIC
// ------------------------------------




void updatePlayerMeleeAttacks(std::vector<Enemy>& enemies, float dt)
{
    if (dt <= 0.0f)
        return;

    for (int i = 0; i < players.size(); i++)
    {
        Player& player = players[i];

        // Only living melee players can attack
        if (player.type != PlayerType::Melee ||
            player.health <= 0 ||
            player.state == PlayerState::Dead)
        {
            continue;
        }

        Enemy* target = nullptr;

        // Find an enemy colliding with this player
        for (int j = 0; j < enemies.size(); j++)
        {
            Enemy& enemy = enemies[j];

            // Ignore dead enemies
            if (enemy.health <= 0 ||
                enemy.state == EnemyState::Dead)
            {
                continue;
            }

            // Both must be in the same lane
            if (player.lane != enemy.lane)
            {
                continue;
            }

            // Triangle collision from Collision.h
            if (charactersCollide(player.position, enemy.position))
            {
                target = &enemy;
                break;
            }
        }

        // No collision: continue moving
        if (target == nullptr)
        {
            if (player.state == PlayerState::Attacking)
            {
                player.state = PlayerState::Moving;
            }

            player.attackTimer = 0.0f;
            continue;
        }

        // Collision detected: attack without cancelling jump or duck.
        if (player.state != PlayerState::Jumping &&
            player.state != PlayerState::Ducking)
            player.state = PlayerState::Attacking;

        // Count time between attacks
        player.attackTimer += dt;

        // Attack every 0.5 seconds
        if (player.attackTimer >= 0.5f)
        {
            player.attackTimer -= 0.5f;

            // Enemy loses 1 health
            damageEnemy(*target, 1);
        }
    }
}