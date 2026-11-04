#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>

#include "TextRenderer.h"

#include <algorithm>
#include <iostream>
#include <vector>

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace
{
    const char* textVertexShaderSource = R"(
        #version 430 core
        layout (location = 0) in vec4 vertex;
        out vec2 TexCoords;
        uniform mat4 projection;
        void main()
        {
            gl_Position = projection * vec4(vertex.xy, 0.0, 1.0);
            TexCoords = vertex.zw;
        }
    )";

    const char* textFragmentShaderSource = R"(
        #version 430 core
        in vec2 TexCoords;
        out vec4 FragColor;
        uniform sampler2D text;
        uniform vec3 textColor;
        void main()
        {
            float alpha = texture(text, TexCoords).r;
            FragColor = vec4(textColor, alpha);
        }
    )";

    GLuint compileTextShader(GLenum shaderType, const char* source)
    {
        GLuint shader = glCreateShader(shaderType);
        glShaderSource(shader, 1, &source, nullptr);
        glCompileShader(shader);

        GLint success = GL_FALSE;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (success == GL_FALSE)
        {
            char infoLog[512]{};
            glGetShaderInfoLog(shader, sizeof(infoLog), nullptr, infoLog);
            std::cerr << "Text shader compile error:\n" << infoLog << '\n';
            glDeleteShader(shader);
            return 0;
        }

        return shader;
    }

    GLuint createTextShaderProgram()
    {
        GLuint vertexShader = compileTextShader(
            GL_VERTEX_SHADER, textVertexShaderSource);
        GLuint fragmentShader = compileTextShader(
            GL_FRAGMENT_SHADER, textFragmentShaderSource);

        if (vertexShader == 0 || fragmentShader == 0)
        {
            if (vertexShader != 0)
                glDeleteShader(vertexShader);
            if (fragmentShader != 0)
                glDeleteShader(fragmentShader);
            return 0;
        }

        GLuint program = glCreateProgram();
        glAttachShader(program, vertexShader);
        glAttachShader(program, fragmentShader);
        glLinkProgram(program);

        GLint success = GL_FALSE;
        glGetProgramiv(program, GL_LINK_STATUS, &success);
        if (success == GL_FALSE)
        {
            char infoLog[512]{};
            glGetProgramInfoLog(program, sizeof(infoLog), nullptr, infoLog);
            std::cerr << "Text shader link error:\n" << infoLog << '\n';
            glDeleteProgram(program);
            program = 0;
        }

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        return program;
    }

    bool loadCharacters(HDC deviceContext,
        std::map<unsigned char, TextRenderer::Character>& characters)
    {
        MAT2 transform{};
        transform.eM11.value = 1;
        transform.eM22.value = 1;

        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

        for (unsigned int code = 0; code < 128; ++code)
        {
            if (code < 32 || code == 127)
            {
                characters.emplace(static_cast<unsigned char>(code),
                    TextRenderer::Character{});
                continue;
            }

            GLYPHMETRICS metrics{};
            const WCHAR characterCode = static_cast<WCHAR>(code);

            if (code == 32)
            {
                int characterWidth = 0;
                if (GetCharWidth32W(deviceContext, characterCode,
                    characterCode, &characterWidth) == 0)
                {
                    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
                    return false;
                }

                TextRenderer::Character space{};
                space.advance = static_cast<unsigned int>(
                    std::max(characterWidth, 0));
                characters.emplace(static_cast<unsigned char>(code), space);
                continue;
            }

            const DWORD bitmapSize = GetGlyphOutlineW(
                deviceContext, characterCode, GGO_GRAY8_BITMAP,
                &metrics, 0, nullptr, &transform);

            if (bitmapSize == GDI_ERROR)
            {
                glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
                return false;
            }

            TextRenderer::Character character{};
            character.size = glm::ivec2(
                static_cast<int>(metrics.gmBlackBoxX),
                static_cast<int>(metrics.gmBlackBoxY));
            character.bearing = glm::ivec2(
                metrics.gmptGlyphOrigin.x,
                metrics.gmptGlyphOrigin.y);
            character.advance = static_cast<unsigned int>(
                std::max<short>(metrics.gmCellIncX, 0));

            if (bitmapSize > 0 && character.size.x > 0 && character.size.y > 0)
            {
                std::vector<unsigned char> grayBitmap(bitmapSize);
                if (GetGlyphOutlineW(
                    deviceContext, characterCode, GGO_GRAY8_BITMAP,
                    &metrics, bitmapSize, grayBitmap.data(), &transform) == GDI_ERROR)
                {
                    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
                    return false;
                }

                const int sourceStride = (character.size.x + 3) & ~3;
                std::vector<unsigned char> bitmap(
                    static_cast<size_t>(character.size.x) * character.size.y);

                for (int row = 0; row < character.size.y; ++row)
                {
                    for (int column = 0; column < character.size.x; ++column)
                    {
                        const unsigned char coverage =
                            grayBitmap[row * sourceStride + column];
                        bitmap[row * character.size.x + column] =
                            static_cast<unsigned char>((coverage * 255) / 64);
                    }
                }

                glGenTextures(1, &character.texture);
                glBindTexture(GL_TEXTURE_2D, character.texture);
                glTexImage2D(
                    GL_TEXTURE_2D,
                    0,
                    GL_RED,
                    character.size.x,
                    character.size.y,
                    0,
                    GL_RED,
                    GL_UNSIGNED_BYTE,
                    bitmap.data());
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            }

            characters.emplace(static_cast<unsigned char>(code), character);
        }

        glBindTexture(GL_TEXTURE_2D, 0);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
        return true;
    }
}

