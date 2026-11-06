
#include "menus.h"
#include "ui.h"
#include "lane.h"
#include "TextRenderer.h"
#include <vector>
#include <string>

extern TextRenderer textRenderer;

struct MenuButton {
    const char* label;
    MenuCommand command;
    float centerY;
    bool enabled;
};

std::vector<MenuButton> getMenuButtons(GameState state, MenuPage page, bool hasActiveGame)
{
    if (page != MenuPage::MAIN)
        return { { "BACK", MenuCommand::BACK, -0.38f, true } };

    if (state == GameState::PAUSED)
        return {
            { "CONTINUE", MenuCommand::CONTINUE, 0.20f, true },
            { "RESTART", MenuCommand::NEW_GAME, 0.00f, true },
            { "MAIN MENU", MenuCommand::MAIN_MENU, -0.20f, true }
    };

    if (state == GameState::LOST || state == GameState::WIN)
        return {
            { "PLAY AGAIN", MenuCommand::PLAY, 0.20f, true },
            { "MAIN MENU", MenuCommand::MAIN_MENU, 0.00f, true },
            { "EXIT", MenuCommand::EXIT, -0.20f, true }
    };

    return {
        { "START", MenuCommand::PLAY, 0.15f, true },
        { "EXIT", MenuCommand::EXIT, -0.15f, true }
    };
}

void renderChristmasMenu(GLuint shaderProgram, GLuint VAO, GLuint VBO, GLint colorLocation, GameState state, MenuPage page, bool hasActiveGame, double mouseX, double mouseY)
{
    drawRect(shaderProgram, VAO, VBO, colorLocation, -1.0f, -1.0f, 1.0f, -0.76f, 0.72f, 0.86f, 0.94f);
    drawRect(shaderProgram, VAO, VBO, colorLocation, -1.0f, -0.76f, 1.0f, -0.72f, 0.92f, 0.97f, 1.0f);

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
        drawRect(shaderProgram, VAO, VBO, colorLocation, flake[0] - 0.008f, flake[1] - 0.008f, flake[0] + 0.008f, flake[1] + 0.008f, 0.85f, 0.95f, 1.0f);
    }

    drawRect(shaderProgram, VAO, VBO, colorLocation, -0.31f, -0.50f, 0.31f, 0.78f, 0.035f, 0.12f, 0.13f, 0.96f);
    drawRect(shaderProgram, VAO, VBO, colorLocation, -0.31f, 0.74f, 0.31f, 0.78f, 0.78f, 0.12f, 0.17f);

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

    textRenderer.renderText(heading, WIDTH * 0.5f - static_cast<float>(heading.size()) * 8.0f, 474.0f, 0.62f, glm::vec3(0.92f, 0.97f, 1.0f));

    if (page == MenuPage::OPTIONS) {
        textRenderer.renderText("Click cards and lanes to deploy", 266.0f, 365.0f, 0.28f, glm::vec3(0.78f, 0.88f, 0.90f));
        textRenderer.renderText("W / UP: jump     S / DOWN: duck", 270.0f, 334.0f, 0.26f, glm::vec3(0.78f, 0.88f, 0.90f));
        textRenderer.renderText("ESC: pause or return to menu", 274.0f, 304.0f, 0.26f, glm::vec3(0.78f, 0.88f, 0.90f));
    }
    else if (page == MenuPage::CREDITS) {
        textRenderer.renderText("Computer Graphics Project", 276.0f, 365.0f, 0.29f, glm::vec3(0.78f, 0.88f, 0.90f));
        textRenderer.renderText("Winter Village Defense", 292.0f, 333.0f, 0.29f, glm::vec3(0.78f, 0.88f, 0.90f));
    }
    else if (state == GameState::MAIN_MENU) {
        textRenderer.renderText("Protect the winter village", 286.0f, 438.0f, 0.28f, glm::vec3(0.68f, 0.83f, 0.88f));
    }

    const std::vector<MenuButton> buttons = getMenuButtons(state, page, hasActiveGame);

    for (const MenuButton& button : buttons) {
        const bool hovered = mouseX >= -0.23 && mouseX <= 0.23 && mouseY >= button.centerY - 0.065f && mouseY <= button.centerY + 0.065f;

        const float r = !button.enabled ? 0.20f : (hovered ? 0.78f : 0.08f);
        const float g = !button.enabled ? 0.24f : (hovered ? 0.52f : 0.36f);
        const float b = !button.enabled ? 0.25f : (hovered ? 0.12f : 0.24f);

        drawRect(shaderProgram, VAO, VBO, colorLocation, -0.24f, button.centerY - 0.065f, 0.24f, button.centerY + 0.065f, 0.83f, 0.68f, 0.30f);
        drawRect(shaderProgram, VAO, VBO, colorLocation, -0.225f, button.centerY - 0.050f, 0.225f, button.centerY + 0.050f, r, g, b);

        const std::string label = button.label;
        const glm::vec3 labelColor = button.enabled ? glm::vec3(0.96f, 0.98f, 0.96f) : glm::vec3(0.58f, 0.65f, 0.65f);

        textRenderer.renderText(label, WIDTH * 0.5f - static_cast<float>(label.size()) * 5.0f, (button.centerY + 1.0f) * HEIGHT * 0.5f - 9.0f, 0.34f, labelColor);
    }
}

MenuCommand getMenuCommandAt(GameState state, MenuPage page, bool hasActiveGame, double mouseX, double mouseY)
{
    if (mouseX < -0.23 || mouseX > 0.23)
        return MenuCommand::NONE;

    for (const MenuButton& button : getMenuButtons(state, page, hasActiveGame)) {
        if (button.enabled && mouseY >= button.centerY - 0.065f && mouseY <= button.centerY + 0.065f)
            return button.command;
    }

    return MenuCommand::NONE;
}
