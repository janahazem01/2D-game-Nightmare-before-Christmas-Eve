//#include <glad/glad.h>
//#include <GLFW/glfw3.h>
//#include <iostream>
//#include <string>
//#include <vector>
//#include "lane.h"
//#include "player.h"
//#include <ft2build.h>
//#include FT_FREETYPE_H
//// Collision-aware player movement overload implemented in player.cpp.
//struct Enemy;
//void update(float dt, const std::vector<Enemy>& enemies);
//#include "Collectible.h"
//#include "WaveManager.h"
//#include "TextRenderer.h"
//#include "ProgressionManager.h" 
//#include "input.h"
//#include "placement.h"
//#include "Enemy.h"
//#include "EnemyRender.h"
//#include "melee.h"
//#include "ranged.h"
//#include "defense.h"
//#include <algorithm>
//#include <cmath>
//#include <cstdlib>
//#include <ctime>
//
//ProgressionManager gameProgression;
//TextRenderer textRenderer;
//
//void gameKeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
//{
//    if (gameProgression.currentState == GameState::PLAYING)
//        keyCallback(window, key, scancode, action, mods);
//}
//
//const char* worldVertexShaderSource = R"(
//    #version 430 core
//
//    layout (location = 0) in vec2 aPos;
//
//    void main()
//    {
//        gl_Position = vec4(aPos, 0.0, 1.0);
//    }
//)";
//
//const char* worldFragmentShaderSource = R"(
//    #version 430 core
//
//    uniform vec4 uColor;
//
//    out vec4 FragColor;
//
//    void main()
//    {
//        FragColor = uColor;
//    }
//)";
//
//GLuint compileWorldShader(GLenum type, const char* source)
//{
//    GLuint shader = glCreateShader(type);
//
//    glShaderSource(shader, 1, &source, nullptr);
//    glCompileShader(shader);
//
//    GLint success = GL_FALSE;
//    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
//
//    if (!success)
//    {
//        char infoLog[1024];
//        glGetShaderInfoLog(shader, sizeof(infoLog), nullptr, infoLog);
//
//        std::cerr << "World shader compilation failed:\n"
//            << infoLog << '\n';
//
//        glDeleteShader(shader);
//        return 0;
//    }
//
//    return shader;
//}
//
//GLuint createWorldShaderProgram()
//{
//    GLuint vertexShader =
//        compileWorldShader(GL_VERTEX_SHADER, worldVertexShaderSource);
//
//    GLuint fragmentShader =
//        compileWorldShader(GL_FRAGMENT_SHADER, worldFragmentShaderSource);
//
//    if (vertexShader == 0 || fragmentShader == 0)
//    {
//        if (vertexShader != 0)
//            glDeleteShader(vertexShader);
//
//        if (fragmentShader != 0)
//            glDeleteShader(fragmentShader);
//
//        return 0;
//    }
//
//    GLuint program = glCreateProgram();
//
//    glAttachShader(program, vertexShader);
//    glAttachShader(program, fragmentShader);
//    glLinkProgram(program);
//
//    GLint success = GL_FALSE;
//    glGetProgramiv(program, GL_LINK_STATUS, &success);
//
//    if (!success)
//    {
//        char infoLog[1024];
//        glGetProgramInfoLog(program, sizeof(infoLog), nullptr, infoLog);
//
//        std::cerr << "World shader linking failed:\n"
//            << infoLog << '\n';
//
//        glDeleteProgram(program);
//        program = 0;
//    }
//
//    glDeleteShader(vertexShader);
//    glDeleteShader(fragmentShader);
//
//    return program;
//}
//
//// Draw a rectangle using two triangles.
//void drawRect(
//    GLuint shaderProgram,
//    GLuint VAO,
//    GLuint VBO,
//    GLint colorLocation,
//    float xLeft,
//    float yBottom,
//    float xRight,
//    float yTop,
//    float r,
//    float g,
//    float b,
//    float a = 1.0f)
//{
//    float vertices[] =
//    {
//        xLeft,  yBottom,
//        xRight, yBottom,
//        xRight, yTop,
//
//        xLeft,  yBottom,
//        xRight, yTop,
//        xLeft,  yTop
//    };
//
//    glUseProgram(shaderProgram);
//
//    glUniform4f(colorLocation, r, g, b, a);
//
//    glBindVertexArray(VAO);
//    glBindBuffer(GL_ARRAY_BUFFER, VBO);
//
//    glBufferSubData(
//        GL_ARRAY_BUFFER,
//        0,
//        sizeof(vertices),
//        vertices);
//
//    glDrawArrays(GL_TRIANGLES, 0, 6);
//
//    glBindVertexArray(0);
//}
//
//void renderMember4UI(GLuint shaderProgram, GLuint VAO, GLuint VBO,
//    GLint colorLocation, int hoveredCardIndex, int currentWave)
//{
//    const char* cardLabels[3] = { "MELEE", "RANGED", "DEFENSE" };
//
//    // Draw Cards
//    for (int i = 0; i < 3; i++) {
//        bool unlocked = gameProgression.isCardUnlocked(gameProgression.cards[i].type);
//        float r = 0.20f, g = 0.20f, b = 0.20f; // Locked Card default (grayscale)
//
//        if (unlocked) {
//            if (gameProgression.currentSelectedCard == gameProgression.cards[i].type) {
//                r = 1.00f; g = 0.84f; b = 0.00f; // Active Selected Card (Gold)
//            }
//            else if (i == hoveredCardIndex) {
//                r = 0.95f; g = 0.95f; b = 0.40f; // Hover Highlight (Yellow)
//            }
//            else {
//                if (i == 0) { r = 0.85f; g = 0.45f; b = 0.15f; } // Melee Orange
//                if (i == 1) { r = 0.25f; g = 0.55f; b = 0.85f; } // Ranged Blue
//                if (i == 2) { r = 0.35f; g = 0.75f; b = 0.35f; } // Defense Green
//            }
//        }
//
//        // Draw Card Quad
//        drawRect(shaderProgram, VAO, VBO, colorLocation,
//            gameProgression.cards[i].xLeft, gameProgression.cards[i].yBottom,
//            gameProgression.cards[i].xRight, gameProgression.cards[i].yTop,
//            r, g, b);
//
//        const float labelX = (gameProgression.cards[i].xLeft + 1.0f) * WIDTH * 0.5f + 8.0f;
//        const float labelY = (gameProgression.cards[i].yBottom + 1.0f) * HEIGHT * 0.5f + 5.0f;
//        const glm::vec3 labelColor = unlocked
//            ? glm::vec3(1.0f, 1.0f, 1.0f)
//            : glm::vec3(0.60f, 0.60f, 0.60f);
//        textRenderer.renderText(cardLabels[i], labelX, labelY, 0.29f, labelColor);
//    }
//
//    // Draw a compact coin panel with a clear label and prominent balance.
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        0.39f, 0.74f, 0.77f, 0.95f,
//        0.08f, 0.11f, 0.16f, 0.94f);
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        0.39f, 0.74f, 0.405f, 0.95f,
//        1.00f, 0.72f, 0.16f);
//
//    // Layered square coin mark keeps the icon crisp at the game's resolution.
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        0.435f, 0.82f, 0.495f, 0.90f,
//        0.70f, 0.42f, 0.08f);
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        0.442f, 0.83f, 0.488f, 0.89f,
//        1.00f, 0.78f, 0.20f);
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        0.458f, 0.845f, 0.472f, 0.875f,
//        1.00f, 0.90f, 0.52f);
//
//    textRenderer.renderText(
//        "COINS", 0.765f * WIDTH, 558.0f, 0.24f,
//        glm::vec3(0.72f, 0.78f, 0.86f));
//    textRenderer.renderText(
//        std::to_string(gameProgression.currentCoins),
//        0.765f * WIDTH, 528.0f, 0.40f,
//        glm::vec3(1.00f, 0.84f, 0.36f));
//    textRenderer.renderText(
//        "WAVE " + std::to_string(currentWave) + "/3",
//        350.0f, 558.0f, 0.34f, glm::vec3(0.94f, 0.96f, 1.0f));
//}
//
//enum class MenuPage { MAIN, OPTIONS, CREDITS };
//enum class MenuCommand { NONE, PLAY, CONTINUE, NEW_GAME, OPTIONS, CREDITS, MAIN_MENU, BACK, EXIT };
//
//struct MenuButton {
//    const char* label;
//    MenuCommand command;
//    float centerY;
//    bool enabled;
//};
//
//std::vector<MenuButton> getMenuButtons(
//    GameState state, MenuPage page, bool hasActiveGame)
//{
//    if (page != MenuPage::MAIN)
//        return { { "BACK", MenuCommand::BACK, -0.38f, true } };
//
//    if (state == GameState::PAUSED)
//        return {
//            { "CONTINUE", MenuCommand::CONTINUE, 0.32f, true },
//            { "NEW GAME", MenuCommand::NEW_GAME, 0.15f, true },
//            { "OPTIONS", MenuCommand::OPTIONS, -0.02f, true },
//            { "CREDITS", MenuCommand::CREDITS, -0.19f, true },
//            { "MAIN MENU", MenuCommand::MAIN_MENU, -0.36f, true }
//    };
//
//    if (state == GameState::LOST || state == GameState::WIN)
//        return {
//            { "PLAY AGAIN", MenuCommand::PLAY, 0.20f, true },
//            { "MAIN MENU", MenuCommand::MAIN_MENU, 0.00f, true },
//            { "EXIT", MenuCommand::EXIT, -0.20f, true }
//    };
//
//    return {
//        { "PLAY", MenuCommand::PLAY, 0.38f, true },
//        { "CONTINUE", MenuCommand::CONTINUE, 0.21f, hasActiveGame },
//        { "OPTIONS", MenuCommand::OPTIONS, 0.04f, true },
//        { "CREDITS", MenuCommand::CREDITS, -0.13f, true },
//        { "EXIT", MenuCommand::EXIT, -0.30f, true }
//    };
//}
//
//void drawTriangle(
//    GLuint shaderProgram, GLuint VAO, GLuint VBO, GLint colorLocation,
//    float x1, float y1, float x2, float y2, float x3, float y3,
//    float r, float g, float b)
//{
//    const float vertices[] = { x1, y1, x2, y2, x3, y3 };
//    glUseProgram(shaderProgram);
//    glUniform4f(colorLocation, r, g, b, 1.0f);
//    glBindVertexArray(VAO);
//    glBindBuffer(GL_ARRAY_BUFFER, VBO);
//    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
//    glDrawArrays(GL_TRIANGLES, 0, 3);
//    glBindVertexArray(0);
//}
//
//void drawCircle(
//    GLuint shaderProgram, GLuint VAO, GLuint VBO, GLint colorLocation,
//    float centerX, float centerY, float radius,
//    float r, float g, float b)
//{
//    const int segments = 16;
//    const float pi = 3.14159265f;
//    float vertices[(segments + 2) * 2] = {};
//    vertices[0] = centerX;
//    vertices[1] = centerY;
//    for (int i = 0; i <= segments; ++i) {
//        const float angle = 2.0f * pi * i / segments;
//        vertices[2 + i * 2] = centerX + std::cos(angle) * radius;
//        vertices[3 + i * 2] = centerY + std::sin(angle) * radius;
//    }
//
//    glUseProgram(shaderProgram);
//    glUniform4f(colorLocation, r, g, b, 1.0f);
//    glBindVertexArray(VAO);
//    glBindBuffer(GL_ARRAY_BUFFER, VBO);
//    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
//    glDrawArrays(GL_TRIANGLE_FAN, 0, segments + 2);
//    glBindVertexArray(0);
//}
//
//void drawSnowbank(
//    GLuint shaderProgram, GLuint VAO, GLuint VBO, GLint colorLocation,
//    float left, float right, float y, bool pointsUp)
//{
//    // A blue shadow under the snow helps separate each lane.
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        left, y - 0.026f, right, y + 0.026f,
//        0.68f, 0.82f, 0.94f);
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        left, y - 0.012f, right, y + 0.012f,
//        0.94f, 0.98f, 1.0f);
//
//    const float bumpWidth = 0.07f;
//    for (float x = left; x < right; x += bumpWidth) {
//        const float nextX = std::min(x + bumpWidth, right);
//        const float middleX = (x + nextX) * 0.5f;
//        const float peakY = y + (pointsUp ? 0.035f : -0.035f);
//        drawTriangle(shaderProgram, VAO, VBO, colorLocation,
//            x, y - 0.012f, nextX, y - 0.012f, middleX, peakY,
//            0.94f, 0.98f, 1.0f);
//        drawTriangle(shaderProgram, VAO, VBO, colorLocation,
//            x, y + 0.012f, nextX, y + 0.012f, middleX, peakY,
//            0.94f, 0.98f, 1.0f);
//    }
//}
//
//void drawStonePath(
//    GLuint shaderProgram, GLuint VAO, GLuint VBO, GLint colorLocation,
//    float left, float right, float bottom, float top)
//{
//    // Dark grout around the stones keeps the path looking like separate tiles.
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        left, bottom, right, top,
//        0.18f, 0.20f, 0.25f);
//
//    const float tileWidth = 0.135f;
//    const float tileHeight = 0.143f;
//    const float gap = 0.006f;
//    const float tileColors[][3] = {
//        { 0.49f, 0.48f, 0.52f },
//        { 0.55f, 0.53f, 0.56f },
//        { 0.45f, 0.46f, 0.51f }
//    };
//
//    int row = 0;
//    for (float y = bottom + gap; y + tileHeight < top; y += tileHeight + gap, ++row) {
//        const float stagger = (row % 2 == 0) ? 0.0f : tileWidth * 0.5f;
//        for (float x = left - stagger; x < right; x += tileWidth + gap) {
//            const float tileLeft = std::max(x, left + gap);
//            const float tileRight = std::min(x + tileWidth, right - gap);
//            if (tileLeft >= tileRight)
//                continue;
//
//            const int color = (row + static_cast<int>((x - left) / tileWidth) + 3) % 3;
//            drawRect(shaderProgram, VAO, VBO, colorLocation,
//                tileLeft, y, tileRight, y + tileHeight,
//                tileColors[color][0], tileColors[color][1], tileColors[color][2]);
//        }
//    }
//}
//
//void drawTopFence(
//    GLuint shaderProgram, GLuint VAO, GLuint VBO, GLint colorLocation,
//    float left, float right)
//{
//    const float fenceBottom = 0.555f;
//    const float fenceTop = 0.615f;
//    const float postWidth = 0.045f;
//
//    // Two wooden rails connect the evenly spaced fence posts.
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        left, 0.565f, right, 0.583f,
//        0.34f, 0.17f, 0.09f);
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        left, 0.595f, right, 0.611f,
//        0.42f, 0.23f, 0.12f);
//
//    for (float x = left; x <= right; x += 0.19f) {
//        const float postLeft = std::min(x, right - postWidth);
//        const float postRight = postLeft + postWidth;
//        drawRect(shaderProgram, VAO, VBO, colorLocation,
//            postLeft, fenceBottom, postRight, fenceTop - 0.008f,
//            0.48f, 0.27f, 0.15f);
//        drawTriangle(shaderProgram, VAO, VBO, colorLocation,
//            postLeft, fenceTop - 0.008f,
//            postRight, fenceTop - 0.008f,
//            (postLeft + postRight) * 0.5f, fenceTop,
//            0.48f, 0.27f, 0.15f);
//        drawRect(shaderProgram, VAO, VBO, colorLocation,
//            postLeft - 0.004f, fenceTop - 0.004f,
//            postRight + 0.004f, fenceTop + 0.003f,
//            0.94f, 0.98f, 1.0f);
//    }
//}
//
//void drawChristmasTree(
//    GLuint shaderProgram, GLuint VAO, GLuint VBO, GLint colorLocation,
//    float centerX, float baseY, float size)
//{
//    const float trunkWidth = size * 0.10f;
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        centerX - trunkWidth, baseY, centerX + trunkWidth,
//        baseY + size * 0.24f, 0.38f, 0.20f, 0.10f);
//
//    const float layerHeight = size * 0.34f;
//    const float widths[] = { size * 0.40f, size * 0.31f, size * 0.22f };
//    for (int layer = 0; layer < 3; ++layer) {
//        const float bottom = baseY + size * 0.18f + layer * size * 0.23f;
//        const float halfWidth = widths[layer];
//        drawTriangle(shaderProgram, VAO, VBO, colorLocation,
//            centerX, bottom + layerHeight,
//            centerX - halfWidth, bottom,
//            centerX + halfWidth, bottom,
//            0.04f, 0.30f, 0.20f);
//
//        // A small snow cap on each branch gives the tree a winter look.
//        drawTriangle(shaderProgram, VAO, VBO, colorLocation,
//            centerX, bottom + layerHeight,
//            centerX - halfWidth * 0.28f, bottom + layerHeight * 0.72f,
//            centerX + halfWidth * 0.28f, bottom + layerHeight * 0.72f,
//            0.82f, 0.93f, 1.0f);
//    }
//
//    const float ornamentY[] = {
//        baseY + size * 0.34f, baseY + size * 0.52f,
//        baseY + size * 0.72f
//    };
//    const float ornamentX[] = { centerX - size * 0.14f, centerX + size * 0.12f,
//        centerX - size * 0.07f };
//    const float ornamentColors[][3] = {
//        { 0.85f, 0.12f, 0.18f }, { 1.0f, 0.76f, 0.18f },
//        { 0.85f, 0.12f, 0.18f }
//    };
//    for (int i = 0; i < 3; ++i) {
//        drawRect(shaderProgram, VAO, VBO, colorLocation,
//            ornamentX[i] - 0.012f, ornamentY[i] - 0.012f,
//            ornamentX[i] + 0.012f, ornamentY[i] + 0.012f,
//            ornamentColors[i][0], ornamentColors[i][1], ornamentColors[i][2]);
//    }
//}
//
//void drawSnowyBush(
//    GLuint shaderProgram, GLuint VAO, GLuint VBO, GLint colorLocation,
//    float centerX, float centerY, float radius)
//{
//    drawCircle(shaderProgram, VAO, VBO, colorLocation,
//        centerX, centerY, radius, 0.015f, 0.18f, 0.08f);
//    drawCircle(shaderProgram, VAO, VBO, colorLocation,
//        centerX, centerY, radius * 0.88f, 0.04f, 0.42f, 0.16f);
//
//    // Snow spots sit along the rounded top of each bush.
//    for (int i = 0; i < 3; ++i) {
//        const float snowX = centerX + (i - 1) * radius * 0.58f;
//        drawCircle(shaderProgram, VAO, VBO, colorLocation,
//            snowX, centerY + radius * 0.78f, radius * 0.11f,
//            0.93f, 0.98f, 1.0f);
//    }
//}
//
//void drawChristmasPresent(
//    GLuint shaderProgram, GLuint VAO, GLuint VBO, GLint colorLocation,
//    float centerX, float bottomY, float size, float r, float g, float b)
//{
//    const float halfWidth = size * 0.5f;
//    const float boxTop = bottomY + size * 0.72f;
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        centerX - halfWidth, bottomY, centerX + halfWidth, boxTop,
//        r, g, b);
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        centerX - size * 0.09f, bottomY,
//        centerX + size * 0.09f, boxTop + size * 0.10f,
//        1.0f, 0.82f, 0.28f);
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        centerX - halfWidth, bottomY + size * 0.32f,
//        centerX + halfWidth, bottomY + size * 0.43f,
//        1.0f, 0.82f, 0.28f);
//    drawTriangle(shaderProgram, VAO, VBO, colorLocation,
//        centerX, boxTop + size * 0.08f,
//        centerX - size * 0.18f, boxTop + size * 0.24f,
//        centerX - size * 0.04f, boxTop + size * 0.26f,
//        1.0f, 0.82f, 0.28f);
//    drawTriangle(shaderProgram, VAO, VBO, colorLocation,
//        centerX, boxTop + size * 0.08f,
//        centerX + size * 0.18f, boxTop + size * 0.24f,
//        centerX + size * 0.04f, boxTop + size * 0.26f,
//        1.0f, 0.82f, 0.28f);
//}
//
//void drawGingerbreadMan(
//    GLuint shaderProgram, GLuint VAO, GLuint VBO, GLint colorLocation,
//    float centerX, float bottomY, float size)
//{
//    const float cookieR = 0.58f;
//    const float cookieG = 0.27f;
//    const float cookieB = 0.12f;
//    const float icingR = 1.0f;
//    const float icingG = 0.91f;
//    const float icingB = 0.73f;
//
//    // Pixel-like rectangles make a simple gingerbread figure from lab shapes.
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        centerX - size * 0.18f, bottomY + size * 0.23f,
//        centerX + size * 0.18f, bottomY + size * 0.62f,
//        cookieR, cookieG, cookieB);
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        centerX - size * 0.23f, bottomY + size * 0.60f,
//        centerX + size * 0.23f, bottomY + size * 0.98f,
//        cookieR, cookieG, cookieB);
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        centerX - size * 0.42f, bottomY + size * 0.38f,
//        centerX - size * 0.16f, bottomY + size * 0.53f,
//        cookieR, cookieG, cookieB);
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        centerX + size * 0.16f, bottomY + size * 0.38f,
//        centerX + size * 0.42f, bottomY + size * 0.53f,
//        cookieR, cookieG, cookieB);
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        centerX - size * 0.18f, bottomY,
//        centerX - size * 0.04f, bottomY + size * 0.27f,
//        cookieR, cookieG, cookieB);
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        centerX + size * 0.04f, bottomY,
//        centerX + size * 0.18f, bottomY + size * 0.27f,
//        cookieR, cookieG, cookieB);
//
//    // White icing and candy buttons stand out against the brown cookie.
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        centerX - size * 0.14f, bottomY + size * 0.84f,
//        centerX - size * 0.06f, bottomY + size * 0.91f,
//        icingR, icingG, icingB);
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        centerX + size * 0.06f, bottomY + size * 0.84f,
//        centerX + size * 0.14f, bottomY + size * 0.91f,
//        icingR, icingG, icingB);
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        centerX - size * 0.045f, bottomY + size * 0.68f,
//        centerX + size * 0.045f, bottomY + size * 0.74f,
//        0.88f, 0.10f, 0.12f);
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        centerX - size * 0.045f, bottomY + size * 0.48f,
//        centerX + size * 0.045f, bottomY + size * 0.54f,
//        0.12f, 0.62f, 0.30f);
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        centerX - size * 0.045f, bottomY + size * 0.32f,
//        centerX + size * 0.045f, bottomY + size * 0.38f,
//        0.88f, 0.10f, 0.12f);
//}
//
//void drawChristmasHomeBase(
//    GLuint shaderProgram, GLuint VAO, GLuint VBO, GLint colorLocation)
//{
//    // A low hedge with snowy tops fills the space above the cottage.
//    const float bushCenters[] = { -0.86f, -0.70f, -0.54f };
//    for (float centerX : bushCenters) {
//        drawSnowyBush(shaderProgram, VAO, VBO, colorLocation,
//            centerX, 0.68f, 0.095f);
//    }
//
//    // Chimney and snowy roof sit behind the front wall.
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        -0.64f, 0.20f, -0.58f, 0.51f,
//        0.64f, 0.22f, 0.14f);
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        -0.65f, 0.49f, -0.57f, 0.52f,
//        0.94f, 0.98f, 1.0f);
//    drawTriangle(shaderProgram, VAO, VBO, colorLocation,
//        -0.99f, 0.06f, -0.51f, 0.06f, -0.75f, 0.54f,
//        0.92f, 0.96f, 1.0f);
//    drawTriangle(shaderProgram, VAO, VBO, colorLocation,
//        -0.95f, 0.09f, -0.55f, 0.09f, -0.75f, 0.48f,
//        0.62f, 0.17f, 0.13f);
//
//    // Warm red walls, snowy foundation, and a wooden front door.
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        -0.93f, -0.42f, -0.57f, 0.10f,
//        0.76f, 0.31f, 0.20f);
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        -0.96f, -0.44f, -0.54f, -0.39f,
//        0.92f, 0.97f, 1.0f);
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        -0.79f, -0.39f, -0.70f, -0.14f,
//        0.34f, 0.16f, 0.11f);
//    drawCircle(shaderProgram, VAO, VBO, colorLocation,
//        -0.77f, -0.28,0.01,
//        1.0f, 0.78f, 0.20f);
//
//    // Two bright windows with simple crossbars.
//        drawRect(shaderProgram, VAO, VBO, colorLocation,
//            -0.90f, -0.07f, -0.82f, 0.04f,
//            1.0f, 0.78f, 0.30f);
//        drawRect(shaderProgram, VAO, VBO, colorLocation,
//            -0.865f, -0.07f, -0.855f, 0.04f,
//            0.92f, 0.94f, 0.86f);
//        drawRect(shaderProgram, VAO, VBO, colorLocation,
//            -0.90f, -0.02f, -0.82f, -0.01f,
//            0.92f, 0.94f, 0.86f);
//        drawRect(shaderProgram, VAO, VBO, colorLocation,
//            -0.68f, -0.07f, -0.6f, 0.04f,
//            1.0f, 0.78f, 0.30f);
//        drawRect(shaderProgram, VAO, VBO, colorLocation,
//            -0.68f + 0.035f, -0.07f, -0.635f, 0.04f,
//            0.92f, 0.94f, 0.86f);
//        drawRect(shaderProgram, VAO, VBO, colorLocation,
//            -0.68f, -0.02f, -0.6f, -0.01f,
//            0.92f, 0.94f, 0.86f);
//    
//
//   /* // A small wreath above the door, made from overlapping squares.
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        -0.80f, 0.12f, -0.69f, 0.20f,
//        0.05f, 0.42f, 0.19f);
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        -0.77f, 0.15f, -0.72f, 0.18f,
//        0.88f, 0.10f, 0.12f);*/
//
//    //draw circles of green
//    drawCircle(shaderProgram, VAO, VBO, colorLocation,
//       -0.745f, 0.23f, 0.015f,
//		0.05f, 0.42f, 0.19f);
//    drawCircle(shaderProgram, VAO, VBO, colorLocation,
//        -0.705f, 0.19f, 0.015f,
//        0.05f, 0.42f, 0.19f);
//    drawCircle(shaderProgram, VAO, VBO, colorLocation,
//        -0.785f, 0.19f, 0.015f,
//        0.05f, 0.42f, 0.19f);
//    drawCircle(shaderProgram, VAO, VBO, colorLocation,
//        -0.745f, 0.15f, 0.015f,
//        0.05f, 0.42f, 0.19f);
//
//    drawCircle(shaderProgram, VAO, VBO, colorLocation,
//        -0.725f, 0.22464f, 0.015f,
//        0.05f, 0.42f, 0.19f);
//    drawCircle(shaderProgram, VAO, VBO, colorLocation,
//        -0.71036, 0.21f, 0.015f,
//        0.05f, 0.42f, 0.19f);
//    drawCircle(shaderProgram, VAO, VBO, colorLocation,
//        -0.765f,0.22464f, 0.015f,
//        0.05f, 0.42f, 0.19f);
//    drawCircle(shaderProgram, VAO, VBO, colorLocation,
//        -0.77964f,0.21f, 0.015f,
//        0.05f, 0.42f, 0.19f);
//    drawCircle(shaderProgram, VAO, VBO, colorLocation,
//        -0.725f,0.15536f, 0.015f,
//        0.05f, 0.42f, 0.19f);
//    drawCircle(shaderProgram, VAO, VBO, colorLocation,
//        -0.71036f,0.17f, 0.015f,
//        0.05f, 0.42f, 0.19f);
//    drawCircle(shaderProgram, VAO, VBO, colorLocation,
//        -0.765f, 0.15536f, 0.015f,
//        0.05f, 0.42f, 0.19f);
//    drawCircle(shaderProgram, VAO, VBO, colorLocation,
//        -0.77964f, 0.17f, 0.015f,
//        0.05f, 0.42f, 0.19f);
//    drawCircle(shaderProgram, VAO, VBO, colorLocation,
//        -0.765f, 0.15536f, 0.015f,
//        0.05f, 0.42f, 0.19f);
//
//    //drawing a bow
//    drawCircle(shaderProgram, VAO, VBO, colorLocation,
//        -0.745f, 0.15f, 0.013f,
//        0.85f, 0.08f, 0.12f);
//    drawTriangle(shaderProgram, VAO, VBO, colorLocation,
//        -0.7515f, 0.15f,
//        -0.710f, 0.17f,
//        -0.710f, 0.13f,
//        0.85f, 0.08f, 0.12f);
//    drawTriangle(shaderProgram, VAO, VBO, colorLocation,
//        -0.7385f, 0.15f,
//        -0.780f, 0.17f,
//        -0.780f, 0.13f,
//        0.85f, 0.08f, 0.12f);
//
//
//
//
//    // The tree and gingerbread visitor sit in the home yard.
//    drawChristmasTree(shaderProgram, VAO, VBO, colorLocation,
//        -0.90f, -0.91f, 0.20f);
//    drawGingerbreadMan(shaderProgram, VAO, VBO, colorLocation,
//        -0.78f, -0.91f, 0.13f);
//
//    // Presents sit on the snowy porch, on either side of the door.
//    drawChristmasPresent(shaderProgram, VAO, VBO, colorLocation,
//        -0.85f, -0.39f, 0.085f, 0.78f, 0.12f, 0.15f);
//    drawChristmasPresent(shaderProgram, VAO, VBO, colorLocation,
//        -0.62f, -0.39f, 0.085f, 0.10f, 0.48f, 0.26f);
//
//    // Small round bulbs decorate the bushes without a connecting wire.
//    const float bulbColors[][3] = {
//        { 0.95f, 0.12f, 0.14f }, { 1.0f, 0.76f, 0.12f },
//        { 0.14f, 0.70f, 0.96f }, { 0.18f, 0.88f, 0.34f }
//    };
//    for (int i = 0; i < 7; ++i) {
//        const float bulbX = -0.92f + i * 0.072f;
//        const int color = i % 4;
//        drawCircle(shaderProgram, VAO, VBO, colorLocation,
//            bulbX, 0.665f, 0.010f,
//            bulbColors[color][0], bulbColors[color][1], bulbColors[color][2]);
//    }
//}
//
//void renderChristmasMenu(
//    GLuint shaderProgram, GLuint VAO, GLuint VBO, GLint colorLocation,
//    GameState state, MenuPage page, bool hasActiveGame,
//    double mouseX, double mouseY)
//{
//    // Snowy ground and a quiet winter sky.
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        -1.0f, -1.0f, 1.0f, -0.76f, 0.72f, 0.86f, 0.94f);
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        -1.0f, -0.76f, 1.0f, -0.72f, 0.92f, 0.97f, 1.0f);
//
//    // Layered evergreen silhouettes frame the menu.
//    drawChristmasTree(shaderProgram, VAO, VBO, colorLocation, -0.78f, -0.72f, 0.56f);
//    drawChristmasTree(shaderProgram, VAO, VBO, colorLocation, -0.56f, -0.72f, 0.42f);
//    drawChristmasTree(shaderProgram, VAO, VBO, colorLocation, 0.78f, -0.72f, 0.58f);
//    drawChristmasTree(shaderProgram, VAO, VBO, colorLocation, 0.57f, -0.72f, 0.40f);
//
//    const float snowflakes[][2] = {
//        { -0.88f, 0.70f }, { -0.63f, 0.54f }, { -0.42f, 0.78f },
//        { 0.40f, 0.73f }, { 0.67f, 0.58f }, { 0.91f, 0.79f },
//        { -0.32f, -0.52f }, { 0.31f, -0.60f }
//    };
//    for (const auto& flake : snowflakes) {
//        drawRect(shaderProgram, VAO, VBO, colorLocation,
//            flake[0] - 0.008f, flake[1] - 0.008f,
//            flake[0] + 0.008f, flake[1] + 0.008f,
//            0.85f, 0.95f, 1.0f);
//    }
//
//    // Dark spruce panel keeps the title and buttons readable over the snow.
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        -0.31f, -0.50f, 0.31f, 0.78f,
//        0.035f, 0.12f, 0.13f, 0.96f);
//    drawRect(shaderProgram, VAO, VBO, colorLocation,
//        -0.31f, 0.74f, 0.31f, 0.78f,
//        0.78f, 0.12f, 0.17f);
//
//    std::string heading = "WINTER DEFENSE";
//    if (page == MenuPage::OPTIONS)
//        heading = "CONTROLS";
//    else if (page == MenuPage::CREDITS)
//        heading = "CREDITS";
//    else if (state == GameState::PAUSED)
//        heading = "PAUSED";
//    else if (state == GameState::LOST)
//        heading = "VILLAGE LOST";
//    else if (state == GameState::WIN)
//        heading = "VICTORY!";
//
//    textRenderer.renderText(heading,
//        WIDTH * 0.5f - static_cast<float>(heading.size()) * 8.0f,
//        474.0f, 0.62f, glm::vec3(0.92f, 0.97f, 1.0f));
//
//    if (page == MenuPage::OPTIONS) {
//        textRenderer.renderText("Click cards and lanes to deploy",
//            266.0f, 365.0f, 0.28f, glm::vec3(0.78f, 0.88f, 0.90f));
//        textRenderer.renderText("W / UP: jump     S / DOWN: duck",
//            270.0f, 334.0f, 0.26f, glm::vec3(0.78f, 0.88f, 0.90f));
//        textRenderer.renderText("ESC: pause or return to menu",
//            274.0f, 304.0f, 0.26f, glm::vec3(0.78f, 0.88f, 0.90f));
//    }
//    else if (page == MenuPage::CREDITS) {
//        textRenderer.renderText("Computer Graphics Project",
//            276.0f, 365.0f, 0.29f, glm::vec3(0.78f, 0.88f, 0.90f));
//        textRenderer.renderText("Winter Village Defense",
//            292.0f, 333.0f, 0.29f, glm::vec3(0.78f, 0.88f, 0.90f));
//    }
//    else if (state == GameState::MAIN_MENU) {
//        textRenderer.renderText("Protect the winter village",
//            286.0f, 438.0f, 0.28f, glm::vec3(0.68f, 0.83f, 0.88f));
//    }
//
//    const std::vector<MenuButton> buttons =
//        getMenuButtons(state, page, hasActiveGame);
//    for (const MenuButton& button : buttons) {
//        const bool hovered = mouseX >= -0.23 && mouseX <= 0.23 &&
//            mouseY >= button.centerY - 0.065f &&
//            mouseY <= button.centerY + 0.065f;
//        const float r = !button.enabled ? 0.20f : (hovered ? 0.78f : 0.08f);
//        const float g = !button.enabled ? 0.24f : (hovered ? 0.52f : 0.36f);
//        const float b = !button.enabled ? 0.25f : (hovered ? 0.12f : 0.24f);
//        drawRect(shaderProgram, VAO, VBO, colorLocation,
//            -0.24f, button.centerY - 0.065f,
//            0.24f, button.centerY + 0.065f,
//            0.83f, 0.68f, 0.30f);
//        drawRect(shaderProgram, VAO, VBO, colorLocation,
//            -0.225f, button.centerY - 0.050f,
//            0.225f, button.centerY + 0.050f,
//            r, g, b);
//        const std::string label = button.label;
//        const glm::vec3 labelColor = button.enabled
//            ? glm::vec3(0.96f, 0.98f, 0.96f)
//            : glm::vec3(0.58f, 0.65f, 0.65f);
//        textRenderer.renderText(label,
//            WIDTH * 0.5f - static_cast<float>(label.size()) * 5.0f,
//            (button.centerY + 1.0f) * HEIGHT * 0.5f - 9.0f,
//            0.34f, labelColor);
//    }
//}
//
//MenuCommand getMenuCommandAt(
//    GameState state, MenuPage page, bool hasActiveGame,
//    double mouseX, double mouseY)
//{
//    if (mouseX < -0.23 || mouseX > 0.23)
//        return MenuCommand::NONE;
//
//    for (const MenuButton& button : getMenuButtons(state, page, hasActiveGame)) {
//        if (button.enabled && mouseY >= button.centerY - 0.065f &&
//            mouseY <= button.centerY + 0.065f)
//            return button.command;
//    }
//    return MenuCommand::NONE;
//}
//
//int main()
//{
//    // 1. Initialize GLFW.
//    if (!glfwInit())
//    {
//        std::cerr << "Failed to initialize GLFW.\n";
//        return -1;
//    }
//
//    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
//    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
//    glfwWindowHint(
//        GLFW_OPENGL_PROFILE,
//        GLFW_OPENGL_CORE_PROFILE);
//    //glfwWindowHint(GLFW_MAXIMIZED, GLFW_TRUE);
//
//    GLFWwindow* window = glfwCreateWindow(
//        WIDTH,
//        HEIGHT,
//        "Game World - Member 4 Progression & Economy",
//        nullptr,
//        nullptr);
//
//    if (!window)
//    {
//        std::cerr << "Failed to create GLFW window.\n";
//        glfwTerminate();
//        return -1;
//    }
//
//    glfwMakeContextCurrent(window);
//    glfwSwapInterval(1);
//
//    // 2. Initialize GLAD.
//    if (!gladLoadGLLoader(
//        reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
//    {
//        std::cerr << "Failed to initialize GLAD.\n";
//
//        glfwDestroyWindow(window);
//        glfwTerminate();
//        return -1;
//    }
//
//    //glViewport(0, 0, WIDTH, HEIGHT);
//    int fbW, fbH;
//    glfwGetFramebufferSize(window, &fbW, &fbH);
//    applyViewport(fbW, fbH);
//    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
//    glfwSetMouseButtonCallback(window, mouseButtonCallback);
//
//    // 3. Initialize the world shader.
//    GLuint worldShaderProgram = createWorldShaderProgram();
//
//    if (worldShaderProgram == 0)
//    {
//        glfwDestroyWindow(window);
//        glfwTerminate();
//        return -1;
//    }
//
//    GLint colorLocation =
//        glGetUniformLocation(worldShaderProgram, "uColor");
//
//    // 4. Create the world VAO and VBO.
//    GLuint worldVAO;
//    GLuint worldVBO;
//
//    glGenVertexArrays(1, &worldVAO);
//    glGenBuffers(1, &worldVBO);
//
//    glBindVertexArray(worldVAO);
//    glBindBuffer(GL_ARRAY_BUFFER, worldVBO);
//
//    glBufferData(
//        GL_ARRAY_BUFFER,
//        36 * sizeof(float),
//        nullptr,
//        GL_DYNAMIC_DRAW);
//
//    glVertexAttribPointer(
//        0, 2, GL_FLOAT, GL_FALSE,
//        2 * sizeof(float), (void*)0);
//
//    glEnableVertexAttribArray(0);
//
//    glBindBuffer(GL_ARRAY_BUFFER, 0);
//    glBindVertexArray(0);
//
//    // 5. Initialize player rendering.
//    if (!initializePlayerGraphics())
//    {
//        std::cerr << "Failed to initialize player graphics.\n";
//
//        glDeleteBuffers(1, &worldVBO);
//        glDeleteVertexArrays(1, &worldVAO);
//        glDeleteProgram(worldShaderProgram);
//
//        glfwDestroyWindow(window);
//        glfwTerminate();
//        return -1;
//    }
//
//    // MEMBER 3: Initialize separate enemy renderer without modifying
//    // Member 1 world shader or Member 2 player shader.
//    if (!EnemyGraphics::initialize()) {
//        std::cerr << "Failed to initialize enemy graphics.\n";
//        cleanupPlayerGraphics();
//        glDeleteBuffers(1, &worldVBO);
//        glDeleteVertexArrays(1, &worldVAO);
//        glDeleteProgram(worldShaderProgram);
//        glfwDestroyWindow(window);
//        glfwTerminate();
//        return -1;
//    }
//
//    if (!textRenderer.initialize(WIDTH, HEIGHT)) {
//        std::cerr << "Failed to initialize text rendering.\n";
//        EnemyGraphics::cleanup();
//        cleanupPlayerGraphics();
//        glDeleteBuffers(1, &worldVBO);
//        glDeleteVertexArrays(1, &worldVAO);
//        glDeleteProgram(worldShaderProgram);
//        glfwDestroyWindow(window);
//        glfwTerminate();
//        return -1;
//    }
//
//    std::srand(static_cast<unsigned>(std::time(nullptr)));
//    std::vector<Enemy> enemies;
//    std::vector<EnemyProjectile> enemyProjectiles;
//    std::vector<EnemyDeathEvent> enemyDeaths;
//    int nextEnemyId = 1;
//    WaveManager waveManager;
//
//    // Keyboard controls are handled by player.cpp.
//    glfwSetKeyCallback(window, gameKeyCallback);
//
//    // World colors.
//    const float backgroundR = 0.08f;
//    const float backgroundG = 0.10f;
//    const float backgroundB = 0.14f;
//
//    const float laneR = 0.58f;
//    const float laneG = 0.73f;
//    const float laneB = 0.84f;
//
//    const float hoverR = 0.68f;
//    const float hoverG = 0.81f;
//    const float hoverB = 0.91f;
//
//    const float selectedR = 0.63f;
//    const float selectedG = 0.82f;
//    const float selectedB = 0.78f;
//
//    //int hoveredLane = -1;
//    int hoveredCard = -1;
//    //bool leftMouseWasDown = false;
//    bool restartKeyWasDown = false;
//    bool escapeWasDown = false;
//    bool hasActiveGame = false;
//    MenuPage menuPage = MenuPage::MAIN;
//
//    auto resetGame = [&]() {
//        gameProgression.resetForNewGame();
//        resetPlayers();
//        cancelDefensePlacement();
//        collectibles.clear();
//        enemies.clear();
//        enemyProjectiles.clear();
//        enemyDeaths.clear();
//        waveManager.reset();
//        nextEnemyId = 1;
//        clearLaneSelection();
//        hasActiveGame = true;
//        };
//
//    double previousTime = glfwGetTime();
//
//    /*std::cout << "Controls:\n"
//        << "  Mouse click on Card: select troop type\n"
//        << "  Mouse click on Lane: place selected troop or toggle lane\n"
//        << "  1, 2, 3: choose a keyboard lane\n"
//        << "  SPACE: spawn a Melee player\n"
//        << "  W / UP: jump\n"
//        << "  S / DOWN: duck\n"
//        << "  R: restart after win or loss\n"
//        << "  ESC: exit\n";*/
//    std::cout << "Controls:\n"
//        << "  Click a lane: select / deselect it (several allowed)\n"
//        << "  Click an unlocked card: place that troop in every selected lane\n"
//        << "  W / UP: jump (selected lanes)\n"
//        << "  S / DOWN: duck (selected lanes)\n"
//        << "  R: restart after win or loss\n"
//        << "  ESC: exit\n";
//
//    // 6. Main game loop.
//    while (!glfwWindowShouldClose(window))
//    {
//        double currentTime = glfwGetTime();
//
//        float dt = static_cast<float>(currentTime - previousTime);
//        previousTime = currentTime;
//
//        glfwPollEvents();
//
//        const bool escapeDown = glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS;
//        if (escapeDown && !escapeWasDown) {
//            if (gameProgression.currentState == GameState::PLAYING) {
//                gameProgression.currentState = GameState::PAUSED;
//                menuPage = MenuPage::MAIN;
//            }
//            else if (menuPage != MenuPage::MAIN) {
//                menuPage = MenuPage::MAIN;
//            }
//            else if (gameProgression.currentState == GameState::PAUSED) {
//                gameProgression.currentState = GameState::MAIN_MENU;
//            }
//            else if (gameProgression.currentState == GameState::LOST ||
//                gameProgression.currentState == GameState::WIN) {
//                gameProgression.currentState = GameState::MAIN_MENU;
//                hasActiveGame = false;
//            }
//            else {
//                glfwSetWindowShouldClose(window, true);
//            }
//        }
//        escapeWasDown = escapeDown;
//
//        bool restartKeyDown = glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS;
//        if (restartKeyDown && !restartKeyWasDown &&
//            (gameProgression.currentState == GameState::PAUSED ||
//                gameProgression.currentState == GameState::LOST ||
//                gameProgression.currentState == GameState::WIN))
//        {
//            resetGame();
//            menuPage = MenuPage::MAIN;
//        }
//        restartKeyWasDown = restartKeyDown;
//
//        // Get mouse position in normalized device coordinates.
//        double mouseX;
//        double mouseY;
//
//        getMouseNDC(window, mouseX, mouseY);
//
//        // 1. Check UI Card Hover (Section 4.2: ignore locked cards)
//        hoveredCard = -1;
//        for (int i = 0; i < 3; i++) {
//            if (gameProgression.isCardUnlocked(gameProgression.cards[i].type)) {
//                if (mouseX >= gameProgression.cards[i].xLeft && mouseX <= gameProgression.cards[i].xRight &&
//                    mouseY >= gameProgression.cards[i].yBottom && mouseY <= gameProgression.cards[i].yTop) {
//                    hoveredCard = i;
//                    break;
//                }
//            }
//        }
//
//        // Find the lane under the cursor unless the pointer is over a card.
//        if (hoveredCard == -1)
//            updateHoveredLane(mouseX, mouseY);
//        else
//            hoveredLane = -1;
//
//        // The input callback records each click; the game loop handles it here.
//        const bool clicked = consumeLeftClick();
//        if (clicked) {
//            if (gameProgression.currentState != GameState::PLAYING) {
//                const MenuCommand command = getMenuCommandAt(
//                    gameProgression.currentState, menuPage, hasActiveGame,
//                    mouseX, mouseY);
//
//                switch (command) {
//                case MenuCommand::PLAY:
//                case MenuCommand::NEW_GAME:
//                    resetGame();
//                    menuPage = MenuPage::MAIN;
//                    break;
//                case MenuCommand::CONTINUE:
//                    if (hasActiveGame)
//                        gameProgression.currentState = GameState::PLAYING;
//                    break;
//                case MenuCommand::OPTIONS:
//                    menuPage = MenuPage::OPTIONS;
//                    break;
//                case MenuCommand::CREDITS:
//                    menuPage = MenuPage::CREDITS;
//                    break;
//                case MenuCommand::MAIN_MENU:
//                    if (gameProgression.currentState == GameState::LOST ||
//                        gameProgression.currentState == GameState::WIN)
//                        hasActiveGame = false;
//                    gameProgression.currentState = GameState::MAIN_MENU;
//                    menuPage = MenuPage::MAIN;
//                    break;
//                case MenuCommand::BACK:
//                    menuPage = MenuPage::MAIN;
//                    break;
//                case MenuCommand::EXIT:
//                    glfwSetWindowShouldClose(window, true);
//                    break;
//                case MenuCommand::NONE:
//                    break;
//                }
//            }
//            else if (isDefensePlacementPending())
//            {
//                // The next click places Defense, rather than selecting another lane.
//                finishDefensePlacement(static_cast<float>(mouseX),
//                    static_cast<float>(mouseY));
//            }
//            else if (hoveredCard != -1)
//            {
//                placePlayersInSelectedLanes(gameProgression,
//                    gameProgression.cards[hoveredCard].type);
//            }
//            else if (hoveredLane != -1)
//            {
//                toggleLane(hoveredLane);
//            }
//        }
//
//        if (gameProgression.currentState == GameState::PLAYING)
//        {
//            // Player movement and combat (Melee, Ranged, Defense).
//            // Keep the player integration from the second file.
//            const float enemyDt = std::clamp(dt, 0.0f, 0.05f);
//            // Move players with triangle collision checks against ALL enemies.
//            update(enemyDt, enemies);
//            // Move enemies with the SAME triangle collision checks against ALL players.
//            updateEnemies(enemies, enemyProjectiles, enemyDt);
//            prepareEnemyEncounters(enemies);
//            // Attacks happen after movement, so newly touching characters fight immediately.
//            updatePlayerMeleeAttacks(enemies, enemyDt);
//            updatePlayerRangedAttacks(enemies, enemyDt);
//
//            gameProgression.addCoins(collectCollidingCollectibles(players));
//            removeCollectedCollectibles();
//
//            // MEMBER 3: GLM movement, projectiles, and automatic player combat.
//            stopRangedEnemyCollision(enemies);
//
//            for (const Enemy& enemy : enemies)
//            {
//                if (enemyReachedHomeBase(enemy))
//                {
//                    gameProgression.finishGame(GameState::LOST);
//                    std::cout << "The home base was breached. You lose.\n";
//                    break;
//                }
//            }
//
//            if (gameProgression.currentState == GameState::PLAYING)
//            {
//                updateEnemyProjectiles(enemyProjectiles, enemyDt);
//                resolveEnemyPlayerCombat(enemies, enemyProjectiles, enemyDt);
//                enemyDeaths.clear();
//                removeDeadEnemies(enemies, enemyDeaths);
//                waveManager.recordDefeatedEnemies(enemyDeaths.size());
//
//                for (const EnemyDeathEvent& death : enemyDeaths)
//                    spawnCollectible(death.position, death.lane, CollectibleValue);
//
//                waveManager.update(enemyDt, enemies, nextEnemyId);
//                if (waveManager.allWavesComplete)
//                {
//                    gameProgression.finishGame(GameState::WIN);
//                    std::cout << "All three waves defeated. You win!\n";
//                }
//            }
//        }
//        enforceLaneLocks(enemies);
//
//        // Clear the screen.
//        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
//        glClear(GL_COLOR_BUFFER_BIT);
//
//        // Draw the background.
//        drawRect(
//            worldShaderProgram, worldVAO, worldVBO, colorLocation,
//            -1.0f, -1.0f, 1.0f, 1.0f,
//            backgroundR, backgroundG, backgroundB);
//
//        if (gameProgression.currentState != GameState::PLAYING) {
//            renderChristmasMenu(
//                worldShaderProgram, worldVAO, worldVBO, colorLocation,
//                gameProgression.currentState, menuPage, hasActiveGame,
//                mouseX, mouseY);
//            glfwSwapBuffers(window);
//            continue;
//        }
//
//        // Draw lanes and show hover/selection states.
//        for (int i = 0; i < LANES; ++i)
//        {
//            float r = laneR;
//            float g = laneG;
//            float b = laneB;
//
//            if (i == hoveredLane)
//            {
//                r = hoverR;
//                g = hoverG;
//                b = hoverB;
//            }
//
//            // Selected color takes priority over hover color.
//            if (lanes[i].isSelected)
//            {
//                r = selectedR;
//                g = selectedG;
//                b = selectedB;
//            }
//
//            drawRect(
//                worldShaderProgram, worldVAO, worldVBO, colorLocation,
//                lanes[i].xStart,
//                lanes[i].yBottom,
//                lanes[i].xEnd,
//                lanes[i].yTop,
//                r, g, b);
//
//            // Small marker on the left side of selected lanes.
//            if (lanes[i].isSelected)
//            {
//                drawRect(
//                    worldShaderProgram, worldVAO, worldVBO, colorLocation,
//                    lanes[i].xStart,
//                    lanes[i].yBottom,
//                    lanes[i].xStart + 0.025f,
//                    lanes[i].yTop,
//                    0.95f, 0.65f, 0.20f);
//            }
//        }
//
//        // Leave a stone-tiled strip beside the lanes for the future home base.
//        drawStonePath(worldShaderProgram, worldVAO, worldVBO, colorLocation,
//            -0.98f, HOME_BASE_EDGE_X - 0.04f,
//            lanes[LANES - 1].yBottom, lanes[0].yTop);
//
//        drawChristmasHomeBase(worldShaderProgram, worldVAO, worldVBO,
//            colorLocation);
//
//        // Snow caps the outside edges and forms a raised divider between lanes.
//        drawSnowbank(worldShaderProgram, worldVAO, worldVBO, colorLocation,
//            HOME_BASE_EDGE_X, ENEMY_ENTRY_X, lanes[0].yTop, true);
//        for (int i = 1; i < LANES; ++i) {
//            drawSnowbank(worldShaderProgram, worldVAO, worldVBO, colorLocation,
//                HOME_BASE_EDGE_X, ENEMY_ENTRY_X, lanes[i].yTop, true);
//        }
//        drawSnowbank(worldShaderProgram, worldVAO, worldVBO, colorLocation,
//            HOME_BASE_EDGE_X, ENEMY_ENTRY_X, lanes[LANES - 1].yBottom, false);
//
//        // A small timber fence sits above the snowy playfield.
//        drawTopFence(worldShaderProgram, worldVAO, worldVBO, colorLocation,
//            HOME_BASE_EDGE_X, ENEMY_ENTRY_X);
//
//        // Draw the player's home-base boundary.
//        drawRect(
//            worldShaderProgram, worldVAO, worldVBO, colorLocation,
//            HOME_BASE_EDGE_X - 0.04f, lanes[LANES - 1].yBottom,
//            HOME_BASE_EDGE_X, lanes[0].yTop + 0.10f,
//            //-0.90f, -0.85f, -0.86f, 0.85f,
//            0.20f, 0.65f, 0.95f);
//
//        // Draw the opposite boundary.
//        drawRect(
//            worldShaderProgram, worldVAO, worldVBO, colorLocation,
//            ENEMY_ENTRY_X, lanes[LANES - 1].yBottom,
//            ENEMY_ENTRY_X + 0.04f, lanes[0].yTop + 0.10f,
//            //0.84f, -0.85f, 0.88f, 0.85f,
//            0.90f, 0.35f, 0.25f);
//
//        // Draw players on top of the world.
//        for (const Collectible& collectible : collectibles)
//        {
//            const float x = collectible.position.x;
//            const float y = collectible.position.y + 0.055f;
//            drawRect(
//                worldShaderProgram, worldVAO, worldVBO, colorLocation,
//                x - 0.025f, y - 0.025f, x + 0.025f, y + 0.025f,
//                1.0f, 0.72f, 0.08f);
//            drawRect(
//                worldShaderProgram, worldVAO, worldVBO, colorLocation,
//                x - 0.008f, y - 0.020f, x + 0.008f, y + 0.020f,
//                1.0f, 0.90f, 0.38f);
//        }
//
//        render();
//
//        // Defense preview follows the mouse inside its purchased lane.
//        if (isDefensePlacementPending())
//        {
//            int lane = pendingDefenseLane();
//            if (lane >= 0 && lane < LANES &&
//                mouseX >= lanes[lane].xStart && mouseX <= lanes[lane].xEnd &&
//                mouseY >= lanes[lane].yBottom && mouseY < lanes[lane].yTop)
//            {
//                renderDefensePreview(lane, static_cast<float>(mouseX));
//            }
//        }
//
//        // MEMBER 3: Draw enemies and projectiles using their own GLM shader.
//        for (const Enemy& enemy : enemies)
//            EnemyGraphics::drawEnemy(enemy);
//        for (const EnemyProjectile& projectile : enemyProjectiles)
//            EnemyGraphics::drawProjectile(projectile);
//
//        // Member 4: Render Player Cards UI & Coin Balance Display
//        renderMember4UI(worldShaderProgram, worldVAO, worldVBO,
//            colorLocation, hoveredCard, waveManager.currentWave);
//
//        glfwSwapBuffers(window);
//    }
//
//    // 7. Clean up graphics resources while the context still exists.
//    textRenderer.cleanup();
//    EnemyGraphics::cleanup();
//    cleanupPlayerGraphics();
//
//    glDeleteBuffers(1, &worldVBO);
//    glDeleteVertexArrays(1, &worldVAO);
//    glDeleteProgram(worldShaderProgram);
//
//    glfwDestroyWindow(window);
//    glfwTerminate();
//
//    return 0;
//}
//
//
//
////#include "player.h"
////#include "lane.h"
////#include "melee.h"
////#include "Ranged.h"
////#include "Defense.h"
////#include <glad/glad.h>
////#include <glm/glm.hpp>
////#include <glm/gtc/matrix_transform.hpp>
////#include <glm/gtc/type_ptr.hpp>
////#include <iostream>
////#include <vector>
////
////std::vector<Player> players;
////int selectedLane = 0;
////static int nextPlayerId = 1;
////static GLuint playerShaderProgram = 0;
////static GLuint healthVAO = 0;
////static GLuint healthVBO = 0;
////
////static const char* vertexShaderSource = R"(
////#version 430 core
////layout (location = 0) in vec3 aPos;
////layout (location = 1) in vec3 aColor;
////out vec3 vColor;
////uniform mat4 u_Transform;
////void main()
////{
////    gl_Position = u_Transform * vec4(aPos, 1.0);
////    vColor = aColor;
////}
////)";
////
////static const char* fragmentShaderSource = R"(
////#version 430 core
////in vec3 vColor;
////out vec4 FragColor;
////uniform vec4 u_Tint;
////uniform float u_Damage;
////void main()
////{
////    vec3 color = mix(vColor, vec3(1.0, 0.0, 0.0), u_Damage);
////    FragColor = vec4(color, 1.0) * u_Tint;
////}
////)";
////
////static GLuint compilePlayerShader(GLenum type, const char* source)
////{
////    GLuint shader = glCreateShader(type);
////    glShaderSource(shader, 1, &source, nullptr);
////    glCompileShader(shader);
////
////    int success = 0;
////    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
////    if (success == 0)
////    {
////        char message[512];
////        glGetShaderInfoLog(shader, 512, nullptr, message);
////        std::cout << "Shader error: " << message << "\n";
////        glDeleteShader(shader);
////        return 0;
////    }
////    return shader;
////}
////
////static GLuint createPlayerShaderProgram()
////{
////    GLuint vertexShader = compilePlayerShader(GL_VERTEX_SHADER, vertexShaderSource);
////    GLuint fragmentShader = compilePlayerShader(GL_FRAGMENT_SHADER, fragmentShaderSource);
////    if (vertexShader == 0 || fragmentShader == 0)
////    {
////        if (vertexShader != 0) glDeleteShader(vertexShader);
////        if (fragmentShader != 0) glDeleteShader(fragmentShader);
////        return 0;
////    }
////
////    GLuint program = glCreateProgram();
////    glAttachShader(program, vertexShader);
////    glAttachShader(program, fragmentShader);
////    glLinkProgram(program);
////    glDeleteShader(vertexShader);
////    glDeleteShader(fragmentShader);
////
////    int success = 0;
////    glGetProgramiv(program, GL_LINK_STATUS, &success);
////    if (success == 0)
////    {
////        char message[512];
////        glGetProgramInfoLog(program, 512, nullptr, message);
////        std::cout << "Program error: " << message << "\n";
////        glDeleteProgram(program);
////        return 0;
////    }
////    return program;
////}
////
////static void initializeHealthBar()
////{
////    // A rectangle made from two triangles. Each vertex has XYZ and RGB.
////    float vertices[] = {
////        0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
////        1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
////        1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f,
////        0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
////        1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f,
////        0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f
////    };
////
////    glGenVertexArrays(1, &healthVAO);
////    glGenBuffers(1, &healthVBO);
////    glBindVertexArray(healthVAO);
////    glBindBuffer(GL_ARRAY_BUFFER, healthVBO);
////    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
////    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
////    glEnableVertexAttribArray(0);
////    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
////    glEnableVertexAttribArray(1);
////    glBindVertexArray(0);
////}
////
////static void drawHealthNumber(int health, float x, float y)
////{
////    // 7 lines used to draw numbers
////    float lines[] = {
////        0, 1, 0, 1,1,1,   1, 1, 0, 1,1,1, // top
////        1, 1, 0, 1,1,1,   1, 0.5f, 0, 1,1,1, // upper right
////        1, 0.5f, 0, 1,1,1,  1, 0, 0, 1,1,1, // lower right
////        0, 0, 0, 1,1,1,   1, 0, 0, 1,1,1, // bottom
////        0, 0, 0, 1,1,1,   0, 0.5f, 0, 1,1,1, // lower left
////        0, 0.5f, 0, 1,1,1,  0, 1, 0, 1,1,1, // upper left
////        0, 0.5f, 0, 1,1,1,  1, 0.5f, 0, 1,1,1 // middle
////    };
////
////    // Which lines to draw for each number
////    int numbers[8][7] = {
////        {1,1,1,1,1,1,0}, // 0
////        {0,1,1,0,0,0,0}, // 1
////        {1,1,0,1,1,0,1}, // 2
////        {1,1,1,1,0,0,1}, // 3
////        {0,1,1,0,0,1,1}, // 4
////        {1,0,1,1,0,1,1}, // 5
////        {1,0,1,1,1,1,1}, // 6
////        {1,1,1,0,0,0,0}  // 7
////    };
////
////    if (health < 0) health = 0;
////    if (health > 7) health = 7;
////
////    glUseProgram(playerShaderProgram);
////
////    glBindVertexArray(healthVAO);
////    glBindBuffer(GL_ARRAY_BUFFER, healthVBO);
////    glBufferData(GL_ARRAY_BUFFER, sizeof(lines), lines, GL_DYNAMIC_DRAW);
////
////    // Make the number larger
////    glm::mat4 transform(1.0f);
////    transform = glm::translate(transform, glm::vec3(x, y, 0.0f));
////    transform = glm::scale(transform, glm::vec3(0.035f, 0.055f, 1.0f));
////
////    glUniformMatrix4fv(
////        glGetUniformLocation(playerShaderProgram, "u_Transform"),
////        1, GL_FALSE, glm::value_ptr(transform)
////    );
////
////    // Yellow number
////    glUniform4f(
////        glGetUniformLocation(playerShaderProgram, "u_Tint"),
////        1.0f, 1.0f, 0.0f, 1.0f
////    );
////
////    glUniform1f(
////        glGetUniformLocation(playerShaderProgram, "u_Damage"),
////        0.0f
////    );
////
////    // Make lines thicker
////    glLineWidth(3.0f);
////
////    // Draw the number
////    for (int i = 0; i < 7; i++)
////    {
////        if (numbers[health][i] == 1)
////        {
////            glDrawArrays(GL_LINES, i * 2, 2);
////        }
////    }
////
////    glLineWidth(1.0f);
////    glBindVertexArray(0);
////}
////
////static void drawHealthBar(const Player& player)
////{
////    glUseProgram(playerShaderProgram);
////
////    drawHealthNumber(
////        player.health,
////        player.position.x - 0.0175f,
////        player.position.y + 0.18f
////    );
////}
////
////void spawnPlayer(PlayerType type, int lane)
////{
////    if (lane < 0 || lane >= LANES) return;
////    Player player{};
////    player.id = nextPlayerId++;
////    player.type = type;
////    player.lane = lane;
////    player.position = glm::vec2(lanes[lane].xStart + 0.08f, laneY(lane));
////    if (type == PlayerType::Melee)
////    {
////        player.health = 5;
////        player.speed = 0.19f;
////    }
////    else if (type == PlayerType::Ranged)
////    {
////        player.health = 5;
////        player.speed = 0.15f;
////    }
////    else
////    {
////        player.health = 7;
////        player.speed = 0.0f;
////    }
////    player.state = PlayerState::Moving;
////    player.attackTimer = 0.0f;
////    player.animationTime = 0.0f;
////    player.actionTimer = 0.0f;
////    players.push_back(player);
////    std::cout << "Spawned player " << player.id << " in lane " << lane + 1 << "\n";
////}
////
////void spawnMelee(int lane)
////{
////    spawnPlayer(PlayerType::Melee, lane);
////}
////
////void resetPlayers()
////{
////    players.clear();
////    nextPlayerId = 1;
////    selectedLane = 0;
////}
////
////bool initializePlayerGraphics()
////{
////    playerShaderProgram = createPlayerShaderProgram();
////
////    if (playerShaderProgram == 0)
////        return false;
////
////    if (!initializeMeleeGraphics())
////    {
////        glDeleteProgram(playerShaderProgram);
////        playerShaderProgram = 0;
////        return false;
////    }
////
////    if (!initializeRangedGraphics())
////    {
////        cleanupMeleeGraphics();
////        glDeleteProgram(playerShaderProgram);
////        playerShaderProgram = 0;
////        return false;
////    }
////    if (!initializeDefenseGraphics())
////    {
////        return false;
////    }
////    initializeHealthBar();
////
////    return true;
////}
////void update(float dt)
////{
////    if (dt < 0.0f) dt = 0.0f;
////    if (dt > 0.05f) dt = 0.05f;
////    for (Player& player : players)
////    {
////        if (player.health <= 0)
////        {
////            player.state = PlayerState::Dead;
////            continue;
////        }
////        if (player.state == PlayerState::Dead) continue;
////        if (player.lane < 0 || player.lane >= LANES) continue;
////        player.animationTime += dt;
////        if (player.state == PlayerState::Jumping || player.state == PlayerState::Ducking)
////        {
////            player.actionTimer -= dt;
////            if (player.actionTimer <= 0.0f)
////            {
////                player.actionTimer = 0.0f;
////                player.state = PlayerState::Moving;
////            }
////        }
////        if (player.state == PlayerState::Moving || player.state == PlayerState::Jumping || player.state == PlayerState::Ducking)
////        {
////            player.position.x += player.speed * dt;
////            float rightLimit = lanes[player.lane].xEnd - 0.05f;
////            if (player.position.x > rightLimit) player.position.x = rightLimit;
////        }
////    }
////    // Remove players that reached the right border.
////    for (int i = 0; i < (int)players.size(); i++)
////    {
////        if (players[i].position.x >= lanes[players[i].lane].xEnd - 0.05f)
////        {
////            players.erase(players.begin() + i);
////            i--;
////        }
////    }
////}
////
////void render()
////{
////    if (playerShaderProgram == 0)
////        return;
////
////    glUseProgram(playerShaderProgram);
////
////    for (const Player& player : players)
////    {
////        if (player.health <= 0 ||
////            player.state == PlayerState::Dead)
////            continue;
////
////        if (player.type == PlayerType::Melee)
////        {
////            drawMelee(player, playerShaderProgram);
////        }
////
////        if (player.type == PlayerType::Ranged)
////        {
////            drawRanged(player, playerShaderProgram);
////        }
////        if (player.type == PlayerType::Defense)
////        {
////            drawDefense(player, playerShaderProgram);
////        }
////
////        drawHealthBar(player);
////    }
////
////    // Draw the arrows AFTER drawing the players
////    drawRangedArrows(playerShaderProgram);
////
////    glUseProgram(0);
////}void cleanupPlayerGraphics()
////{
////    cleanupMeleeGraphics();
////    cleanupRangedGraphics();
////    cleanupDefenseGraphics();
////
////    if (healthVBO != 0)
////        glDeleteBuffers(1, &healthVBO);
////
////    if (healthVAO != 0)
////        glDeleteVertexArrays(1, &healthVAO);
////
////    if (playerShaderProgram != 0)
////        glDeleteProgram(playerShaderProgram);
////
////
////    healthVBO = 0;
////    healthVAO = 0;
////    playerShaderProgram = 0;
////}
//
//FT_Library ft;
//
//if (FT_Init_FreeType(&ft))
//{
//    std::cout << "ERROR: FreeType failed!" << std::endl;
//}
//else
//{
//    std::cout << "FreeType works!" << std::endl;
//    FT_Done_FreeType(ft);
//}
//}
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <string>
#include <vector>
#include "lane.h"
#include "player.h"
#include <ft2build.h>
#include FT_FREETYPE_H
// Collision-aware player movement overload implemented in player.cpp.
struct Enemy;
void update(float dt, const std::vector<Enemy>& enemies);
#include "Collectible.h"
#include "WaveManager.h"
#include "TextRenderer.h"
#include "ProgressionManager.h" 
#include "input.h"
#include "placement.h"
#include "Enemy.h"
#include "EnemyRender.h"
#include "melee.h"
#include "ranged.h"
#include "defense.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <ctime>

