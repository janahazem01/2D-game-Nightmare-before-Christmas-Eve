#pragma once

#include "player.h"
#include <glad/glad.h>

bool initializeMeleeGraphics();

void drawMelee(const Player& player, GLuint shaderProgram);

void cleanupMeleeGraphics();