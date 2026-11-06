#pragma once

#include "Enemy.h"
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <cmath>
#include <iostream>
#include <string>
#include "TextRenderer.h"
#include "lane.h"

// TextRenderer is defined elsewhere in the game.
extern TextRenderer textRenderer;

namespace EnemyGraphics {

    GLuint VAO = 0;
    GLuint VBO = 0;
    GLuint shaderProgram = 0;
    GLint locTransform = -1;
    GLint locColor = -1;

    // -1 mirrors a drawing horizontally; 1 draws it normally.
    float faceDirection = 1.0f;

    const char* vertexShaderSource = R"(
#version 430 core
layout (location = 0) in vec3 aPos;
uniform mat4 u_Transform;
void main() {
    gl_Position = u_Transform * vec4(aPos, 1.0);
}
)";

    const char* fragmentShaderSource = R"(
#version 430 core
out vec4 FragColor;
uniform vec4 u_Color;
void main() {
    FragColor = u_Color;
}
)";

    GLuint compileShader(GLenum type, const char* source) {
        GLuint shader = glCreateShader(type);
        glShaderSource(shader, 1, &source, nullptr);
        glCompileShader(shader);
        int success = 0;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            char infoLog[512];
            glGetShaderInfoLog(shader, 512, nullptr, infoLog);
            std::cerr << "Enemy shader error: " << infoLog << std::endl;
            glDeleteShader(shader);
            return 0;
        }
        return shader;
    }

    bool initialize() {
        if (shaderProgram != 0) return true;

        GLuint vertexShader = compileShader(GL_VERTEX_SHADER, vertexShaderSource);
        GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentShaderSource);
        if (vertexShader == 0 || fragmentShader == 0) {
            if (vertexShader != 0) glDeleteShader(vertexShader);
            if (fragmentShader != 0) glDeleteShader(fragmentShader);
            return false;
        }

        shaderProgram = glCreateProgram();
        glAttachShader(shaderProgram, vertexShader);
        glAttachShader(shaderProgram, fragmentShader);
        glLinkProgram(shaderProgram);

        int success;
        glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        if (!success) {
            char infoLog[512];
            glGetProgramInfoLog(shaderProgram, 512, nullptr, infoLog);
            std::cerr << "Enemy program error: " << infoLog << std::endl;
            glDeleteProgram(shaderProgram);
            shaderProgram = 0;
            return false;
        }

        locTransform = glGetUniformLocation(shaderProgram, "u_Transform");
        locColor = glGetUniformLocation(shaderProgram, "u_Color");

        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);
        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, 38 * 3 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);
        return true;
    }

    // Send simple vertices to the GPU, then draw them with the chosen primitive.
    void drawShape(const glm::vec2& position, float scale,
        const float vertices[], int count, GLenum mode, glm::vec4 color) {

        if (shaderProgram == 0) return;
        glm::mat4 transform(1.0f);
        transform = glm::translate(transform, glm::vec3(position.x, position.y, 0.0f));
        transform = glm::scale(transform, glm::vec3(scale * faceDirection, scale, 1.0f));

        glUseProgram(shaderProgram);
        glUniformMatrix4fv(locTransform, 1, GL_FALSE, glm::value_ptr(transform));
        glUniform4f(locColor, color.r, color.g, color.b, color.a);
        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferSubData(GL_ARRAY_BUFFER, 0, count * 3 * sizeof(float), vertices);
        glDrawArrays(mode, 0, count);
        glBindVertexArray(0);
    }

    void line(const glm::vec2& pos, float s,
        float x1, float y1, float x2, float y2, glm::vec4 color) {
        float vertices[] = { x1, y1, 0.0f, x2, y2, 0.0f };
        glLineWidth(3.0f);
        drawShape(pos, s, vertices, 2, GL_LINES, color);
        glLineWidth(1.0f);
    }

    // Rotate one leg segment around the hip, exactly like the player renderer.
    void legLine(const glm::vec2& pos, float s,
        float hipX, float hipY, float angle,
        float x1, float y1, float x2, float y2, glm::vec4 color) {

        if (shaderProgram == 0) return;

        float vertices[] = { x1, y1, 0.0f, x2, y2, 0.0f };

        glm::mat4 transform(1.0f);
        transform = glm::translate(transform, glm::vec3(pos.x, pos.y, 0.0f));
        transform = glm::scale(transform, glm::vec3(s * faceDirection, s, 1.0f));

        // Move to the hip, rotate, then move back.
        transform = glm::translate(transform, glm::vec3(hipX, hipY, 0.0f));
        transform = glm::rotate(transform, glm::radians(angle), glm::vec3(0.0f, 0.0f, 1.0f));
        transform = glm::translate(transform, glm::vec3(-hipX, -hipY, 0.0f));

        glUseProgram(shaderProgram);
        glUniformMatrix4fv(locTransform, 1, GL_FALSE, glm::value_ptr(transform));
        glUniform4f(locColor, color.r, color.g, color.b, color.a);
        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
        glLineWidth(3.0f);
        glDrawArrays(GL_LINES, 0, 2);
        glLineWidth(1.0f);
        glBindVertexArray(0);
    }

    void triangle(const glm::vec2& pos, float s,
        float x1, float y1, float x2, float y2, float x3, float y3, glm::vec4 color) {
        float vertices[] = { x1,y1,0.0f, x2,y2,0.0f, x3,y3,0.0f };
        drawShape(pos, s, vertices, 3, GL_TRIANGLES, color);
    }

    void rect(const glm::vec2& pos, float s,
        float left, float bottom, float right, float top, glm::vec4 color) {
        float vertices[] = {
            left,bottom,0.0f, right,bottom,0.0f, right,top,0.0f,
            left,bottom,0.0f, right,top,0.0f, left,top,0.0f
        };
        drawShape(pos, s, vertices, 6, GL_TRIANGLES, color);
    }

    // Circle made with a triangle fan, as in the lab's primitive drawing idea.
    void circle(const glm::vec2& pos, float s,
        float cx, float cy, float radius, glm::vec4 color) {
        const int segments = 36;
        const float pi = 3.14159265f;
        float vertices[(36 + 2) * 3];
        vertices[0] = cx;
        vertices[1] = cy;
        vertices[2] = 0.0f;

        for (int i = 0; i <= segments; i++) {
            float angle = 2.0f * pi * i / segments;
            vertices[(i + 1) * 3] = cx + radius * std::cos(angle);
            vertices[(i + 1) * 3 + 1] = cy + radius * std::sin(angle);
            vertices[(i + 1) * 3 + 2] = 0.0f;
        }
        drawShape(pos, s, vertices, segments + 2, GL_TRIANGLE_FAN, color);
    }

    // Draw a white snowball or head with a dark outline.
    inline void outlinedCircle(const glm::vec2& pos, float s,
        float x, float y, float radius, glm::vec4 fill) {
        glm::vec4 black(0.08f, 0.08f, 0.08f, 1.0f);
        circle(pos, s, x, y, radius + 0.004f, black);
        circle(pos, s, x, y, radius, fill);
    }

    inline void drawHealthNumber(int health, float x, float y) {
        float screenX = (x + 1.0f) * WIDTH / 2.0f;
        float screenY = (y + 1.0f) * HEIGHT / 2.0f;
        textRenderer.renderText(std::to_string(health), screenX, screenY,
            0.40f, glm::vec3(1.0f, 0.95f, 0.20f));
    }

    // White snow turns red as the enemy loses health.
    inline glm::vec4 snowColor(const Enemy& e) {
        float damage = 0.0f;
        if (e.maxHealth > 0) {
            damage = 1.0f - (float)e.health / e.maxHealth;
        }
        if (damage < 0.0f) damage = 0.0f;
        if (damage > 1.0f) damage = 1.0f;
        return glm::vec4(1.0f, 1.0f - 0.75f * damage,
            1.0f - 0.75f * damage, 1.0f);
    }

    // MEDIUM: three-ball snowman with low-projectile hand at (-0.115, -0.065).
    inline void drawMedium(const Enemy& e) {
        glm::vec4 black(0.08f, 0.08f, 0.08f, 1.0f);
        glm::vec4 white = snowColor(e);
        glm::vec4 orange(1.0f, 0.49f, 0.06f, 1.0f);
        float s = 1.0f;
        // Same leg angle and rotation as the Melee Player.
        float legAngle = 0.0f;
        if (e.blockedByPlayer == false) {
            legAngle = std::sin((float)glfwGetTime() * 10.0f) * 25.0f;
        }

        // Stick arms and legs go behind the snowballs.
        line(e.position, s, -0.042f, 0.025f, -0.094f, -0.012f, black);
        line(e.position, s, -0.094f, -0.012f, -0.115f, -0.065f, black);
        line(e.position, s, 0.044f, 0.029f, 0.095f, 0.075f, black);
        line(e.position, s, 0.095f, 0.075f, 0.108f, 0.119f, black);
        // Both parts of each leg rotate together around their own hip.
        legLine(e.position, s, -0.022f, -0.064f, legAngle, -0.022f, -0.064f, -0.046f, -0.116f, black);
        legLine(e.position, s, -0.022f, -0.064f, legAngle, -0.046f, -0.116f, -0.053f, -0.158f, black);
        legLine(e.position, s, -0.022f, -0.064f, legAngle, -0.053f, -0.158f, -0.078f, -0.158f, black);
        legLine(e.position, s, 0.021f, -0.065f, -legAngle, 0.021f, -0.065f, 0.049f, -0.116f, black);
        legLine(e.position, s, 0.021f, -0.065f, -legAngle, 0.049f, -0.116f, 0.056f, -0.158f, black);
        legLine(e.position, s, 0.021f, -0.065f, -legAngle, 0.056f, -0.158f, 0.082f, -0.158f, black);

        outlinedCircle(e.position, s, 0.0f, -0.057f, 0.060f, white);
        outlinedCircle(e.position, s, 0.0f, 0.036f, 0.048f, white);
        outlinedCircle(e.position, s, 0.0f, 0.111f, 0.033f, white);

        // Buttons and eyes.
        circle(e.position, s, 0.0f, 0.049f, 0.0045f, black);
        circle(e.position, s, 0.0f, 0.023f, 0.0045f, black);
        circle(e.position, s, 0.0f, -0.003f, 0.0045f, black);
        circle(e.position, s, -0.010f, 0.118f, 0.0038f, black);
        circle(e.position, s, 0.010f, 0.118f, 0.0038f, black);
        line(e.position, s, -0.016f, 0.097f, 0.013f, 0.094f, black);
        // Orange carrot nose pointing right.
        triangle(e.position, s, 0.000f, 0.112f, 0.041f, 0.103f, 0.000f, 0.101f, black);
        triangle(e.position, s, 0.003f, 0.109f, 0.033f, 0.103f, 0.003f, 0.103f, orange);
    }

    // EASY: mirrored top-hat snowman with high-projectile hand at (-0.084, 0.045).
    inline void drawEasy(const Enemy& e) {
        glm::vec4 black(0.08f, 0.08f, 0.08f, 1.0f);
        glm::vec4 white = snowColor(e);
        glm::vec4 red(0.75f, 0.12f, 0.15f, 1.0f);
        glm::vec4 orange(1.0f, 0.49f, 0.06f, 1.0f);
        float s = 1.0f;
        // Same leg angle and rotation as the Melee Player.
        float legAngle = 0.0f;
        if (e.blockedByPlayer == false) {
            legAngle = std::sin((float)glfwGetTime() * 10.0f) * 25.0f;
        }

        // Stick body, legs and arms.
        line(e.position, s, 0.0f, 0.045f, 0.0f, -0.079f, black);
        // Easy snowman: rotate both legs around the same hip.
        legLine(e.position, s, 0.0f, -0.079f, legAngle, 0.0f, -0.079f, -0.042f, -0.149f, black);
        legLine(e.position, s, 0.0f, -0.079f, legAngle, -0.042f, -0.149f, -0.066f, -0.149f, black);
        legLine(e.position, s, 0.0f, -0.079f, -legAngle, 0.0f, -0.079f, 0.040f, -0.149f, black);
        legLine(e.position, s, 0.0f, -0.079f, -legAngle, 0.040f, -0.149f, 0.064f, -0.149f, black);
        line(e.position, s, -0.002f, 0.022f, -0.055f, -0.005f, black);
        line(e.position, s, -0.055f, -0.005f, -0.087f, -0.073f, black);
        line(e.position, s, 0.002f, 0.024f, 0.048f, 0.005f, black);
        line(e.position, s, 0.048f, 0.005f, 0.084f, 0.045f, black);
        circle(e.position, s, 0.084f, 0.045f, 0.018f, black);
        circle(e.position, s, 0.084f, 0.045f, 0.014f, white);

        // Head and face.
        outlinedCircle(e.position, s, 0.0f, 0.078f, 0.031f, white);
        circle(e.position, s, -0.010f, 0.085f, 0.0035f, black);
        circle(e.position, s, 0.009f, 0.085f, 0.0035f, black);
        triangle(e.position, s, 0.0f, 0.079f, 0.036f, 0.071f, 0.0f, 0.069f, black);
        triangle(e.position, s, 0.003f, 0.076f, 0.028f, 0.071f, 0.003f, 0.072f, orange);

        // Tall black top hat with a red ribbon.
        rect(e.position, s, -0.031f, 0.103f, 0.031f, 0.111f, black);
        rect(e.position, s, -0.021f, 0.107f, 0.021f, 0.164f, black);
        rect(e.position, s, -0.021f, 0.116f, 0.021f, 0.123f, red);
        circle(e.position, s, 0.0f, -0.013f, 0.004f, black);
        circle(e.position, s, 0.0f, -0.036f, 0.004f, black);
    }

    // HARD: stick figure with red Santa hat and a white beard.
    void drawHard(const Enemy& e) {
        glm::vec4 black(0.08f, 0.08f, 0.08f, 1.0f);
        glm::vec4 white = snowColor(e);
        glm::vec4 skin(1.0f, 0.88f, 0.78f, 1.0f);
        glm::vec4 red(0.88f, 0.16f, 0.17f, 1.0f);
        float s = 1.05f;
        // Same leg angle and rotation as the Melee Player.
        float legAngle = 0.0f;
        if (e.blockedByPlayer == false) {
            legAngle = std::sin((float)glfwGetTime() * 10.0f) * 25.0f;
        }

        // Arms, torso and walking legs.
        line(e.position, s, 0.0f, 0.027f, 0.0f, -0.074f, black);
        line(e.position, s, 0.0f, 0.000f, -0.050f, -0.040f, black);
        line(e.position, s, -0.050f, -0.040f, -0.077f, -0.018f, black);
        line(e.position, s, 0.0f, 0.000f, 0.052f, -0.020f, black);
        line(e.position, s, 0.052f, -0.020f, 0.079f, 0.006f, black);
        // Hard Santa: rotate both legs around the hip.
        legLine(e.position, s, 0.0f, -0.074f, legAngle, 0.0f, -0.074f, -0.064f, -0.153f, black);
        legLine(e.position, s, 0.0f, -0.074f, legAngle, -0.064f, -0.153f, -0.087f, -0.153f, black);
        legLine(e.position, s, 0.0f, -0.074f, -legAngle, 0.0f, -0.074f, 0.061f, -0.136f, black);
        legLine(e.position, s, 0.0f, -0.074f, -legAngle, 0.061f, -0.136f, 0.089f, -0.148f, black);

        // Face, eyes, white Santa beard.
        outlinedCircle(e.position, s, 0.0f, 0.067f, 0.036f, skin);
        triangle(e.position, s, -0.028f, 0.059f, 0.028f, 0.059f, 0.0f, 0.001f, black);
        triangle(e.position, s, -0.024f, 0.057f, 0.024f, 0.057f, 0.0f, 0.009f, white);
        circle(e.position, s, -0.013f, 0.075f, 0.0038f, black);
        circle(e.position, s, 0.013f, 0.075f, 0.0038f, black);

        // Santa hat: white brim, red triangle, white pom-pom.
        triangle(e.position, s, -0.037f, 0.095f, 0.028f, 0.095f, 0.024f, 0.172f, black);
        triangle(e.position, s, -0.032f, 0.101f, 0.023f, 0.101f, 0.020f, 0.163f, red);
        rect(e.position, s, -0.039f, 0.092f, 0.037f, 0.105f, black);
        rect(e.position, s, -0.035f, 0.096f, 0.033f, 0.102f, white);
        outlinedCircle(e.position, s, 0.024f, 0.174f, 0.012f, white);
    }

    void drawEnemy(const Enemy& e) {
        if (e.state == EnemyState::Dead) return;

        if (e.type == EnemyType::Easy) {
            faceDirection = -1.0f;
            drawEasy(e);
            faceDirection = 1.0f;
        }
        else if (e.type == EnemyType::Medium) {
            drawMedium(e);
        }
        else if (e.type == EnemyType::Hard) {
            drawHard(e);
        }

        // Small yellow flash when the enemy attacks.
        if (e.state == EnemyState::Attacking) {
            glm::vec4 flash(1.0f, 0.90f, 0.25f, 1.0f);
            if (e.type == EnemyType::Easy) {
                circle(e.position, 1.0f, -0.084f, 0.045f, 0.011f, flash);
            }
            else if (e.type == EnemyType::Medium) {
                circle(e.position, 1.0f, -0.115f, -0.065f, 0.011f, flash);
            }
            else {
                circle(e.position, 1.0f, -0.105f, 0.057f, 0.011f, flash);
            }
        }
        drawHealthNumber(e.health, e.position.x, e.position.y + 0.195f);
    }

    // Both Easy and Medium enemies fire identical ice balls.
    // Their vertical starting positions are set in Enemy.cpp.
    inline void drawProjectile(const EnemyProjectile& p) {
        if (p.active == false) {
            return;
        }

        glm::vec4 black(0.08f, 0.08f, 0.08f, 1.0f);
        glm::vec4 ice(0.60f, 0.90f, 1.0f, 1.0f);
        glm::vec4 shine(0.94f, 1.0f, 1.0f, 1.0f);

        circle(p.position, 1.0f, 0.0f, 0.0f, 0.016f, black);
        circle(p.position, 1.0f, 0.0f, 0.0f, 0.013f, ice);
        circle(p.position, 1.0f, -0.004f, 0.005f, 0.004f, shine);
    }

    inline void cleanup() {
        if (VAO != 0) glDeleteVertexArrays(1, &VAO);
        if (VBO != 0) glDeleteBuffers(1, &VBO);
        if (shaderProgram != 0) glDeleteProgram(shaderProgram);
        VAO = 0;
        VBO = 0;
        shaderProgram = 0;
        locTransform = -1;
        locColor = -1;
    }
}