#include <GLFW/glfw3.h>

int main()
{
    glfwInit();
    GLFWwindow * window = glfwCreateWindow(700, 500, "Test_OpenGL", nullptr, nullptr);
    glfwMakeContextCurrent(window);

    while (!glfwWindowShouldClose(window))
    {
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
