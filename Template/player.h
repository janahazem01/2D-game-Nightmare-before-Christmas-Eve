#pragma once
#include "lane.h"
#include <glm/glm.hpp>
#include <vector>

struct Enemy;
struct GLFWwindow;
//void updatePlayerMeleeAttacks(std::vector<Enemy>& enemies, float dt);

enum class PlayerType { Melee, Ranged, Defense };
enum class PlayerState { Moving, Attacking, Jumping, Ducking, Dead };

struct Player {
    int id;
    int lane;
    glm::vec2 position;
    int health;
    float speed;
    PlayerState state;
    PlayerType type;
    float attackTimer = 0.0f;
    float animationTime = 0.0f;
    float actionTimer = 0.0f;
};
extern std::vector<Player> players;
extern int selectedLane;

void spawnPlayer(PlayerType type, int lane);
//void spawnMelee(int lane);
void resetPlayers();
void update(float dt);
void update(float dt, const std::vector<Enemy>& enemies);
bool initializePlayerGraphics();
void render();
//void renderDefensePreview(int lane, float x);
void cleanupPlayerGraphics();
void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
