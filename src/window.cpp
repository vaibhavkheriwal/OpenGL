#include <iostream>
#include <thread>
#include <atomic>
#include <string>
#include <fstream>
#include <sstream>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

std::string fileReader(const std::string& filePath);
std::atomic<float> posX = {0.0f}, posY = {0.0f}, posZ = {0.0f};
std::atomic<bool> closeAllThread = {false};

int main()
{
    std::thread inputValuesThread([](){
        float x = 1, y = 1, z = 1;
        while (!closeAllThread.load())
        {
            posX.store(x);
            posY.store(y);
            posZ.store(z);

            std::cout<<"Scale"<<std::endl;
            std::cout<<"X Y Z: ";
            std::cin>>x>>y>>z;
        }
    });

    unsigned int VBO, VAO, colorVBO, vertexShader, fragmentShader, shaderProgram;
    int shaderAngleLocation, tetrahedronModelLocation, framebufferHeight, framebufferWidth;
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

    glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);
    glViewport(0, 0, framebufferWidth, framebufferHeight);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);

    float tetrahedron_vertices[] = {
        0.0f,  0.5f,  0.0f,
        0.5f, -0.5f,  0.0f,
        -0.5f, -0.5f,  0.0f,

        0.0f, -0.1667f, -0.8165f,
        0.0f,  0.5f,  0.0f,
        -0.5f, -0.5f,  0.0f,

        0.0f, -0.1667f, -0.8165f,
        -0.5f, -0.5f,  0.0f,
        0.5f, -0.5f,  0.0f,

        0.0f, -0.1667f, -0.8165f,
        0.5f, -0.5f,  0.0f,
        0.0f,  0.5f,  0.0f
    };

    float color_tetrahedron_face[] = {
        1.0f, 0.0f, 0.0f, 1.0f,
        1.0f, 0.0f, 0.0f, 1.0f,
        1.0f, 0.0f, 0.0f, 1.0f,

        0.0f, 1.0f, 0.0f, 1.0f,
        0.0f, 1.0f, 0.0f, 1.0f,
        0.0f, 1.0f, 0.0f, 1.0f,

        0.0f, 0.0f, 1.0f, 1.0f,
        0.0f, 0.0f, 1.0f, 1.0f,
        0.0f, 0.0f, 1.0f, 1.0f,

        1.0f, 1.0f, 0.0f, 1.0f,
        1.0f, 1.0f, 0.0f, 1.0f,
        1.0f, 1.0f, 0.0f, 1.0f
    };

    glm::mat4 tetrahedronModel = glm::mat4(1.0f);

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(tetrahedron_vertices), tetrahedron_vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glGenBuffers(1, &colorVBO);
    glBindBuffer(GL_ARRAY_BUFFER, colorVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(color_tetrahedron_face), color_tetrahedron_face, GL_STATIC_DRAW);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);

    vertexShader = glCreateShader(GL_VERTEX_SHADER);
    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, nullptr);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, nullptr);
    glCompileShader(vertexShader);
    glCompileShader(fragmentShader);

    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    glUseProgram(shaderProgram);

    shaderAngleLocation = glGetUniformLocation(shaderProgram, "angle");
    tetrahedronModelLocation = glGetUniformLocation(shaderProgram, "tetrahedronModel");

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    
    while (!glfwWindowShouldClose(window))
    {
        angle += 0.001f;
        tetrahedronModel = glm::mat4(1.0f);
        tetrahedronModel = glm::scale(tetrahedronModel, glm::vec3(posX.load(), posY.load(), posZ.load()));
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

        glUniform1f(shaderAngleLocation, angle);
        glUniformMatrix4fv(tetrahedronModelLocation, 1, GL_FALSE, glm::value_ptr(tetrahedronModel));

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glDrawArrays(GL_TRIANGLES, 0, 12);
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    
    closeAllThread.store(true);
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