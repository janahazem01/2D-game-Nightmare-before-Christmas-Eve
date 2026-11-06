
#include "melee.h"
#include "player.h"
#include "Enemy.h"
#include "Collision.h"

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <cmath>
#include <vector>

// Graphics variables
static GLuint meleeVAO = 0;
static GLuint meleeVBO = 0;

static int headStart = 0, headCount = 0;
static int bodyStart = 0, bodyCount = 0;
static int hatStart = 0, hatCount = 0;
static int candyStart = 0, candyCount = 0;

static int leftLegStart = 0;
static int rightLegStart = 0;

static const float modelScale = 0.15f;

// Add one vertex: position + RGB color
static void addVertex(
    std::vector<float>& vertices,
    float x, float y,
    float r, float g, float b)
{
    vertices.push_back(x);
    vertices.push_back(y);
    vertices.push_back(0.0f);

    vertices.push_back(r);
    vertices.push_back(g);
    vertices.push_back(b);
}

// Initialize melee graphics
bool initializeMeleeGraphics()
{
    if (meleeVAO != 0)
        return true;

    std::vector<float> vertices;

    // 1. Circular head
    headStart = (int)vertices.size() / 6;

    int segments = 20;
    float radius = 0.12f;

    addVertex(vertices, 0.0f, 0.35f,
        1.0f, 0.8f, 0.6f);

    for (int i = 0; i <= segments; i++)
    {
        float angle =
            2.0f * 3.14159265f * i / segments;

        float x = radius * std::cos(angle);
        float y = 0.35f + radius * std::sin(angle);

        addVertex(vertices, x, y,
            1.0f, 0.8f, 0.6f);
    }

    headCount = (int)vertices.size() / 6 - headStart;

    // 2. Black stickman body
    bodyStart = (int)vertices.size() / 6;

    // Spine
    addVertex(vertices, 0.0f, 0.23f, 0, 0, 0);
    addVertex(vertices, 0.0f, -0.15f, 0, 0, 0);

    // Left arm - holds candy cane
    addVertex(vertices, 0.0f, 0.12f, 0, 0, 0);
    addVertex(vertices, -0.20f, 0.0f, 0, 0, 0);

    // Right arm
    addVertex(vertices, 0.0f, 0.12f, 0, 0, 0);
    addVertex(vertices, 0.22f, 0.05f, 0, 0, 0);

    bodyCount = (int)vertices.size() / 6 - bodyStart;

    // 3. Left leg
    leftLegStart = (int)vertices.size() / 6;

    addVertex(vertices, 0.0f, -0.15f, 0, 0, 0);
    addVertex(vertices, -0.12f, -0.45f, 0, 0, 0);

    // 4. Right leg
    rightLegStart = (int)vertices.size() / 6;

    addVertex(vertices, 0.0f, -0.15f, 0, 0, 0);
    addVertex(vertices, 0.12f, -0.45f, 0, 0, 0);

    // 5. Red Christmas hat
    hatStart = (int)vertices.size() / 6;

    addVertex(vertices, -0.08f, 0.44f, 1, 0, 0);
    addVertex(vertices, 0.14f, 0.42f, 1, 0, 0);
    addVertex(vertices, 0.18f, 0.68f, 1, 0, 0);

    // White pom-pom
    addVertex(vertices, 0.18f, 0.68f, 1, 1, 1);
    addVertex(vertices, 0.22f, 0.72f, 1, 1, 1);
    addVertex(vertices, 0.14f, 0.72f, 1, 1, 1);

    hatCount = (int)vertices.size() / 6 - hatStart;

    // 6. Candy cane held in LEFT hand
    candyStart = (int)vertices.size() / 6;

    addVertex(vertices, -0.20f, 0.0f, 1, 0, 0);
    addVertex(vertices, -0.30f, 0.25f, 1, 0, 0);

    addVertex(vertices, -0.30f, 0.25f, 1, 0, 0);
    addVertex(vertices, -0.27f, 0.32f, 1, 0, 0);

    addVertex(vertices, -0.27f, 0.32f, 1, 0, 0);
    addVertex(vertices, -0.20f, 0.33f, 1, 0, 0);

    candyCount = (int)vertices.size() / 6 - candyStart;

    // Create VAO and VBO
    glGenVertexArrays(1, &meleeVAO);
    glGenBuffers(1, &meleeVBO);

    glBindVertexArray(meleeVAO);
    glBindBuffer(GL_ARRAY_BUFFER, meleeVBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        vertices.size() * sizeof(float),
        vertices.data(),
        GL_STATIC_DRAW
    );

    // Position attribute
    glVertexAttribPointer(
        0, 3, GL_FLOAT, GL_FALSE,
        6 * sizeof(float), (void*)0
    );
    glEnableVertexAttribArray(0);

    // Color attribute
    glVertexAttribPointer(
        1, 3, GL_FLOAT, GL_FALSE,
        6 * sizeof(float),
        (void*)(3 * sizeof(float))
    );
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);

    return true;
}

