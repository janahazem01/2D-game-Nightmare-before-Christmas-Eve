#pragma once

#include "player.h"
#include <glad/glad.h>
#include <vector>

struct Enemy;

bool initializeMeleeGraphics();
void drawMelee(const Player& player, GLuint shaderProgram);
void cleanupMeleeGraphics();
void updatePlayerMeleeAttacks(std::vector<Enemy>& enemies, float dt);
