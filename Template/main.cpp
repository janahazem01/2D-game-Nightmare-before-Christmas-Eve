#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <string>
#include <vector>
#include "lane.h"
#include "player.h"
#include "Collectible.h"
#include "WaveManager.h"
#include "TextRenderer.h"
#include "Cutscene.h"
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

#include "ui.h"
#include "menus.h"

ProgressionManager gameProgression;
TextRenderer textRenderer;

void gameKeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if (key == GLFW_KEY_ESCAPE)
        return;

    if (gameProgression.currentState == GameState::PLAYING)
        keyCallback(window, key, scancode, action, mods);
}

int main()
{
    if (!glfwInit()) { return -1; }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "Nightmare before Christmas Eve", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create GLFW window.\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
        std::cerr << "Failed to initialize GLAD.\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    int fbW, fbH;
    glfwGetFramebufferSize(window, &fbW, &fbH);
    applyViewport(fbW, fbH);
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    glfwSetMouseButtonCallback(window, mouseButtonCallback);

    GLuint worldShaderProgram = createWorldShaderProgram();
    if (worldShaderProgram == 0) {
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    GLint colorLocation = glGetUniformLocation(worldShaderProgram, "uColor");

    GLuint worldVAO;
    GLuint worldVBO;
    glGenVertexArrays(1, &worldVAO);
    glGenBuffers(1, &worldVBO);
    glBindVertexArray(worldVAO);
    glBindBuffer(GL_ARRAY_BUFFER, worldVBO);
    glBufferData(GL_ARRAY_BUFFER, 36 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    if (!initializePlayerGraphics()) {
        std::cerr << "Failed to initialize player graphics.\n";
        glDeleteBuffers(1, &worldVBO);
        glDeleteVertexArrays(1, &worldVAO);
        glDeleteProgram(worldShaderProgram);
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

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

    std::srand((unsigned)std::time(nullptr));
    std::vector<Enemy> enemies;
    std::vector<EnemyProjectile> enemyProjectiles;
    std::vector<EnemyDeathEvent> enemyDeaths;
    int nextEnemyId = 1;
    WaveManager waveManager;

    glfwSetKeyCallback(window, gameKeyCallback);

    const float backgroundR = 0.08f;
    const float backgroundG = 0.10f;
    const float backgroundB = 0.14f;

    const float laneR = 0.58f;
    const float laneG = 0.73f;
    const float laneB = 0.84f;


    const float hoverR = 0.30f;
    const float hoverG = 0.52f;
    const float hoverB = 0.72f;



    const float selectedR = 0.30f;
    const float selectedG = 0.74f;
    const float selectedB = 0.57f;


    int hoveredCard = -1;
    bool restartKeyWasDown = false;
    bool escapeWasDown = false;
    bool hasActiveGame = false;
    MenuPage menuPage = MenuPage::MAIN;

    std::string placementErrorMessage;
    float placementErrorTimer = 0.0f;

    auto resetGame = [&]() {
        gameProgression.resetForNewGame();
        resetPlayers();
        resetRangedArrows();
        cancelDefensePlacement();
        collectibles.clear();
        enemies.clear();
        enemyProjectiles.clear();
        enemyDeaths.clear();
        waveManager.reset();
        nextEnemyId = 1;
        clearLaneSelection();
        hasActiveGame = true;
        placementErrorMessage.clear();
        placementErrorTimer = 0.0f;
        };

    double previousTime = glfwGetTime();

    std::cout << "Controls:\n"
        << "  Click a lane: select / deselect it (several allowed)\n"
        << "  Click an unlocked card: place that troop in every selected lane\n"
        << "  W / UP: jump (selected lanes)\n"
        << "  S / DOWN: duck (selected lanes)\n"
        << "  R: restart after win or loss\n"
        << "  ESC: pause / menu / exit\n";

    while (!glfwWindowShouldClose(window))
    {
        double currentTime = glfwGetTime();

        float dt = (float)(currentTime - previousTime);
        previousTime = currentTime;

        if (placementErrorTimer > 0.0f)
        {
            placementErrorTimer -= dt;
            if (placementErrorTimer <= 0.0f)
            {
                placementErrorTimer = 0.0f;
                placementErrorMessage.clear();
            }
        }

        glfwPollEvents();

        const bool escapeDown = glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS;
        if (escapeDown && !escapeWasDown) {
            if (gameProgression.currentState == GameState::CUTSCENE) {
            }
            else if (gameProgression.currentState == GameState::PLAYING) {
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

        double mouseX;
        double mouseY;

        getMouseNDC(window, mouseX, mouseY);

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

        if (hoveredCard == -1)
            updateHoveredLane(mouseX, mouseY);
        else
            hoveredLane = -1;

        const bool clicked = consumeLeftClick();
        if (clicked && gameProgression.currentState != GameState::CUTSCENE) {
            if (gameProgression.currentState != GameState::PLAYING) {
                const MenuCommand command = getMenuCommandAt(
                    gameProgression.currentState, menuPage, hasActiveGame,
                    mouseX, mouseY);

                switch (command) {
                case MenuCommand::PLAY:
                    if (gameProgression.currentState == GameState::LOST || gameProgression.currentState == GameState::WIN) {
                        resetGame();
                    }
                    else {
                        gameProgression.currentState = GameState::CUTSCENE;
                        startCutscene();
                    }
                    menuPage = MenuPage::MAIN;
                    break;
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
                finishDefensePlacement((float)mouseX,
                    (float)mouseY);
            }
            else if (hoveredCard != -1)
            {
                int selectedLaneCount = 0;
                for (int i = 0; i < LANES; ++i)
                {
                    if (lanes[i].isSelected)
                        ++selectedLaneCount;
                }

                if (selectedLaneCount > 1)
                {
                    placementErrorMessage = "Select only one lane to place a player.";
                    placementErrorTimer = 2.5f;
                    std::cout << placementErrorMessage << std::endl;
                }
                else
                {
                    placePlayersInSelectedLanes(gameProgression,
                        gameProgression.cards[hoveredCard].type);
                }
            }
            else if (hoveredLane != -1)
            {
                toggleLane(hoveredLane);
            }
        }

        if (gameProgression.currentState == GameState::PLAYING)
        {
            const float enemyDt = std::clamp(dt, 0.0f, 0.05f);
            update(enemyDt, enemies);
            updateEnemies(enemies, enemyProjectiles, enemyDt);
            prepareEnemyEncounters(enemies);
            updatePlayerMeleeAttacks(enemies, enemyDt);
            updatePlayerRangedAttacks(enemies, enemyDt);

            gameProgression.addCoins(collectCollidingCollectibles(players));
            removeCollectedCollectibles();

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
        if (gameProgression.currentState == GameState::CUTSCENE && cutsceneFinished())
        {
            resetGame();
        }

        if (gameProgression.currentState == GameState::PLAYING)
            enforceLaneLocks(enemies);

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        drawRect(worldShaderProgram, worldVAO, worldVBO, colorLocation, -1.0f, -1.0f, 1.0f, 1.0f, backgroundR, backgroundG, backgroundB);

        if (gameProgression.currentState == GameState::CUTSCENE)
        {
            drawCutscene(worldShaderProgram, worldVAO, worldVBO, colorLocation, textRenderer);
            glfwSwapBuffers(window);
            continue;
        }

        if (gameProgression.currentState != GameState::PLAYING) {
            renderChristmasMenu(worldShaderProgram, worldVAO, worldVBO, colorLocation, gameProgression.currentState, menuPage, hasActiveGame, mouseX, mouseY);
            glfwSwapBuffers(window);
            continue;
        }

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

            if (lanes[i].isSelected)
            {
                drawRect(worldShaderProgram, worldVAO, worldVBO, colorLocation, lanes[i].xStart, lanes[i].yBottom, lanes[i].xStart + 0.025f, lanes[i].yTop, 0.95f, 0.65f, 0.20f);
            }
        }

        drawStonePath(worldShaderProgram, worldVAO, worldVBO, colorLocation, -0.98f, homeBaseEdgeX - 0.04f, lanes[LANES - 1].yBottom, lanes[0].yTop);

        drawChristmasHomeBase(worldShaderProgram, worldVAO, worldVBO, colorLocation);

        drawSnowbank(worldShaderProgram, worldVAO, worldVBO, colorLocation, homeBaseEdgeX, enemyEntryX, lanes[0].yTop, true);
        for (int i = 1; i < LANES; ++i) {
            drawSnowbank(worldShaderProgram, worldVAO, worldVBO, colorLocation, homeBaseEdgeX, enemyEntryX, lanes[i].yTop, true);
        }
        drawSnowbank(worldShaderProgram, worldVAO, worldVBO, colorLocation, homeBaseEdgeX, enemyEntryX, lanes[LANES - 1].yBottom, false);

        drawTopFence(worldShaderProgram, worldVAO, worldVBO, colorLocation, homeBaseEdgeX, enemyEntryX);

        drawRect(worldShaderProgram, worldVAO, worldVBO, colorLocation, homeBaseEdgeX - 0.04f, lanes[LANES - 1].yBottom, homeBaseEdgeX, lanes[0].yTop + 0.10f, 0.20f, 0.65f, 0.95f);

        drawRect(worldShaderProgram, worldVAO, worldVBO, colorLocation, enemyEntryX, lanes[LANES - 1].yBottom, enemyEntryX + 0.04f, lanes[0].yTop + 0.10f, 0.90f, 0.35f, 0.25f);

        for (const Collectible& collectible : collectibles)
        {
            const float x = collectible.position.x;
            const float y = collectible.position.y + 0.055f;
            drawRect(worldShaderProgram, worldVAO, worldVBO, colorLocation, x - 0.025f, y - 0.025f, x + 0.025f, y + 0.025f, 1.0f, 0.72f, 0.08f);
            drawRect(worldShaderProgram, worldVAO, worldVBO, colorLocation, x - 0.008f, y - 0.020f, x + 0.008f, y + 0.020f, 1.0f, 0.90f, 0.38f);
        }

        render();

        if (isDefensePlacementPending())
        {
            int lane = pendingDefenseLane();
            if (lane >= 0 && lane < LANES &&
                mouseX >= lanes[lane].xStart && mouseX <= lanes[lane].xEnd &&
                mouseY >= lanes[lane].yBottom && mouseY < lanes[lane].yTop)
            {
                const float previewX = (float)mouseX;
                const float previewY = laneY(lane);
                drawRect(worldShaderProgram, worldVAO, worldVBO, colorLocation, previewX - 0.035f, previewY - 0.035f, previewX + 0.035f, previewY + 0.035f, 0.95f, 0.75f, 0.20f);
            }
        }

        for (const Enemy& enemy : enemies)
            EnemyGraphics::drawEnemy(enemy);
        for (const EnemyProjectile& projectile : enemyProjectiles)
            EnemyGraphics::drawProjectile(projectile);

        renderMember4UI(worldShaderProgram, worldVAO, worldVBO, colorLocation, hoveredCard, waveManager.currentWave);

        if (placementErrorTimer > 0.0f && !placementErrorMessage.empty())
        {
            drawRect(worldShaderProgram, worldVAO, worldVBO, colorLocation, -0.58f, -0.90f, 0.58f, -0.75f, 0.08f, 0.10f, 0.14f);
            textRenderer.renderText(placementErrorMessage, 225.0f, 46.0f, 0.40f, glm::vec3(1.0f, 0.30f, 0.30f));
        }

        glfwSwapBuffers(window);
    }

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

