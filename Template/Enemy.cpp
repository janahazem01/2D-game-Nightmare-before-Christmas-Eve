
#include "Enemy.h"
#include "player.h"
#include "lane.h"
#include "Collision.h"
#include <cstdlib>
#include <iostream>

namespace {
    const float PROJECTILE_HIT_DISTANCE = 0.055f;

    bool living(const Player& p) {
        if (p.health <= 0) return false;
        if (p.state == PlayerState::Dead) return false;
        return true;
    }

    void damagePlayer(Player& p, int amount) {
        if (living(p) == false || amount <= 0) return;

        p.health -= amount;
        if (p.health <= 0) {
            p.health = 0;
            p.state = PlayerState::Dead;
        }
    }

    Player* nearestPlayerAtX(const Enemy& e, float enemyX)
    {
        Player* nearest = NULL;
        float best = 1000.0f;

        for (Player& p : players)
        {
            if (!living(p))
                continue;

            if (p.lane != e.lane)
                continue;

            glm::vec2 enemyPosition(enemyX, e.position.y);

            if (charactersCollide(p.position, enemyPosition))
            {
                float distance = p.position.x - enemyX;

                if (distance < 0.0f)
                    distance = -distance;

                if (distance < best)
                {
                    best = distance;
                    nearest = &p;
                }
            }
        }

        return nearest;
    }
}

Enemy createEasyEnemy(int id, int lane, float x, float y) {
    Enemy e;
    e.id = id;
    e.type = EnemyType::Easy;
    e.lane = lane;
    e.position = glm::vec2(x, y);
    e.health = 5;
    e.maxHealth = 5;
    e.speed = 0.1f;
    e.attackCooldown = 2.0f;
    return e;
}

Enemy createMediumEnemy(int id, int lane, float x, float y) {
    Enemy e;
    e.id = id;
    e.type = EnemyType::Medium;
    e.lane = lane;
    e.position = glm::vec2(x, y);
    e.health = 5;
    e.maxHealth = 5;
    e.speed = 0.1f;
    e.attackCooldown = 2.0f;
    return e;
}

Enemy createHardEnemy(int id, int lane, float x, float y) {
    Enemy e;
    e.id = id;
    e.type = EnemyType::Hard;
    e.lane = lane;
    e.position = glm::vec2(x, y);
    e.health = 7;
    e.maxHealth = 7;
    e.speed = 0.2f;
    e.attackCooldown = 2.0f;
    return e;
}

Enemy spawnEnemy(EnemyType type, int id) {
    int lane = rand() % LANES;
    float x = lanes[lane].xEnd - 0.08f;
    float y = laneY(lane);

    if (type == EnemyType::Easy) return createEasyEnemy(id, lane, x, y);
    if (type == EnemyType::Medium) return createMediumEnemy(id, lane, x, y);
    return createHardEnemy(id, lane, x, y);
}

void updateEnemy(Enemy& e, float dt)
{
    if (e.state == EnemyState::Dead)
        return;

    if (e.health <= 0)
    {
        e.health = 0;
        e.state = EnemyState::Dead;
        return;
    }

    if (dt <= 0.0f)
        return;

    e.attackTimer += dt;

    if (e.attackAnimationTimer > 0.0f)
    {
        e.attackAnimationTimer -= dt;

        if (e.attackAnimationTimer <= 0.0f)
        {
            e.attackAnimationTimer = 0.0f;
            e.state = EnemyState::Moving;
        }
    }

    Player* contact = nearestPlayerAtX(e, e.position.x);

    if (contact != NULL)
    {
        e.blockedByPlayer = true;
        return;
    }

    float nextX = e.position.x - e.speed * dt;

    contact = nearestPlayerAtX(e, nextX);

    if (contact != NULL)
    {
        e.blockedByPlayer = true;

        if (e.type == EnemyType::Hard)
            e.position.x = nextX;

        return;
    }

    e.blockedByPlayer = false;
    e.position.x = nextX;
}

void updateEnemies(std::vector<Enemy>& enemies, std::vector<EnemyProjectile>& projectiles, float dt) {
    for (Enemy& e : enemies) {
        updateEnemy(e, dt);
        if (e.state == EnemyState::Dead || e.type == EnemyType::Hard) continue;
        if (e.attackTimer < e.attackCooldown) continue;

        e.attackTimer -= e.attackCooldown;
        e.state = EnemyState::Attacking;
        e.attackAnimationTimer = 0.20f;

        EnemyProjectile p;
        p.enemyId = e.id;
        p.lane = e.lane;
        p.position.x = e.position.x - 0.09f;

        if (e.type == EnemyType::Easy)
        {
            p.highAttack = true;
            p.position.y = e.position.y + 0.10f;
        }
        else
        {
            p.highAttack = false;
            p.position.y = e.position.y - 0.08f;
        }

        p.velocity.x = -0.34f;
        p.velocity.y = 0.0f;
        p.previousPosition = p.position;

        projectiles.push_back(p);
    }
}

