#pragma once

#include <glm/glm.hpp>
#include <vector>

// Game dimensions
constexpr int WIDTH = 1000;
constexpr int HEIGHT = 650;

constexpr int LANES = 3;
constexpr float LEFT = -0.82f;
constexpr float RIGHT = 0.90f;

// Task 2.1: Player types
enum class PlayerType {
    Melee,
    Ranged,
    Defense
};

// Task 2.2: Player states
enum class PlayerState {
    Moving,
    Attacking,
    Jumping,
    Ducking,
    Dead
};

// Tasks 2.1-2.2: Common player attributes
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

// Temporary enemy model until Member 3's system
struct Enemy {
    int id;
    int lane;
    glm::vec2 position;
    int health;
    float speed;
    bool alive = true;
};

// Shared game objects
extern std::vector<Player> players;
extern std::vector<Enemy> enemies;
extern int selectedLane;

// Game logic
float laneY(int lane);
void spawnMelee(int lane);
void update(float dt);

// Graphics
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