ProgressionManager gameProgression;
extern TextRenderer textRenderer;

void gameKeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if (gameProgression.currentState == GameState::PLAYING)
        keyCallback(window, key, scancode, action, mods);
}

const char* worldVertexShaderSource = R"(
    #version 430 core

    layout (location = 0) in vec2 aPos;

    void main()
    {
        gl_Position = vec4(aPos, 0.0, 1.0);
    }
)";

const char* worldFragmentShaderSource = R"(
    #version 430 core

    uniform vec4 uColor;

    out vec4 FragColor;

    void main()
    {
        FragColor = uColor;
    }
)";

GLuint compileWorldShader(GLenum type, const char* source)
{
    GLuint shader = glCreateShader(type);

    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint success = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success)
    {
        char infoLog[1024];
        glGetShaderInfoLog(shader, sizeof(infoLog), nullptr, infoLog);

        std::cerr << "World shader compilation failed:\n"
            << infoLog << '\n';

        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

GLuint createWorldShaderProgram()
{
    GLuint vertexShader =
        compileWorldShader(GL_VERTEX_SHADER, worldVertexShaderSource);

    GLuint fragmentShader =
        compileWorldShader(GL_FRAGMENT_SHADER, worldFragmentShaderSource);

    if (vertexShader == 0 || fragmentShader == 0)
    {
        if (vertexShader != 0)
            glDeleteShader(vertexShader);

        if (fragmentShader != 0)
            glDeleteShader(fragmentShader);

        return 0;
    }

    GLuint program = glCreateProgram();

    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);

    GLint success = GL_FALSE;
    glGetProgramiv(program, GL_LINK_STATUS, &success);

    if (!success)
    {
        char infoLog[1024];
        glGetProgramInfoLog(program, sizeof(infoLog), nullptr, infoLog);

        std::cerr << "World shader linking failed:\n"
            << infoLog << '\n';

        glDeleteProgram(program);
        program = 0;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return program;
}

// Draw a rectangle using two triangles.
void drawRect(
    GLuint shaderProgram,
    GLuint VAO,
    GLuint VBO,
    GLint colorLocation,
    float xLeft,
    float yBottom,
    float xRight,
    float yTop,
    float r,
    float g,
    float b,
    float a = 1.0f)
{
    float vertices[] =
    {
        xLeft,  yBottom,
        xRight, yBottom,
        xRight, yTop,

        xLeft,  yBottom,
        xRight, yTop,
        xLeft,  yTop
    };

    glUseProgram(shaderProgram);

    glUniform4f(colorLocation, r, g, b, a);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferSubData(
        GL_ARRAY_BUFFER,
        0,
        sizeof(vertices),
        vertices);

    glDrawArrays(GL_TRIANGLES, 0, 6);

    glBindVertexArray(0);
}

void renderMember4UI(GLuint shaderProgram, GLuint VAO, GLuint VBO,
    GLint colorLocation, int hoveredCardIndex, int currentWave)
{
    const char* cardLabels[3] = { "MELEE", "RANGED", "DEFENSE" };

    // Draw Cards
    for (int i = 0; i < 3; i++) {
        bool unlocked = gameProgression.isCardUnlocked(gameProgression.cards[i].type);
        float r = 0.20f, g = 0.20f, b = 0.20f; // Locked Card default (grayscale)

        if (unlocked) {
            if (gameProgression.currentSelectedCard == gameProgression.cards[i].type) {
                r = 1.00f; g = 0.84f; b = 0.00f; // Active Selected Card (Gold)
            }
            else if (i == hoveredCardIndex) {
                r = 0.95f; g = 0.95f; b = 0.40f; // Hover Highlight (Yellow)
            }
            else {
                if (i == 0) { r = 0.85f; g = 0.45f; b = 0.15f; } // Melee Orange
                if (i == 1) { r = 0.25f; g = 0.55f; b = 0.85f; } // Ranged Blue
                if (i == 2) { r = 0.35f; g = 0.75f; b = 0.35f; } // Defense Green
            }
        }

        // Draw Card Quad
        drawRect(shaderProgram, VAO, VBO, colorLocation,
            gameProgression.cards[i].xLeft, gameProgression.cards[i].yBottom,
            gameProgression.cards[i].xRight, gameProgression.cards[i].yTop,
            r, g, b);

        const float labelX = (gameProgression.cards[i].xLeft + 1.0f) * WIDTH * 0.5f + 8.0f;
        const float labelY = (gameProgression.cards[i].yBottom + 1.0f) * HEIGHT * 0.5f + 5.0f;
        const glm::vec3 labelColor = unlocked
            ? glm::vec3(1.0f, 1.0f, 1.0f)
            : glm::vec3(0.60f, 0.60f, 0.60f);
        textRenderer.renderText(cardLabels[i], labelX, labelY, 0.29f, labelColor);
    }

    // Draw a compact coin panel with a clear label and prominent balance.
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        0.39f, 0.74f, 0.77f, 0.95f,
        0.08f, 0.11f, 0.16f, 0.94f);
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        0.39f, 0.74f, 0.405f, 0.95f,
        1.00f, 0.72f, 0.16f);

    // Layered square coin mark keeps the icon crisp at the game's resolution.
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        0.435f, 0.82f, 0.495f, 0.90f,
        0.70f, 0.42f, 0.08f);
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        0.442f, 0.83f, 0.488f, 0.89f,
        1.00f, 0.78f, 0.20f);
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        0.458f, 0.845f, 0.472f, 0.875f,
        1.00f, 0.90f, 0.52f);

    textRenderer.renderText(
        "COINS", 0.765f * WIDTH, 558.0f, 0.24f,
        glm::vec3(0.72f, 0.78f, 0.86f));
    textRenderer.renderText(
        std::to_string(gameProgression.currentCoins),
        0.765f * WIDTH, 528.0f, 0.40f,
        glm::vec3(1.00f, 0.84f, 0.36f));
    textRenderer.renderText(
        "WAVE " + std::to_string(currentWave) + "/3",
        350.0f, 558.0f, 0.34f, glm::vec3(0.94f, 0.96f, 1.0f));
}

