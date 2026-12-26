#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

std::string fileReader(const std::string& filePath);

int main()
{
    unsigned int VAO, VBO, vertexShader, fragmentShader, shaderProgram;
    int shaderAngleLocation;
    float angle = 0.0f;

    std::string vertexShaderCode = fileReader("shader/vertex.glsl");
    std::string fragmentShaderCode = fileReader("shader/fragment.glsl");

    const char* vertexShaderSource = vertexShaderCode.c_str();
    const char* fragmentShaderSource = fragmentShaderCode.c_str();

    glfwInit();

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow * window = glfwCreateWindow(700, 500, "Test_OpenGL", nullptr, nullptr);
    glfwMakeContextCurrent(window);
    gladLoadGL((GLADloadfunc)glfwGetProcAddress);
    glEnable(GL_DEPTH_TEST);

    float triangle_vertices[] = {
        0.0f,  0.5f,  0.0f,
        -0.5f, -0.5f,  0.0f,
        0.5f, -0.5f,  0.0f,

        0.0f, -0.1667f, -0.8165f,
        0.0f,  0.5f,  0.0f,
        -0.5f, -0.5f,  0.0f,

        0.0f, -0.1667f, -0.8165f,
        -0.5f, -0.5f,  0.0f,
        0.5f, -0.5f,  0.0f,

        0.0f, -0.1667f, -0.8165f,
        0.0f,  0.5f,  0.0f,
        0.5f, -0.5f,  0.0f
    };

    glGenBuffers(1, &VBO);
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(triangle_vertices), triangle_vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, nullptr);
    glCompileShader(vertexShader);
    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, nullptr);
    glCompileShader(fragmentShader);
    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    glUseProgram(shaderProgram);

    shaderAngleLocation = glGetUniformLocation(shaderProgram, "angle");

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    while (!glfwWindowShouldClose(window))
    {
        angle += 0.001f;
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glUniform1f(shaderAngleLocation, angle);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glDrawArrays(GL_TRIANGLES, 0, 12);
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}

std::string fileReader(const std::string& filePath)
{
    std::ifstream file(filePath);
    std::stringstream fileText;
    fileText << file.rdbuf();
    return fileText.str();
}