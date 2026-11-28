#pragma once
#include <glad/glad.h>

GLuint createWorldShaderProgram();
void drawRect(GLuint shaderProgram, GLuint VAO, GLuint VBO, GLint colorLocation, float xLeft, float yBottom, float xRight, float yTop,float r, float g, float b, float a = 1.0f);
void renderMember4UI(GLuint shaderProgram, GLuint VAO, GLuint VBO, GLint colorLocation, int hoveredCardIndex, int currentWave);
void drawChristmasTree(GLuint shaderProgram, GLuint VAO, GLuint VBO,GLint colorLocation, float centerX, float baseY, float size);
void drawStonePath(GLuint shaderProgram, GLuint VAO, GLuint VBO, GLint colorLocation, float left, float right, float bottom, float top);
void drawSnowbank(GLuint shaderProgram, GLuint VAO, GLuint VBO,GLint colorLocation, float left, float right, float y, bool pointsUp);
void drawTopFence(GLuint shaderProgram, GLuint VAO, GLuint VBO, GLint colorLocation, float left, float right);
void drawChristmasHomeBase(GLuint shaderProgram, GLuint VAO, GLuint VBO,GLint colorLocation);