enum class MenuPage { MAIN, OPTIONS, CREDITS };
enum class MenuCommand { NONE, PLAY, CONTINUE, NEW_GAME, OPTIONS, CREDITS, MAIN_MENU, BACK, EXIT };

struct MenuButton {
    const char* label;
    MenuCommand command;
    float centerY;
    bool enabled;
};

std::vector<MenuButton> getMenuButtons(
    GameState state, MenuPage page, bool hasActiveGame)
{
    if (page != MenuPage::MAIN)
        return { { "BACK", MenuCommand::BACK, -0.38f, true } };

    if (state == GameState::PAUSED)
        return {
            { "CONTINUE", MenuCommand::CONTINUE, 0.32f, true },
            { "NEW GAME", MenuCommand::NEW_GAME, 0.15f, true },
            { "OPTIONS", MenuCommand::OPTIONS, -0.02f, true },
            { "CREDITS", MenuCommand::CREDITS, -0.19f, true },
            { "MAIN MENU", MenuCommand::MAIN_MENU, -0.36f, true }
    };

    if (state == GameState::LOST || state == GameState::WIN)
        return {
            { "PLAY AGAIN", MenuCommand::PLAY, 0.20f, true },
            { "MAIN MENU", MenuCommand::MAIN_MENU, 0.00f, true },
            { "EXIT", MenuCommand::EXIT, -0.20f, true }
    };

    return {
        { "PLAY", MenuCommand::PLAY, 0.38f, true },
        { "CONTINUE", MenuCommand::CONTINUE, 0.21f, hasActiveGame },
        { "OPTIONS", MenuCommand::OPTIONS, 0.04f, true },
        { "CREDITS", MenuCommand::CREDITS, -0.13f, true },
        { "EXIT", MenuCommand::EXIT, -0.30f, true }
    };
}

