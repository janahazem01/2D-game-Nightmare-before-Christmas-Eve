#include "Defense.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

static GLuint defenseVAO = 0;
static GLuint defenseVBO = 0;

bool initializeDefenseGraphics()
{
    // Each vertex contains X, Y, Z, R, G, B.
    // Every group of 3 vertices forms one triangle.
    float vertices[] = {
        // BOOTS (dark blue): 4 triangles, vertices 0-11
        -0.038f,-0.065f,0, .05f,.16f,.39f, -0.005f,-0.065f,0, .05f,.16f,.39f, -0.005f,-0.030f,0, .05f,.16f,.39f,
        -0.038f,-0.065f,0, .05f,.16f,.39f, -0.005f,-0.030f,0, .05f,.16f,.39f, -0.038f,-0.030f,0, .05f,.16f,.39f,
         0.005f,-0.065f,0, .05f,.16f,.39f,  0.038f,-0.065f,0, .05f,.16f,.39f,  0.038f,-0.030f,0, .05f,.16f,.39f,
         0.005f,-0.065f,0, .05f,.16f,.39f,  0.038f,-0.030f,0, .05f,.16f,.39f,  0.005f,-0.030f,0, .05f,.16f,.39f,
         // BODY (bright blue): 2 triangles, vertices 12-17
         -0.042f,-0.034f,0, .05f,.50f,.88f,  .042f,-0.034f,0, .05f,.50f,.88f,  .035f,.048f,0, .05f,.50f,.88f,
         -0.042f,-0.034f,0, .05f,.50f,.88f,  .035f,.048f,0, .05f,.50f,.88f, -.035f,.048f,0, .05f,.50f,.88f,
         // HELMET (blue): 2 triangles, vertices 18-23
         -.040f,.042f,0, .02f,.64f,.97f, .040f,.042f,0, .02f,.64f,.97f, .040f,.109f,0, .02f,.64f,.97f,
         -.040f,.042f,0, .02f,.64f,.97f, .040f,.109f,0, .02f,.64f,.97f, -.040f,.109f,0, .02f,.64f,.97f,
         // POINTED HELMET TOP: 1 triangle, vertices 24-26
         -.039f,.109f,0, .02f,.64f,.97f, .039f,.109f,0, .02f,.64f,.97f, .000f,.153f,0, .02f,.64f,.97f,
         // DARK VISOR: 2 triangles, vertices 27-32
         -.028f,.066f,0, .04f,.12f,.24f, .028f,.066f,0, .04f,.12f,.24f, .028f,.090f,0, .04f,.12f,.24f,
         -.028f,.066f,0, .04f,.12f,.24f, .028f,.090f,0, .04f,.12f,.24f, -.028f,.090f,0, .04f,.12f,.24f,
         // EYES (gold): 2 triangles, vertices 33-38
         -.018f,.074f,0, 1,.87f,.36f, -.007f,.074f,0, 1,.87f,.36f, -.012f,.083f,0, 1,.87f,.36f,
          .007f,.074f,0, 1,.87f,.36f,  .018f,.074f,0, 1,.87f,.36f,  .012f,.083f,0, 1,.87f,.36f,
          // SHIELD (gold): 3 triangles, vertices 39-47
          .006f,.025f,0, 1,.74f,.13f, .073f,.025f,0, 1,.74f,.13f, .073f,-.030f,0, 1,.74f,.13f,
          .006f,.025f,0, 1,.74f,.13f, .073f,-.030f,0, 1,.74f,.13f, .039f,-.063f,0, 1,.74f,.13f,
          .006f,.025f,0, 1,.74f,.13f, .039f,-.063f,0, 1,.74f,.13f, .006f,-.030f,0, 1,.74f,.13f,
          // SWORD BLADE (cyan): 1 triangle, vertices 48-50
          -.074f,.030f,0, .22f,.87f,1, -.058f,.030f,0, .22f,.87f,1, -.095f,.142f,0, .22f,.87f,1,
          // SWORD HANDLE (brown): 2 triangles, vertices 51-56
          -.068f,-.013f,0, .38f,.20f,.10f, -.058f,-.013f,0, .38f,.20f,.10f, -.058f,.042f,0, .38f,.20f,.10f,
          -.068f,-.013f,0, .38f,.20f,.10f, -.058f,.042f,0, .38f,.20f,.10f, -.068f,.042f,0, .38f,.20f,.10f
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
    float damage = (7.0f - player.health) / 7.0f;
    if (damage < 0.0f) damage = 0.0f;
    if (damage > 1.0f) damage = 1.0f;
    glUniform1f(glGetUniformLocation(shaderProgram, "u_Damage"), damage);
    glUniform4f(glGetUniformLocation(shaderProgram, "u_Tint"), 1, 1, 1, 1);
    glm::mat4 transform(1.0f);
    transform = glm::translate(transform, glm::vec3(player.position.x, player.position.y, 0));
    glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "u_Transform"), 1, GL_FALSE, glm::value_ptr(transform));
    glDrawArrays(GL_TRIANGLES, 0, 57);
    glBindVertexArray(0);
}

void cleanupDefenseGraphics()
{
    if (defenseVBO != 0) glDeleteBuffers(1, &defenseVBO);
    if (defenseVAO != 0) glDeleteVertexArrays(1, &defenseVAO);
    defenseVBO = 0;
    defenseVAO = 0;
}
