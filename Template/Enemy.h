#pragma once
#include <glm/glm.hpp>
#include <vector>

// All lane indices are 0, 1, 2, matching lane.h and player.h.
enum class EnemyType { Easy, Medium, Hard };
enum class EnemyState { Moving, Attacking, Dead };

struct Enemy {
    int id = 0;
    EnemyType type = EnemyType::Easy;
    EnemyState state = EnemyState::Moving;
    int lane = 0;
    glm::vec2 position{ 0.0f, 0.0f };
    int health = 5;
    int maxHealth = 5;
    float speed = 0.15f;
    int damage = 1;
    float attackTimer = 0.0f;
    float attackCooldown = 1.5f;
    float attackAnimationTimer = 0.0f;
    bool blockedByPlayer = false;
};

struct EnemyProjectile {
    int enemyId = 0;
    int lane = 0;
    glm::vec2 position{ 0.0f, 0.0f };
    glm::vec2 velocity{ -0.34f, 0.0f };
    glm::vec2 previousPosition{ 0.0f, 0.0f };
    int damage = 1;
    bool highAttack = true;
    bool active = true;
};

struct EnemyDeathEvent {
    int id = 0;
    EnemyType type = EnemyType::Easy;
    int lane = 0;
    glm::vec2 position{ 0.0f, 0.0f };
};

Enemy createEasyEnemy(int id, int lane, float x, float y);
Enemy createMediumEnemy(int id, int lane, float x, float y);
Enemy createHardEnemy(int id, int lane, float x, float y);
float enemyLaneY(int lane);
Enemy spawnEnemy(EnemyType type, int id);
void updateEnemy(Enemy& enemy, float dt);
void updateEnemies(std::vector<Enemy>& enemies,
    std::vector<EnemyProjectile>& projectiles, float dt);
void updateEnemyProjectiles(std::vector<EnemyProjectile>& projectiles, float dt);
bool damageEnemy(Enemy& enemy, int amount);
void removeDeadEnemies(std::vector<Enemy>& enemies,
    std::vector<EnemyDeathEvent>& deaths);

// Member 3 integration: accesses the existing players vector; does not
// change player.h, player.cpp, lane files or ProgressionManager.
void prepareEnemyEncounters(std::vector<Enemy>& enemies);
void resolveEnemyPlayerCombat(std::vector<Enemy>& enemies,
    std::vector<EnemyProjectile>& projectiles,
    float dt);