void drawTriangle(
    GLuint shaderProgram, GLuint VAO, GLuint VBO, GLint colorLocation,
    float x1, float y1, float x2, float y2, float x3, float y3,
    float r, float g, float b)
{
    const float vertices[] = { x1, y1, x2, y2, x3, y3 };
    glUseProgram(shaderProgram);
    glUniform4f(colorLocation, r, g, b, 1.0f);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindVertexArray(0);
}

void drawCircle(
    GLuint shaderProgram, GLuint VAO, GLuint VBO, GLint colorLocation,
    float centerX, float centerY, float radius,
    float r, float g, float b)
{
    const int segments = 16;
    const float pi = 3.14159265f;
    float vertices[(segments + 2) * 2] = {};
    vertices[0] = centerX;
    vertices[1] = centerY;
    for (int i = 0; i <= segments; ++i) {
        const float angle = 2.0f * pi * i / segments;
        vertices[2 + i * 2] = centerX + std::cos(angle) * radius;
        vertices[3 + i * 2] = centerY + std::sin(angle) * radius;
    }

    glUseProgram(shaderProgram);
    glUniform4f(colorLocation, r, g, b, 1.0f);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
    glDrawArrays(GL_TRIANGLE_FAN, 0, segments + 2);
    glBindVertexArray(0);
}

