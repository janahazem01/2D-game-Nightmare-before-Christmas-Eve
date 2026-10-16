#include "player.h"
#include "ProgressionManager.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <string>

// --- Member 4 Global Manager ---
ProgressionManager gameProgression;

// --- Member 4 UI Shader & Renderer Setup ---
const char* uiVertexShaderSource = R"(
#version 430 core
layout (location = 0) in vec3 aPos;
void main() { gl_Position = vec4(aPos, 1.0); }
)";

const char* uiFragmentShaderSource = R"(
#version 430 core
out vec4 FragColor;
uniform vec4 uColor;
void main() { FragColor = uColor; }
)";

GLuint uiShaderProgram = 0;
GLint uiColorLocation = -1;
GLuint uiVAO = 0, uiVBO = 0;

GLuint compileUIShader(GLenum type, const char* source)
{
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);
    return shader;
}

void initUIRenderer()
{
    GLuint vs = compileUIShader(GL_VERTEX_SHADER, uiVertexShaderSource);
    GLuint fs = compileUIShader(GL_FRAGMENT_SHADER, uiFragmentShaderSource);
    uiShaderProgram = glCreateProgram();
    glAttachShader(uiShaderProgram, vs);
    glAttachShader(uiShaderProgram, fs);
    glLinkProgram(uiShaderProgram);
    glDeleteShader(vs);
    glDeleteShader(fs);

    uiColorLocation = glGetUniformLocation(uiShaderProgram, "uColor");

    glGenVertexArrays(1, &uiVAO);
    glGenBuffers(1, &uiVBO);

    glBindVertexArray(uiVAO);
    glBindBuffer(GL_ARRAY_BUFFER, uiVBO);
    glBufferData(GL_ARRAY_BUFFER, 18 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void drawUIRect(float xLeft, float yBottom, float xRight, float yTop, const float color[4])
{
    float vertices[] = {
        xLeft,  yBottom, 0.0f, xRight, yBottom, 0.0f, xRight, yTop, 0.0f,
        xLeft,  yBottom, 0.0f, xRight, yTop,    0.0f, xLeft,  yTop, 0.0f
    };
    glUseProgram(uiShaderProgram);
    glBindVertexArray(uiVAO);
    glBindBuffer(GL_ARRAY_BUFFER, uiVBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
    glUniform4f(uiColorLocation, color[0], color[1], color[2], color[3]);
    glDrawArrays(GL_TRIANGLES, 0, 6);
}

void drawUIDigit(int digit, float x, float y, float w, float h, const float color[4])
{
    float t = w * 0.22f;
    bool seg[10][7] = {
        {1,1,1,0,1,1,1},{0,0,1,0,0,1,0},{1,0,1,1,1,0,1},{1,0,1,1,0,1,1},{0,1,1,1,0,1,0},
        {1,1,0,1,0,1,1},{1,1,0,1,1,1,1},{1,0,1,0,0,1,0},{1,1,1,1,1,1,1},{1,1,1,1,0,1,1}
    };
    if (digit < 0 || digit > 9) return;
    if (seg[digit][0]) drawUIRect(x, y + h - t, x + w, y + h, color);
    if (seg[digit][1]) drawUIRect(x, y + h / 2.0f, x + t, y + h, color);
    if (seg[digit][2]) drawUIRect(x + w - t, y + h / 2.0f, x + w, y + h, color);
    if (seg[digit][3]) drawUIRect(x, y + h / 2.0f - t / 2.0f, x + w, y + h / 2.0f + t / 2.0f, color);
    if (seg[digit][4]) drawUIRect(x, y, x + t, y + h / 2.0f, color);
    if (seg[digit][5]) drawUIRect(x + w - t, y, x + w, y + h / 2.0f, color);
    if (seg[digit][6]) drawUIRect(x, y, x + w, y + t, color);
}

void drawUINumber(int number, float startX, float startY, float digitW, float digitH, const float color[4])
{
    std::string str = std::to_string(number);
    float offset = 0.0f;
    for (char c : str) {
        drawUIDigit(c - '0', startX + offset, startY, digitW, digitH, color);
        offset += digitW + 0.015f;
    }
}

void renderMember4UI(int hoveredCardIndex)
{
    const float cardMeleeColor[] = { 0.85f, 0.45f, 0.15f, 1.0f }; // Orange
    const float cardRangedColor[] = { 0.25f, 0.55f, 0.85f, 1.0f }; // Blue
    const float cardDefColor[] = { 0.35f, 0.75f, 0.35f, 1.0f }; // Green
    const float cardLockedColor[] = { 0.20f, 0.20f, 0.20f, 1.0f }; // Locked / Grayscale
    const float cardHoverColor[] = { 0.95f, 0.95f, 0.40f, 1.0f };
    const float cardSelColor[] = { 1.00f, 0.84f, 0.00f, 1.0f };
    const float iconColor[] = { 1.00f, 1.00f, 1.00f, 1.0f };
    const float coinGoldColor[] = { 1.00f, 0.84f, 0.00f, 1.0f };

    // Draw Cards
    for (int i = 0; i < 3; i++) {
        bool unlocked = gameProgression.isCardUnlocked(gameProgression.cards[i].type);
        const float* colorToUse = cardLockedColor;

        if (unlocked) {
            if (gameProgression.currentSelectedCard == gameProgression.cards[i].type) {
                colorToUse = cardSelColor;
            }
            else if (i == hoveredCardIndex) {
                colorToUse = cardHoverColor;
            }
            else {
                if (i == 0) colorToUse = cardMeleeColor;
                if (i == 1) colorToUse = cardRangedColor;
                if (i == 2) colorToUse = cardDefColor;
            }
        }

        // Card Background
        drawUIRect(gameProgression.cards[i].xLeft, gameProgression.cards[i].yBottom,
            gameProgression.cards[i].xRight, gameProgression.cards[i].yTop, colorToUse);

        // Troop Icons
        float cx = (gameProgression.cards[i].xLeft + gameProgression.cards[i].xRight) / 2.0f;
        float cy = (gameProgression.cards[i].yBottom + gameProgression.cards[i].yTop) / 2.0f;

        if (i == 0) { // Sword
            drawUIRect(cx - 0.015f, cy - 0.04f, cx + 0.015f, cy + 0.04f, iconColor);
        }
        else if (i == 1) { // Arrow
            drawUIRect(cx - 0.04f, cy - 0.01f, cx + 0.04f, cy + 0.01f, iconColor);
            drawUIRect(cx + 0.02f, cy - 0.025f, cx + 0.04f, cy + 0.025f, iconColor);
        }
        else if (i == 2) { // Shield
            drawUIRect(cx - 0.04f, cy - 0.03f, cx + 0.04f, cy + 0.03f, iconColor);
        }
    }

    // Coin Counter (Top-Right)
    drawUIRect(0.60f, 0.83f, 0.66f, 0.91f, coinGoldColor);
    drawUINumber(gameProgression.currentCoins, 0.70f, 0.83f, 0.035f, 0.08f, coinGoldColor);
}

int main()
{
    // --------------------------------------
    // 1. Initialize GLFW
    // --------------------------------------

    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW\n";
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // --------------------------------------
    // 2. Create Window
    // --------------------------------------

    GLFWwindow* window = glfwCreateWindow(
        WIDTH,
        HEIGHT,
        "Melee Player - Tasks 2.1 to 2.10",
        nullptr,
        nullptr
    );

    if (window == nullptr)
    {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    // --------------------------------------
    // 3. Initialize GLAD
    // --------------------------------------

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "Failed to initialize GLAD\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    glViewport(0, 0, WIDTH, HEIGHT);

    // Initialize Member 4 UI Renderer
    initUIRenderer();

    // --------------------------------------
    // 4. Initialize Player Graphics
    // --------------------------------------

    if (!initializePlayerGraphics())
    {
        std::cerr << "Failed to initialize player graphics\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    // --------------------------------------
    // 5. Register Keyboard Callback
    // --------------------------------------

    glfwSetKeyCallback(window, keyCallback);

    // --------------------------------------
    // 6. Spawn Test Players
    // --------------------------------------

    spawnMelee(0);
    spawnMelee(1);
    spawnMelee(2);

    // --------------------------------------
    // 8. Display Controls
    // --------------------------------------

    std::cout << "============================\n";
    std::cout << "   MELEE PLAYER TEST GAME   \n";
    std::cout << "============================\n";

    std::cout << "1 / 2 / 3 : Select lane\n";
    std::cout << "SPACE     : Spawn Melee Player\n";
    std::cout << "E         : Spawn Test Enemy\n";
    std::cout << "W / UP    : Jump\n";
    std::cout << "S / DOWN  : Duck\n";
    std::cout << "ESC       : Exit\n";

    // --------------------------------------
    // 9. Delta Time
    // --------------------------------------

    float previous = (float)glfwGetTime();
    bool leftMouseWasDown = false;

    // --------------------------------------
    // 10. Main Game Loop
    // --------------------------------------

    while (!glfwWindowShouldClose(window))
    {
        float now = (float)glfwGetTime();
        float dt = now - previous;
        previous = now;

        glfwPollEvents();

        // Member 4 Mouse Card Detection
        double mouseX, mouseY;
        glfwGetCursorPos(window, &mouseX, &mouseY);
        int windowWidth, windowHeight;
        glfwGetWindowSize(window, &windowWidth, &windowHeight);

        int hoveredCardIndex = -1;
        if (windowWidth > 0 && windowHeight > 0) {
            float mouseNdcX = 2.0f * float(mouseX) / windowWidth - 1.0f;
            float mouseNdcY = 1.0f - 2.0f * float(mouseY) / windowHeight;

            for (int i = 0; i < 3; i++) {
                if (gameProgression.isCardUnlocked(gameProgression.cards[i].type)) {
                    if (mouseNdcX >= gameProgression.cards[i].xLeft && mouseNdcX <= gameProgression.cards[i].xRight &&
                        mouseNdcY >= gameProgression.cards[i].yBottom && mouseNdcY <= gameProgression.cards[i].yTop) {
                        hoveredCardIndex = i;
                        break;
                    }
                }
            }
        }

        bool leftMouseDown = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;
        if (leftMouseDown && !leftMouseWasDown) {
            if (hoveredCardIndex != -1) {
                gameProgression.currentSelectedCard = gameProgression.cards[hoveredCardIndex].type;
            }
        }
        leftMouseWasDown = leftMouseDown;

        glClearColor(0.10f, 0.10f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Update player and enemy logic
        update(dt);

        // Draw lanes, players, and enemies
        render();

        // Render Member 4 UI Cards & Coin Counter
        renderMember4UI(hoveredCardIndex);

        glfwSwapBuffers(window);
    }

    // --------------------------------------
    // 11. Cleanup
    // --------------------------------------

    glDeleteVertexArrays(1, &uiVAO);
    glDeleteBuffers(1, &uiVBO);
    glDeleteProgram(uiShaderProgram);

    cleanupPlayerGraphics();
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}