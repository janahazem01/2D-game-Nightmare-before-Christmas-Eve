#pragma once
#include "player.h"
#include <glad/glad.h>

bool initializeDefenseGraphics();
void drawDefense(const Player& player, GLuint shaderProgram);
void cleanupDefenseGraphics();
