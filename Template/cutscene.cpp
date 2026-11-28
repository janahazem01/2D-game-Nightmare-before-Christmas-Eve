#include "Cutscene.h"
#include "TextRenderer.h"
#include "lane.h"
#include "Enemy.h"
#include "player.h"
#include "Ranged.h"
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <cmath>

namespace EnemyGraphics { void drawEnemy(const Enemy& enemy); }


static double cutsceneStartTime = 0.0;
static const float cutsceneLength = 14.0f;

void startCutscene()
{
    cutsceneStartTime = glfwGetTime();
}

bool cutsceneFinished()
{
    return glfwGetTime() - cutsceneStartTime >= cutsceneLength;
}

static void rectangle(GLuint shader, GLuint vao, GLuint vbo, GLint color,
    float left, float bottom, float right, float top,
    float r, float g, float b)
{
    float vertices[] = {
        left, bottom, right, bottom, right, top,
        left, bottom, right, top, left, top
    };
    glUseProgram(shader);
    glUniform4f(color, r, g, b, 1.0f);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
}

static void triangle(GLuint shader, GLuint vao, GLuint vbo, GLint color,
    float x1, float y1, float x2, float y2, float x3, float y3,
    float r, float g, float b)
{
    float vertices[] = { x1, y1, x2, y2, x3, y3 };
    glUseProgram(shader);
    glUniform4f(color, r, g, b, 1.0f);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindVertexArray(0);
}

static void circle(GLuint shader, GLuint vao, GLuint vbo, GLint color,
    float x, float y, float radius, float r, float g, float b)
{
    const int segments = 16;
    float vertices[(segments + 2) * 2];
    vertices[0] = x;
    vertices[1] = y;
    for (int i = 0; i <= segments; i++)
    {
        float angle = 6.2831853f * i / segments;
        vertices[2 + i * 2] = x + std::cos(angle) * radius;
        vertices[3 + i * 2] = y + std::sin(angle) * radius;
    }
    glUseProgram(shader);
    glUniform4f(color, r, g, b, 1.0f);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
    glDrawArrays(GL_TRIANGLE_FAN, 0, segments + 2);
    glBindVertexArray(0);
}

static void tree(GLuint shader, GLuint vao, GLuint vbo, GLint color, float glow)
{
    circle(shader, vao, vbo, color, -0.62f, -0.06f, 0.23f,0.12f + glow * 0.15f, 0.19f + glow * 0.12f, 0.22f);
    rectangle(shader, vao, vbo, color, -0.65f, -0.55f, -0.59f, -0.30f,0.43f, 0.24f, 0.13f);
    for (int i = 0; i < 3; i++)
    {
        float y = -0.37f + i * 0.18f;
        float width = 0.25f - i * 0.05f;
        triangle(shader, vao, vbo, color, -0.62f, y + 0.38f, -0.62f - width, y, -0.62f + width, y,0.07f, 0.36f + glow * 0.15f, 0.23f);
    }
    circle(shader, vao, vbo, color, -0.62f, 0.35f, 0.045f, 1.0f, 0.75f + glow * 0.20f, 0.18f);
    circle(shader, vao, vbo, color, -0.71f, -0.15f, 0.018f, 0.95f, 0.22f, 0.24f);
    circle(shader, vao, vbo, color, -0.53f, -0.22f, 0.018f, 1.0f, 0.80f, 0.20f);
    circle(shader, vao, vbo, color, -0.62f, 0.03f, 0.018f, 0.95f, 0.22f, 0.24f);
}

static void house(GLuint shader, GLuint vao, GLuint vbo, GLint color,float x, float size)
{
    rectangle(shader, vao, vbo, color,x - size * 0.5f, -0.55f, x + size * 0.5f, -0.55f + size,0.29f, 0.23f, 0.37f);
    triangle(shader, vao, vbo, color,x - size * 0.6f, -0.55f + size, x + size * 0.6f, -0.55f + size,x + size * 0.1f, -0.55f + size * 1.55f,0.42f, 0.19f, 0.26f);
    rectangle(shader, vao, vbo, color,x - size * 0.12f, -0.55f + size * 0.4f,x + size * 0.12f, -0.55f + size * 0.7f,0.98f, 0.73f, 0.30f);
}

static GLuint cutsceneRangedShader = 0;

static GLuint compileCutsceneShader(GLenum type, const char* source)
{
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);
    GLint success = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

static GLuint getCutsceneRangedShader()
{
    if (cutsceneRangedShader != 0)
        return cutsceneRangedShader;

    const char* vertexSource = R"(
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

    const char* fragmentSource = R"(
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

    GLuint vertex = compileCutsceneShader(GL_VERTEX_SHADER, vertexSource);
    GLuint fragment = compileCutsceneShader(GL_FRAGMENT_SHADER, fragmentSource);
    if (vertex == 0 || fragment == 0)
    {
        if (vertex != 0) glDeleteShader(vertex);
        if (fragment != 0) glDeleteShader(fragment);
        return 0;
    }

    GLuint program = glCreateProgram();
    glAttachShader(program, vertex);
    glAttachShader(program, fragment);
    glLinkProgram(program);
    glDeleteShader(vertex);
    glDeleteShader(fragment);

    GLint linked = GL_FALSE;
    glGetProgramiv(program, GL_LINK_STATUS, &linked);
    if (!linked)
    {
        glDeleteProgram(program);
        return 0;
    }

    cutsceneRangedShader = program;
    return cutsceneRangedShader;
}

