#pragma once

#include "Enemy.h"

#include <cstddef>
#include <iostream>
#include <vector>

inline bool enemyReachedHomeBase(const Enemy& enemy)
{
    return enemy.position.x <= -0.86f;
}

// Tasks 4.18-4.26 and 4.30: three-wave enemy progression.
class WaveManager {
public:
    int currentWave = 1;
    int enemiesSpawnedThisWave = 0;
    int enemiesAlive = 0;
    bool spawningComplete = false;
    bool allWavesComplete = false;

    void update(float dt, std::vector<Enemy>& enemies, int& nextEnemyId)
    {
        if (allWavesComplete)
            return;

        if (spawningComplete && enemiesAlive == 0)
        {
            if (currentWave == 3)
            {
                allWavesComplete = true;
                return;
            }

            ++currentWave;
            enemiesSpawnedThisWave = 0;
            spawningComplete = false;
            spawnTimer = 0.75f;
            std::cout << "Starting Wave " << currentWave << ".\n";
        }

        const std::vector<EnemyType>& wave = waves[currentWave - 1];
        if (spawningComplete)
            return;

        spawnTimer -= dt;
        if (spawnTimer > 0.0f)
            return;

        Enemy enemy = spawnEnemy(wave[enemiesSpawnedThisWave], nextEnemyId++);
        enemies.push_back(enemy);
        ++enemiesSpawnedThisWave;
        ++enemiesAlive;
        spawnTimer = SPAWN_INTERVAL;

        if (enemiesSpawnedThisWave == static_cast<int>(wave.size()))
        {
            spawningComplete = true;
            std::cout << "Wave " << currentWave << " spawning complete.\n";
        }
    }

    void recordDefeatedEnemies(std::size_t count)
    {
        enemiesAlive -= static_cast<int>(count);
        if (enemiesAlive < 0)
            enemiesAlive = 0;
    }

    void reset()
    {
        currentWave = 1;
        enemiesSpawnedThisWave = 0;
        enemiesAlive = 0;
        spawningComplete = false;
        allWavesComplete = false;
        spawnTimer = 0.0f;
    }

private:
    static constexpr float SPAWN_INTERVAL = 2.0f;
    float spawnTimer = 0.0f;

    const std::vector<std::vector<EnemyType>> waves = {
        { EnemyType::Easy, EnemyType::Easy, EnemyType::Easy },
        { EnemyType::Easy, EnemyType::Medium, EnemyType::Easy,
          EnemyType::Medium, EnemyType::Easy },
        { EnemyType::Easy, EnemyType::Medium, EnemyType::Hard,
          EnemyType::Easy, EnemyType::Medium, EnemyType::Hard,
          EnemyType::Easy, EnemyType::Medium, EnemyType::Hard,
          EnemyType::Easy }
    };
};
