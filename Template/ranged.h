#pragma once
#include "player.h"
#include <glad/glad.h>
#include <vector>

struct Enemy;

bool initializeRangedGraphics();
void drawRanged(const Player& player, GLuint shaderProgram);
void drawRangedArrows(GLuint shaderProgram);
void updatePlayerRangedAttacks(std::vector<Enemy>& enemies, float dt);
void resetRangedArrows();
void cleanupRangedGraphics();
void stopRangedEnemyCollision(std::vector<Enemy>& enemies);