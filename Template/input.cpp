
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "input.h"
#include "lane.h"
#include "player.h"
#include "ProgressionManager.h"

extern ProgressionManager gameProgression;

int hoveredLane = -1;

static bool isMousePressed = false;
static bool leftClickPending = false;

static int vpX = 0;
static int vpY = 0;
static int vpW = WIDTH;
static int vpH = HEIGHT;

// Mouse callback - Lab 3
void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods)
{
    if (button != GLFW_MOUSE_BUTTON_LEFT)
        return;

    if (action == GLFW_PRESS)
    {
        isMousePressed = true;
        leftClickPending = true;
    }
    else if (action == GLFW_RELEASE)
    {
        isMousePressed = false;
    }
}

// Check if the mouse was clicked
bool consumeLeftClick()
{
    bool clicked = leftClickPending;
    leftClickPending = false;
    return clicked;
}

// Update the viewport
void applyViewport(int x, int y, int width, int height)
{
    if (width <= 0 || height <= 0)
        return;

    vpX = x;
    vpY = y;
    vpW = width;
    vpH = height;

    glViewport(x, y, width, height);
}

// Window resize callback
void framebufferSizeCallback(GLFWwindow* window, int width, int height)
{
    applyViewport(0, 0, width, height);
}

// Convert mouse position to OpenGL coordinates
void getMouseNDC(GLFWwindow* window, double& x, double& y)
{
    double mouseX, mouseY;

    glfwGetCursorPos(window, &mouseX, &mouseY);

    int winW, winH;
    int fbW, fbH;

    glfwGetWindowSize(window, &winW, &winH);
    glfwGetFramebufferSize(window, &fbW, &fbH);

    if (winW <= 0 || winH <= 0 || vpW <= 0 || vpH <= 0)
    {
        x = -2.0;
        y = -2.0;
        return;
    }

    double px = mouseX * fbW / winW;
    double py = mouseY * fbH / winH;

    double viewportTop = fbH - vpY - vpH;

    x = 2.0 * (px - vpX) / vpW - 1.0;
    y = 1.0 - 2.0 * (py - viewportTop) / vpH;
}

// Find the lane under the mouse
void updateHoveredLane(double ndcX, double ndcY)
{
    hoveredLane = laneAtPoint((float)ndcX, (float)ndcY);
}

// Select or deselect a lane
void toggleLane(int lane)
{
    if (lane < 0 || lane >= LANES)
        return;

    lanes[lane].isSelected = !lanes[lane].isSelected;
}

// Deselect all lanes
void clearLaneSelection()
{
    for (int i = 0; i < LANES; i++)
    {
        lanes[i].isSelected = false;
    }
}

// Movement durations
const float JUMP_DURATION = 0.55f;
const float DUCK_DURATION = 0.45f;

// Get the movement state of a player
MovementState movementStateOf(const Player& player)
{
    if (player.state == PlayerState::Jumping)
        return MovementState::Jumping;

    if (player.state == PlayerState::Ducking)
        return MovementState::Ducking;

    return MovementState::Standing;
}

// Apply jump or duck to players in selected lanes
static void applyMovementCommand(PlayerState action, float duration)
{
    for (Player& p : players)
    {
        if (p.health <= 0 || p.state == PlayerState::Dead)
            continue;

        if (p.lane < 0 || p.lane >= LANES)
            continue;

        if (lanes[p.lane].isSelected == false)
            continue;

        // Defense players cannot jump or duck
        if (p.type == PlayerType::Defense)
            continue;

        // Do not restart an action already happening
        if (p.state == PlayerState::Jumping ||
            p.state == PlayerState::Ducking)
            continue;

        p.state = action;
        p.actionTimer = duration;
    }
}

// Keyboard callback - Lab 3
void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, true);
        return;
    }

    if (action != GLFW_PRESS)
        return;

    if (gameProgression.currentState != GameState::PLAYING)
        return;

    // W or UP arrow -> Jump
    if (key == GLFW_KEY_W || key == GLFW_KEY_UP)
    {
        applyMovementCommand(PlayerState::Jumping, JUMP_DURATION);
    }

    // S or DOWN arrow -> Duck
    if (key == GLFW_KEY_S || key == GLFW_KEY_DOWN)
    {
        applyMovementCommand(PlayerState::Ducking, DUCK_DURATION);
    }
}
