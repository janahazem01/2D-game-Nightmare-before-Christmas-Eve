//#include "ranged.h"
//#include "Enemy.h"
//#include "lane.h"
//#include "Collision.h"
//#include <glm/gtc/matrix_transform.hpp>
//#include <glm/gtc/type_ptr.hpp>
//#include <cmath>
//#include <iostream>
//static GLuint rangedVAO = 0;
//static GLuint rangedVBO = 0;
//static GLuint arrowVAO = 0;
//static GLuint arrowVBO = 0;
//
//struct RangedArrow { glm::vec2 position; int lane; bool active; };
//static RangedArrow arrows[100];
//static int arrowCount = 0;
//
//bool initializeRangedGraphics()
//{
//    // Every vertex: x, y, z, red, green, blue.
//    // All shapes are near (0,0); drawRanged moves them to the lane.
//    float vertices[] = {
//        // BOOTS: 2 triangles per boot, 12 vertices (0..11)
//        -0.032f,-0.070f,0, 0.32f,0.16f,0.11f,   -0.004f,-0.070f,0, 0.32f,0.16f,0.11f,   -0.004f,-0.038f,0, 0.32f,0.16f,0.11f,
//        -0.032f,-0.070f,0, 0.32f,0.16f,0.11f,   -0.004f,-0.038f,0, 0.32f,0.16f,0.11f,   -0.032f,-0.038f,0, 0.32f,0.16f,0.11f,
//         0.005f,-0.070f,0, 0.32f,0.16f,0.11f,    0.033f,-0.070f,0, 0.32f,0.16f,0.11f,    0.033f,-0.038f,0, 0.32f,0.16f,0.11f,
//         0.005f,-0.070f,0, 0.32f,0.16f,0.11f,    0.033f,-0.038f,0, 0.32f,0.16f,0.11f,    0.005f,-0.038f,0, 0.32f,0.16f,0.11f,
//         // TUNIC: 2 triangles, 6 vertices (12..17)
//         -0.036f,-0.039f,0, 0.07f,0.57f,0.56f,   0.037f,-0.039f,0, 0.07f,0.57f,0.56f,   0.028f,0.047f,0, 0.07f,0.57f,0.56f,
//         -0.036f,-0.039f,0, 0.07f,0.57f,0.56f,   0.028f,0.047f,0, 0.07f,0.57f,0.56f,  -0.028f,0.047f,0, 0.07f,0.57f,0.56f,
//         // BELT: 2 triangles, 6 vertices (18..23)
//         -0.036f,-0.016f,0, 0.46f,0.24f,0.12f,   0.036f,-0.016f,0, 0.46f,0.24f,0.12f,   0.036f,-0.007f,0, 0.46f,0.24f,0.12f,
//         -0.036f,-0.016f,0, 0.46f,0.24f,0.12f,   0.036f,-0.007f,0, 0.46f,0.24f,0.12f,  -0.036f,-0.007f,0, 0.46f,0.24f,0.12f,
//         // SCARF: 2 triangles, 6 vertices (24..29)
//         -0.031f,0.042f,0, 0.80f,0.16f,0.15f,    0.034f,0.042f,0, 0.80f,0.16f,0.15f,   0.030f,0.061f,0, 0.80f,0.16f,0.15f,
//         -0.031f,0.042f,0, 0.80f,0.16f,0.15f,    0.030f,0.061f,0, 0.80f,0.16f,0.15f,  -0.026f,0.061f,0, 0.80f,0.16f,0.15f,
//         // FACE: 2 triangles, 6 vertices (30..35)
//         -0.027f,0.060f,0, 0.98f,0.68f,0.43f,    0.028f,0.060f,0, 0.98f,0.68f,0.43f,   0.028f,0.114f,0, 0.98f,0.68f,0.43f,
//         -0.027f,0.060f,0, 0.98f,0.68f,0.43f,    0.028f,0.114f,0, 0.98f,0.68f,0.43f,  -0.027f,0.114f,0, 0.98f,0.68f,0.43f,
//         // SPIKY HAIR: 5 triangles, 15 vertices (36..50)
//         -0.037f,0.101f,0, 0.40f,0.19f,0.11f,   -0.016f,0.119f,0, 0.40f,0.19f,0.11f,  -0.045f,0.133f,0, 0.40f,0.19f,0.11f,
//         -0.024f,0.111f,0, 0.40f,0.19f,0.11f,    0.004f,0.116f,0, 0.40f,0.19f,0.11f,  -0.012f,0.147f,0, 0.40f,0.19f,0.11f,
//         -0.005f,0.114f,0, 0.40f,0.19f,0.11f,    0.025f,0.109f,0, 0.40f,0.19f,0.11f,   0.024f,0.142f,0, 0.40f,0.19f,0.11f,
//          0.013f,0.109f,0, 0.40f,0.19f,0.11f,    0.037f,0.091f,0, 0.40f,0.19f,0.11f,   0.047f,0.123f,0, 0.40f,0.19f,0.11f,
//         -0.036f,0.100f,0, 0.40f,0.19f,0.11f,    0.031f,0.105f,0, 0.40f,0.19f,0.11f,  -0.012f,0.120f,0, 0.40f,0.19f,0.11f,
//         // SCARF TAIL: triangle, 3 vertices (51..53)
//         -0.027f,0.047f,0, 0.80f,0.16f,0.15f,  -0.066f,0.025f,0, 0.80f,0.16f,0.15f,  -0.037f,0.061f,0, 0.80f,0.16f,0.15f,
//         // ARMS: 4 vertices / 2 lines (54..57)
//         -0.028f,0.032f,0, 0.98f,0.68f,0.43f,  -0.053f,0.004f,0, 0.98f,0.68f,0.43f,
//          0.028f,0.032f,0, 0.98f,0.68f,0.43f,   0.065f,0.027f,0, 0.98f,0.68f,0.43f,
//          // BOW: 6 vertices / 3 lines (58..63)
//           0.076f,0.103f,0, 0.55f,0.29f,0.12f,   0.103f,0.063f,0, 0.55f,0.29f,0.12f,
//           0.103f,0.063f,0, 0.55f,0.29f,0.12f,   0.108f,0.008f,0, 0.55f,0.29f,0.12f,
//           0.108f,0.008f,0, 0.55f,0.29f,0.12f,   0.078f,-0.030f,0,0.55f,0.29f,0.12f,
//           // BOWSTRING: 2 vertices / 1 line (64..65)
//            0.076f,0.103f,0, 0.93f,0.89f,0.72f,   0.078f,-0.030f,0,0.93f,0.89f,0.72f,
//            // EYES: 2 vertices / 1 line (66..67)
//             0.008f,0.086f,0, 0.12f,0.08f,0.07f,   0.022f,0.086f,0, 0.12f,0.08f,0.07f
//    };
//
//    glGenVertexArrays(1, &rangedVAO);
//    glGenBuffers(1, &rangedVBO);
//    glBindVertexArray(rangedVAO);
//    glBindBuffer(GL_ARRAY_BUFFER, rangedVBO);
//    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
//    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
//    glEnableVertexAttribArray(0);
//    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
//    glEnableVertexAttribArray(1);
//    glBindVertexArray(0);
//
//    // Projectile: one shaft and two arrowhead edges.
//    float arrowVertices[] = {
//        -0.023f,0,0, 0.72f,0.48f,0.21f,   0.025f,0,0, 0.72f,0.48f,0.21f,
//         0.025f,0,0, 0.78f,0.78f,0.80f,   0.012f,0.009f,0, 0.78f,0.78f,0.80f,
//         0.025f,0,0, 0.78f,0.78f,0.80f,   0.012f,-0.009f,0,0.78f,0.78f,0.80f
//    };
//    glGenVertexArrays(1, &arrowVAO);
//    glGenBuffers(1, &arrowVBO);
//    glBindVertexArray(arrowVAO);
//    glBindBuffer(GL_ARRAY_BUFFER, arrowVBO);
//    glBufferData(GL_ARRAY_BUFFER, sizeof(arrowVertices), arrowVertices, GL_STATIC_DRAW);
//    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
//    glEnableVertexAttribArray(0);
//    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
//    glEnableVertexAttribArray(1);
//    glBindVertexArray(0);
//    return true;
//}
//
//void drawRanged(const Player& player, GLuint shaderProgram)
//{
//    glUseProgram(shaderProgram);
//    glBindVertexArray(rangedVAO);
//    GLint transformLocation = glGetUniformLocation(shaderProgram, "u_Transform");
//    GLint tintLocation = glGetUniformLocation(shaderProgram, "u_Tint");
//    GLint damageLocation = glGetUniformLocation(shaderProgram, "u_Damage");
//    float damage = (5.0f - player.health) / 5.0f;
//    if (damage < 0) damage = 0;
//    if (damage > 1) damage = 1;
//    glUniform1f(damageLocation, damage);
//    glUniform4f(tintLocation, 1, 1, 1, 1);
//
//    glm::mat4 transform(1.0f);
//    transform = glm::translate(transform, glm::vec3(player.position.x, player.position.y, 0));
//    if (player.state == PlayerState::Jumping)
//        transform = glm::translate(transform, glm::vec3(0, 0.12f, 0));
//
//    // Draw boots separately, so crouching does not squash them.
//    glm::mat4 leftBoot = transform;
//    glm::mat4 rightBoot = transform;
//    if (player.state == PlayerState::Jumping) {
//        leftBoot = glm::translate(leftBoot, glm::vec3(-0.018f, -0.038f, 0));
//        leftBoot = glm::rotate(leftBoot, glm::radians(25.0f), glm::vec3(0, 0, 1));
//        leftBoot = glm::translate(leftBoot, glm::vec3(0.018f, 0.038f, 0));
//        rightBoot = glm::translate(rightBoot, glm::vec3(0.019f, -0.038f, 0));
//        rightBoot = glm::rotate(rightBoot, glm::radians(-25.0f), glm::vec3(0, 0, 1));
//        rightBoot = glm::translate(rightBoot, glm::vec3(-0.019f, 0.038f, 0));
//    }
//    glUniformMatrix4fv(transformLocation, 1, GL_FALSE, glm::value_ptr(leftBoot));
//    glDrawArrays(GL_TRIANGLES, 0, 6);
//    glUniformMatrix4fv(transformLocation, 1, GL_FALSE, glm::value_ptr(rightBoot));
//    glDrawArrays(GL_TRIANGLES, 6, 6);
//
//    // Lower only the upper body while ducking; boots stay at ground level.
//    if (player.state == PlayerState::Ducking) {
//        transform = glm::translate(transform, glm::vec3(0, -0.035f, 0));
//        transform = glm::scale(transform, glm::vec3(1, 0.65f, 1));
//    }
//    glUniformMatrix4fv(transformLocation, 1, GL_FALSE, glm::value_ptr(transform));
//    glDrawArrays(GL_TRIANGLES, 12, 42); // tunic, belt, scarf, face, hair
//    glLineWidth(5);
//    glDrawArrays(GL_LINES, 54, 4); // arms
//    glLineWidth(4);
//    glDrawArrays(GL_LINES, 58, 6); // bow
//    glLineWidth(1);
//    glDrawArrays(GL_LINES, 64, 2); // string
//    glLineWidth(5);
//    glDrawArrays(GL_LINES, 66, 2); // eyes
//    glBindVertexArray(0);
//}
//
//void drawRangedArrows(GLuint shaderProgram)
//{
//    glUseProgram(shaderProgram);
//    glBindVertexArray(arrowVAO);
//    GLint transformLocation = glGetUniformLocation(shaderProgram, "u_Transform");
//    GLint tintLocation = glGetUniformLocation(shaderProgram, "u_Tint");
//    GLint damageLocation = glGetUniformLocation(shaderProgram, "u_Damage");
//    glUniform1f(damageLocation, 0);
//    glUniform4f(tintLocation, 1, 1, 1, 1);
//    glLineWidth(3);
//    for (int i = 0; i < arrowCount; i++) {
//        if (!arrows[i].active) continue;
//        glm::mat4 transform(1.0f);
//        transform = glm::translate(transform, glm::vec3(arrows[i].position, 0));
//        glUniformMatrix4fv(transformLocation, 1, GL_FALSE, glm::value_ptr(transform));
//        glDrawArrays(GL_LINES, 0, 6);
//    }
//    glBindVertexArray(0);
//}
//
//void updatePlayerRangedAttacks(std::vector<Enemy>& enemies, float dt)
//{
//    if (dt < 0.0f)
//        dt = 0.0f;
//
//    if (dt > 0.05f)
//        dt = 0.05f;
//
//    // Find enemies and shoot arrows.
//    for (int i = 0; i < (int)players.size(); i++)
//    {
//        Player& player = players[i];
//
//        if (player.type != PlayerType::Ranged ||
//            player.health <= 0 ||
//            player.state == PlayerState::Dead)
//        {
//            continue;
//        }
//
//        bool foundEnemy = false;
//
//        for (int j = 0; j < (int)enemies.size(); j++)
//        {
//            Enemy& enemy = enemies[j];
//
//            if (enemy.health <= 0 ||
//                enemy.state == EnemyState::Dead ||
//                enemy.lane != player.lane)
//            {
//                continue;
//            }
//
//            float distance = enemy.position.x - player.position.x;
//
//            if (distance > 0.0f && distance <= 0.65f)
//            {
//                foundEnemy = true;
//                break;
//            }
//        }
//
//        if (foundEnemy)
//        {
//            // Keep jumping or ducking while shooting.
//            if (player.state != PlayerState::Jumping &&
//                player.state != PlayerState::Ducking)
//            {
//                player.state = PlayerState::Attacking;
//            }
//
//            player.attackTimer -= dt;
//
//            if (player.attackTimer <= 0.0f)
//            {
//                if (arrowCount < 100)
//                {
//                    arrows[arrowCount].position.x =
//                        player.position.x + 0.11f;
//
//                    arrows[arrowCount].position.y =
//                        player.position.y + 0.03f;
//
//                    arrows[arrowCount].lane = player.lane;
//                    arrows[arrowCount].active = true;
//
//                    arrowCount++;
//                }
//
//                // One arrow every 1 second.
//                player.attackTimer = 1.0f;
//            }
//        }
//        else
//        {
//            if (player.state == PlayerState::Attacking)
//            {
//                player.state = PlayerState::Moving;
//            }
//
//            player.attackTimer = 0.0f;
//        }
//    }
//
//    // Move arrows and detect collisions with enemies.
//    for (int i = 0; i < arrowCount; i++)
//    {
//        if (!arrows[i].active)
//            continue;
//
//        arrows[i].position.x += 0.65f * dt;
//
//        if (arrows[i].position.x > lanes[arrows[i].lane].xEnd)
//        {
//            arrows[i].active = false;
//            continue;
//        }
//
//        for (int j = 0; j < (int)enemies.size(); j++)
//        {
//            Enemy& enemy = enemies[j];
//
//            if (enemy.health <= 0 ||
//                enemy.state == EnemyState::Dead)
//            {
//                continue;
//            }
//
//            if (enemy.lane != arrows[i].lane)
//                continue;
//
//            if (charactersCollide(arrows[i].position, enemy.position))
//            {
//                damageEnemy(enemy, 1);
//                arrows[i].active = false;
//                break;
//            }
//        }
//    }
//
//    // Remove inactive arrows.
//    for (int i = 0; i < arrowCount; i++)
//    {
//        if (!arrows[i].active)
//        {
//            for (int j = i; j < arrowCount - 1; j++)
//            {
//                arrows[j] = arrows[j + 1];
//            }
//
//            arrowCount--;
//            i--;
//        }
//    }
//}
//void stopRangedEnemyCollision(std::vector<Enemy>& enemies)
//{
//    for (int i = 0; i < (int)players.size(); i++)
//    {
//        Player& player = players[i];
//
//        if (player.type != PlayerType::Ranged ||
//            player.health <= 0 ||
//            player.state == PlayerState::Dead)
//        {
//            continue;
//        }
//
//        for (int j = 0; j < (int)enemies.size(); j++)
//        {
//            Enemy& enemy = enemies[j];
//
//            if (enemy.health <= 0 ||
//                enemy.state == EnemyState::Dead ||
//                enemy.lane != player.lane)
//            {
//                continue;
//            }
//
//            if (charactersCollide(player.position, enemy.position))
//            {
//                // Preserve jumping and ducking protection.
//                if (player.state != PlayerState::Jumping &&
//                    player.state != PlayerState::Ducking)
//                {
//                    player.state = PlayerState::Attacking;
//                }
//
//                break;
//            }
//        }
//    }
//}
//void resetRangedArrows()
//{
//    arrowCount = 0;
//}
//
//void cleanupRangedGraphics()
//{
//    resetRangedArrows();
//    if (rangedVBO != 0) glDeleteBuffers(1, &rangedVBO);
//    if (rangedVAO != 0) glDeleteVertexArrays(1, &rangedVAO);
//    if (arrowVBO != 0) glDeleteBuffers(1, &arrowVBO);
//    if (arrowVAO != 0) glDeleteVertexArrays(1, &arrowVAO);
//    rangedVBO = rangedVAO = arrowVBO = arrowVAO = 0;
//}
//#include "ranged.h"
//#include "Enemy.h"
//#include "lane.h"
//#include "Collision.h"
//#include <glm/gtc/matrix_transform.hpp>
//#include <glm/gtc/type_ptr.hpp>
//#include <cmath>
//#include <iostream>
//static GLuint rangedVAO = 0;
//static GLuint rangedVBO = 0;
//static GLuint arrowVAO = 0;
//static GLuint arrowVBO = 0;
//
//struct RangedArrow { glm::vec2 position; int lane; bool active; };
//static RangedArrow arrows[100];
//static int arrowCount = 0;
//
//bool initializeRangedGraphics()
//{
//    // Every vertex: x, y, z, red, green, blue.
//    // All shapes are near (0,0); drawRanged moves them to the lane.
//    float vertices[] = {
//        // BOOTS: 2 triangles per boot, 12 vertices (0..11)
//        -0.032f,-0.070f,0, 0.32f,0.16f,0.11f,   -0.004f,-0.070f,0, 0.32f,0.16f,0.11f,   -0.004f,-0.038f,0, 0.32f,0.16f,0.11f,
//        -0.032f,-0.070f,0, 0.32f,0.16f,0.11f,   -0.004f,-0.038f,0, 0.32f,0.16f,0.11f,   -0.032f,-0.038f,0, 0.32f,0.16f,0.11f,
//         0.005f,-0.070f,0, 0.32f,0.16f,0.11f,    0.033f,-0.070f,0, 0.32f,0.16f,0.11f,    0.033f,-0.038f,0, 0.32f,0.16f,0.11f,
//         0.005f,-0.070f,0, 0.32f,0.16f,0.11f,    0.033f,-0.038f,0, 0.32f,0.16f,0.11f,    0.005f,-0.038f,0, 0.32f,0.16f,0.11f,
//         // TUNIC: 2 triangles, 6 vertices (12..17)
//         -0.036f,-0.039f,0, 0.07f,0.57f,0.56f,   0.037f,-0.039f,0, 0.07f,0.57f,0.56f,   0.028f,0.047f,0, 0.07f,0.57f,0.56f,
//         -0.036f,-0.039f,0, 0.07f,0.57f,0.56f,   0.028f,0.047f,0, 0.07f,0.57f,0.56f,  -0.028f,0.047f,0, 0.07f,0.57f,0.56f,
//         // BELT: 2 triangles, 6 vertices (18..23)
//         -0.036f,-0.016f,0, 0.46f,0.24f,0.12f,   0.036f,-0.016f,0, 0.46f,0.24f,0.12f,   0.036f,-0.007f,0, 0.46f,0.24f,0.12f,
//         -0.036f,-0.016f,0, 0.46f,0.24f,0.12f,   0.036f,-0.007f,0, 0.46f,0.24f,0.12f,  -0.036f,-0.007f,0, 0.46f,0.24f,0.12f,
//         // SCARF: 2 triangles, 6 vertices (24..29)
//         -0.031f,0.042f,0, 0.80f,0.16f,0.15f,    0.034f,0.042f,0, 0.80f,0.16f,0.15f,   0.030f,0.061f,0, 0.80f,0.16f,0.15f,
//         -0.031f,0.042f,0, 0.80f,0.16f,0.15f,    0.030f,0.061f,0, 0.80f,0.16f,0.15f,  -0.026f,0.061f,0, 0.80f,0.16f,0.15f,
//         // FACE: 2 triangles, 6 vertices (30..35)
//         -0.027f,0.060f,0, 0.98f,0.68f,0.43f,    0.028f,0.060f,0, 0.98f,0.68f,0.43f,   0.028f,0.114f,0, 0.98f,0.68f,0.43f,
//         -0.027f,0.060f,0, 0.98f,0.68f,0.43f,    0.028f,0.114f,0, 0.98f,0.68f,0.43f,  -0.027f,0.114f,0, 0.98f,0.68f,0.43f,
//         // SPIKY HAIR: 5 triangles, 15 vertices (36..50)
//         -0.037f,0.101f,0, 0.40f,0.19f,0.11f,   -0.016f,0.119f,0, 0.40f,0.19f,0.11f,  -0.045f,0.133f,0, 0.40f,0.19f,0.11f,
//         -0.024f,0.111f,0, 0.40f,0.19f,0.11f,    0.004f,0.116f,0, 0.40f,0.19f,0.11f,  -0.012f,0.147f,0, 0.40f,0.19f,0.11f,
//         -0.005f,0.114f,0, 0.40f,0.19f,0.11f,    0.025f,0.109f,0, 0.40f,0.19f,0.11f,   0.024f,0.142f,0, 0.40f,0.19f,0.11f,
//          0.013f,0.109f,0, 0.40f,0.19f,0.11f,    0.037f,0.091f,0, 0.40f,0.19f,0.11f,   0.047f,0.123f,0, 0.40f,0.19f,0.11f,
//         -0.036f,0.100f,0, 0.40f,0.19f,0.11f,    0.031f,0.105f,0, 0.40f,0.19f,0.11f,  -0.012f,0.120f,0, 0.40f,0.19f,0.11f,
//         // SCARF TAIL: triangle, 3 vertices (51..53)
//         -0.027f,0.047f,0, 0.80f,0.16f,0.15f,  -0.066f,0.025f,0, 0.80f,0.16f,0.15f,  -0.037f,0.061f,0, 0.80f,0.16f,0.15f,
//         // ARMS: 4 vertices / 2 lines (54..57)
//         -0.028f,0.032f,0, 0.98f,0.68f,0.43f,  -0.053f,0.004f,0, 0.98f,0.68f,0.43f,
//          0.028f,0.032f,0, 0.98f,0.68f,0.43f,   0.065f,0.027f,0, 0.98f,0.68f,0.43f,
//          // BOW: 6 vertices / 3 lines (58..63)
//           0.076f,0.103f,0, 0.55f,0.29f,0.12f,   0.103f,0.063f,0, 0.55f,0.29f,0.12f,
//           0.103f,0.063f,0, 0.55f,0.29f,0.12f,   0.108f,0.008f,0, 0.55f,0.29f,0.12f,
//           0.108f,0.008f,0, 0.55f,0.29f,0.12f,   0.078f,-0.030f,0,0.55f,0.29f,0.12f,
//           // BOWSTRING: 2 vertices / 1 line (64..65)
//            0.076f,0.103f,0, 0.93f,0.89f,0.72f,   0.078f,-0.030f,0,0.93f,0.89f,0.72f,
//            // EYES: 2 vertices / 1 line (66..67)
//             0.008f,0.086f,0, 0.12f,0.08f,0.07f,   0.022f,0.086f,0, 0.12f,0.08f,0.07f
//    };
//
//    glGenVertexArrays(1, &rangedVAO);
//    glGenBuffers(1, &rangedVBO);
//    glBindVertexArray(rangedVAO);
//    glBindBuffer(GL_ARRAY_BUFFER, rangedVBO);
//    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
//    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
//    glEnableVertexAttribArray(0);
//    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
//    glEnableVertexAttribArray(1);
//    glBindVertexArray(0);
//
//    // Projectile: one shaft and two arrowhead edges.
//    float arrowVertices[] = {
//        -0.023f,0,0, 0.72f,0.48f,0.21f,   0.025f,0,0, 0.72f,0.48f,0.21f,
//         0.025f,0,0, 0.78f,0.78f,0.80f,   0.012f,0.009f,0, 0.78f,0.78f,0.80f,
//         0.025f,0,0, 0.78f,0.78f,0.80f,   0.012f,-0.009f,0,0.78f,0.78f,0.80f
//    };
//    glGenVertexArrays(1, &arrowVAO);
//    glGenBuffers(1, &arrowVBO);
//    glBindVertexArray(arrowVAO);
//    glBindBuffer(GL_ARRAY_BUFFER, arrowVBO);
//    glBufferData(GL_ARRAY_BUFFER, sizeof(arrowVertices), arrowVertices, GL_STATIC_DRAW);
//    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
//    glEnableVertexAttribArray(0);
//    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
//    glEnableVertexAttribArray(1);
//    glBindVertexArray(0);
//    return true;
//}
//
//void drawRanged(const Player& player, GLuint shaderProgram)
//{
//    glUseProgram(shaderProgram);
//    glBindVertexArray(rangedVAO);
//    GLint transformLocation = glGetUniformLocation(shaderProgram, "u_Transform");
//    GLint tintLocation = glGetUniformLocation(shaderProgram, "u_Tint");
//    GLint damageLocation = glGetUniformLocation(shaderProgram, "u_Damage");
//    float damage = (5.0f - player.health) / 5.0f;
//    if (damage < 0) damage = 0;
//    if (damage > 1) damage = 1;
//    glUniform1f(damageLocation, damage);
//    glUniform4f(tintLocation, 1, 1, 1, 1);
//
//    glm::mat4 transform(1.0f);
//    transform = glm::translate(transform, glm::vec3(player.position.x, player.position.y, 0));
//    if (player.state == PlayerState::Jumping)
//        transform = glm::translate(transform, glm::vec3(0, 0.12f, 0));
//
//    // Draw boots separately, so crouching does not squash them.
//    glm::mat4 leftBoot = transform;
//    glm::mat4 rightBoot = transform;
//    if (player.state == PlayerState::Jumping) {
//        leftBoot = glm::translate(leftBoot, glm::vec3(-0.018f, -0.038f, 0));
//        leftBoot = glm::rotate(leftBoot, glm::radians(25.0f), glm::vec3(0, 0, 1));
//        leftBoot = glm::translate(leftBoot, glm::vec3(0.018f, 0.038f, 0));
//        rightBoot = glm::translate(rightBoot, glm::vec3(0.019f, -0.038f, 0));
//        rightBoot = glm::rotate(rightBoot, glm::radians(-25.0f), glm::vec3(0, 0, 1));
//        rightBoot = glm::translate(rightBoot, glm::vec3(-0.019f, 0.038f, 0));
//    }
//    glUniformMatrix4fv(transformLocation, 1, GL_FALSE, glm::value_ptr(leftBoot));
//    glDrawArrays(GL_TRIANGLES, 0, 6);
//    glUniformMatrix4fv(transformLocation, 1, GL_FALSE, glm::value_ptr(rightBoot));
//    glDrawArrays(GL_TRIANGLES, 6, 6);
//
//    // Lower only the upper body while ducking; boots stay at ground level.
//    if (player.state == PlayerState::Ducking) {
//        transform = glm::translate(transform, glm::vec3(0, -0.035f, 0));
//        transform = glm::scale(transform, glm::vec3(1, 0.65f, 1));
//    }
//    glUniformMatrix4fv(transformLocation, 1, GL_FALSE, glm::value_ptr(transform));
//    glDrawArrays(GL_TRIANGLES, 12, 42); // tunic, belt, scarf, face, hair
//    glLineWidth(5);
//    glDrawArrays(GL_LINES, 54, 4); // arms
//    glLineWidth(4);
//    glDrawArrays(GL_LINES, 58, 6); // bow
//    glLineWidth(1);
//    glDrawArrays(GL_LINES, 64, 2); // string
//    glLineWidth(5);
//    glDrawArrays(GL_LINES, 66, 2); // eyes
//    glBindVertexArray(0);
//}
//
//void drawRangedArrows(GLuint shaderProgram)
//{
//    glUseProgram(shaderProgram);
//    glBindVertexArray(arrowVAO);
//    GLint transformLocation = glGetUniformLocation(shaderProgram, "u_Transform");
//    GLint tintLocation = glGetUniformLocation(shaderProgram, "u_Tint");
//    GLint damageLocation = glGetUniformLocation(shaderProgram, "u_Damage");
//    glUniform1f(damageLocation, 0);
//    glUniform4f(tintLocation, 1, 1, 1, 1);
//    glLineWidth(3);
//    for (int i = 0; i < arrowCount; i++) {
//        if (!arrows[i].active) continue;
//        glm::mat4 transform(1.0f);
//        transform = glm::translate(transform, glm::vec3(arrows[i].position, 0));
//        glUniformMatrix4fv(transformLocation, 1, GL_FALSE, glm::value_ptr(transform));
//        glDrawArrays(GL_LINES, 0, 6);
//    }
//    glBindVertexArray(0);
//}
//
//void updatePlayerRangedAttacks(std::vector<Enemy>& enemies, float dt)
//{
//    if (dt < 0.0f)
//        dt = 0.0f;
//
//    if (dt > 0.05f)
//        dt = 0.05f;
//
//    // Find enemies and shoot arrows.
//    for (int i = 0; i < (int)players.size(); i++)
//    {
//        Player& player = players[i];
//
//        if (player.type != PlayerType::Ranged ||
//            player.health <= 0 ||
//            player.state == PlayerState::Dead)
//        {
//            continue;
//        }
//
//        bool foundEnemy = false;
//
//        for (int j = 0; j < (int)enemies.size(); j++)
//        {
//            Enemy& enemy = enemies[j];
//
//            if (enemy.health <= 0 ||
//                enemy.state == EnemyState::Dead ||
//                enemy.lane != player.lane)
//            {
//                continue;
//            }
//
//            float distance = enemy.position.x - player.position.x;
//
//            if (distance > 0.0f && distance <= 0.65f)
//            {
//                foundEnemy = true;
//                break;
//            }
//        }
//
//        if (foundEnemy)
//        {
//            // Keep jumping or ducking while shooting.
//            if (player.state != PlayerState::Jumping &&
//                player.state != PlayerState::Ducking)
//            {
//                player.state = PlayerState::Attacking;
//            }
//
//            player.attackTimer -= dt;
//
//            if (player.attackTimer <= 0.0f)
//            {
//                if (arrowCount < 100)
//                {
//                    arrows[arrowCount].position.x =
//                        player.position.x + 0.11f;
//
//                    arrows[arrowCount].position.y =
//                        player.position.y + 0.03f;
//
//                    arrows[arrowCount].lane = player.lane;
//                    arrows[arrowCount].active = true;
//
//                    arrowCount++;
//                }
//
//                // One arrow every 1 second.
//                player.attackTimer = 1.0f;
//            }
//        }
//        else
//        {
//            if (player.state == PlayerState::Attacking)
//            {
//                player.state = PlayerState::Moving;
//            }
//
//            player.attackTimer = 0.0f;
//        }
//    }
//
//    // Move arrows and detect collisions with enemies.
//    for (int i = 0; i < arrowCount; i++)
//    {
//        if (!arrows[i].active)
//            continue;
//
//        arrows[i].position.x += 0.65f * dt;
//
//        if (arrows[i].position.x > lanes[arrows[i].lane].xEnd)
//        {
//            arrows[i].active = false;
//            continue;
//        }
//
//        for (int j = 0; j < (int)enemies.size(); j++)
//        {
//            Enemy& enemy = enemies[j];
//
//            if (enemy.health <= 0 ||
//                enemy.state == EnemyState::Dead)
//            {
//                continue;
//            }
//
//            if (enemy.lane != arrows[i].lane)
//                continue;
//
//            if (charactersCollide(arrows[i].position, enemy.position))
//            {
//                damageEnemy(enemy, 1);
//                arrows[i].active = false;
//                break;
//            }
//        }
//    }
//
//    // Remove inactive arrows.
//    for (int i = 0; i < arrowCount; i++)
//    {
//        if (!arrows[i].active)
//        {
//            for (int j = i; j < arrowCount - 1; j++)
//            {
//                arrows[j] = arrows[j + 1];
//            }
//
//            arrowCount--;
//            i--;
//        }
//    }
//}
//void stopRangedEnemyCollision(std::vector<Enemy>& enemies)
//{
//    for (int i = 0; i < (int)players.size(); i++)
//    {
//        Player& player = players[i];
//
//        if (player.type != PlayerType::Ranged ||
//            player.health <= 0 ||
//            player.state == PlayerState::Dead)
//        {
//            continue;
//        }
//
//        for (int j = 0; j < (int)enemies.size(); j++)
//        {
//            Enemy& enemy = enemies[j];
//
//            if (enemy.health <= 0 ||
//                enemy.state == EnemyState::Dead ||
//                enemy.lane != player.lane)
//            {
//                continue;
//            }
//
//            if (charactersCollide(player.position, enemy.position))
//            {
//                // Preserve jumping and ducking protection.
//                if (player.state != PlayerState::Jumping &&
//                    player.state != PlayerState::Ducking)
//                {
//                    player.state = PlayerState::Attacking;
//                }
//
//                break;
//            }
//        }
//    }
//}
//void resetRangedArrows()
//{
//    arrowCount = 0;
//}
//
//void cleanupRangedGraphics()
//{
//    resetRangedArrows();
//    if (rangedVBO != 0) glDeleteBuffers(1, &rangedVBO);
//    if (rangedVAO != 0) glDeleteVertexArrays(1, &rangedVAO);
//    if (arrowVBO != 0) glDeleteBuffers(1, &arrowVBO);
//    if (arrowVAO != 0) glDeleteVertexArrays(1, &arrowVAO);
//    rangedVBO = rangedVAO = arrowVBO = arrowVAO = 0;
//}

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
    // Every vertex: x, y, z, red, green, blue.
    // All shapes are near (0,0); drawRanged moves them to the lane.
    float vertices[] = {
        // BOOTS: 2 triangles per boot, 12 vertices (0..11)
        -0.032f,-0.070f,0, 0.32f,0.16f,0.11f,   -0.004f,-0.070f,0, 0.32f,0.16f,0.11f,   -0.004f,-0.038f,0, 0.32f,0.16f,0.11f,
        -0.032f,-0.070f,0, 0.32f,0.16f,0.11f,   -0.004f,-0.038f,0, 0.32f,0.16f,0.11f,   -0.032f,-0.038f,0, 0.32f,0.16f,0.11f,
         0.005f,-0.070f,0, 0.32f,0.16f,0.11f,    0.033f,-0.070f,0, 0.32f,0.16f,0.11f,    0.033f,-0.038f,0, 0.32f,0.16f,0.11f,
         0.005f,-0.070f,0, 0.32f,0.16f,0.11f,    0.033f,-0.038f,0, 0.32f,0.16f,0.11f,    0.005f,-0.038f,0, 0.32f,0.16f,0.11f,
         // TUNIC: 2 triangles, 6 vertices (12..17)
         -0.036f,-0.039f,0, 0.07f,0.57f,0.56f,   0.037f,-0.039f,0, 0.07f,0.57f,0.56f,   0.028f,0.047f,0, 0.07f,0.57f,0.56f,
         -0.036f,-0.039f,0, 0.07f,0.57f,0.56f,   0.028f,0.047f,0, 0.07f,0.57f,0.56f,  -0.028f,0.047f,0, 0.07f,0.57f,0.56f,
         // BELT: 2 triangles, 6 vertices (18..23)
         -0.036f,-0.016f,0, 0.46f,0.24f,0.12f,   0.036f,-0.016f,0, 0.46f,0.24f,0.12f,   0.036f,-0.007f,0, 0.46f,0.24f,0.12f,
         -0.036f,-0.016f,0, 0.46f,0.24f,0.12f,   0.036f,-0.007f,0, 0.46f,0.24f,0.12f,  -0.036f,-0.007f,0, 0.46f,0.24f,0.12f,
         // SCARF: 2 triangles, 6 vertices (24..29)
         -0.031f,0.042f,0, 0.80f,0.16f,0.15f,    0.034f,0.042f,0, 0.80f,0.16f,0.15f,   0.030f,0.061f,0, 0.80f,0.16f,0.15f,
         -0.031f,0.042f,0, 0.80f,0.16f,0.15f,    0.030f,0.061f,0, 0.80f,0.16f,0.15f,  -0.026f,0.061f,0, 0.80f,0.16f,0.15f,
         // FACE: 2 triangles, 6 vertices (30..35)
         -0.027f,0.060f,0, 0.98f,0.68f,0.43f,    0.028f,0.060f,0, 0.98f,0.68f,0.43f,   0.028f,0.114f,0, 0.98f,0.68f,0.43f,
         -0.027f,0.060f,0, 0.98f,0.68f,0.43f,    0.028f,0.114f,0, 0.98f,0.68f,0.43f,  -0.027f,0.114f,0, 0.98f,0.68f,0.43f,
         // SPIKY HAIR: 5 triangles, 15 vertices (36..50)
         -0.037f,0.101f,0, 0.40f,0.19f,0.11f,   -0.016f,0.119f,0, 0.40f,0.19f,0.11f,  -0.045f,0.133f,0, 0.40f,0.19f,0.11f,
         -0.024f,0.111f,0, 0.40f,0.19f,0.11f,    0.004f,0.116f,0, 0.40f,0.19f,0.11f,  -0.012f,0.147f,0, 0.40f,0.19f,0.11f,
         -0.005f,0.114f,0, 0.40f,0.19f,0.11f,    0.025f,0.109f,0, 0.40f,0.19f,0.11f,   0.024f,0.142f,0, 0.40f,0.19f,0.11f,
          0.013f,0.109f,0, 0.40f,0.19f,0.11f,    0.037f,0.091f,0, 0.40f,0.19f,0.11f,   0.047f,0.123f,0, 0.40f,0.19f,0.11f,
         -0.036f,0.100f,0, 0.40f,0.19f,0.11f,    0.031f,0.105f,0, 0.40f,0.19f,0.11f,  -0.012f,0.120f,0, 0.40f,0.19f,0.11f,
         // SCARF TAIL: triangle, 3 vertices (51..53)
         -0.027f,0.047f,0, 0.80f,0.16f,0.15f,  -0.066f,0.025f,0, 0.80f,0.16f,0.15f,  -0.037f,0.061f,0, 0.80f,0.16f,0.15f,
         // ARMS: 4 vertices / 2 lines (54..57)
         -0.028f,0.032f,0, 0.98f,0.68f,0.43f,  -0.053f,0.004f,0, 0.98f,0.68f,0.43f,
          0.028f,0.032f,0, 0.98f,0.68f,0.43f,   0.065f,0.027f,0, 0.98f,0.68f,0.43f,
          // BOW: 6 vertices / 3 lines (58..63)
           0.076f,0.103f,0, 0.55f,0.29f,0.12f,   0.103f,0.063f,0, 0.55f,0.29f,0.12f,
           0.103f,0.063f,0, 0.55f,0.29f,0.12f,   0.108f,0.008f,0, 0.55f,0.29f,0.12f,
           0.108f,0.008f,0, 0.55f,0.29f,0.12f,   0.078f,-0.030f,0,0.55f,0.29f,0.12f,
           // BOWSTRING: 2 vertices / 1 line (64..65)
            0.076f,0.103f,0, 0.93f,0.89f,0.72f,   0.078f,-0.030f,0,0.93f,0.89f,0.72f,
            // EYES: 2 vertices / 1 line (66..67)
             0.008f,0.086f,0, 0.12f,0.08f,0.07f,   0.022f,0.086f,0, 0.12f,0.08f,0.07f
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

    // Projectile: one shaft and two arrowhead edges.
    float arrowVertices[] = {
        -0.023f,0,0, 0.72f,0.48f,0.21f,   0.025f,0,0, 0.72f,0.48f,0.21f,
         0.025f,0,0, 0.78f,0.78f,0.80f,   0.012f,0.009f,0, 0.78f,0.78f,0.80f,
         0.025f,0,0, 0.78f,0.78f,0.80f,   0.012f,-0.009f,0,0.78f,0.78f,0.80f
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

    // Draw boots separately, so crouching does not squash them.
    glm::mat4 leftBoot = transform;
    glm::mat4 rightBoot = transform;

    // Same walking animation as the Melee player.
    float legAngle = 0.0f;
    if (player.state == PlayerState::Moving)
    {
        legAngle = std::sin(player.animationTime * 10.0f) * 25.0f;
    }

    if (player.state == PlayerState::Moving)
    {
        // Rotate each boot around its top, in opposite directions.
        leftBoot = glm::translate(leftBoot, glm::vec3(-0.018f, -0.038f, 0));
        leftBoot = glm::rotate(leftBoot, glm::radians(legAngle), glm::vec3(0, 0, 1));
        leftBoot = glm::translate(leftBoot, glm::vec3(0.018f, 0.038f, 0));

        rightBoot = glm::translate(rightBoot, glm::vec3(0.019f, -0.038f, 0));
        rightBoot = glm::rotate(rightBoot, glm::radians(-legAngle), glm::vec3(0, 0, 1));
        rightBoot = glm::translate(rightBoot, glm::vec3(-0.019f, 0.038f, 0));
    }

    // Preserve the original jumping boot animation.
    if (player.state == PlayerState::Jumping) {
        leftBoot = glm::translate(leftBoot, glm::vec3(-0.018f, -0.038f, 0));
        leftBoot = glm::rotate(leftBoot, glm::radians(25.0f), glm::vec3(0, 0, 1));
        leftBoot = glm::translate(leftBoot, glm::vec3(0.018f, 0.038f, 0));
        rightBoot = glm::translate(rightBoot, glm::vec3(0.019f, -0.038f, 0));
        rightBoot = glm::rotate(rightBoot, glm::radians(-25.0f), glm::vec3(0, 0, 1));
        rightBoot = glm::translate(rightBoot, glm::vec3(-0.019f, 0.038f, 0));
    }
    glUniformMatrix4fv(transformLocation, 1, GL_FALSE, glm::value_ptr(leftBoot));
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glUniformMatrix4fv(transformLocation, 1, GL_FALSE, glm::value_ptr(rightBoot));
    glDrawArrays(GL_TRIANGLES, 6, 6);

    // Lower only the upper body while ducking; boots stay at ground level.
    if (player.state == PlayerState::Ducking) {
        transform = glm::translate(transform, glm::vec3(0, -0.035f, 0));
        transform = glm::scale(transform, glm::vec3(1, 0.65f, 1));
    }
    glUniformMatrix4fv(transformLocation, 1, GL_FALSE, glm::value_ptr(transform));
    glDrawArrays(GL_TRIANGLES, 12, 42); // tunic, belt, scarf, face, hair
    glLineWidth(5);
    glDrawArrays(GL_LINES, 54, 4); // arms
    glLineWidth(4);
    glDrawArrays(GL_LINES, 58, 6); // bow
    glLineWidth(1);
    glDrawArrays(GL_LINES, 64, 2); // string
    glLineWidth(5);
    glDrawArrays(GL_LINES, 66, 2); // eyes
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
        glDrawArrays(GL_LINES, 0, 6);
    }
    glBindVertexArray(0);
}

void updatePlayerRangedAttacks(std::vector<Enemy>& enemies, float dt)
{
    if (dt < 0.0f)
        dt = 0.0f;

    if (dt > 0.05f)
        dt = 0.05f;

    // Find enemies and shoot arrows.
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
            // Keep jumping or ducking while shooting.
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

                // One arrow every 1 second.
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

    // Move arrows and detect collisions with enemies.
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

    // Remove inactive arrows.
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
                // Preserve jumping and ducking protection.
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