void drawSnowbank(
    GLuint shaderProgram, GLuint VAO, GLuint VBO, GLint colorLocation,
    float left, float right, float y, bool pointsUp)
{
    // A blue shadow under the snow helps separate each lane.
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        left, y - 0.026f, right, y + 0.026f,
        0.68f, 0.82f, 0.94f);
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        left, y - 0.012f, right, y + 0.012f,
        0.94f, 0.98f, 1.0f);

    const float bumpWidth = 0.07f;
    for (float x = left; x < right; x += bumpWidth) {
        const float nextX = std::min(x + bumpWidth, right);
        const float middleX = (x + nextX) * 0.5f;
        const float peakY = y + (pointsUp ? 0.035f : -0.035f);
        drawTriangle(shaderProgram, VAO, VBO, colorLocation,
            x, y - 0.012f, nextX, y - 0.012f, middleX, peakY,
            0.94f, 0.98f, 1.0f);
        drawTriangle(shaderProgram, VAO, VBO, colorLocation,
            x, y + 0.012f, nextX, y + 0.012f, middleX, peakY,
            0.94f, 0.98f, 1.0f);
    }
}

void drawStonePath(
    GLuint shaderProgram, GLuint VAO, GLuint VBO, GLint colorLocation,
    float left, float right, float bottom, float top)
{
    // Dark grout around the stones keeps the path looking like separate tiles.
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        left, bottom, right, top,
        0.18f, 0.20f, 0.25f);

    const float tileWidth = 0.135f;
    const float tileHeight = 0.143f;
    const float gap = 0.006f;
    const float tileColors[][3] = {
        { 0.49f, 0.48f, 0.52f },
        { 0.55f, 0.53f, 0.56f },
        { 0.45f, 0.46f, 0.51f }
    };

    int row = 0;
    for (float y = bottom + gap; y + tileHeight < top; y += tileHeight + gap, ++row) {
        const float stagger = (row % 2 == 0) ? 0.0f : tileWidth * 0.5f;
        for (float x = left - stagger; x < right; x += tileWidth + gap) {
            const float tileLeft = std::max(x, left + gap);
            const float tileRight = std::min(x + tileWidth, right - gap);
            if (tileLeft >= tileRight)
                continue;

            const int color = (row + static_cast<int>((x - left) / tileWidth) + 3) % 3;
            drawRect(shaderProgram, VAO, VBO, colorLocation,
                tileLeft, y, tileRight, y + tileHeight,
                tileColors[color][0], tileColors[color][1], tileColors[color][2]);
        }
    }
}

