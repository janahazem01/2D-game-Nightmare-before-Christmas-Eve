#include "Enemy.h"
#include "player.h"
#include "lane.h"
#include "Collision.h"
#include <cstdlib>

namespace {
    const float ENCOUNTER_DISTANCE = 0.105f;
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

    // Same point-versus-triangle method shown in Lab 3.
    float triSign(glm::vec2 p1, glm::vec2 p2, glm::vec2 p3) {
        return (p1.x - p3.x) * (p2.y - p3.y)
            - (p2.x - p3.x) * (p1.y - p3.y);
    }

    bool pointInTriangle(glm::vec2 point, glm::vec2 a,
        glm::vec2 b, glm::vec2 c) {
        float d1 = triSign(point, a, b);
        float d2 = triSign(point, b, c);
        float d3 = triSign(point, c, a);

        bool hasNeg = (d1 < 0.0f) || (d2 < 0.0f) || (d3 < 0.0f);
        bool hasPos = (d1 > 0.0f) || (d2 > 0.0f) || (d3 > 0.0f);
        return !(hasNeg && hasPos);
    }

    // Our characters fight in horizontal lanes. Make a rectangle from
    // two triangles, then test the player's lane-centre point against it.
    // The rectangle is expanded by the combined player/enemy hitbox width.
    bool enemyTouchesPlayer(const Enemy& e, const Player& p, float enemyX) {
        if (living(p) == false || p.lane != e.lane) return false;

        float left = enemyX - ENCOUNTER_DISTANCE;
        float right = enemyX + ENCOUNTER_DISTANCE;
        float bottom = enemyLaneY(e.lane) - PROJECTILE_HIT_DISTANCE;
        float top = enemyLaneY(e.lane) + PROJECTILE_HIT_DISTANCE;

        glm::vec2 a(left, bottom);
        glm::vec2 b(right, bottom);
        glm::vec2 c(right, top);
        glm::vec2 d(left, top);
        glm::vec2 playerPoint(p.position.x, enemyLaneY(p.lane));

        if (pointInTriangle(playerPoint, a, b, c)) return true;
        if (pointInTriangle(playerPoint, a, c, d)) return true;
        return false;
    }

    // A separate X input lets us check the enemy's NEXT position too.
    Player* nearestPlayerAtX(const Enemy& e, float enemyX)
    {
        Player* nearest = nullptr;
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

    Player* nearestPlayerInContact(const Enemy& e)
    {
        return nearestPlayerAtX(e, e.position.x);
    }
}
float enemyLaneY(int lane) {
    return laneY(lane);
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
    e.speed = 0.4f;
    e.attackCooldown = 2.0f;
    return e;
}

Enemy spawnEnemy(EnemyType type, int id) {
    int lane = rand() % LANES;
    float x = lanes[lane].xEnd - 0.08f;
    float y = enemyLaneY(lane);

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

    // Check if already colliding with a player
    Player* contact = nearestPlayerInContact(e);

    if (contact != nullptr)
    {
        e.blockedByPlayer = true;
        return;
    }

    // Calculate the enemy's next position
    float nextX = e.position.x - e.speed * dt;

    // Check collision before moving
    contact = nearestPlayerAtX(e, nextX);

    if (contact != nullptr)
    {
        e.blockedByPlayer = true;
        return;
    }

    // No collision, so continue moving
    e.blockedByPlayer = false;
    e.position.x = nextX;
}
void updateEnemies(std::vector<Enemy>& enemies,
    std::vector<EnemyProjectile>& projectiles, float dt) {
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
            // Upper projectile: player ducks to avoid it
            p.highAttack = true;
            p.position.y = e.position.y + 0.10f;
        }
        else
        {
            // Lower projectile: player jumps to avoid it
            p.highAttack = false;
            p.position.y = e.position.y - 0.08f;
        }

        p.velocity.x = -0.34f;
        p.velocity.y = 0.0f;
        p.previousPosition = p.position;

        int index = static_cast<int>(projectiles.size());
        projectiles.resize(index + 1);
        projectiles[index] = p;
    }
}