// Draw melee player
void drawMelee(const Player& player, GLuint shaderProgram)
{
    if (meleeVAO == 0)
        return;

    glUseProgram(shaderProgram);
    glBindVertexArray(meleeVAO);

    GLint transformLocation =
        glGetUniformLocation(shaderProgram, "u_Transform");

    GLint tintLocation =
        glGetUniformLocation(shaderProgram, "u_Tint");

    GLint damageLocation =
        glGetUniformLocation(shaderProgram, "u_Damage");

    // Health-based redness
    float damage = (5.0f - player.health) / 5.0f;

    if (damage < 0.0f)
        damage = 0.0f;

    if (damage > 1.0f)
        damage = 1.0f;

    glUniform1f(damageLocation, damage);
    glUniform4f(tintLocation, 1, 1, 1, 1);

    // Player position
    glm::mat4 transform(1.0f);

    transform = glm::translate(
        transform,
        glm::vec3(
            player.position.x,
            player.position.y,
            0.0f
        )
    );

    // Jump animation
    if (player.state == PlayerState::Jumping)
    {
        transform = glm::translate(
            transform,
            glm::vec3(0.0f, 0.12f, 0.0f)
        );
    }

    // Duck animation
    if (player.state == PlayerState::Ducking)
    {
        transform = glm::translate(
            transform,
            glm::vec3(0.0f, -0.04f, 0.0f)
        );

        transform = glm::scale(
            transform,
            glm::vec3(1.0f, 0.5f, 1.0f)
        );
    }

    // Scale the player
    transform = glm::scale(
        transform,
        glm::vec3(modelScale, modelScale, 1.0f)
    );

    glUniformMatrix4fv(
        transformLocation, 1,
        GL_FALSE, glm::value_ptr(transform)
    );

    // Draw head
    glDrawArrays(GL_TRIANGLE_FAN, headStart, headCount);

    // Draw hat
    glDrawArrays(GL_TRIANGLES, hatStart, hatCount);

    // Draw body
    glLineWidth(4.0f);
    glDrawArrays(GL_LINES, bodyStart, bodyCount);

    // Walking leg animation
    float legAngle = 0.0f;

    if (player.state == PlayerState::Moving)
    {
        legAngle =std::sin(player.animationTime * 10.0f) * 25.0f;
    }

    // Left leg rotation
    glm::mat4 leftLegTransform = transform;

    leftLegTransform = glm::translate(
        leftLegTransform,
        glm::vec3(0.0f, -0.15f, 0.0f)
    );

    leftLegTransform = glm::rotate(
        leftLegTransform,
        glm::radians(legAngle),
        glm::vec3(0.0f, 0.0f, 1.0f)
    );

    leftLegTransform = glm::translate(
        leftLegTransform,
        glm::vec3(0.0f, 0.15f, 0.0f)
    );

    glUniformMatrix4fv(
        transformLocation, 1,
        GL_FALSE, glm::value_ptr(leftLegTransform)
    );

    glDrawArrays(GL_LINES, leftLegStart, 2);

    // Right leg rotation
    glm::mat4 rightLegTransform = transform;

    rightLegTransform = glm::translate(
        rightLegTransform,
        glm::vec3(0.0f, -0.15f, 0.0f)
    );

    rightLegTransform = glm::rotate(
        rightLegTransform,
        glm::radians(-legAngle),
        glm::vec3(0.0f, 0.0f, 1.0f)
    );

    rightLegTransform = glm::translate(
        rightLegTransform,
        glm::vec3(0.0f, 0.15f, 0.0f)
    );

    glUniformMatrix4fv(
        transformLocation, 1,
        GL_FALSE, glm::value_ptr(rightLegTransform)
    );

    glDrawArrays(GL_LINES, rightLegStart, 2);

    // Candy cane attack animation
    float candyAngle = 0.0f;

    if (player.state == PlayerState::Attacking)
    {
        float progress = player.attackTimer / 0.5f;

        if (progress < 0.0f)
            progress = 0.0f;

        if (progress > 1.0f)
            progress = 1.0f;

        if (progress < 0.5f)
        {
            candyAngle =
                -130.0f * progress * 2.0f;
        }
        else
        {
            candyAngle =
                -130.0f * (2.0f - progress * 2.0f);
        }
    }

    // Rotate candy cane around LEFT hand
    glm::mat4 candyTransform = transform;

    candyTransform = glm::translate(
        candyTransform,
        glm::vec3(-0.20f, 0.0f, 0.0f)
    );

    candyTransform = glm::rotate(
        candyTransform,
        glm::radians(-candyAngle),
        glm::vec3(0.0f, 0.0f, 1.0f)
    );

    candyTransform = glm::translate(
        candyTransform,
        glm::vec3(0.20f, 0.0f, 0.0f)
    );

    glUniformMatrix4fv(
        transformLocation, 1,
        GL_FALSE, glm::value_ptr(candyTransform)
    );

    glLineWidth(5.0f);
    glDrawArrays(GL_LINES, candyStart, candyCount);

    glBindVertexArray(0);
}