void drawTopFence(
    GLuint shaderProgram, GLuint VAO, GLuint VBO, GLint colorLocation,
    float left, float right)
{
    const float fenceBottom = 0.555f;
    const float fenceTop = 0.615f;
    const float postWidth = 0.045f;

    // Two wooden rails connect the evenly spaced fence posts.
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        left, 0.565f, right, 0.583f,
        0.34f, 0.17f, 0.09f);
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        left, 0.595f, right, 0.611f,
        0.42f, 0.23f, 0.12f);

    for (float x = left; x <= right; x += 0.19f) {
        const float postLeft = std::min(x, right - postWidth);
        const float postRight = postLeft + postWidth;
        drawRect(shaderProgram, VAO, VBO, colorLocation,
            postLeft, fenceBottom, postRight, fenceTop - 0.008f,
            0.48f, 0.27f, 0.15f);
        drawTriangle(shaderProgram, VAO, VBO, colorLocation,
            postLeft, fenceTop - 0.008f,
            postRight, fenceTop - 0.008f,
            (postLeft + postRight) * 0.5f, fenceTop,
            0.48f, 0.27f, 0.15f);
        drawRect(shaderProgram, VAO, VBO, colorLocation,
            postLeft - 0.004f, fenceTop - 0.004f,
            postRight + 0.004f, fenceTop + 0.003f,
            0.94f, 0.98f, 1.0f);
    }
}

void drawChristmasTree(
    GLuint shaderProgram, GLuint VAO, GLuint VBO, GLint colorLocation,
    float centerX, float baseY, float size)
{
    const float trunkWidth = size * 0.10f;
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        centerX - trunkWidth, baseY, centerX + trunkWidth,
        baseY + size * 0.24f, 0.38f, 0.20f, 0.10f);

    const float layerHeight = size * 0.34f;
    const float widths[] = { size * 0.40f, size * 0.31f, size * 0.22f };
    for (int layer = 0; layer < 3; ++layer) {
        const float bottom = baseY + size * 0.18f + layer * size * 0.23f;
        const float halfWidth = widths[layer];
        drawTriangle(shaderProgram, VAO, VBO, colorLocation,
            centerX, bottom + layerHeight,
            centerX - halfWidth, bottom,
            centerX + halfWidth, bottom,
            0.04f, 0.30f, 0.20f);

        // A small snow cap on each branch gives the tree a winter look.
        drawTriangle(shaderProgram, VAO, VBO, colorLocation,
            centerX, bottom + layerHeight,
            centerX - halfWidth * 0.28f, bottom + layerHeight * 0.72f,
            centerX + halfWidth * 0.28f, bottom + layerHeight * 0.72f,
            0.82f, 0.93f, 1.0f);
    }

    const float ornamentY[] = {
        baseY + size * 0.34f, baseY + size * 0.52f,
        baseY + size * 0.72f
    };
    const float ornamentX[] = { centerX - size * 0.14f, centerX + size * 0.12f,
        centerX - size * 0.07f };
    const float ornamentColors[][3] = {
        { 0.85f, 0.12f, 0.18f }, { 1.0f, 0.76f, 0.18f },
        { 0.85f, 0.12f, 0.18f }
    };
    for (int i = 0; i < 3; ++i) {
        drawRect(shaderProgram, VAO, VBO, colorLocation,
            ornamentX[i] - 0.012f, ornamentY[i] - 0.012f,
            ornamentX[i] + 0.012f, ornamentY[i] + 0.012f,
            ornamentColors[i][0], ornamentColors[i][1], ornamentColors[i][2]);
    }
}

void drawSnowyBush(
    GLuint shaderProgram, GLuint VAO, GLuint VBO, GLint colorLocation,
    float centerX, float centerY, float radius)
{
    drawCircle(shaderProgram, VAO, VBO, colorLocation,
        centerX, centerY, radius, 0.015f, 0.18f, 0.08f);
    drawCircle(shaderProgram, VAO, VBO, colorLocation,
        centerX, centerY, radius * 0.88f, 0.04f, 0.42f, 0.16f);

    // Snow spots sit along the rounded top of each bush.
    for (int i = 0; i < 3; ++i) {
        const float snowX = centerX + (i - 1) * radius * 0.58f;
        drawCircle(shaderProgram, VAO, VBO, colorLocation,
            snowX, centerY + radius * 0.78f, radius * 0.11f,
            0.93f, 0.98f, 1.0f);
    }
}

void drawChristmasPresent(
    GLuint shaderProgram, GLuint VAO, GLuint VBO, GLint colorLocation,
    float centerX, float bottomY, float size, float r, float g, float b)
{
    const float halfWidth = size * 0.5f;
    const float boxTop = bottomY + size * 0.72f;
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        centerX - halfWidth, bottomY, centerX + halfWidth, boxTop,
        r, g, b);
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        centerX - size * 0.09f, bottomY,
        centerX + size * 0.09f, boxTop + size * 0.10f,
        1.0f, 0.82f, 0.28f);
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        centerX - halfWidth, bottomY + size * 0.32f,
        centerX + halfWidth, bottomY + size * 0.43f,
        1.0f, 0.82f, 0.28f);
    drawTriangle(shaderProgram, VAO, VBO, colorLocation,
        centerX, boxTop + size * 0.08f,
        centerX - size * 0.18f, boxTop + size * 0.24f,
        centerX - size * 0.04f, boxTop + size * 0.26f,
        1.0f, 0.82f, 0.28f);
    drawTriangle(shaderProgram, VAO, VBO, colorLocation,
        centerX, boxTop + size * 0.08f,
        centerX + size * 0.18f, boxTop + size * 0.24f,
        centerX + size * 0.04f, boxTop + size * 0.26f,
        1.0f, 0.82f, 0.28f);
}

void drawGingerbreadMan(
    GLuint shaderProgram, GLuint VAO, GLuint VBO, GLint colorLocation,
    float centerX, float bottomY, float size)
{
    const float cookieR = 0.58f;
    const float cookieG = 0.27f;
    const float cookieB = 0.12f;
    const float icingR = 1.0f;
    const float icingG = 0.91f;
    const float icingB = 0.73f;

    // Pixel-like rectangles make a simple gingerbread figure from lab shapes.
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        centerX - size * 0.18f, bottomY + size * 0.23f,
        centerX + size * 0.18f, bottomY + size * 0.62f,
        cookieR, cookieG, cookieB);
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        centerX - size * 0.23f, bottomY + size * 0.60f,
        centerX + size * 0.23f, bottomY + size * 0.98f,
        cookieR, cookieG, cookieB);
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        centerX - size * 0.42f, bottomY + size * 0.38f,
        centerX - size * 0.16f, bottomY + size * 0.53f,
        cookieR, cookieG, cookieB);
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        centerX + size * 0.16f, bottomY + size * 0.38f,
        centerX + size * 0.42f, bottomY + size * 0.53f,
        cookieR, cookieG, cookieB);
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        centerX - size * 0.18f, bottomY,
        centerX - size * 0.04f, bottomY + size * 0.27f,
        cookieR, cookieG, cookieB);
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        centerX + size * 0.04f, bottomY,
        centerX + size * 0.18f, bottomY + size * 0.27f,
        cookieR, cookieG, cookieB);

    // White icing and candy buttons stand out against the brown cookie.
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        centerX - size * 0.14f, bottomY + size * 0.84f,
        centerX - size * 0.06f, bottomY + size * 0.91f,
        icingR, icingG, icingB);
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        centerX + size * 0.06f, bottomY + size * 0.84f,
        centerX + size * 0.14f, bottomY + size * 0.91f,
        icingR, icingG, icingB);
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        centerX - size * 0.045f, bottomY + size * 0.68f,
        centerX + size * 0.045f, bottomY + size * 0.74f,
        0.88f, 0.10f, 0.12f);
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        centerX - size * 0.045f, bottomY + size * 0.48f,
        centerX + size * 0.045f, bottomY + size * 0.54f,
        0.12f, 0.62f, 0.30f);
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        centerX - size * 0.045f, bottomY + size * 0.32f,
        centerX + size * 0.045f, bottomY + size * 0.38f,
        0.88f, 0.10f, 0.12f);
}

