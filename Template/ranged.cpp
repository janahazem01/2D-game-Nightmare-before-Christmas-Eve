#include "ranged.h"
#include "Enemy.h"
#include "lane.h"
#include "Collision.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <cmath>
#include <iostream>

static GLuint rangedVAO = 0;
static GLuint rangedVBO = 0;
static GLuint arrowVAO = 0;
static GLuint arrowVBO = 0;

struct RangedArrow { glm::vec2 position; int lane; bool active; };
static RangedArrow arrows[100];
static int arrowCount = 0;

bool initializeRangedGraphics()
{
    float vertices[] = {
        -0.035f, 0.04f, 0,  0.85f, 0.85f, 0.85f,
         0.035f, 0.04f, 0,  0.85f, 0.85f, 0.85f,
         0.035f, 0.11f, 0,  0.85f, 0.85f, 0.85f,
        -0.035f, 0.04f, 0,  0.85f, 0.85f, 0.85f,
         0.035f, 0.11f, 0,  0.85f, 0.85f, 0.85f,
        -0.035f, 0.11f, 0,  0.85f, 0.85f, 0.85f,

        -0.035f, 0.075f, 0, 0.90f, 0.10f, 0.10f,
         0.035f, 0.075f, 0, 0.90f, 0.10f, 0.10f,
         0.000f, 0.040f, 0, 0.90f, 0.10f, 0.10f,
         0.000f, 0.110f, 0, 0.90f, 0.10f, 0.10f,

         -0.015f, 0.110f, 0, 0.90f, 0.10f, 0.10f,
         -0.000f, 0.135f, 0, 0.90f, 0.10f, 0.10f,
         -0.000f, 0.135f, 0, 0.90f, 0.10f, 0.10f,
          0.015f, 0.110f, 0, 0.90f, 0.10f, 0.10f,
         -0.010f, 0.125f, 0, 0.90f, 0.10f, 0.10f,
          0.010f, 0.125f, 0, 0.90f, 0.10f, 0.10f,

          -0.030f, 0.035f, 0, 0.10f, 0.60f, 0.20f,
           0.030f, 0.035f, 0, 0.10f, 0.60f, 0.20f,
          -0.025f, 0.028f, 0, 0.10f, 0.70f, 0.30f,
           0.025f, 0.028f, 0, 0.10f, 0.70f, 0.30f,

            0.000f,  0.030f, 0, 0.12f, 0.68f, 0.26f,
            0.000f, -0.050f, 0, 0.12f, 0.68f, 0.26f,

             0.000f,  0.015f, 0, 0.12f, 0.68f, 0.26f,
            -0.045f, -0.015f, 0, 0.12f, 0.68f, 0.26f,
             0.000f,  0.015f, 0, 0.12f, 0.68f, 0.26f,
             0.055f,  0.010f, 0, 0.12f, 0.68f, 0.26f,

              0.055f,  0.035f, 0, 0.75f, 0.55f, 0.15f,
              0.055f, -0.015f, 0, 0.75f, 0.55f, 0.15f,
              0.055f,  0.035f, 0, 0.90f, 0.90f, 0.90f, 
              0.035f,  0.010f, 0, 0.90f, 0.90f, 0.90f,

               0.000f, -0.050f, 0, 0.12f, 0.68f, 0.26f,
              -0.025f, -0.080f, 0, 0.12f, 0.68f, 0.26f,
              -0.025f, -0.080f, 0, 0.12f, 0.68f, 0.26f,
              -0.015f, -0.115f, 0, 0.12f, 0.68f, 0.26f,

               0.000f, -0.050f, 0, 0.12f, 0.68f, 0.26f,
               0.025f, -0.080f, 0, 0.12f, 0.68f, 0.26f,
               0.025f, -0.080f, 0, 0.12f, 0.68f, 0.26f,
               0.015f, -0.115f, 0, 0.12f, 0.68f, 0.26f
    };

    glGenVertexArrays(1, &rangedVAO);
    glGenBuffers(1, &rangedVBO);
    glBindVertexArray(rangedVAO);
    glBindBuffer(GL_ARRAY_BUFFER, rangedVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);

    float arrowVertices[] = {
        -0.008f, 0.018f, 0,  0.80f, 0.70f, 0.20f,
         0.008f, 0.018f, 0,  0.80f, 0.70f, 0.20f,
         0.000f, 0.018f, 0,  0.80f, 0.70f, 0.20f,
         0.000f, 0.025f, 0,  0.80f, 0.70f, 0.20f,
         -0.015f,  0.005f, 0,  0.92f, 0.15f, 0.15f,
          0.015f,  0.005f, 0,  0.92f, 0.15f, 0.15f,
          0.000f,  0.020f, 0,  0.92f, 0.15f, 0.15f,
          0.000f, -0.010f, 0,  0.92f, 0.15f, 0.15f
    };
    glGenVertexArrays(1, &arrowVAO);
    glGenBuffers(1, &arrowVBO);
    glBindVertexArray(arrowVAO);
    glBindBuffer(GL_ARRAY_BUFFER, arrowVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(arrowVertices), arrowVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);
    return true;
}

