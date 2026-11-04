#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <string>
#include "lane.h"
#include "player.h"
#include "Collectible.h"
#include "WaveManager.h"
#include "ProgressionManager.h" // Member 4 Progression & Economy Class
#include "input.h"
#include "placement.h"
// Member 3 enemy module (separate GLM renderer and combat logic).
#include "Enemy.h"
#include "EnemyRender.h"
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include "ranged.h"
#include "melee.h"
#include "defense.h"

// --- Global Instance of Member 4 State Manager ---
ProgressionManager gameProgression;

// World rendering shaders.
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

// Helper to draw a 7-segment digit for the coin balance
void drawDigit(
    GLuint shaderProgram, GLuint VAO, GLuint VBO, GLint colorLocation,
    int digit, float x, float y, float w, float h, float r, float g, float b, float a = 1.0f)
{
    float t = w * 0.22f; // thickness

    bool seg[10][7] = {
        {1,1,1,0,1,1,1},{0,0,1,0,0,1,0},{1,0,1,1,1,0,1},{1,0,1,1,0,1,1},{0,1,1,1,0,1,0},
        {1,1,0,1,0,1,1},{1,1,0,1,1,1,1},{1,0,1,0,0,1,0},{1,1,1,1,1,1,1},{1,1,1,1,0,1,1}
    };

    if (digit < 0 || digit > 9) return;

    if (seg[digit][0]) drawRect(shaderProgram, VAO, VBO, colorLocation, x, y + h - t, x + w, y + h, r, g, b, a);
    if (seg[digit][1]) drawRect(shaderProgram, VAO, VBO, colorLocation, x, y + h / 2.0f, x + t, y + h, r, g, b, a);
    if (seg[digit][2]) drawRect(shaderProgram, VAO, VBO, colorLocation, x + w - t, y + h / 2.0f, x + w, y + h, r, g, b, a);
    if (seg[digit][3]) drawRect(shaderProgram, VAO, VBO, colorLocation, x, y + h / 2.0f - t / 2.0f, x + w, y + h / 2.0f + t / 2.0f, r, g, b, a);
    if (seg[digit][4]) drawRect(shaderProgram, VAO, VBO, colorLocation, x, y, x + t, y + h / 2.0f, r, g, b, a);
    if (seg[digit][5]) drawRect(shaderProgram, VAO, VBO, colorLocation, x + w - t, y, x + w, y + h / 2.0f, r, g, b, a);
    if (seg[digit][6]) drawRect(shaderProgram, VAO, VBO, colorLocation, x, y, x + w, y + t, r, g, b, a);
}

// Helper to draw multi-digit numbers
void drawNumber(
    GLuint shaderProgram, GLuint VAO, GLuint VBO, GLint colorLocation,
    int number, float startX, float startY, float digitW, float digitH, float r, float g, float b, float a = 1.0f)
{
    std::string str = std::to_string(number);
    float offset = 0.0f;
    for (char c : str) {
        drawDigit(shaderProgram, VAO, VBO, colorLocation, c - '0', startX + offset, startY, digitW, digitH, r, g, b, a);
        offset += digitW + 0.015f;
    }
}