// Cleanup
void cleanupMeleeGraphics()
{
    if (meleeVBO != 0)
        glDeleteBuffers(1, &meleeVBO);

    if (meleeVAO != 0)
        glDeleteVertexArrays(1, &meleeVAO);

    meleeVBO = 0;
    meleeVAO = 0;
}

// Melee attack logic
void updatePlayerMeleeAttacks(
    std::vector<Enemy>& enemies,
    float dt)
{
    if (dt <= 0.0f)
        return;

    for (Player& player : players)
    {
        if (player.type != PlayerType::Melee ||
            player.health <= 0 ||
            player.state == PlayerState::Dead)
        {
            continue;
        }

        bool foundEnemy = false;

        for (Enemy& enemy : enemies)
        {
            if (enemy.health <= 0 ||
                enemy.state == EnemyState::Dead)
                continue;

            if (player.lane != enemy.lane)
                continue;

            // Existing collision logic
            if (charactersCollide(
                player.position,
                enemy.position))
            {
                foundEnemy = true;

                if (player.state != PlayerState::Jumping &&
                    player.state != PlayerState::Ducking)
                {
                    player.state = PlayerState::Attacking;
                }

                player.attackTimer += dt;

                if (player.attackTimer >= 0.5f)
                {
                    player.attackTimer -= 0.5f;
                    damageEnemy(enemy, 1);
                }

                break;
            }
        }

        if (foundEnemy == false)
        {
            if (player.state == PlayerState::Attacking)
            {
                player.state = PlayerState::Moving;
            }

            player.attackTimer = 0.0f;
        }
    }
}
