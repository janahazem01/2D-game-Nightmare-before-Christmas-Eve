#include "Enemy.h"
#include "player.h"
#include "lane.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace {
    constexpr float ENCOUNTER_DISTANCE = 0.105f;
    constexpr float PROJECTILE_HIT_DISTANCE = 0.055f;
    constexpr float MELEE_PLAYER_COOLDOWN = 0.70f;

    bool living(const Player& p) {
        return p.health > 0 && p.state != PlayerState::Dead;
    }

    void damagePlayer(Player& p, int amount) {
        if (!living(p) || amount <= 0) return;
        p.health = std::max(0, p.health - amount);
        if (p.health == 0) p.state = PlayerState::Dead;
    }

    Player* nearestPlayerInContact(const Enemy& e) {
        Player* nearest = nullptr;
        float best = ENCOUNTER_DISTANCE;
        for (Player& p : players) {
            if (!living(p) || p.lane != e.lane) continue;
            const float dx = std::abs(p.position.x - e.position.x);
            if (dx <= best) {
                best = dx;
                nearest = &p;
            }
        }
        return nearest;
    }
}

float enemyLaneY(int lane) {
    return laneY(lane); // Zero-based; authoritative Member 1 lane centers.
}

Enemy createEasyEnemy(int id, int lane, float x, float y) {
    Enemy e{};
    e.id = id; e.type = EnemyType::Easy; e.lane = lane;
    e.position = glm::vec2(x, y);
    e.health = e.maxHealth = 5;
    e.speed = 0.15f; e.damage = 1; e.attackCooldown = 1.5f;
    return e;
}

Enemy createMediumEnemy(int id, int lane, float x, float y) {
    Enemy e{};
    e.id = id; e.type = EnemyType::Medium; e.lane = lane;
    e.position = glm::vec2(x, y);
    e.health = e.maxHealth = 5;
    e.speed = 0.15f; e.damage = 1; e.attackCooldown = 1.8f;
    return e;
}

Enemy createHardEnemy(int id, int lane, float x, float y) {
    Enemy e{};
    e.id = id; e.type = EnemyType::Hard; e.lane = lane;
    e.position = glm::vec2(x, y);
    e.health = e.maxHealth = 7;
    e.speed = 0.28f; e.damage = 2; e.attackCooldown = 0.9f;
    return e;
}

Enemy spawnEnemy(EnemyType type, int id) {
    const int lane = std::rand() % LANES;
    const float x = lanes[lane].xEnd - 0.08f;
    const float y = enemyLaneY(lane);
    if (type == EnemyType::Easy) return createEasyEnemy(id, lane, x, y);
    if (type == EnemyType::Medium) return createMediumEnemy(id, lane, x, y);
    return createHardEnemy(id, lane, x, y);
}

void updateEnemy(Enemy& e, float dt) {
    if (e.state == EnemyState::Dead) return;
    if (e.health <= 0) { e.health = 0; e.state = EnemyState::Dead; return; }
    if (dt <= 0.0f) return;
    e.attackTimer += dt;
    if (e.attackAnimationTimer > 0.0f) {
        e.attackAnimationTimer = std::max(0.0f, e.attackAnimationTimer - dt);
        if (e.attackAnimationTimer == 0.0f) e.state = EnemyState::Moving;
    }
    if (!e.blockedByPlayer) {
        const glm::vec2 velocity(-e.speed, 0.0f);
        e.position += velocity * dt;
    }
}

void updateEnemies(std::vector<Enemy>& enemies,
    std::vector<EnemyProjectile>& projectiles, float dt) {
    for (Enemy& e : enemies) {
        updateEnemy(e, dt);
        if (e.state == EnemyState::Dead || e.type == EnemyType::Hard) continue;
        if (e.attackTimer < e.attackCooldown) continue;
        e.attackTimer -= e.attackCooldown;
        e.attackAnimationTimer = 0.20f;
        e.state = EnemyState::Attacking;
        EnemyProjectile p{};
        p.enemyId = e.id;
        p.lane = e.lane;
        p.highAttack = e.type == EnemyType::Easy;
        p.position = e.position + glm::vec2(-0.09f, p.highAttack ? 0.065f : -0.055f);
        p.velocity = glm::vec2(-0.34f, 0.0f);
        p.previousPosition = p.position;
        p.damage = e.damage;
        projectiles.push_back(p);
    }
}