void updateEnemyProjectiles(std::vector<EnemyProjectile>& projectiles, float dt) {
    if (dt <= 0.0f) return;

    for (int i = 0; i < static_cast<int>(projectiles.size()); i++) {
        if (projectiles[i].active == false) continue;
        projectiles[i].previousPosition = projectiles[i].position;
        projectiles[i].position.x += projectiles[i].velocity.x * dt;
        if (projectiles[i].position.x < -0.90f) projectiles[i].active = false;
    }

    int count = 0;
    for (int i = 0; i < static_cast<int>(projectiles.size()); i++) {
        if (projectiles[i].active == true) {
            projectiles[count] = projectiles[i];
            count++;
        }
    }
    projectiles.resize(count);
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
            if (nearestPlayerInContact(e) != NULL) e.blockedByPlayer = true;
        }
    }
}

void resolveEnemyPlayerCombat(std::vector<Enemy>& enemies,
    std::vector<EnemyProjectile>& projectiles, float dt) {
    if (dt < 0.0f) dt = 0.0f;
    if (dt > 0.05f) dt = 0.05f;

    for (Enemy& e : enemies) {
        if (e.state == EnemyState::Dead) continue;
        Player* p = nearestPlayerInContact(e);
        if (p == NULL) {
            e.blockedByPlayer = false;
            continue;
        }

        e.blockedByPlayer = true;
        // The enemy is already stopped by updateEnemy(). Do not push the player.
        if (e.type == EnemyType::Hard && e.attackTimer >= e.attackCooldown) {
            e.attackTimer -= e.attackCooldown;
            e.state = EnemyState::Attacking;
            e.attackAnimationTimer = 0.20f;
            damagePlayer(*p, 2);
        }
    }

    // Projectiles travel from right to left. Check the rightmost player first,
    // so a Defense player in front blocks the shot before it reaches allies.
    for (EnemyProjectile& projectile : projectiles) {
        if (projectile.active == false) continue;

        float left = projectile.previousPosition.x;
        float right = projectile.position.x;
        if (left > right) {
            float temp = left;
            left = right;
            right = temp;
        }
        left -= PROJECTILE_HIT_DISTANCE;
        right += PROJECTILE_HIT_DISTANCE;

        // Find the first player that this projectile can actually hit.
        // A correctly timed jump/duck allows the projectile to continue.
        Player* firstHit = nullptr;
        for (Player& p : players) {
            if (living(p) == false || p.lane != projectile.lane) continue;
            if (p.position.x < left || p.position.x > right) continue;

            bool avoided = false;
            if (p.type != PlayerType::Defense) {
                if (projectile.highAttack && p.state == PlayerState::Ducking)
                    avoided = true;
                if (!projectile.highAttack && p.state == PlayerState::Jumping)
                    avoided = true;
            }
            if (avoided) continue;

            if (firstHit == nullptr || p.position.x > firstHit->position.x)
                firstHit = &p;
        }

        if (firstHit != nullptr) {
            damagePlayer(*firstHit, projectile.damage);
            projectile.active = false;
        }
    }

    int projectileCount = 0;
    for (int i = 0; i < static_cast<int>(projectiles.size()); i++) {
        if (projectiles[i].active == true) {
            projectiles[projectileCount] = projectiles[i];
            projectileCount++;
        }
    }
    projectiles.resize(projectileCount);

    int playerCount = 0;
    for (int i = 0; i < static_cast<int>(players.size()); i++) {
        if (living(players[i]) == true) {
            players[playerCount] = players[i];
            playerCount++;
        }
    }
    players.resize(playerCount);
}

void removeDeadEnemies(std::vector<Enemy>& enemies,
    std::vector<EnemyDeathEvent>& deaths) {
    int deathCount = static_cast<int>(deaths.size());
    for (int i = 0; i < static_cast<int>(enemies.size()); i++) {
        if (enemies[i].state == EnemyState::Dead) {
            deaths.resize(deathCount + 1);
            deaths[deathCount].id = enemies[i].id;
            deaths[deathCount].type = enemies[i].type;
            deaths[deathCount].lane = enemies[i].lane;
            deaths[deathCount].position = enemies[i].position;
            deathCount++;
        }
    }

    int aliveCount = 0;
    for (int i = 0; i < static_cast<int>(enemies.size()); i++) {
        if (enemies[i].state != EnemyState::Dead) {
            enemies[aliveCount] = enemies[i];
            aliveCount++;
        }
    }
    enemies.resize(aliveCount);
}