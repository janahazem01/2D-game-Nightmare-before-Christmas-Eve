#include "Defense.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

static GLuint defenseVAO = 0;
static GLuint defenseVBO = 0;

bool initializeDefenseGraphics()
{
    // Each vertex contains x, y, z, red, green, blue.
    // A stationary defender with a rectangular shield.
    float vertices[] = {
        // Body (two triangles)
        -0.020f,-0.045f,0, 0.20f,0.65f,0.35f,
         0.020f,-0.045f,0, 0.20f,0.65f,0.35f,
         0.020f, 0.060f,0, 0.20f,0.65f,0.35f,
        -0.020f,-0.045f,0, 0.20f,0.65f,0.35f,
         0.020f, 0.060f,0, 0.20f,0.65f,0.35f,
        -0.020f, 0.060f,0, 0.20f,0.65f,0.35f,
        // Head (two triangles)
        -0.022f, 0.060f,0, 0.96f,0.77f,0.60f,
         0.022f, 0.060f,0, 0.96f,0.77f,0.60f,
         0.022f, 0.108f,0, 0.96f,0.77f,0.60f,
        -0.022f, 0.060f,0, 0.96f,0.77f,0.60f,
         0.022f, 0.108f,0, 0.96f,0.77f,0.60f,
        -0.022f, 0.108f,0, 0.96f,0.77f,0.60f,
        // Shield (two triangles), facing the enemies on the right
         0.025f,-0.050f,0, 0.85f,0.67f,0.20f,
         0.065f,-0.050f,0, 0.85f,0.67f,0.20f,
         0.065f, 0.085f,0, 0.85f,0.67f,0.20f,
         0.025f,-0.050f,0, 0.85f,0.67f,0.20f,
         0.065f, 0.085f,0, 0.85f,0.67f,0.20f,
         0.025f, 0.085f,0, 0.85f,0.67f,0.20f,
         // Legs
         -0.016f,-0.045f,0, 0.18f,0.25f,0.24f,
         -0.016f,-0.095f,0, 0.18f,0.25f,0.24f,
          0.016f,-0.045f,0, 0.18f,0.25f,0.24f,
          0.016f,-0.095f,0, 0.18f,0.25f,0.24f
    };

    glGenVertexArrays(1, &defenseVAO);
    glGenBuffers(1, &defenseVBO);
    glBindVertexArray(defenseVAO);
    glBindBuffer(GL_ARRAY_BUFFER, defenseVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);
    return true;
}

void drawDefense(const Player& player, GLuint shaderProgram)
{
    glUseProgram(shaderProgram);
    glBindVertexArray(defenseVAO);

    glm::mat4 transform(1.0f);
    transform = glm::translate(transform, glm::vec3(player.position.x, player.position.y, 0.0f));
    GLint transformLocation = glGetUniformLocation(shaderProgram, "u_Transform");
    glUniformMatrix4fv(transformLocation, 1, GL_FALSE, glm::value_ptr(transform));
    GLint tintLocation = glGetUniformLocation(shaderProgram, "u_Tint");
    glUniform4f(tintLocation, 1, 1, 1, 1);
    GLint damageLocation = glGetUniformLocation(shaderProgram, "u_Damage");
    float damage = (7.0f - player.health) / 7.0f;
    if (damage < 0) damage = 0;
    if (damage > 1) damage = 1;
    glUniform1f(damageLocation, damage);

    glDrawArrays(GL_TRIANGLES, 0, 18);
    glLineWidth(3.0f);
    glDrawArrays(GL_LINES, 18, 4);
    glBindVertexArray(0);
}

void cleanupDefenseGraphics()
{
    if (defenseVBO != 0) glDeleteBuffers(1, &defenseVBO);
    if (defenseVAO != 0) glDeleteVertexArrays(1, &defenseVAO);
    defenseVBO = 0;
    defenseVAO = 0;
}
