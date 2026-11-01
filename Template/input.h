#pragma once
#include "player.h"

enum class MovementState { Standing, Jumping, Ducking };   
MovementState movementStateOf(const Player& player); 
struct GLFWwindow;
extern int hoveredLane;                     
void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
void framebufferSizeCallback(GLFWwindow* window, int width, int height);
void applyViewport(int fbWidth, int fbHeight);         
void getMouseNDC(GLFWwindow* window, double& x, double& y);
void updateHoveredLane(double ndcX, double ndcY);       
bool consumeLeftClick();                                
void toggleLane(int lane);                              
void clearLaneSelection();