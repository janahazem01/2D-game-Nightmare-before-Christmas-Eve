#pragma once
#include <glad/glad.h>
#include "ProgressionManager.h"

enum class MenuPage { MAIN, OPTIONS, CREDITS };
enum class MenuCommand { NONE, PLAY, CONTINUE, NEW_GAME, OPTIONS, CREDITS, MAIN_MENU, BACK, EXIT };

void renderChristmasMenu(GLuint shaderProgram, GLuint VAO, GLuint VBO,GLint colorLocation, GameState state, MenuPage page, bool hasActiveGame,double mouseX, double mouseY);
MenuCommand getMenuCommandAt(GameState state, MenuPage page,bool hasActiveGame, double mouseX, double mouseY);