// Member 4: Render Cards UI & Coin Balance Display
void renderMember4UI(GLuint shaderProgram, GLuint VAO, GLuint VBO, GLint colorLocation, int hoveredCardIndex)
{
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

        // Draw Troop Icons inside cards
        float cx = (gameProgression.cards[i].xLeft + gameProgression.cards[i].xRight) / 2.0f;
        float cy = (gameProgression.cards[i].yBottom + gameProgression.cards[i].yTop) / 2.0f;

        if (i == 0) { // Sword Icon (Melee)
            drawRect(shaderProgram, VAO, VBO, colorLocation, cx - 0.015f, cy - 0.04f, cx + 0.015f, cy + 0.04f, 1.0f, 1.0f, 1.0f);
        }
        else if (i == 1) { // Arrow Icon (Ranged)
            drawRect(shaderProgram, VAO, VBO, colorLocation, cx - 0.04f, cy - 0.01f, cx + 0.04f, cy + 0.01f, 1.0f, 1.0f, 1.0f);
            drawRect(shaderProgram, VAO, VBO, colorLocation, cx + 0.02f, cy - 0.025f, cx + 0.04f, cy + 0.025f, 1.0f, 1.0f, 1.0f);
        }
        else if (i == 2) { // Shield Icon (Defense)
            drawRect(shaderProgram, VAO, VBO, colorLocation, cx - 0.04f, cy - 0.03f, cx + 0.04f, cy + 0.03f, 1.0f, 1.0f, 1.0f);
        }
    }

    // Draw Coin Counter (Gold square + Digital balance)
    drawRect(shaderProgram, VAO, VBO, colorLocation, 0.60f, 0.83f, 0.66f, 0.91f, 1.00f, 0.84f, 0.00f);
    drawNumber(shaderProgram, VAO, VBO, colorLocation, gameProgression.currentCoins, 0.70f, 0.83f, 0.035f, 0.08f, 1.00f, 0.84f, 0.00f);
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
        18 * sizeof(float),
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

    std::srand(static_cast<unsigned>(std::time(nullptr)));
    gameProgression.currentState = GameState::PLAYING;
    std::vector<Enemy> enemies;
    std::vector<EnemyProjectile> enemyProjectiles;
    std::vector<EnemyDeathEvent> enemyDeaths;
    int nextEnemyId = 1;
    WaveManager waveManager;

    // Keyboard controls are handled by player.cpp.
    glfwSetKeyCallback(window, keyCallback);

    // World colors.
    const float backgroundR = 0.08f;
    const float backgroundG = 0.10f;
    const float backgroundB = 0.14f;

    const float laneR = 0.20f;
    const float laneG = 0.25f;
    const float laneB = 0.30f;

    const float hoverR = 0.35f;
    const float hoverG = 0.45f;
    const float hoverB = 0.55f;

    const float selectedR = 0.20f;
    const float selectedG = 0.50f;
    const float selectedB = 0.35f;

    //int hoveredLane = -1;
    int hoveredCard = -1;
    //bool leftMouseWasDown = false;
    bool restartKeyWasDown = false;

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

        bool restartKeyDown = glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS;
        if (restartKeyDown && !restartKeyWasDown &&
            gameProgression.currentState != GameState::PLAYING)
        {
            gameProgression.resetForNewGame();
            resetPlayers();
            collectibles.clear();
            enemies.clear();
            enemyProjectiles.clear();
            enemyDeaths.clear();
            waveManager.reset();
            nextEnemyId = 1;
            //for (int i = 0; i < LANES; ++i)
                //lanes[i].isSelected = false;
            clearLaneSelection();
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

        // 2. Find the lane under the cursor (only if not hovering over cards)
        /*hoveredLane = -1;
        if (hoveredCard == -1) {
            for (int i = 0; i < LANES; ++i)
            {
                if (mouseX >= lanes[i].xStart &&
                    mouseX <= lanes[i].xEnd &&
                    mouseY >= lanes[i].yBottom &&
                    mouseY <= lanes[i].yTop)
                {
                    hoveredLane = i;
                    break;
                }
            }
        }
        */
        if (hoveredCard == -1)
            updateHoveredLane(mouseX, mouseY);
        else
            hoveredLane = -1;
        /*Handle Mouse Clicks for Card Selection& Troop Placement
        bool leftMouseDown =
            glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT)
            == GLFW_PRESS;
        bool clicked = consumeLeftClick();
        if (clicked && gameProgression.currentState == GameState::PLAYING)
        {
            if (hoveredCard != -1) {
                // Clicked Card -> Select Troop Card
                gameProgression.currentSelectedCard = gameProgression.cards[hoveredCard].type;
            }
            else if (hoveredLane != -1) {
                // Clicked Lane -> Try to buy & place selected troop
                if (gameProgression.currentSelectedCard != SelectedCard::NONE) {
                    SelectedCard cardToSpawn = gameProgression.currentSelectedCard;

                    if (gameProgression.tryPlacePlayer(cardToSpawn, hoveredLane)) {
                        PlayerType playerType = PlayerType::Melee;
                        if (cardToSpawn == SelectedCard::RANGED)
                            playerType = PlayerType::Ranged;
                        else if (cardToSpawn == SelectedCard::DEFENSE)
                            playerType = PlayerType::Defense;

                        spawnPlayer(playerType, hoveredLane);

                        lanes[hoveredLane].isSelected = true;
                        gameProgression.currentSelectedCard = SelectedCard::NONE; // Clear active selection
                    }
                }
                else {
                    // Toggle lane selection if no card is active
                    //lanes[hoveredLane].isSelected = !lanes[hoveredLane].isSelected;
                    toggleLane(hoveredLane);
                }
            }
        }*/
        // Handle Mouse Clicks for Card Selection & Troop Placement
        bool clicked = consumeLeftClick();      // always consume so old clicks don't pile up

        if (clicked && gameProgression.currentState == GameState::PLAYING)
        {
            if (hoveredCard != -1)
            {
                // Click on an unlocked card: buy + place in every selected lane
                placePlayersInSelectedLanes(gameProgression,
                    gameProgression.cards[hoveredCard].type);
            }
            else if (hoveredLane != -1)
            {
                toggleLane(hoveredLane);        // Tasks 1.8, 1.9, 1.10
            }
        }

        //leftMouseWasDown = leftMouseDown;

        if (gameProgression.currentState == GameState::PLAYING)
        {
            // MEMBER 3: Mark existing encounters before both systems move.
            const float enemyDt = std::clamp(dt, 0.0f, 0.05f);
            prepareEnemyEncounters(enemies);
            updatePlayerMeleeAttacks(enemies, enemyDt);
            updatePlayerRangedAttacks(enemies, enemyDt);
            update(enemyDt);

            gameProgression.addCoins(collectCollidingCollectibles(players));
            removeCollectedCollectibles();

            // MEMBER 3: GLM movement, projectiles, and automatic player combat.
            updateEnemies(enemies, enemyProjectiles, enemyDt);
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
                    spawnCollectible(death.position, death.lane, COLLECTIBLE_VALUE);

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

        // Draw the player's home-base boundary.
        drawRect(
            worldShaderProgram, worldVAO, worldVBO, colorLocation,
            HOME_BASE_EDGE_X - 0.04f, -0.85f, HOME_BASE_EDGE_X, 0.85f,
            //-0.90f, -0.85f, -0.86f, 0.85f,
            0.20f, 0.65f, 0.95f);

        // Draw the opposite boundary.
        drawRect(
            worldShaderProgram, worldVAO, worldVBO, colorLocation,
            ENEMY_ENTRY_X, -0.85f, ENEMY_ENTRY_X + 0.04f, 0.85f,
            //0.84f, -0.85f, 0.88f, 0.85f,
            0.90f, 0.35f, 0.25f);

        // Draw players on top of the world.
        for (const Collectible& collectible : collectibles)
        {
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

        // MEMBER 3: Draw enemies and projectiles using their own GLM shader.
        for (const Enemy& enemy : enemies)
            EnemyGraphics::drawEnemy(enemy);
        for (const EnemyProjectile& projectile : enemyProjectiles)
            EnemyGraphics::drawProjectile(projectile);

        // Member 4: Render Player Cards UI & Coin Balance Display
        renderMember4UI(worldShaderProgram, worldVAO, worldVBO, colorLocation, hoveredCard);

        glfwSwapBuffers(window);
    }

    // 7. Clean up graphics resources while the context still exists.
    EnemyGraphics::cleanup();
    cleanupPlayerGraphics();

    glDeleteBuffers(1, &worldVBO);
    glDeleteVertexArrays(1, &worldVAO);
    glDeleteProgram(worldShaderProgram);

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
