#include "player.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

int main()
{
    // --------------------------------------
    // 1. Initialize GLFW
    // --------------------------------------

    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW\n";
        return -1;
    }

    // Use OpenGL 4.3 Core Profile
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // --------------------------------------
    // 2. Create Window
    // --------------------------------------

    GLFWwindow* window = glfwCreateWindow(
        WIDTH,
        HEIGHT,
        "Melee Player - Tasks 2.1 to 2.10",
        nullptr,
        nullptr
    );

    if (window == nullptr)
    {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    // Enable VSync
    glfwSwapInterval(1);

    // --------------------------------------
    // 3. Initialize GLAD
    // --------------------------------------

    if (!gladLoadGLLoader(
        (GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "Failed to initialize GLAD\n";

        glfwDestroyWindow(window);
        glfwTerminate();

        return -1;
    }

    // Set viewport
    glViewport(0, 0, WIDTH, HEIGHT);

    // --------------------------------------
    // 4. Initialize Player Graphics
    // --------------------------------------

    if (!initializePlayerGraphics())
    {
        std::cerr
            << "Failed to initialize player graphics\n";

        glfwDestroyWindow(window);
        glfwTerminate();

        return -1;
    }

    // --------------------------------------
    // 5. Register Keyboard Callback
    // --------------------------------------

    glfwSetKeyCallback(window, keyCallback);

    // --------------------------------------
    // 6. Spawn Test Players
    // --------------------------------------

    spawnMelee(0);
    spawnMelee(1);
    spawnMelee(2);

   
    // --------------------------------------
    // 8. Display Controls
    // --------------------------------------

    std::cout << "============================\n";
    std::cout << "   MELEE PLAYER TEST GAME   \n";
    std::cout << "============================\n";

    std::cout << "1 / 2 / 3 : Select lane\n";
    std::cout << "SPACE     : Spawn Melee Player\n";
    std::cout << "E         : Spawn Test Enemy\n";
    std::cout << "W / UP    : Jump\n";
    std::cout << "S / DOWN  : Duck\n";
    std::cout << "ESC       : Exit\n";

    // --------------------------------------
    // 9. Delta Time
    // --------------------------------------

    float previous = (float)glfwGetTime();

    // --------------------------------------
    // 10. Main Game Loop
    // --------------------------------------

    while (!glfwWindowShouldClose(window))
    {
        // Calculate delta time
        float now = (float)glfwGetTime();

        float dt = now - previous;

        previous = now;

        // Process keyboard and window events
        glfwPollEvents();

        // Clear previous frame
        glClearColor(
            0.10f,
            0.10f,
            0.15f,
            1.0f
        );

        glClear(GL_COLOR_BUFFER_BIT);

        // Update player and enemy logic
        update(dt);

        // Draw lanes, players, and enemies
        render();

        // Display completed frame
        glfwSwapBuffers(window);
    }

    // --------------------------------------
    // 11. Cleanup
    // --------------------------------------

    cleanupPlayerGraphics();

    glfwDestroyWindow(window);

    glfwTerminate();

    return 0;
}
