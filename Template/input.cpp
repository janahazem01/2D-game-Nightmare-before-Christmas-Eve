#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "input.h"
#include "lane.h"
#include "player.h"
#include "ProgressionManager.h"

extern ProgressionManager gameProgression;   
int hoveredLane = -1;

static bool leftClickPending = false;
const float jumpDuration = 0.55f;
const float duckDuration = 0.45f;

//the callback only records the event the game loop decides what to do 
void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods){
    if (button != GLFW_MOUSE_BUTTON_LEFT)
        return;
    if (action == GLFW_PRESS)
        leftClickPending = true;
}

bool consumeLeftClick(){
    bool clicked = leftClickPending;
    leftClickPending = false;
    return clicked;
}
void applyViewport(int fbWidth, int fbHeight) {
    if (fbWidth <= 0 || fbHeight <= 0) //window minimized
        return;
    glViewport(0, 0, fbWidth, fbHeight);
}
void framebufferSizeCallback(GLFWwindow* window, int width, int height){
    applyViewport(width, height);
}

void getMouseNDC(GLFWwindow* window, double& x, double& y){
    double mouseX, mouseY;
    glfwGetCursorPos(window, &mouseX, &mouseY);

    int windowWidth, windowHeight;
    glfwGetWindowSize(window, &windowWidth, &windowHeight);

    if (windowWidth <= 0 || windowHeight <= 0){
        x = -2.0; //outside the screen so nothing gets hovered 
        y = -2.0;
        return;
    }
    x = (2.0 * mouseX) / windowWidth - 1.0; //width for x
    y = 1.0 - (2.0 * mouseY) / windowHeight; //height y flipped
}

void updateHoveredLane(double ndcX, double ndcY) {
    hoveredLane = laneAtPoint((float)ndcX, (float)ndcY);
}

void toggleLane(int lane){
    if (lane < 0 || lane >= LANES)
        return;
    lanes[lane].isSelected = !lanes[lane].isSelected;
}

void clearLaneSelection(){
    for (int i = 0; i < LANES; ++i)
        lanes[i].isSelected = false;
}

//the player system reads the state through this func
MovementState movementStateOf(const Player& player){
    if (player.state == PlayerState::Jumping) return MovementState::Jumping;
    if (player.state == PlayerState::Ducking) return MovementState::Ducking;
    return MovementState::Standing;
}

void applyMovementCommand(PlayerState action, float duration) {
    for (int i = 0; i < (int)players.size(); i++)
    {
        Player& p = players[i];
        if (p.health <= 0 || p.state == PlayerState::Dead)
            continue;
        if (p.lane < 0 || p.lane >= LANES)
            continue;
        if (!lanes[p.lane].isSelected)// only selected lanes
            continue;
        if (p.type == PlayerType::Defense)//defense doesnt jump or duck
            continue;
        if (p.state == PlayerState::Jumping || p.state == PlayerState::Ducking)
            continue;// already doing one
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

    // Jump using W or UP arrow
    if (key == GLFW_KEY_W || key == GLFW_KEY_UP)
    {
        applyMovementCommand(PlayerState::Jumping, jumpDuration);
    }

    // Duck using S or DOWN arrow
    if (key == GLFW_KEY_S || key == GLFW_KEY_DOWN)
    {
        applyMovementCommand(PlayerState::Ducking, duckDuration);
    }

}

