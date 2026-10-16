#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>

#include "lane.h"
#include "player.h"

// World rendering shaders.
const char* worldVertexShaderSource = R"(
    #version 430 core

    layout (location = 0) in vec2 aPos;

    void main()
    {
        gl_Position = vec4(aPos, 0.0, 1.0);
    }
)";

const char* worldFragmentShaderSource = R"(
    #version 430 core

    uniform vec4 uColor;

    out vec4 FragColor;

    void main()
    {
        FragColor = uColor;
    }
)";

GLuint compileWorldShader(GLenum type, const char* source)
{
    GLuint shader = glCreateShader(type);

    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint success = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success)
    {
        char infoLog[1024];
        glGetShaderInfoLog(shader, sizeof(infoLog), nullptr, infoLog);

        std::cerr << "World shader compilation failed:\n"
            << infoLog << '\n';

        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

GLuint createWorldShaderProgram()
{
    GLuint vertexShader =
        compileWorldShader(GL_VERTEX_SHADER, worldVertexShaderSource);

    GLuint fragmentShader =
        compileWorldShader(GL_FRAGMENT_SHADER, worldFragmentShaderSource);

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

    if (!success)
    {
        char infoLog[1024];
        glGetProgramInfoLog(program, sizeof(infoLog), nullptr, infoLog);

        std::cerr << "World shader linking failed:\n"
            << infoLog << '\n';

        glDeleteProgram(program);
        program = 0;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return program;
}

// Draw a rectangle using two triangles.
void drawRect(
    GLuint shaderProgram,
    GLuint VAO,
    GLuint VBO,
    GLint colorLocation,
    float xLeft,
    float yBottom,
    float xRight,
    float yTop,
    float r,
    float g,
    float b,
    float a = 1.0f)
{
    float vertices[] =
    {
        xLeft,  yBottom,
        xRight, yBottom,
        xRight, yTop,

        xLeft,  yBottom,
        xRight, yTop,
        xLeft,  yTop
    };

    glUseProgram(shaderProgram);

    glUniform4f(colorLocation, r, g, b, a);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferSubData(
        GL_ARRAY_BUFFER,
        0,
        sizeof(vertices),
        vertices);

    glDrawArrays(GL_TRIANGLES, 0, 6);

    glBindVertexArray(0);
}

// Convert mouse position into OpenGL's normalized device coordinates.
void getMouseNDC(
    GLFWwindow* window,
    double& mouseX,
    double& mouseY)
{
    double pixelX;
    double pixelY;

    glfwGetCursorPos(window, &pixelX, &pixelY);

    int windowWidth;
    int windowHeight;

    glfwGetWindowSize(window, &windowWidth, &windowHeight);

    mouseX = (2.0 * pixelX / windowWidth) - 1.0;
    mouseY = 1.0 - (2.0 * pixelY / windowHeight);
}

int main()
{
    // 1. Initialize GLFW.
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW.\n";
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(
        GLFW_OPENGL_PROFILE,
        GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(
        WIDTH,
        HEIGHT,
        "Game World - Player Integration",
        nullptr,
        nullptr);

    if (!window)
    {
        std::cerr << "Failed to create GLFW window.\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    // 2. Initialize GLAD.
    if (!gladLoadGLLoader(
        reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    {
        std::cerr << "Failed to initialize GLAD.\n";

        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    glViewport(0, 0, WIDTH, HEIGHT);

    // 3. Initialize the world shader.
    GLuint worldShaderProgram = createWorldShaderProgram();

    if (worldShaderProgram == 0)
    {
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    GLint colorLocation =
        glGetUniformLocation(worldShaderProgram, "uColor");

    // 4. Create the world VAO and VBO.
    GLuint worldVAO;
    GLuint worldVBO;

    glGenVertexArrays(1, &worldVAO);
    glGenBuffers(1, &worldVBO);

    glBindVertexArray(worldVAO);
    glBindBuffer(GL_ARRAY_BUFFER, worldVBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        18 * sizeof(float),
        nullptr,
        GL_DYNAMIC_DRAW);

    glVertexAttribPointer(
        0, 2, GL_FLOAT, GL_FALSE,
        2 * sizeof(float), (void*)0);

    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // 5. Initialize player rendering.
    if (!initializePlayerGraphics())
    {
        std::cerr << "Failed to initialize player graphics.\n";

        glDeleteBuffers(1, &worldVBO);
        glDeleteVertexArrays(1, &worldVAO);
        glDeleteProgram(worldShaderProgram);

        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    // Keyboard controls are handled by player.cpp.
    glfwSetKeyCallback(window, keyCallback);

    // World colors.
    const float backgroundR = 0.08f;
    const float backgroundG = 0.10f;
    const float backgroundB = 0.14f;

    const float laneR = 0.20f;
    const float laneG = 0.25f;
    const float laneB = 0.30f;

    const float hoverR = 0.35f;
    const float hoverG = 0.45f;
    const float hoverB = 0.55f;

    const float selectedR = 0.20f;
    const float selectedG = 0.50f;
    const float selectedB = 0.35f;

    int hoveredLane = -1;
    bool leftMouseWasDown = false;

    double previousTime = glfwGetTime();

    std::cout << "Controls:\n"
        << "  Mouse click: select/deselect a lane\n"
        << "  1, 2, 3: choose a keyboard lane\n"
        << "  SPACE: spawn a Melee player\n"
        << "  W / UP: jump\n"
        << "  S / DOWN: duck\n"
        << "  ESC: exit\n";

    // 6. Main game loop.
    while (!glfwWindowShouldClose(window))
    {
        double currentTime = glfwGetTime();

        float dt = static_cast<float>(currentTime - previousTime);
        previousTime = currentTime;

        glfwPollEvents();

        // Get mouse position in normalized device coordinates.
        double mouseX;
        double mouseY;

        getMouseNDC(window, mouseX, mouseY);

        // Find the lane under the cursor.
        hoveredLane = -1;

        for (int i = 0; i < LANES; ++i)
        {
            if (mouseX >= lanes[i].xStart &&
                mouseX <= lanes[i].xEnd &&
                mouseY >= lanes[i].yBottom &&
                mouseY <= lanes[i].yTop)
            {
                hoveredLane = i;
                break;
            }
        }

        // Toggle lane selection on a new left mouse click.
        bool leftMouseDown =
            glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT)
            == GLFW_PRESS;

        if (leftMouseDown && !leftMouseWasDown &&
            hoveredLane != -1)
        {
            lanes[hoveredLane].isSelected =
                !lanes[hoveredLane].isSelected;

            std::cout
                << (lanes[hoveredLane].isSelected
                    ? "Selected lane "
                    : "Deselected lane ")
                << lanes[hoveredLane].id
                << '\n';
        }

        leftMouseWasDown = leftMouseDown;

        // Update player positions and movement states.
        update(dt);

        // Clear the screen.
        glClearColor(
            backgroundR,
            backgroundG,
            backgroundB,
            1.0f);

        glClear(GL_COLOR_BUFFER_BIT);

        // Draw the background.
        drawRect(
            worldShaderProgram, worldVAO, worldVBO, colorLocation,
            -1.0f, -1.0f, 1.0f, 1.0f,
            backgroundR, backgroundG, backgroundB);

        // Draw lanes and show hover/selection states.
        for (int i = 0; i < LANES; ++i)
        {
            float r = laneR;
            float g = laneG;
            float b = laneB;

            if (i == hoveredLane)
            {
                r = hoverR;
                g = hoverG;
                b = hoverB;
            }

            // Selected color takes priority over hover color.
            if (lanes[i].isSelected)
            {
                r = selectedR;
                g = selectedG;
                b = selectedB;
            }

            drawRect(
                worldShaderProgram, worldVAO, worldVBO, colorLocation,
                lanes[i].xStart,
                lanes[i].yBottom,
                lanes[i].xEnd,
                lanes[i].yTop,
                r, g, b);

            // Small marker on the left side of selected lanes.
            if (lanes[i].isSelected)
            {
                drawRect(
                    worldShaderProgram, worldVAO, worldVBO, colorLocation,
                    lanes[i].xStart,
                    lanes[i].yBottom,
                    lanes[i].xStart + 0.025f,
                    lanes[i].yTop,
                    0.95f, 0.65f, 0.20f);
            }
        }

        // Draw the player's home-base boundary.
        drawRect(
            worldShaderProgram, worldVAO, worldVBO, colorLocation,
            -0.90f, -0.85f, -0.86f, 0.85f,
            0.20f, 0.65f, 0.95f);

        // Draw the opposite boundary.
        drawRect(
            worldShaderProgram, worldVAO, worldVBO, colorLocation,
            0.84f, -0.85f, 0.88f, 0.85f,
            0.90f, 0.35f, 0.25f);

        // Draw players on top of the world.
        render();

        glfwSwapBuffers(window);
    }

    // 7. Clean up graphics resources while the context still exists.
    cleanupPlayerGraphics();

    glDeleteBuffers(1, &worldVBO);
    glDeleteVertexArrays(1, &worldVAO);
    glDeleteProgram(worldShaderProgram);

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}