void updateEnemyProjectiles(std::vector<EnemyProjectile>& projectiles, float dt) {
    if (dt <= 0.0f) return;

    for (EnemyProjectile& projectile : projectiles)
    {
        if (projectile.active == false)
            continue;

        projectile.previousPosition = projectile.position;
        projectile.position.x += projectile.velocity.x * dt;

        if (projectile.position.x < -0.90f)
            projectile.active = false;
    }

    std::vector<EnemyProjectile> activeProjectiles;

    for (const EnemyProjectile& projectile : projectiles) {
        if (projectile.active)
            activeProjectiles.push_back(projectile);
    }

    projectiles = activeProjectiles;
}

bool damageEnemy(Enemy& e, int amount) {
    if (e.state == EnemyState::Dead || e.health <= 0 || amount <= 0) return false;

    e.health -= amount;

    if (e.health <= 0) {
        e.health = 0;
        e.state = EnemyState::Dead;
    }

    return true;
}

void prepareEnemyEncounters(std::vector<Enemy>& enemies) {
    for (Enemy& e : enemies) {
        e.blockedByPlayer = false;

        if (e.state != EnemyState::Dead) {
            if (nearestPlayerAtX(e, e.position.x) != NULL) e.blockedByPlayer = true;
        }
    }
}

void resolveEnemyPlayerCombat(std::vector<Enemy>& enemies, std::vector<EnemyProjectile>& projectiles, float dt)
{
    if (dt < 0.0f)
        dt = 0.0f;

    if (dt > 0.05f)
        dt = 0.05f;

    for (Enemy& e : enemies)
    {
        if (e.state == EnemyState::Dead)
            continue;

        Player* p = nearestPlayerAtX(e, e.position.x);

        if (e.type == EnemyType::Hard)
        {
            std::cout << "Hard Enemy ID: " << e.id
                << " | Player detected: " << (p != NULL)
                << " | Attack Timer: " << e.attackTimer
                << " | Cooldown: " << e.attackCooldown << "\n";
        }

        if (p == NULL)
        {
            e.blockedByPlayer = false;
            continue;
        }

        e.blockedByPlayer = true;

        if (e.type == EnemyType::Hard && e.attackTimer >= e.attackCooldown)
        {
            e.attackTimer -= e.attackCooldown;
            e.state = EnemyState::Attacking;
            e.attackAnimationTimer = 0.20f;

            damagePlayer(*p, 2);

            std::cout << "Hard enemy attacked! Player health: " << p->health << "\n";
        }
    }

    for (EnemyProjectile& projectile : projectiles)
    {
        if (projectile.active == false)
            continue;

        float left = projectile.previousPosition.x;
        float right = projectile.position.x;

        if (left > right)
        {
            float temp = left;
            left = right;
            right = temp;
        }

        left -= PROJECTILE_HIT_DISTANCE;
        right += PROJECTILE_HIT_DISTANCE;

        Player* firstHit = NULL;

        for (Player& p : players)
        {
            if (living(p) == false || p.lane != projectile.lane)
                continue;

            if (p.position.x < left || p.position.x > right)
                continue;

            bool avoided = false;

            if (p.type != PlayerType::Defense)
            {
                if (projectile.highAttack && p.state == PlayerState::Ducking)
                    avoided = true;

                if (!projectile.highAttack && p.state == PlayerState::Jumping)
                    avoided = true;
            }

            if (avoided)
                continue;

            if (firstHit == NULL || p.position.x > firstHit->position.x)
                firstHit = &p;
        }

        if (firstHit != NULL)
        {
            damagePlayer(*firstHit, projectile.damage);
            projectile.active = false;
        }
    }

    std::vector<EnemyProjectile> activeProjectiles;

    for (const EnemyProjectile& projectile : projectiles)
    {
        if (projectile.active)
            activeProjectiles.push_back(projectile);
    }

    projectiles = activeProjectiles;

    std::vector<Player> livingPlayers;

    for (const Player& player : players)
    {
        if (living(player))
            livingPlayers.push_back(player);
    }

    players = livingPlayers;
}

void removeDeadEnemies(std::vector<Enemy>& enemies, std::vector<EnemyDeathEvent>& deaths)
{
    std::vector<Enemy> livingEnemies;

    for (const Enemy& enemy : enemies)
    {
        if (enemy.state == EnemyState::Dead)
        {
            EnemyDeathEvent death;
            death.id = enemy.id;
            death.type = enemy.type;
            death.lane = enemy.lane;
            death.position = enemy.position;
            deaths.push_back(death);
        }
        else
        {
            livingEnemies.push_back(enemy);
        }
    }

    enemies = livingEnemies;
}
