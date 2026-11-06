
#pragma once

#include <GLFW/glfw3.h>
#include "player.h"

// Movement states
enum class MovementState
{
    Standing,
    Jumping,
    Ducking
};

// Currently hovered lane
extern int hoveredLane;

// Mouse input
void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods);

bool consumeLeftClick();

// Viewport
void applyViewport(int x, int y, int width, int height);

void framebufferSizeCallback(GLFWwindow* window, int width, int height);

// Mouse coordinates
void getMouseNDC(GLFWwindow* window, double& x, double& y);

// Lane selection
void updateHoveredLane(double ndcX, double ndcY);

void toggleLane(int lane);

void clearLaneSelection();

// Player movement
MovementState movementStateOf(const Player& player);

// Keyboard input
void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
