#include "Enemy.h"
#include "player.h"
#include "lane.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace {
    const float ENCOUNTER_DISTANCE = 0.105f;
    const float PROJECTILE_HIT_DISTANCE = 0.055f;
    const float MELEE_PLAYER_COOLDOWN = 0.70f;

    bool living(const Player& p) {
        return p.health > 0 && p.state != PlayerState::Dead;
    }

    void damagePlayer(Player& p, int amount) {
        if (!living(p) || amount <= 0) return;
        p.health = std::max(0, p.health - amount);
        if (p.health == 0) p.state = PlayerState::Dead;
    }

    Player* nearestPlayerInContact(const Enemy& e) {
        Player* nearest = NULL ;
        /*float best = ENCOUNTER_DISTANCE;*/
        float best = ENCOUNTER_DISTANCE + 0.015f;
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

    e.speed = 0.15f;
    e.attackCooldown = 1.5f;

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

    e.speed = 0.15f;
    e.attackCooldown = 1.5f;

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

    e.speed = 0.28f;
    e.attackCooldown = 1.5f;

    return e;
}

Enemy spawnEnemy(EnemyType type, int id) {

    int lane = rand() % LANES;

    float x = lanes[lane].xEnd - 0.08f;
    float y = enemyLaneY(lane);

    if (type == EnemyType::Easy) {
        return createEasyEnemy(id, lane, x, y);
    }
    else if (type == EnemyType::Medium) {
        return createMediumEnemy(id, lane, x, y);
    }
    else {
        return createHardEnemy(id, lane, x, y);
    }
}

//------------------------------------------------------------------

void updateEnemy(Enemy& e, float dt) {

    if (e.state == EnemyState::Dead) {
        return;
    }

    if (e.health <= 0) {
        e.state = EnemyState::Dead;
        return;
    }

    if (dt <= 0.0f) {
        return;
    }

    e.attackTimer += dt;

    if (e.attackAnimationTimer > 0.0f) {
        e.attackAnimationTimer -= dt;

        if (e.attackAnimationTimer <= 0.0f) {
            e.attackAnimationTimer = 0.0f;
            e.state = EnemyState::Moving;
        }
    }

    if (!e.blockedByPlayer) {
        e.position.x -= e.speed * dt;
    }
}



void updateEnemies(std::vector<Enemy>& enemies,
    std::vector<EnemyProjectile>& projectiles, float dt) {

    for (Enemy& e : enemies) {

        updateEnemy(e, dt);

        if (e.state == EnemyState::Dead || e.type == EnemyType::Hard) {
            continue;
        }

        if (e.attackTimer < e.attackCooldown) {
            continue;
        }


        e.attackTimer -= e.attackCooldown;
        e.state = EnemyState::Attacking;
        e.attackAnimationTimer = 0.20f;

        EnemyProjectile p;

        p.enemyId = e.id;
        p.lane = e.lane;
        p.position.x = e.position.x - 0.09f;

        if (e.type == EnemyType::Easy) {
            p.highAttack = true;
            p.position.y = e.position.y + 0.065f;
        }

        else if (e.type == EnemyType::Medium) {
            p.highAttack = false;
            p.position.y = e.position.y - 0.055f;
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

    if (dt <= 0.0f) {
        return;
    }

    for (int i = 0; i < projectiles.size(); i++) {

        if (projectiles[i].active == false) {
            continue;
        }

        projectiles[i].previousPosition = projectiles[i].position;

        projectiles[i].position.x += projectiles[i].velocity.x * dt;
        if (projectiles[i].position.x < -0.90f) {
            projectiles[i].active = false;
        }
    }

    int count = 0;

    for (int i = 0; i < projectiles.size(); i++) {

        if (projectiles[i].active == true) {
            projectiles[count] = projectiles[i];
            count++;
        }
    }
    projectiles.resize(count);
}


bool damageEnemy(Enemy& e, int amount) {

    if (e.state == EnemyState::Dead || e.health <= 0) {
        return false;
    }

    if (amount <= 0) {
        return false;
    }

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
            if (nearestPlayerInContact(e) != NULL) {
                e.blockedByPlayer = true;
            }
        }
    }
}
//--------------------------------------------------


void resolveEnemyPlayerCombat(std::vector<Enemy>& enemies,
    std::vector<EnemyProjectile>& projectiles,
    float dt) {

    if (dt < 0.0f) {
        dt = 0.0f;
    }

    if (dt > 0.05f) {
        dt = 0.05f;
    }

    for (Enemy& e : enemies) {

        if (e.state == EnemyState::Dead) {
            continue;
        }

        Player* p = nearestPlayerInContact(e);

        if (p == NULL) {
            e.blockedByPlayer = false;
            continue;
        }

        e.blockedByPlayer = true;

        if (p->position.x > e.position.x - ENCOUNTER_DISTANCE) {
            p->position.x = e.position.x - ENCOUNTER_DISTANCE;
        }

        if (e.type == EnemyType::Hard) {

            if (e.attackTimer >= e.attackCooldown) {

                e.attackTimer -= e.attackCooldown;

                e.state = EnemyState::Attacking;
                e.attackAnimationTimer = 0.20f;

                damagePlayer(*p, 2);
            }
        }
    }

    for (EnemyProjectile& projectile : projectiles) {

        if (projectile.active == false) {
            continue;
        }

        for (Player& p : players) {

            if (living(p) == false) {
                continue;
            }

            if (p.lane != projectile.lane) {
                continue;
            }

            float left = projectile.previousPosition.x;
            float right = projectile.position.x;

            if (left > right) {
                float temp = left;
                left = right;
                right = temp;
            }

            left -= PROJECTILE_HIT_DISTANCE;
            right += PROJECTILE_HIT_DISTANCE;

            if (p.position.x < left || p.position.x > right) {
                continue;
            }

            bool avoided = false;

            if (projectile.highAttack == true) {

                if (p.state == PlayerState::Ducking) {
                    avoided = true;
                }
            }
            else {

                if (p.state == PlayerState::Jumping) {
                    avoided = true;
                }
            }

            if (avoided == false) {
                damagePlayer(p, 1);
            }

            projectile.active = false;
            break;
        }
    }

    int projectileCount = 0;

    for (int i = 0; i < projectiles.size(); i++) {

        if (projectiles[i].active == true) {
            projectiles[projectileCount] = projectiles[i];
            projectileCount++;
        }
    }

    projectiles.resize(projectileCount);

    int playerCount = 0;

    for (int i = 0; i < players.size(); i++) {

        if (living(players[i]) == true) {
            players[playerCount] = players[i];
            playerCount++;
        }
    }

    players.resize(playerCount);
}



void removeDeadEnemies(std::vector<Enemy>& enemies,
    std::vector<EnemyDeathEvent>& deaths) {

    //int deathCount = deaths.size();
    int deathCount = static_cast<int>(deaths.size());

    for (int i = 0; i < enemies.size(); i++) {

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

    for (int i = 0; i < enemies.size(); i++) {

        if (enemies[i].state != EnemyState::Dead) {

            enemies[aliveCount] = enemies[i];
            aliveCount++;
        }
    }

    enemies.resize(aliveCount);
}

