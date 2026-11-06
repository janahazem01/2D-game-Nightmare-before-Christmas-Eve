#pragma once

#include <glad/glad.h>

class TextRenderer;

void startCutscene();
bool cutsceneFinished();
void drawCutscene(GLuint shaderProgram, GLuint VAO, GLuint VBO,GLint colorLocation, TextRenderer& textRenderer);
