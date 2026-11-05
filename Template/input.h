#pragma once
#include "player.h"
struct GLFWwindow;

enum class MovementState { Standing, Jumping, Ducking };
MovementState movementStateOf(const Player& player);

extern int hoveredLane; //lane the mouse is over rn

//callbacks
void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
void framebufferSizeCallback(GLFWwindow* window, int width, int height);

void applyViewport(int fbWidth, int fbHeight);
void getMouseNDC(GLFWwindow* window, double& x, double& y);

void updateHoveredLane(double ndcX, double ndcY);
bool consumeLeftClick();
void toggleLane(int lane);
void clearLaneSelection();

void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);