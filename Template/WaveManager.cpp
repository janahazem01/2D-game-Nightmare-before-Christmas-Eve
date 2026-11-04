#include "WaveManager.h"

#include <iostream>

bool enemyReachedHomeBase(const Enemy& enemy)
{
    return enemy.position.x <= -0.86f;
}

WaveManager::WaveManager()
    : currentWave(1),
      enemiesSpawnedThisWave(0),
      enemiesAlive(0),
      spawningComplete(false),
      allWavesComplete(false),
      spawnTimer(0.0f),
      waves{
          { EnemyType::Easy, EnemyType::Easy, EnemyType::Easy },
          { EnemyType::Easy, EnemyType::Medium, EnemyType::Easy,
            EnemyType::Medium, EnemyType::Easy },
          { EnemyType::Easy, EnemyType::Medium, EnemyType::Hard,
            EnemyType::Easy, EnemyType::Medium, EnemyType::Hard,
            EnemyType::Easy, EnemyType::Medium, EnemyType::Hard,
            EnemyType::Easy }
      }
{
}

void WaveManager::update(float dt, std::vector<Enemy>& enemies, int& nextEnemyId)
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

void WaveManager::recordDefeatedEnemies(std::size_t count)
{
    enemiesAlive -= static_cast<int>(count);
    if (enemiesAlive < 0)
        enemiesAlive = 0;
}

void WaveManager::reset()
{
    currentWave = 1;
    enemiesSpawnedThisWave = 0;
    enemiesAlive = 0;
    spawningComplete = false;
    allWavesComplete = false;
    spawnTimer = 0.0f;
}