void drawChristmasHomeBase(
    GLuint shaderProgram, GLuint VAO, GLuint VBO, GLint colorLocation)
{
    // A low hedge with snowy tops fills the space above the cottage.
    const float bushCenters[] = { -0.86f, -0.70f, -0.54f };
    for (float centerX : bushCenters) {
        drawSnowyBush(shaderProgram, VAO, VBO, colorLocation,
            centerX, 0.68f, 0.095f);
    }

    // Chimney and snowy roof sit behind the front wall.
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        -0.64f, 0.20f, -0.58f, 0.51f,
        0.64f, 0.22f, 0.14f);
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        -0.65f, 0.49f, -0.57f, 0.52f,
        0.94f, 0.98f, 1.0f);
    drawTriangle(shaderProgram, VAO, VBO, colorLocation,
        -0.99f, 0.06f, -0.51f, 0.06f, -0.75f, 0.54f,
        0.92f, 0.96f, 1.0f);
    drawTriangle(shaderProgram, VAO, VBO, colorLocation,
        -0.95f, 0.09f, -0.55f, 0.09f, -0.75f, 0.48f,
        0.62f, 0.17f, 0.13f);

    // Warm red walls, snowy foundation, and a wooden front door.
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        -0.93f, -0.42f, -0.57f, 0.10f,
        0.76f, 0.31f, 0.20f);
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        -0.96f, -0.44f, -0.54f, -0.39f,
        0.92f, 0.97f, 1.0f);
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        -0.79f, -0.39f, -0.70f, -0.14f,
        0.34f, 0.16f, 0.11f);
    drawCircle(shaderProgram, VAO, VBO, colorLocation,
        -0.77f, -0.28, 0.01,
        1.0f, 0.78f, 0.20f);

    // Two bright windows with simple crossbars.
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        -0.90f, -0.07f, -0.82f, 0.04f,
        1.0f, 0.78f, 0.30f);
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        -0.865f, -0.07f, -0.855f, 0.04f,
        0.92f, 0.94f, 0.86f);
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        -0.90f, -0.02f, -0.82f, -0.01f,
        0.92f, 0.94f, 0.86f);
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        -0.68f, -0.07f, -0.6f, 0.04f,
        1.0f, 0.78f, 0.30f);
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        -0.68f + 0.035f, -0.07f, -0.635f, 0.04f,
        0.92f, 0.94f, 0.86f);
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        -0.68f, -0.02f, -0.6f, -0.01f,
        0.92f, 0.94f, 0.86f);


    /* // A small wreath above the door, made from overlapping squares.
     drawRect(shaderProgram, VAO, VBO, colorLocation,
         -0.80f, 0.12f, -0.69f, 0.20f,
         0.05f, 0.42f, 0.19f);
     drawRect(shaderProgram, VAO, VBO, colorLocation,
         -0.77f, 0.15f, -0.72f, 0.18f,
         0.88f, 0.10f, 0.12f);*/

         //draw circles of green
    drawCircle(shaderProgram, VAO, VBO, colorLocation,
        -0.745f, 0.23f, 0.015f,
        0.05f, 0.42f, 0.19f);
    drawCircle(shaderProgram, VAO, VBO, colorLocation,
        -0.705f, 0.19f, 0.015f,
        0.05f, 0.42f, 0.19f);
    drawCircle(shaderProgram, VAO, VBO, colorLocation,
        -0.785f, 0.19f, 0.015f,
        0.05f, 0.42f, 0.19f);
    drawCircle(shaderProgram, VAO, VBO, colorLocation,
        -0.745f, 0.15f, 0.015f,
        0.05f, 0.42f, 0.19f);

    drawCircle(shaderProgram, VAO, VBO, colorLocation,
        -0.725f, 0.22464f, 0.015f,
        0.05f, 0.42f, 0.19f);
    drawCircle(shaderProgram, VAO, VBO, colorLocation,
        -0.71036, 0.21f, 0.015f,
        0.05f, 0.42f, 0.19f);
    drawCircle(shaderProgram, VAO, VBO, colorLocation,
        -0.765f, 0.22464f, 0.015f,
        0.05f, 0.42f, 0.19f);
    drawCircle(shaderProgram, VAO, VBO, colorLocation,
        -0.77964f, 0.21f, 0.015f,
        0.05f, 0.42f, 0.19f);
    drawCircle(shaderProgram, VAO, VBO, colorLocation,
        -0.725f, 0.15536f, 0.015f,
        0.05f, 0.42f, 0.19f);
    drawCircle(shaderProgram, VAO, VBO, colorLocation,
        -0.71036f, 0.17f, 0.015f,
        0.05f, 0.42f, 0.19f);
    drawCircle(shaderProgram, VAO, VBO, colorLocation,
        -0.765f, 0.15536f, 0.015f,
        0.05f, 0.42f, 0.19f);
    drawCircle(shaderProgram, VAO, VBO, colorLocation,
        -0.77964f, 0.17f, 0.015f,
        0.05f, 0.42f, 0.19f);
    drawCircle(shaderProgram, VAO, VBO, colorLocation,
        -0.765f, 0.15536f, 0.015f,
        0.05f, 0.42f, 0.19f);

    //drawing a bow
    drawCircle(shaderProgram, VAO, VBO, colorLocation,
        -0.745f, 0.15f, 0.013f,
        0.85f, 0.08f, 0.12f);
    drawTriangle(shaderProgram, VAO, VBO, colorLocation,
        -0.7515f, 0.15f,
        -0.710f, 0.17f,
        -0.710f, 0.13f,
        0.85f, 0.08f, 0.12f);
    drawTriangle(shaderProgram, VAO, VBO, colorLocation,
        -0.7385f, 0.15f,
        -0.780f, 0.17f,
        -0.780f, 0.13f,
        0.85f, 0.08f, 0.12f);




    // The tree and gingerbread visitor sit in the home yard.
    drawChristmasTree(shaderProgram, VAO, VBO, colorLocation,
        -0.90f, -0.91f, 0.20f);
    drawGingerbreadMan(shaderProgram, VAO, VBO, colorLocation,
        -0.78f, -0.91f, 0.13f);

    // Presents sit on the snowy porch, on either side of the door.
    drawChristmasPresent(shaderProgram, VAO, VBO, colorLocation,
        -0.85f, -0.39f, 0.085f, 0.78f, 0.12f, 0.15f);
    drawChristmasPresent(shaderProgram, VAO, VBO, colorLocation,
        -0.62f, -0.39f, 0.085f, 0.10f, 0.48f, 0.26f);

    // Small round bulbs decorate the bushes without a connecting wire.
    const float bulbColors[][3] = {
        { 0.95f, 0.12f, 0.14f }, { 1.0f, 0.76f, 0.12f },
        { 0.14f, 0.70f, 0.96f }, { 0.18f, 0.88f, 0.34f }
    };
    for (int i = 0; i < 7; ++i) {
        const float bulbX = -0.92f + i * 0.072f;
        const int color = i % 4;
        drawCircle(shaderProgram, VAO, VBO, colorLocation,
            bulbX, 0.665f, 0.010f,
            bulbColors[color][0], bulbColors[color][1], bulbColors[color][2]);
    }
}

void renderChristmasMenu(
    GLuint shaderProgram, GLuint VAO, GLuint VBO, GLint colorLocation,
    GameState state, MenuPage page, bool hasActiveGame,
    double mouseX, double mouseY)
{
    // Snowy ground and a quiet winter sky.
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        -1.0f, -1.0f, 1.0f, -0.76f, 0.72f, 0.86f, 0.94f);
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        -1.0f, -0.76f, 1.0f, -0.72f, 0.92f, 0.97f, 1.0f);

    // Layered evergreen silhouettes frame the menu.
    drawChristmasTree(shaderProgram, VAO, VBO, colorLocation, -0.78f, -0.72f, 0.56f);
    drawChristmasTree(shaderProgram, VAO, VBO, colorLocation, -0.56f, -0.72f, 0.42f);
    drawChristmasTree(shaderProgram, VAO, VBO, colorLocation, 0.78f, -0.72f, 0.58f);
    drawChristmasTree(shaderProgram, VAO, VBO, colorLocation, 0.57f, -0.72f, 0.40f);

    const float snowflakes[][2] = {
        { -0.88f, 0.70f }, { -0.63f, 0.54f }, { -0.42f, 0.78f },
        { 0.40f, 0.73f }, { 0.67f, 0.58f }, { 0.91f, 0.79f },
        { -0.32f, -0.52f }, { 0.31f, -0.60f }
    };
    for (const auto& flake : snowflakes) {
        drawRect(shaderProgram, VAO, VBO, colorLocation,
            flake[0] - 0.008f, flake[1] - 0.008f,
            flake[0] + 0.008f, flake[1] + 0.008f,
            0.85f, 0.95f, 1.0f);
    }

    // Dark spruce panel keeps the title and buttons readable over the snow.
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        -0.31f, -0.50f, 0.31f, 0.78f,
        0.035f, 0.12f, 0.13f, 0.96f);
    drawRect(shaderProgram, VAO, VBO, colorLocation,
        -0.31f, 0.74f, 0.31f, 0.78f,
        0.78f, 0.12f, 0.17f);

    std::string heading = "WINTER DEFENSE";
    if (page == MenuPage::OPTIONS)
        heading = "CONTROLS";
    else if (page == MenuPage::CREDITS)
        heading = "CREDITS";
    else if (state == GameState::PAUSED)
        heading = "PAUSED";
    else if (state == GameState::LOST)
        heading = "VILLAGE LOST";
    else if (state == GameState::WIN)
        heading = "VICTORY!";

    textRenderer.renderText(heading,
        WIDTH * 0.5f - static_cast<float>(heading.size()) * 8.0f,
        474.0f, 0.62f, glm::vec3(0.92f, 0.97f, 1.0f));

    if (page == MenuPage::OPTIONS) {
        textRenderer.renderText("Click cards and lanes to deploy",
            266.0f, 365.0f, 0.28f, glm::vec3(0.78f, 0.88f, 0.90f));
        textRenderer.renderText("W / UP: jump     S / DOWN: duck",
            270.0f, 334.0f, 0.26f, glm::vec3(0.78f, 0.88f, 0.90f));
        textRenderer.renderText("ESC: pause or return to menu",
            274.0f, 304.0f, 0.26f, glm::vec3(0.78f, 0.88f, 0.90f));
    }
    else if (page == MenuPage::CREDITS) {
        textRenderer.renderText("Computer Graphics Project",
            276.0f, 365.0f, 0.29f, glm::vec3(0.78f, 0.88f, 0.90f));
        textRenderer.renderText("Winter Village Defense",
            292.0f, 333.0f, 0.29f, glm::vec3(0.78f, 0.88f, 0.90f));
    }
    else if (state == GameState::MAIN_MENU) {
        textRenderer.renderText("Protect the winter village",
            286.0f, 438.0f, 0.28f, glm::vec3(0.68f, 0.83f, 0.88f));
    }

    const std::vector<MenuButton> buttons =
        getMenuButtons(state, page, hasActiveGame);
    for (const MenuButton& button : buttons) {
        const bool hovered = mouseX >= -0.23 && mouseX <= 0.23 &&
            mouseY >= button.centerY - 0.065f &&
            mouseY <= button.centerY + 0.065f;
        const float r = !button.enabled ? 0.20f : (hovered ? 0.78f : 0.08f);
        const float g = !button.enabled ? 0.24f : (hovered ? 0.52f : 0.36f);
        const float b = !button.enabled ? 0.25f : (hovered ? 0.12f : 0.24f);
        drawRect(shaderProgram, VAO, VBO, colorLocation,
            -0.24f, button.centerY - 0.065f,
            0.24f, button.centerY + 0.065f,
            0.83f, 0.68f, 0.30f);
        drawRect(shaderProgram, VAO, VBO, colorLocation,
            -0.225f, button.centerY - 0.050f,
            0.225f, button.centerY + 0.050f,
            r, g, b);
        const std::string label = button.label;
        const glm::vec3 labelColor = button.enabled
            ? glm::vec3(0.96f, 0.98f, 0.96f)
            : glm::vec3(0.58f, 0.65f, 0.65f);
        textRenderer.renderText(label,
            WIDTH * 0.5f - static_cast<float>(label.size()) * 5.0f,
            (button.centerY + 1.0f) * HEIGHT * 0.5f - 9.0f,
            0.34f, labelColor);
    }
}

MenuCommand getMenuCommandAt(
    GameState state, MenuPage page, bool hasActiveGame,
    double mouseX, double mouseY)
{
    if (mouseX < -0.23 || mouseX > 0.23)
        return MenuCommand::NONE;

    for (const MenuButton& button : getMenuButtons(state, page, hasActiveGame)) {
        if (button.enabled && mouseY >= button.centerY - 0.065f &&
            mouseY <= button.centerY + 0.065f)
            return button.command;
    }
    return MenuCommand::NONE;
}

