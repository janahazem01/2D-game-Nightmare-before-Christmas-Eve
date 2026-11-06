#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "input.h"
#include "lane.h"
#include "player.h"
#include "ProgressionManager.h"

extern ProgressionManager gameProgression;
int hoveredLane = -1;

static bool leftClickPending = false;
static int vpX = 0, vpY = 0, vpW = WIDTH, vpH = HEIGHT;   

void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    (void)window; (void)mods;
    if (button != GLFW_MOUSE_BUTTON_LEFT)
        return;
    if (action == GLFW_PRESS)
        leftClickPending = true;
}

bool consumeLeftClick() {
    bool clicked = leftClickPending;
    leftClickPending = false;
    return clicked;
}

void applyViewport(int fbWidth, int fbHeight) {
    if (fbWidth <= 0 || fbHeight <= 0) 
        return;
    vpX = 0;  vpY = 0;
    vpW = fbWidth;  vpH = fbHeight; 
    glViewport(vpX, vpY, vpW, vpH);
}
void framebufferSizeCallback(GLFWwindow* window, int width, int height) {
    (void)window;
    applyViewport(width, height);
}

void getMouseNDC(GLFWwindow* window, double& x, double& y) {
    double cx, cy;
    glfwGetCursorPos(window, &cx, &cy); 
    int winW, winH, fbW, fbH;
    glfwGetWindowSize(window, &winW, &winH);
    glfwGetFramebufferSize(window, &fbW, &fbH);
    if (winW <= 0 || winH <= 0 || vpW <= 0 || vpH <= 0)
    {
        x = y = -2.0; 
        return;
    }

    double px = cx * fbW / winW;
    double py = cy * fbH / winH;

    double viewportTop = fbH - vpY - vpH; 
    x = 2.0 * (px - vpX) / vpW - 1.0;
    y = 1.0 - 2.0 * (py - viewportTop) / vpH;
}

void updateHoveredLane(double ndcX, double ndcY) {
    hoveredLane = laneAtPoint(static_cast<float>(ndcX), static_cast<float>(ndcY));
}

void toggleLane(int lane) {
    if (lane < 0 || lane >= LANES)
        return;
    lanes[lane].isSelected = !lanes[lane].isSelected;
}

void clearLaneSelection() {
    for (int i = 0; i < LANES; ++i)
        lanes[i].isSelected = false;
}
constexpr float JUMP_DURATION = 0.55f;
constexpr float DUCK_DURATION = 0.45f;

MovementState movementStateOf(const Player& player) {
    if (player.state == PlayerState::Jumping) return MovementState::Jumping;
    if (player.state == PlayerState::Ducking) return MovementState::Ducking;
    return MovementState::Standing;
}

static void applyMovementCommand(PlayerState action, float duration) {
    for (Player& p : players)
    {
        if (p.health <= 0 || p.state == PlayerState::Dead)
            continue;
        if (p.lane < 0 || p.lane >= LANES || !lanes[p.lane].isSelected)
            continue;
        if (p.type == PlayerType::Defense)
            continue;
        if (p.state == PlayerState::Jumping || p.state == PlayerState::Ducking)
            continue;

        p.state = action;
        p.actionTimer = duration;
    }
}


void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    (void)scancode; (void)mods;
    if (action != GLFW_PRESS)
        return;

    if (key == GLFW_KEY_ESCAPE)
    {
        glfwSetWindowShouldClose(window, true);
        return;
    }

    if (gameProgression.currentState != GameState::PLAYING)
        return;

    if (key == GLFW_KEY_W || key == GLFW_KEY_UP)
    {
        applyMovementCommand(PlayerState::Jumping, JUMP_DURATION);
    }

    if (key == GLFW_KEY_S || key == GLFW_KEY_DOWN)
    {
        applyMovementCommand(PlayerState::Ducking, DUCK_DURATION);
    }

}