static void drawCutsceneMediumEnemy(float x, float step, bool walking)
{
    Enemy enemy = createMediumEnemy(0, 0, x, -0.39f + step);
    enemy.blockedByPlayer = !walking;
    GLint viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);

    GLboolean scissorWasEnabled = glIsEnabled(GL_SCISSOR_TEST);
    GLint previousScissor[4];
    glGetIntegerv(GL_SCISSOR_BOX, previousScissor);
    float clipTop = enemy.position.y + 0.17f;
    int clipHeight = int((clipTop + 1.0f) * 0.5f * viewport[3]);
    if (clipHeight < 0) clipHeight = 0;
    if (clipHeight > viewport[3]) clipHeight = viewport[3];

    glEnable(GL_SCISSOR_TEST);
    glScissor(viewport[0], viewport[1], viewport[2], clipHeight);
    EnemyGraphics::drawEnemy(enemy);

    glScissor(previousScissor[0], previousScissor[1],
        previousScissor[2], previousScissor[3]);
    if (scissorWasEnabled == GL_FALSE)
        glDisable(GL_SCISSOR_TEST);
}

static void drawCutsceneRangedPlayer(float x, float step, float time, bool walking)
{
    GLuint shader = getCutsceneRangedShader();
    if (shader == 0)
        return;

    Player player{};
    player.id = 0;
    player.type = PlayerType::Ranged;
    player.lane = 0;
    player.position = glm::vec2(x, -0.39f + step);
    player.health = 5;
    player.state = walking ? PlayerState::Moving : PlayerState::Attacking;
    player.animationTime = walking ? time : 10.0f;
    player.attackTimer = 0.0f;

    drawRanged(player, shader);
}
static void drawBoldDialogue(TextRenderer& textRenderer,const std::string& message, float x, float y, float scale)
{
    glm::vec3 black(0.0f, 0.0f, 0.0f);
    textRenderer.renderText(message, x - 1.0f, y, scale, black);
    textRenderer.renderText(message, x + 1.0f, y, scale, black);
    textRenderer.renderText(message, x, y - 1.0f, scale, black);
    textRenderer.renderText(message, x, y + 1.0f, scale, black);
    textRenderer.renderText(message, x, y, scale, black);
}

void drawCutscene(GLuint shader, GLuint vao, GLuint vbo, GLint color, TextRenderer& textRenderer)
{
    float time = float(glfwGetTime() - cutsceneStartTime);

    rectangle(shader, vao, vbo, color, -1.0f, -1.0f, 1.0f, 1.0f,0.11f, 0.09f, 0.22f);
    circle(shader, vao, vbo, color, 0.72f, 0.68f, 0.12f,0.87f, 0.91f, 0.95f);
    house(shader, vao, vbo, color, -0.90f, 0.25f);
    house(shader, vao, vbo, color, 0.57f, 0.34f);
    house(shader, vao, vbo, color, 0.88f, 0.24f);
    rectangle(shader, vao, vbo, color, -1.0f, -1.0f, 1.0f, -0.55f, 0.74f, 0.84f, 0.91f);

    for (int i = 0; i < 20; i++)
    {
        float x = -0.94f + (i % 10) * 0.21f;
        float y = 0.85f - (i / 10) * 0.52f - time * (0.035f + (i % 3) * 0.012f);
        while (y < -0.52f)
            y += 1.55f;
        rectangle(shader, vao, vbo, color, x, y, x + 0.008f, y + 0.008f,0.94f, 0.97f, 1.0f);
    }

    float glow = 0.15f;
    if (time >= 11.0f)
        glow = 0.15f + (time - 11.0f) * 0.22f;
    if (glow > 0.8f)
        glow = 0.8f;
    tree(shader, vao, vbo, color, glow);

    if (time >= 4.0f)
    {
        float enemyX = 1.15f - (time - 4.0f) * 0.18f;
        if (enemyX < 0.20f)
            enemyX = 0.20f;
        bool enemyWalking = enemyX > 0.20f;
        float step = enemyWalking ? 0.012f * std::sin(time * 12.0f) : 0.0f;
        drawCutsceneMediumEnemy(enemyX, step, enemyWalking);


    }

    if (time >= 8.0f)
    {
        float playerX = -0.25f + (time - 8.0f) * 0.13f;
        if (playerX > 0.01f)
            playerX = 0.01f;
        bool playerWalking = time < 10.0f;
        float step = playerWalking ? 0.012f * std::sin(time * 12.0f) : 0.0f;
        drawCutsceneRangedPlayer(playerX, step, time, playerWalking);
    }

    if (time < 4.0f)
    {
        textRenderer.renderText("CHRISTMAS EVE... THE CLOCK STRIKES TWELVE",135.0f, 560.0f, 0.38f, glm::vec3(1.0f, 0.87f, 0.60f));
        drawBoldDialogue(textRenderer, "The Everlight Tree keeps our Christmas magic alive.",160.0f, 45.0f, 0.30f);
    }
    else if (time < 8.0f)
    {
        textRenderer.renderText("THE DECORATIONS HAVE BEEN CURSED!",220.0f, 560.0f, 0.40f, glm::vec3(1.0f, 0.65f, 0.65f));
        drawBoldDialogue(textRenderer, "NUTCRACKER: The Christmas magic is ours!",220.0f, 45.0f, 0.32f);
    }
    else if (time < 12.0f)
    {
        textRenderer.renderText("A DEFENDER STANDS AGAINST THE NIGHTMARE",125.0f, 560.0f, 0.36f, glm::vec3(1.0f, 0.87f, 0.60f));
        drawBoldDialogue(textRenderer, "Defense: Not while we're here!",280.0f, 45.0f, 0.34f);
    }
    else
    {
        textRenderer.renderText("PROTECT THE EVERLIGHT TREE!",235.0f, 560.0f, 0.46f, glm::vec3(1.0f, 0.88f, 0.38f));
        drawBoldDialogue(textRenderer, "Keep the cursed decorations away from the village!",160.0f, 45.0f, 0.30f);
    }
}