int main()
{
    // 1. Initialize GLFW.
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW.\n";
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(
        GLFW_OPENGL_PROFILE,
        GLFW_OPENGL_CORE_PROFILE);
    //glfwWindowHint(GLFW_MAXIMIZED, GLFW_TRUE);

    GLFWwindow* window = glfwCreateWindow(
        WIDTH,
        HEIGHT,
        "Game World - Member 4 Progression & Economy",
        nullptr,
        nullptr);

    if (!window)
    {
        std::cerr << "Failed to create GLFW window.\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    // 2. Initialize GLAD.
    if (!gladLoadGLLoader(
        reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    {
        std::cerr << "Failed to initialize GLAD.\n";

        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    //glViewport(0, 0, WIDTH, HEIGHT);
    int fbW, fbH;
    glfwGetFramebufferSize(window, &fbW, &fbH);
    applyViewport(fbW, fbH);
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    glfwSetMouseButtonCallback(window, mouseButtonCallback);

    // 3. Initialize the world shader.
    GLuint worldShaderProgram = createWorldShaderProgram();

    if (worldShaderProgram == 0)
    {
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    GLint colorLocation =
        glGetUniformLocation(worldShaderProgram, "uColor");

    // 4. Create the world VAO and VBO.
    GLuint worldVAO;
    GLuint worldVBO;

    glGenVertexArrays(1, &worldVAO);
    glGenBuffers(1, &worldVBO);

    glBindVertexArray(worldVAO);
    glBindBuffer(GL_ARRAY_BUFFER, worldVBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        36 * sizeof(float),
        nullptr,
        GL_DYNAMIC_DRAW);

    glVertexAttribPointer(
        0, 2, GL_FLOAT, GL_FALSE,
        2 * sizeof(float), (void*)0);

    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // 5. Initialize player rendering.
    if (!initializePlayerGraphics())
    {
        std::cerr << "Failed to initialize player graphics.\n";

        glDeleteBuffers(1, &worldVBO);
        glDeleteVertexArrays(1, &worldVAO);
        glDeleteProgram(worldShaderProgram);

        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    // MEMBER 3: Initialize separate enemy renderer without modifying
    // Member 1 world shader or Member 2 player shader.
    if (!EnemyGraphics::initialize()) {
        std::cerr << "Failed to initialize enemy graphics.\n";
        cleanupPlayerGraphics();
        glDeleteBuffers(1, &worldVBO);
        glDeleteVertexArrays(1, &worldVAO);
        glDeleteProgram(worldShaderProgram);
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    if (!textRenderer.initialize(WIDTH, HEIGHT)) {
        std::cerr << "Failed to initialize text rendering.\n";
        EnemyGraphics::cleanup();
        cleanupPlayerGraphics();
        glDeleteBuffers(1, &worldVBO);
        glDeleteVertexArrays(1, &worldVAO);
        glDeleteProgram(worldShaderProgram);
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    std::srand(static_cast<unsigned>(std::time(nullptr)));
    std::vector<Enemy> enemies;
    std::vector<EnemyProjectile> enemyProjectiles;
    std::vector<EnemyDeathEvent> enemyDeaths;
    int nextEnemyId = 1;
    WaveManager waveManager;

    // Keyboard controls are handled by player.cpp.
    glfwSetKeyCallback(window, gameKeyCallback);

    // World colors.
    const float backgroundR = 0.08f;
    const float backgroundG = 0.10f;
    const float backgroundB = 0.14f;

    const float laneR = 0.58f;
    const float laneG = 0.73f;
    const float laneB = 0.84f;

    const float hoverR = 0.68f;
    const float hoverG = 0.81f;
    const float hoverB = 0.91f;

    const float selectedR = 0.63f;
    const float selectedG = 0.82f;
    const float selectedB = 0.78f;

    //int hoveredLane = -1;
    int hoveredCard = -1;
    //bool leftMouseWasDown = false;
    bool restartKeyWasDown = false;
    bool escapeWasDown = false;
    bool hasActiveGame = false;
    MenuPage menuPage = MenuPage::MAIN;

    auto resetGame = [&]() {
        gameProgression.resetForNewGame();
        resetPlayers();
        cancelDefensePlacement();
        collectibles.clear();
        enemies.clear();
        enemyProjectiles.clear();
        enemyDeaths.clear();
        waveManager.reset();
        nextEnemyId = 1;
        clearLaneSelection();
        hasActiveGame = true;
        };

    double previousTime = glfwGetTime();

    /*std::cout << "Controls:\n"
        << "  Mouse click on Card: select troop type\n"
        << "  Mouse click on Lane: place selected troop or toggle lane\n"
        << "  1, 2, 3: choose a keyboard lane\n"
        << "  SPACE: spawn a Melee player\n"
        << "  W / UP: jump\n"
        << "  S / DOWN: duck\n"
        << "  R: restart after win or loss\n"
        << "  ESC: exit\n";*/
    std::cout << "Controls:\n"
        << "  Click a lane: select / deselect it (several allowed)\n"
        << "  Click an unlocked card: place that troop in every selected lane\n"
        << "  W / UP: jump (selected lanes)\n"
        << "  S / DOWN: duck (selected lanes)\n"
        << "  R: restart after win or loss\n"
        << "  ESC: exit\n";

    // 6. Main game loop.
    while (!glfwWindowShouldClose(window))
    {
        double currentTime = glfwGetTime();

        float dt = static_cast<float>(currentTime - previousTime);
        previousTime = currentTime;

        glfwPollEvents();

        const bool escapeDown = glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS;
        if (escapeDown && !escapeWasDown) {
            if (gameProgression.currentState == GameState::PLAYING) {
                gameProgression.currentState = GameState::PAUSED;
                menuPage = MenuPage::MAIN;
            }
            else if (menuPage != MenuPage::MAIN) {
                menuPage = MenuPage::MAIN;
            }
            else if (gameProgression.currentState == GameState::PAUSED) {
                gameProgression.currentState = GameState::MAIN_MENU;
            }
            else if (gameProgression.currentState == GameState::LOST ||
                gameProgression.currentState == GameState::WIN) {
                gameProgression.currentState = GameState::MAIN_MENU;
                hasActiveGame = false;
            }
            else {
                glfwSetWindowShouldClose(window, true);
            }
        }
        escapeWasDown = escapeDown;

        bool restartKeyDown = glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS;
        if (restartKeyDown && !restartKeyWasDown &&
            (gameProgression.currentState == GameState::PAUSED ||
                gameProgression.currentState == GameState::LOST ||
                gameProgression.currentState == GameState::WIN))
        {
            resetGame();
            menuPage = MenuPage::MAIN;
        }
        restartKeyWasDown = restartKeyDown;

        // Get mouse position in normalized device coordinates.
        double mouseX;
        double mouseY;

        getMouseNDC(window, mouseX, mouseY);

        // 1. Check UI Card Hover (Section 4.2: ignore locked cards)
        hoveredCard = -1;
        for (int i = 0; i < 3; i++) {
            if (gameProgression.isCardUnlocked(gameProgression.cards[i].type)) {
                if (mouseX >= gameProgression.cards[i].xLeft && mouseX <= gameProgression.cards[i].xRight &&
                    mouseY >= gameProgression.cards[i].yBottom && mouseY <= gameProgression.cards[i].yTop) {
                    hoveredCard = i;
                    break;
                }
            }
        }

        // Find the lane under the cursor unless the pointer is over a card.
        if (hoveredCard == -1)
            updateHoveredLane(mouseX, mouseY);
        else
            hoveredLane = -1;

        // The input callback records each click; the game loop handles it here.
        const bool clicked = consumeLeftClick();
        if (clicked) {
            if (gameProgression.currentState != GameState::PLAYING) {
                const MenuCommand command = getMenuCommandAt(
                    gameProgression.currentState, menuPage, hasActiveGame,
                    mouseX, mouseY);

                switch (command) {
                case MenuCommand::PLAY:
                case MenuCommand::NEW_GAME:
                    resetGame();
                    menuPage = MenuPage::MAIN;
                    break;
                case MenuCommand::CONTINUE:
                    if (hasActiveGame)
                        gameProgression.currentState = GameState::PLAYING;
                    break;
                case MenuCommand::OPTIONS:
                    menuPage = MenuPage::OPTIONS;
                    break;
                case MenuCommand::CREDITS:
                    menuPage = MenuPage::CREDITS;
                    break;
                case MenuCommand::MAIN_MENU:
                    if (gameProgression.currentState == GameState::LOST ||
                        gameProgression.currentState == GameState::WIN)
                        hasActiveGame = false;
                    gameProgression.currentState = GameState::MAIN_MENU;
                    menuPage = MenuPage::MAIN;
                    break;
                case MenuCommand::BACK:
                    menuPage = MenuPage::MAIN;
                    break;
                case MenuCommand::EXIT:
                    glfwSetWindowShouldClose(window, true);
                    break;
                case MenuCommand::NONE:
                    break;
                }
            }
            else if (isDefensePlacementPending())
            {
                // The next click places Defense, rather than selecting another lane.
                finishDefensePlacement(static_cast<float>(mouseX),
                    static_cast<float>(mouseY));
            }
            else if (hoveredCard != -1)
            {
                placePlayersInSelectedLanes(gameProgression,
                    gameProgression.cards[hoveredCard].type);
            }
            else if (hoveredLane != -1)
            {
                toggleLane(hoveredLane);
            }
        }

        if (gameProgression.currentState == GameState::PLAYING)
        {
            // Player movement and combat (Melee, Ranged, Defense).
            // Keep the player integration from the second file.
            const float enemyDt = std::clamp(dt, 0.0f, 0.05f);
            // Move players with triangle collision checks against ALL enemies.
            update(enemyDt, enemies);
            // Move enemies with the SAME triangle collision checks against ALL players.
            updateEnemies(enemies, enemyProjectiles, enemyDt);
            prepareEnemyEncounters(enemies);
            // Attacks happen after movement, so newly touching characters fight immediately.
            updatePlayerMeleeAttacks(enemies, enemyDt);
            updatePlayerRangedAttacks(enemies, enemyDt);

            gameProgression.addCoins(collectCollidingCollectibles(players));
            // Collected items are marked and ignored by the renderer.

            // MEMBER 3: GLM movement, projectiles, and automatic player combat.
            stopRangedEnemyCollision(enemies);

            for (const Enemy& enemy : enemies)
            {
                if (enemyReachedHomeBase(enemy))
                {
                    gameProgression.finishGame(GameState::LOST);
                    std::cout << "The home base was breached. You lose.\n";
                    break;
                }
            }

            if (gameProgression.currentState == GameState::PLAYING)
            {
                updateEnemyProjectiles(enemyProjectiles, enemyDt);
                resolveEnemyPlayerCombat(enemies, enemyProjectiles, enemyDt);
                enemyDeaths.clear();
                removeDeadEnemies(enemies, enemyDeaths);
                waveManager.recordDefeatedEnemies(enemyDeaths.size());

                for (const EnemyDeathEvent& death : enemyDeaths)
                    spawnCollectible(death.position, death.lane, CollectibleValue);

                waveManager.update(enemyDt, enemies, nextEnemyId);
                if (waveManager.allWavesComplete)
                {
                    gameProgression.finishGame(GameState::WIN);
                    std::cout << "All three waves defeated. You win!\n";
                }
            }
        }
        enforceLaneLocks(enemies);

        // Clear the screen.
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Draw the background.
        drawRect(
            worldShaderProgram, worldVAO, worldVBO, colorLocation,
            -1.0f, -1.0f, 1.0f, 1.0f,
            backgroundR, backgroundG, backgroundB);

        if (gameProgression.currentState != GameState::PLAYING) {
            renderChristmasMenu(
                worldShaderProgram, worldVAO, worldVBO, colorLocation,
                gameProgression.currentState, menuPage, hasActiveGame,
                mouseX, mouseY);
            glfwSwapBuffers(window);
            continue;
        }

        // Draw lanes and show hover/selection states.
        for (int i = 0; i < LANES; ++i)
        {
            float r = laneR;
            float g = laneG;
            float b = laneB;

            if (i == hoveredLane)
            {
                r = hoverR;
                g = hoverG;
                b = hoverB;
            }

            // Selected color takes priority over hover color.
            if (lanes[i].isSelected)
            {
                r = selectedR;
                g = selectedG;
                b = selectedB;
            }

            drawRect(
                worldShaderProgram, worldVAO, worldVBO, colorLocation,
                lanes[i].xStart,
                lanes[i].yBottom,
                lanes[i].xEnd,
                lanes[i].yTop,
                r, g, b);

            // Small marker on the left side of selected lanes.
            if (lanes[i].isSelected)
            {
                drawRect(
                    worldShaderProgram, worldVAO, worldVBO, colorLocation,
                    lanes[i].xStart,
                    lanes[i].yBottom,
                    lanes[i].xStart + 0.025f,
                    lanes[i].yTop,
                    0.95f, 0.65f, 0.20f);
            }
        }

        // Leave a stone-tiled strip beside the lanes for the future home base.
        drawStonePath(worldShaderProgram, worldVAO, worldVBO, colorLocation,
            -0.98f, HOME_BASE_EDGE_X - 0.04f,
            lanes[LANES - 1].yBottom, lanes[0].yTop);

        drawChristmasHomeBase(worldShaderProgram, worldVAO, worldVBO,
            colorLocation);

        // Snow caps the outside edges and forms a raised divider between lanes.
        drawSnowbank(worldShaderProgram, worldVAO, worldVBO, colorLocation,
            HOME_BASE_EDGE_X, ENEMY_ENTRY_X, lanes[0].yTop, true);
        for (int i = 1; i < LANES; ++i) {
            drawSnowbank(worldShaderProgram, worldVAO, worldVBO, colorLocation,
                HOME_BASE_EDGE_X, ENEMY_ENTRY_X, lanes[i].yTop, true);
        }
        drawSnowbank(worldShaderProgram, worldVAO, worldVBO, colorLocation,
            HOME_BASE_EDGE_X, ENEMY_ENTRY_X, lanes[LANES - 1].yBottom, false);

        // A small timber fence sits above the snowy playfield.
        drawTopFence(worldShaderProgram, worldVAO, worldVBO, colorLocation,
            HOME_BASE_EDGE_X, ENEMY_ENTRY_X);

        // Draw the player's home-base boundary.
        drawRect(
            worldShaderProgram, worldVAO, worldVBO, colorLocation,
            HOME_BASE_EDGE_X - 0.04f, lanes[LANES - 1].yBottom,
            HOME_BASE_EDGE_X, lanes[0].yTop + 0.10f,
            //-0.90f, -0.85f, -0.86f, 0.85f,
            0.20f, 0.65f, 0.95f);

        // Draw the opposite boundary.
        drawRect(
            worldShaderProgram, worldVAO, worldVBO, colorLocation,
            ENEMY_ENTRY_X, lanes[LANES - 1].yBottom,
            ENEMY_ENTRY_X + 0.04f, lanes[0].yTop + 0.10f,
            //0.84f, -0.85f, 0.88f, 0.85f,
            0.90f, 0.35f, 0.25f);

        // Draw players on top of the world.
        for (const Collectible& collectible : collectibles)
        {
            if (collectible.collected) continue;
            const float x = collectible.position.x;
            const float y = collectible.position.y + 0.055f;
            drawRect(
                worldShaderProgram, worldVAO, worldVBO, colorLocation,
                x - 0.025f, y - 0.025f, x + 0.025f, y + 0.025f,
                1.0f, 0.72f, 0.08f);
            drawRect(
                worldShaderProgram, worldVAO, worldVBO, colorLocation,
                x - 0.008f, y - 0.020f, x + 0.008f, y + 0.020f,
                1.0f, 0.90f, 0.38f);
        }

        render();

        // Defense preview follows the mouse inside its purchased lane.
        if (isDefensePlacementPending())
        {
            int lane = pendingDefenseLane();
            if (lane >= 0 && lane < LANES &&
                mouseX >= lanes[lane].xStart && mouseX <= lanes[lane].xEnd &&
                mouseY >= lanes[lane].yBottom && mouseY < lanes[lane].yTop)
            {
                // Defense preview temporarily disabled (declaration missing).
            }
        }

        // MEMBER 3: Draw enemies and projectiles using their own GLM shader.
        for (const Enemy& enemy : enemies)
            EnemyGraphics::drawEnemy(enemy);
        for (const EnemyProjectile& projectile : enemyProjectiles)
            EnemyGraphics::drawProjectile(projectile);

        // Member 4: Render Player Cards UI & Coin Balance Display
        renderMember4UI(worldShaderProgram, worldVAO, worldVBO,
            colorLocation, hoveredCard, waveManager.currentWave);

        glfwSwapBuffers(window);
    }

    // 7. Clean up graphics resources while the context still exists.
    textRenderer.cleanup();
    EnemyGraphics::cleanup();
    cleanupPlayerGraphics();

    glDeleteBuffers(1, &worldVBO);
    glDeleteVertexArrays(1, &worldVAO);
    glDeleteProgram(worldShaderProgram);

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}