bool TextRenderer::initialize(unsigned int width, unsigned int height)
{
    screenWidth = width;
    screenHeight = height;

    HDC deviceContext = CreateCompatibleDC(nullptr);
    if (deviceContext == nullptr)
    {
        std::cerr << "Text renderer could not create a GDI device context.\n";
        return false;
    }

    HFONT font = CreateFontW(
        -48, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Arial");
    if (font == nullptr)
    {
        DeleteDC(deviceContext);
        std::cerr << "Text renderer could not create the Arial font.\n";
        return false;
    }

    HGDIOBJ previousFont = SelectObject(deviceContext, font);
    const bool charactersLoaded = loadCharacters(deviceContext, characters);
    SelectObject(deviceContext, previousFont);
    DeleteObject(font);
    DeleteDC(deviceContext);

    if (!charactersLoaded)
    {
        cleanup();
        std::cerr << "Text renderer could not rasterize the ASCII glyphs.\n";
        return false;
    }

    shaderProgram = createTextShaderProgram();
    if (shaderProgram == 0)
    {
        cleanup();
        return false;
    }

    glUseProgram(shaderProgram);
    const GLint projectionLocation = glGetUniformLocation(shaderProgram, "projection");
    textColorLocation = glGetUniformLocation(shaderProgram, "textColor");
    glUniform1i(glGetUniformLocation(shaderProgram, "text"), 0);

    const glm::mat4 projection = glm::ortho(
        0.0f, static_cast<float>(screenWidth),
        0.0f, static_cast<float>(screenHeight));
    glUniformMatrix4fv(
        projectionLocation, 1, GL_FALSE, glm::value_ptr(projection));

    glGenVertexArrays(1, &vertexArray);
    glGenBuffers(1, &vertexBuffer);
    glBindVertexArray(vertexArray);
    glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 4, nullptr, GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE,
        4 * sizeof(float), nullptr);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
    glUseProgram(0);

    return true;
}

void TextRenderer::renderText(const std::string& text, float x, float y,
    float scale, const glm::vec3& color) const
{
    if (shaderProgram == 0 || vertexArray == 0)
        return;

    const GLboolean blendingWasEnabled = glIsEnabled(GL_BLEND);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glUseProgram(shaderProgram);
    glUniform3f(textColorLocation, color.x, color.y, color.z);
    glActiveTexture(GL_TEXTURE0);
    glBindVertexArray(vertexArray);

    for (unsigned char characterCode : text)
    {
        const unsigned char safeCode = characterCode < 128 ? characterCode : '?';
        const auto found = characters.find(safeCode);
        if (found == characters.end())
            continue;

        const Character& character = found->second;
        const float xpos = x + character.bearing.x * scale;
        const float ypos = y - (character.size.y - character.bearing.y) * scale;
        const float width = character.size.x * scale;
        const float height = character.size.y * scale;

        if (character.texture != 0)
        {
            const float vertices[6][4] = {
                { xpos,         ypos + height, 0.0f, 0.0f },
                { xpos,         ypos,          0.0f, 1.0f },
                { xpos + width, ypos,          1.0f, 1.0f },
                { xpos,         ypos + height, 0.0f, 0.0f },
                { xpos + width, ypos,          1.0f, 1.0f },
                { xpos + width, ypos + height, 1.0f, 0.0f }
            };

            glBindTexture(GL_TEXTURE_2D, character.texture);
            glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer);
            glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
            glDrawArrays(GL_TRIANGLES, 0, 6);
        }

        x += character.advance * scale;
    }

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);
    glUseProgram(0);

    if (blendingWasEnabled == GL_FALSE)
        glDisable(GL_BLEND);
}

void TextRenderer::cleanup()
{
    for (auto& [code, character] : characters)
    {
        (void)code;
        if (character.texture != 0)
            glDeleteTextures(1, &character.texture);
    }
    characters.clear();

    if (vertexBuffer != 0)
        glDeleteBuffers(1, &vertexBuffer);
    if (vertexArray != 0)
        glDeleteVertexArrays(1, &vertexArray);
    if (shaderProgram != 0)
        glDeleteProgram(shaderProgram);

    vertexBuffer = 0;
    vertexArray = 0;
    shaderProgram = 0;
    textColorLocation = -1;
}