void drawRangedMovingLegs(const Player& player, GLuint shaderProgram, const glm::mat4& playerTransform)
{
    GLint transformLocation = glGetUniformLocation(shaderProgram, "u_Transform");
    float angle = 0.0f;
    if (player.state == PlayerState::Moving)
        angle = std::sin(player.animationTime * 10.0f) * 20.0f;

    glm::mat4 leftLeg = glm::translate(playerTransform, glm::vec3(0.0f, -0.05f, 0.0f));
    leftLeg = glm::rotate(leftLeg, glm::radians(angle), glm::vec3(0.0f, 0.0f, 1.0f));
    leftLeg = glm::translate(leftLeg, glm::vec3(0.0f, 0.05f, 0.0f));
    glUniformMatrix4fv(transformLocation, 1, GL_FALSE, glm::value_ptr(leftLeg));
    glDrawArrays(GL_LINES, 30, 4);

    glm::mat4 rightLeg = glm::translate(playerTransform, glm::vec3(0.0f, -0.05f, 0.0f));
    rightLeg = glm::rotate(rightLeg, glm::radians(-angle), glm::vec3(0.0f, 0.0f, 1.0f));
    rightLeg = glm::translate(rightLeg, glm::vec3(0.0f, 0.05f, 0.0f));
    glUniformMatrix4fv(transformLocation, 1, GL_FALSE, glm::value_ptr(rightLeg));
    glDrawArrays(GL_LINES, 34, 4);
}

void drawRanged(const Player& player, GLuint shaderProgram)
{
    glUseProgram(shaderProgram);
    glBindVertexArray(rangedVAO);
    GLint transformLocation = glGetUniformLocation(shaderProgram, "u_Transform");
    GLint tintLocation = glGetUniformLocation(shaderProgram, "u_Tint");
    GLint damageLocation = glGetUniformLocation(shaderProgram, "u_Damage");
    float damage = (5.0f - player.health) / 5.0f;
    if (damage < 0) damage = 0;
    if (damage > 1) damage = 1;
    glUniform1f(damageLocation, damage);
    glUniform4f(tintLocation, 1, 1, 1, 1);

    glm::mat4 transform(1.0f);
    transform = glm::translate(transform, glm::vec3(player.position.x, player.position.y, 0));
    if (player.state == PlayerState::Jumping)
        transform = glm::translate(transform, glm::vec3(0, 0.12f, 0));

    if (player.state == PlayerState::Ducking) {
        transform = glm::translate(transform, glm::vec3(0, -0.035f, 0));
        transform = glm::scale(transform, glm::vec3(1, 0.65f, 1));
    }

    glUniformMatrix4fv(transformLocation, 1, GL_FALSE, glm::value_ptr(transform));

    glDrawArrays(GL_TRIANGLES, 0, 6);


    glLineWidth(3);
    glDrawArrays(GL_LINES, 6, 4); 
    glDrawArrays(GL_LINES, 10, 6); 
    glLineWidth(4);
    glDrawArrays(GL_LINES, 16, 4); 
    glLineWidth(3);
    glDrawArrays(GL_LINES, 20, 2); 
    glLineWidth(4);
    glDrawArrays(GL_LINES, 22, 4); 
    glDrawArrays(GL_LINES, 26, 4); 
    glLineWidth(3);
    drawRangedMovingLegs(player, shaderProgram, transform); 

    glBindVertexArray(0);
}

void drawRangedArrows(GLuint shaderProgram)
{
    glUseProgram(shaderProgram);
    glBindVertexArray(arrowVAO);
    GLint transformLocation = glGetUniformLocation(shaderProgram, "u_Transform");
    GLint tintLocation = glGetUniformLocation(shaderProgram, "u_Tint");
    GLint damageLocation = glGetUniformLocation(shaderProgram, "u_Damage");
    glUniform1f(damageLocation, 0);
    glUniform4f(tintLocation, 1, 1, 1, 1);
    glLineWidth(3);
    for (int i = 0; i < arrowCount; i++) {
        if (!arrows[i].active) continue;
        glm::mat4 transform(1.0f);
        transform = glm::translate(transform, glm::vec3(arrows[i].position, 0));
        glUniformMatrix4fv(transformLocation, 1, GL_FALSE, glm::value_ptr(transform));
        glDrawArrays(GL_LINES, 0, 8); 
    }
    glBindVertexArray(0);
}

