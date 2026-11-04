
#pragma once

#include "Enemy.h"
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>

namespace EnemyGraphics {

    struct Context {
        GLuint program = 0;
        GLuint vao = 0;
        GLuint vbo = 0;
        GLint modelUniform = -1;
        GLint colorUniform = -1;
    };

    inline Context& context() {
        static Context ctx;
        return ctx;
    }

    inline GLuint compile(GLenum type, const char* source) {
        GLuint shader = glCreateShader(type);
        glShaderSource(shader, 1, &source, nullptr);
        glCompileShader(shader);

        GLint success = GL_FALSE;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

        if (!success) {
            char log[1024] = {};
            glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
            std::cerr << "Enemy shader compilation error: " << log << '\n';
            glDeleteShader(shader);
            return 0;
        }

        return shader;
    }

    inline bool initialize() {
        Context& c = context();

        if (c.program) return true;

        const char* vertex = R"(
            #version 430 core
            layout(location = 0) in vec2 aPos;
            uniform mat4 uModel;

            void main() {
                gl_Position = uModel * vec4(aPos, 0.0, 1.0);
            }
        )";

        const char* fragment = R"(
            #version 430 core
            uniform vec4 uColor;
            out vec4 FragColor;

            void main() {
                FragColor = uColor;
            }
        )";

        GLuint vs = compile(GL_VERTEX_SHADER, vertex);
        GLuint fs = compile(GL_FRAGMENT_SHADER, fragment);

        if (!vs || !fs) {
            if (vs) glDeleteShader(vs);
            if (fs) glDeleteShader(fs);
            return false;
        }

        c.program = glCreateProgram();
        glAttachShader(c.program, vs);
        glAttachShader(c.program, fs);
        glLinkProgram(c.program);

        glDeleteShader(vs);
        glDeleteShader(fs);

        GLint success = GL_FALSE;
        glGetProgramiv(c.program, GL_LINK_STATUS, &success);

        if (!success) {
            char log[1024] = {};
            glGetProgramInfoLog(c.program, sizeof(log), nullptr, log);
            std::cerr << "Enemy shader link error: " << log << '\n';
            glDeleteProgram(c.program);
            c.program = 0;
            return false;
        }

        c.modelUniform = glGetUniformLocation(c.program, "uModel");
        c.colorUniform = glGetUniformLocation(c.program, "uColor");

        glGenVertexArrays(1, &c.vao);
        glGenBuffers(1, &c.vbo);

        glBindVertexArray(c.vao);
        glBindBuffer(GL_ARRAY_BUFFER, c.vbo);

        glBufferData(GL_ARRAY_BUFFER, 12 * sizeof(float),
            nullptr, GL_DYNAMIC_DRAW);

        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE,
            2 * sizeof(float), nullptr);

        glEnableVertexAttribArray(0);
        glBindVertexArray(0);

        return true;
    }

    inline void cleanup() {
        Context& c = context();

        if (c.vbo) glDeleteBuffers(1, &c.vbo);
        if (c.vao) glDeleteVertexArrays(1, &c.vao);
        if (c.program) glDeleteProgram(c.program);

        c = Context{};
    }

    inline void rect(const glm::vec2& origin, float scale,
        float left, float bottom, float right, float top,
        const glm::vec4& color) {

        Context& c = context();
        if (!c.program) return;

        const float vertices[] = {
            left, bottom, right, bottom, right, top,
            left, bottom, right, top, left, top
        };

        glm::mat4 model(1.0f);

        model = glm::translate(model, glm::vec3(origin, 0.0f));
        model = glm::scale(model, glm::vec3(scale, scale, 1.0f));

        glUseProgram(c.program);

        glUniformMatrix4fv(c.modelUniform, 1, GL_FALSE,
            glm::value_ptr(model));

        glUniform4fv(c.colorUniform, 1, glm::value_ptr(color));

        glBindVertexArray(c.vao);
        glBindBuffer(GL_ARRAY_BUFFER, c.vbo);

        glBufferSubData(GL_ARRAY_BUFFER, 0,
            sizeof(vertices), vertices);

        glDrawArrays(GL_TRIANGLES, 0, 6);

        glBindVertexArray(0);
    }

    // Change the enemy color based on its remaining health.
    // Less health means a stronger red color.
    inline glm::vec4 getEnemyColor(const Enemy& e) {

        glm::vec4 color;

        // Each enemy starts with its own normal color.
        if (e.type == EnemyType::Easy) {
            color = glm::vec4(0.45f, 0.72f, 0.46f, 1.0f);
        }
        else if (e.type == EnemyType::Medium) {
            color = glm::vec4(0.35f, 0.56f, 0.90f, 1.0f);
        }
        else {
            color = glm::vec4(0.70f, 0.54f, 0.34f, 1.0f);
        }

        // Calculate how much health the enemy has lost.
        float healthRatio = (float)e.health / e.maxHealth;
        float damageRatio = 1.0f - healthRatio;

        // Increase red as the enemy takes damage.
        color.r += (1.0f - color.r) * damageRatio;

        // Decrease green and blue to make red stronger.
        color.g *= (1.0f - damageRatio);
        color.b *= (1.0f - damageRatio);

        return color;
    }

    inline void drawEnemy(const Enemy& e) {

        if (e.state == EnemyState::Dead) return;

        const glm::vec4 dark(.10f, .12f, .17f, 1.0f);
        const glm::vec4 metal(.65f, .70f, .76f, 1.0f);
        const glm::vec4 eye(1.0f, .95f, .55f, 1.0f);
        const glm::vec4 barBack(.35f, .08f, .08f, 1.0f);
        const glm::vec4 barFill(.25f, .90f, .32f, 1.0f);
        const glm::vec4 flash(1.0f, .85f, .25f, 1.0f);

        // Get the enemy color based on its current health.
        glm::vec4 base = getEnemyColor(e);

        const float s = e.type == EnemyType::Hard ? 1.20f : 1.0f;

        const auto part = [&](float l, float b, float r,
            float t, const glm::vec4& c) {
            rect(e.position, s, l, b, r, t, c);
        };

        // Enemy legs
        part(-.047f, -.093f, -.008f, -.075f, dark);
        part(.008f, -.093f, .047f, -.075f, dark);

        // Enemy body
        part(-.034f, -.078f, -.014f, -.027f, base);
        part(.014f, -.078f, .034f, -.027f, base);
        part(-.050f, -.040f, .050f, .043f, base);

        // Enemy head
        part(-.031f, .040f, .032f, .095f, base);

        // Enemy face
        part(-.033f, .057f, -.004f, .079f, dark);
        part(-.028f, .064f, -.010f, .074f, eye);

        part(.032f, -.018f, .054f, .020f, metal);

        // Easy enemy weapon
        if (e.type == EnemyType::Easy) {
            part(-.105f, .025f, -.043f, .045f, dark);
            part(-.083f, .045f, -.060f, .062f, metal);
            part(.017f, .095f, .024f, .133f, dark);
            part(.010f, .127f, .032f, .138f, eye);
        }

        // Medium enemy weapon
        else if (e.type == EnemyType::Medium) {
            part(-.112f, -.066f, -.042f, -.036f, dark);
            part(-.095f, -.070f, -.082f, -.031f, metal);
            part(.043f, -.037f, .085f, .045f, dark);
            part(.050f, -.027f, .077f, .028f, metal);
            part(-.050f, .022f, -.025f, .049f, dark);
        }

        // Hard enemy weapon
        else {
            part(-.070f, -.047f, -.048f, .055f, metal);
            part(-.105f, -.052f, -.070f, .059f, dark);
            part(-.100f, -.045f, -.075f, .050f, base);
            part(-.143f, -.015f, -.106f, .010f, metal);
            part(-.153f, -.034f, -.139f, .033f, metal);
            part(.039f, .035f, .080f, .072f, dark);
        }

        // Show attack animation
        if (e.state == EnemyState::Attacking) {
            part(-.125f, .018f, -.105f, .052f, flash);
        }

        // Draw the enemy health bar.
        const float barY =
            e.type == EnemyType::Hard ? .175f : .155f;

        part(-.059f, barY, .059f, barY + .017f, barBack);

        // The green bar becomes smaller as health decreases.
        float ratio = (float)e.health / e.maxHealth;

        part(-.059f, barY,
            -.059f + .118f * ratio,
            barY + .017f, barFill);
    }

    inline void drawProjectile(const EnemyProjectile& p) {

        if (!p.active) return;

        const glm::vec4 color = p.highAttack
            ? glm::vec4(1.0f, .85f, .20f, 1.0f)
            : glm::vec4(.20f, .85f, 1.0f, 1.0f);

        rect(p.position, 1.0f,
            -.022f, -.010f, .012f, .010f, color);

        rect(p.position, 1.0f,
            -.016f, -.003f, -.004f, .003f,
            glm::vec4(1.0f));
    }
}
