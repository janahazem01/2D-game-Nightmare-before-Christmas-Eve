//
//#pragma once
//
//#include "lane.h"
//
//#include <glm/glm.hpp>
//#include <vector>
//
//// Player types
//enum class PlayerType {
//    Melee,
//    Ranged,
//    Defense
//};
//
//// Player states
//enum class PlayerState {
//    Moving,
//    Attacking,
//    Jumping,
//    Ducking,
//    Dead
//};
//
//// Player data
//struct Player {
//    int id;
//    PlayerType type;
//    int lane;
//    glm::vec2 position;
//    int health;
//    float speed;
//    PlayerState state;
//
//    float attackTimer = 0.0f;
//    float animationTime = 0.0f;
//    float actionTimer = 0.0f;
//};
//
//// Shared player data
//extern std::vector<Player> players;
//
//// Currently keyboard-selected lane (0, 1, or 2)
//extern int selectedLane;
//
//// Player logic
//void spawnMelee(int lane);
//void update(float dt);
//
//// Player graphics
//bool initializePlayerGraphics();
//void render();
//void cleanupPlayerGraphics();
//
//
//struct GLFWwindow;
//
//void keyCallback(
//    GLFWwindow* window,
//    int key,
//    int scancode,
//    int action,
//    int mods
//);


#pragma once

#include "lane.h"

#include <glm/glm.hpp>
#include <vector>

struct Enemy;
void updatePlayerMeleeAttacks(std::vector<Enemy>& enemies, float dt);

// Player types
enum class PlayerType {
    Melee,
    Ranged,
    Defense
};

// Player states
enum class PlayerState {
    Moving,
    Attacking,
    Jumping,
    Ducking,
    Dead
};

// Player data
struct Player {
    int id;
    PlayerType type;
    int lane;
    glm::vec2 position;
    int health;
    float speed;
    PlayerState state;

    float attackTimer = 0.0f;
    float animationTime = 0.0f;
    float actionTimer = 0.0f;
};

// Shared player data
extern std::vector<Player> players;

// Currently keyboard-selected lane (0, 1, or 2)
//extern int selectedLane;

// Player logic
void spawnPlayer(PlayerType type, int lane);
void spawnMelee(int lane);
void resetPlayers();
void update(float dt);

// Player graphics
bool initializePlayerGraphics();
void render();
void cleanupPlayerGraphics();

// Keyboard input
struct GLFWwindow;

void keyCallback(
    GLFWwindow* window,
    int key,
    int scancode,
    int action,
    int mods
);