void updatePlayerRangedAttacks(std::vector<Enemy>& enemies, float dt)
{
    if (dt < 0.0f)
        dt = 0.0f;

    if (dt > 0.05f)
        dt = 0.05f;

    for (int i = 0; i < (int)players.size(); i++)
    {
        Player& player = players[i];

        if (player.type != PlayerType::Ranged ||
            player.health <= 0 ||
            player.state == PlayerState::Dead)
        {
            continue;
        }

        bool foundEnemy = false;

        for (int j = 0; j < (int)enemies.size(); j++)
        {
            Enemy& enemy = enemies[j];

            if (enemy.health <= 0 ||
                enemy.state == EnemyState::Dead ||
                enemy.lane != player.lane)
            {
                continue;
            }

            float distance = enemy.position.x - player.position.x;

            if (distance > 0.0f && distance <= 0.65f)
            {
                foundEnemy = true;
                break;
            }
        }

        if (foundEnemy)
        {
            if (player.state != PlayerState::Jumping &&
                player.state != PlayerState::Ducking)
            {
                player.state = PlayerState::Attacking;
            }

            player.attackTimer -= dt;

            if (player.attackTimer <= 0.0f)
            {
                if (arrowCount < 100)
                {
                    arrows[arrowCount].position.x =
                        player.position.x + 0.11f;

                    arrows[arrowCount].position.y =
                        player.position.y + 0.03f;

                    arrows[arrowCount].lane = player.lane;
                    arrows[arrowCount].active = true;

                    arrowCount++;
                }

                player.attackTimer = 1.0f;
            }
        }
        else
        {
            if (player.state == PlayerState::Attacking)
            {
                player.state = PlayerState::Moving;
            }

            player.attackTimer = 0.0f;
        }
    }

    for (int i = 0; i < arrowCount; i++)
    {
        if (!arrows[i].active)
            continue;

        arrows[i].position.x += 0.65f * dt;

        if (arrows[i].position.x > lanes[arrows[i].lane].xEnd)
        {
            arrows[i].active = false;
            continue;
        }

        for (int j = 0; j < (int)enemies.size(); j++)
        {
            Enemy& enemy = enemies[j];

            if (enemy.health <= 0 ||
                enemy.state == EnemyState::Dead)
            {
                continue;
            }

            if (enemy.lane != arrows[i].lane)
                continue;

            if (charactersCollide(arrows[i].position, enemy.position))
            {
                damageEnemy(enemy, 1);
                arrows[i].active = false;
                break;
            }
        }
    }

    for (int i = 0; i < arrowCount; i++)
    {
        if (!arrows[i].active)
        {
            for (int j = i; j < arrowCount - 1; j++)
            {
                arrows[j] = arrows[j + 1];
            }

            arrowCount--;
            i--;
        }
    }
}

void stopRangedEnemyCollision(std::vector<Enemy>& enemies)
{
    for (int i = 0; i < (int)players.size(); i++)
    {
        Player& player = players[i];

        if (player.type != PlayerType::Ranged ||
            player.health <= 0 ||
            player.state == PlayerState::Dead)
        {
            continue;
        }

        for (int j = 0; j < (int)enemies.size(); j++)
        {
            Enemy& enemy = enemies[j];

            if (enemy.health <= 0 ||
                enemy.state == EnemyState::Dead ||
                enemy.lane != player.lane)
            {
                continue;
            }

            if (charactersCollide(player.position, enemy.position))
            {
                if (player.state != PlayerState::Jumping &&
                    player.state != PlayerState::Ducking)
                {
                    player.state = PlayerState::Attacking;
                }

                break;
            }
        }
    }

}

void resetRangedArrows()
{
    arrowCount = 0;
}

void cleanupRangedGraphics()
{
    resetRangedArrows();
    if (rangedVBO != 0) glDeleteBuffers(1, &rangedVBO);
    if (rangedVAO != 0) glDeleteVertexArrays(1, &rangedVAO);
    if (arrowVBO != 0) glDeleteBuffers(1, &arrowVBO);
    if (arrowVAO != 0) glDeleteVertexArrays(1, &arrowVAO);
    rangedVBO = rangedVAO = arrowVBO = arrowVAO = 0;
}