void updateEnemyProjectiles(std::vector<EnemyProjectile>& projectiles, float dt) {
    for (EnemyProjectile& p : projectiles) {
        if (!p.active) continue;
        p.previousPosition = p.position;
        p.position += p.velocity * dt;
        if (p.position.x < -0.90f) p.active = false;
    }
    projectiles.erase(std::remove_if(projectiles.begin(), projectiles.end(),
        [](const EnemyProjectile& p) { return !p.active; }), projectiles.end());
}

bool damageEnemy(Enemy& e, int amount) {
    if (e.state == EnemyState::Dead || amount <= 0) return false;
    e.health = std::max(0, e.health - amount);
    if (e.health == 0) e.state = EnemyState::Dead;
    return true;
}

void prepareEnemyEncounters(std::vector<Enemy>& enemies) {
    for (Enemy& e : enemies) {
        e.blockedByPlayer = e.state != EnemyState::Dead &&
            nearestPlayerInContact(e) != nullptr;
    }
}

void resolveEnemyPlayerCombat(std::vector<Enemy>& enemies,
    std::vector<EnemyProjectile>& projectiles,
    float dt) {
    dt = std::clamp(dt, 0.0f, 0.05f);

    // Player.cpp moves players automatically. Correct their position at
    // encounters here, without changing its movement implementation.
    for (Enemy& e : enemies) {
        if (e.state == EnemyState::Dead) continue;
        Player* p = nearestPlayerInContact(e);
        if (!p) { e.blockedByPlayer = false; continue; }
        e.blockedByPlayer = true;
        // Keep the player on the left and enemy on the right.
        if (p->position.x > e.position.x - ENCOUNTER_DISTANCE)
            p->position.x = e.position.x - ENCOUNTER_DISTANCE;

        // Member 2 has a Melee player and no attack implementation yet.
        // Reuse its existing attackTimer for automatic close-range attacks.
        if (p->type == PlayerType::Melee) {
            p->attackTimer -= dt;
            if (p->attackTimer <= 0.0f) {
                damageEnemy(e, 1);
                p->attackTimer = MELEE_PLAYER_COOLDOWN;
            }
        }

        // Hard enemies use melee attacks, not projectiles.
        if (e.type == EnemyType::Hard && e.state != EnemyState::Dead &&
            e.attackTimer >= e.attackCooldown) {
            e.attackTimer -= e.attackCooldown;
            e.state = EnemyState::Attacking;
            e.attackAnimationTimer = 0.20f;
            damagePlayer(*p, e.damage);
        }
    }

    // High projectiles are avoided by ducking; low by jumping.
    for (EnemyProjectile& projectile : projectiles) {
        if (!projectile.active) continue;
        for (Player& p : players) {
            if (!living(p) || p.lane != projectile.lane) continue;
            // Swept horizontal collision: also catches shots that cross a player
            // between frames, rather than testing only the projectile endpoint.
            const float left = std::min(projectile.previousPosition.x, projectile.position.x)
                - PROJECTILE_HIT_DISTANCE;
            const float right = std::max(projectile.previousPosition.x, projectile.position.x)
                + PROJECTILE_HIT_DISTANCE;
            if (p.position.x < left || p.position.x > right)
                continue;
            const bool avoided = projectile.highAttack
                ? p.state == PlayerState::Ducking
                : p.state == PlayerState::Jumping;
            if (!avoided) damagePlayer(p, projectile.damage);
            projectile.active = false; // One projectile can hit or pass one target.
            break;
        }
    }
    projectiles.erase(std::remove_if(projectiles.begin(), projectiles.end(),
        [](const EnemyProjectile& p) { return !p.active; }), projectiles.end());

    // Member 2's renderer does not hide Dead players, so remove them from
    // its existing shared vector once defeated. No edits to player.cpp.
    players.erase(std::remove_if(players.begin(), players.end(),
        [](const Player& p) { return p.health <= 0 || p.state == PlayerState::Dead; }),
        players.end());
}

void removeDeadEnemies(std::vector<Enemy>& enemies,
    std::vector<EnemyDeathEvent>& deaths) {
    for (const Enemy& e : enemies) {
        if (e.state == EnemyState::Dead) {
            EnemyDeathEvent event{};
            event.id = e.id; event.type = e.type;
            event.lane = e.lane; event.position = e.position;
            deaths.push_back(event);
        }
    }
    enemies.erase(std::remove_if(enemies.begin(), enemies.end(),
        [](const Enemy& e) { return e.state == EnemyState::Dead; }), enemies.end());
}
