#include "Defense.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include <cmath>

static GLuint defenseVAO = 0;
static GLuint defenseVBO = 0;

struct Part { GLint start; GLsizei count; GLenum mode; };
static std::vector<Part> parts;
static std::vector<float> vertices;

static void vertex(float x, float y, float r, float g, float b)
{
    vertices.push_back(x); vertices.push_back(y); vertices.push_back(0.0f);
    vertices.push_back(r); vertices.push_back(g); vertices.push_back(b);
}

static void line(float x1, float y1, float x2, float y2,
    float r, float g, float b)
{
    GLint start = (GLint)(vertices.size() / 6);
    vertex(x1, y1, r, g, b); vertex(x2, y2, r, g, b);
    parts.push_back({ start,2,GL_LINES });
}

static void triangle(float x1, float y1, float x2, float y2, float x3, float y3,
    float r, float g, float b)
{
    GLint start = (GLint)(vertices.size() / 6);
    vertex(x1, y1, r, g, b); vertex(x2, y2, r, g, b); vertex(x3, y3, r, g, b);
    parts.push_back({ start,3,GL_TRIANGLES });
}

static void circle(float cx, float cy, float radius,
    float r, float g, float b, bool filled)
{
    const int segments = 32;
    GLint start = (GLint)(vertices.size() / 6);
    if (filled) vertex(cx, cy, r, g, b);
    for (int i = 0; i < segments; i++) {
        float a = 6.2831853f * i / segments;
        vertex(cx + radius * std::cos(a), cy + radius * std::sin(a), r, g, b);
    }
    if (filled) {
        vertex(cx + radius, cy, r, g, b);
        parts.push_back({ start,segments + 2,GL_TRIANGLE_FAN });
    }
    else {
        parts.push_back({ start,segments,GL_LINE_LOOP });
    }
}

bool initializeDefenseGraphics()
{
    if (defenseVAO != 0) return true;
    vertices.clear(); parts.clear();

    // Spear behind the stickman's left hand.
    line(-0.112f, -0.118f, -0.124f, 0.178f, 0.62f, 0.32f, 0.13f);
    triangle(-0.140f, 0.178f, -0.124f, 0.230f, -0.108f, 0.178f,
        0.56f, 0.60f, 0.65f);
    triangle(-0.124f, 0.230f, -0.108f, 0.178f, -0.124f, 0.186f,
        0.72f, 0.75f, 0.79f);

    // Stickman: circular black head, neck, torso, arms and long legs.
    circle(0.0f, 0.128f, 0.035f, 0.04f, 0.04f, 0.04f, false);
    line(0.0f, 0.093f, 0.0f, -0.027f, 0.04f, 0.04f, 0.04f);
    line(0.0f, 0.066f, -0.060f, 0.026f, 0.04f, 0.04f, 0.04f);
    line(-0.060f, 0.026f, -0.112f, 0.012f, 0.04f, 0.04f, 0.04f);
    line(0.0f, 0.066f, 0.055f, 0.029f, 0.04f, 0.04f, 0.04f);
    line(0.055f, 0.029f, 0.082f, 0.017f, 0.04f, 0.04f, 0.04f);
    line(0.0f, -0.027f, -0.025f, -0.111f, 0.04f, 0.04f, 0.04f);
    line(-0.025f, -0.111f, -0.034f, -0.171f, 0.04f, 0.04f, 0.04f);
    line(0.0f, -0.027f, 0.022f, -0.111f, 0.04f, 0.04f, 0.04f);
    line(0.022f, -0.111f, 0.045f, -0.171f, 0.04f, 0.04f, 0.04f);
    line(-0.034f, -0.171f, -0.050f, -0.174f, 0.04f, 0.04f, 0.04f);
    line(0.045f, -0.171f, 0.060f, -0.174f, 0.04f, 0.04f, 0.04f);

    // Gingerbread man's rounded head and body, held in the right hand.
    const float brownR = 0.66f, brownG = 0.34f, brownB = 0.15f;
    circle(0.100f, 0.045f, 0.029f, brownR, brownG, brownB, true);
    // Body and arms: overlapping filled circles make a rounded silhouette.
    circle(0.100f, -0.012f, 0.037f, brownR, brownG, brownB, true);
    circle(0.058f, -0.010f, 0.018f, brownR, brownG, brownB, true);
    circle(0.142f, -0.010f, 0.018f, brownR, brownG, brownB, true);
    circle(0.077f, -0.051f, 0.019f, brownR, brownG, brownB, true);
    circle(0.123f, -0.051f, 0.019f, brownR, brownG, brownB, true);
    // Eyes and smile.
    circle(0.091f, 0.052f, 0.0035f, 0.10f, 0.07f, 0.04f, true);
    circle(0.109f, 0.052f, 0.0035f, 0.10f, 0.07f, 0.04f, true);
    line(0.091f, 0.036f, 0.100f, 0.031f, 1.0f, 0.96f, 0.86f);
    line(0.100f, 0.031f, 0.109f, 0.036f, 1.0f, 0.96f, 0.86f);
    // Candy buttons.
    circle(0.100f, 0.010f, 0.004f, 0.91f, 0.20f, 0.24f, true);
    circle(0.100f, -0.006f, 0.004f, 0.18f, 0.66f, 0.32f, true);
    circle(0.100f, -0.022f, 0.004f, 0.91f, 0.20f, 0.24f, true);
    // White icing on hands and feet.
    line(0.051f, -0.011f, 0.060f, -0.005f, 1.0f, 0.96f, 0.86f);
    line(0.140f, -0.005f, 0.149f, -0.011f, 1.0f, 0.96f, 0.86f);
    line(0.070f, -0.056f, 0.078f, -0.051f, 1.0f, 0.96f, 0.86f);
    line(0.122f, -0.051f, 0.130f, -0.056f, 1.0f, 0.96f, 0.86f);

    glGenVertexArrays(1, &defenseVAO);
    glGenBuffers(1, &defenseVBO);
    glBindVertexArray(defenseVAO);
    glBindBuffer(GL_ARRAY_BUFFER, defenseVBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);
    return true;
}

void drawDefense(const Player& player, GLuint shaderProgram)
{
    if (defenseVAO == 0) return;
    glUseProgram(shaderProgram);
    glBindVertexArray(defenseVAO);
    glm::mat4 transform(1.0f);
    transform = glm::translate(transform, glm::vec3(player.position.x, player.position.y, 0.0f));
    GLint transformLocation = glGetUniformLocation(shaderProgram, "u_Transform");
    glUniformMatrix4fv(transformLocation, 1, GL_FALSE, glm::value_ptr(transform));
    GLint tintLocation = glGetUniformLocation(shaderProgram, "u_Tint");
    glUniform4f(tintLocation, 1.0f, 1.0f, 1.0f, 1.0f);
    GLint damageLocation = glGetUniformLocation(shaderProgram, "u_Damage");
    float damage = (7.0f - player.health) / 7.0f;
    if (damage < 0.0f)damage = 0.0f;
    if (damage > 1.0f)damage = 1.0f;
    if (damageLocation >= 0)glUniform1f(damageLocation, damage);
    glLineWidth(3.0f);
    for (int i = 0; i < (int)parts.size(); i++)
        glDrawArrays(parts[i].mode, parts[i].start, parts[i].count);
    glBindVertexArray(0);
}

void cleanupDefenseGraphics()
{
    if (defenseVBO != 0)glDeleteBuffers(1, &defenseVBO);
    if (defenseVAO != 0)glDeleteVertexArrays(1, &defenseVAO);
    defenseVBO = 0;
    defenseVAO = 0;
    vertices.clear();
    parts.clear();
}
