#pragma once

#include "Enemy.h"

#include <cstddef>
#include <vector>

bool enemyReachedHomeBase(const Enemy& enemy);

class WaveManager {
public:
    int currentWave;
    int enemiesSpawnedThisWave;
    int enemiesAlive;
    bool spawningComplete;
    bool allWavesComplete;

    WaveManager();

    void update(float dt, std::vector<Enemy>& enemies, int& nextEnemyId);
    void recordDefeatedEnemies(std::size_t count);
    void reset();

private:
    static constexpr float SPAWN_INTERVAL = 2.0f;
    float spawnTimer;
    std::vector<std::vector<EnemyType>> waves;
};
