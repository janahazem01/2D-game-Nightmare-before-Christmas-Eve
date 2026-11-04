#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>

#include <map>
#include <string>

class TextRenderer {
public:
    struct Character {
        GLuint texture = 0;
        glm::ivec2 size{ 0, 0 };
        glm::ivec2 bearing{ 0, 0 };
        unsigned int advance = 0;
    };

    bool initialize(unsigned int screenWidth, unsigned int screenHeight);
    void renderText(const std::string& text, float x, float y,
        float scale, const glm::vec3& color) const;
    void cleanup();

private:
    std::map<unsigned char, Character> characters;
    GLuint shaderProgram = 0;
    GLuint vertexArray = 0;
    GLuint vertexBuffer = 0;
    GLint textColorLocation = -1;
    unsigned int screenWidth = 0;
    unsigned int screenHeight = 0;
};
