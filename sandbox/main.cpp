#define _USE_MATH_DEFINES

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <stdio.h>
#include <iostream>
#include <vector>
#include <memory>
#include <ctime>
#include <random>

#include "Application.hpp"

std::unique_ptr<Application> application;

int windowWidth = 640;
int windowHeight = 480;

// void animate()
// {
//     for (int i = 0; i < colorBoxesModels.size(); i++) {
//         colorBoxesModels[i] = glm::rotate(colorBoxesModels[i], 0.01f, glm::vec3(0, 0, 1));
//     }
// }

void resize_window(GLFWwindow *window, int width, int height)
{
    application->resizeWindow(width, height);
}

void keyboard(GLFWwindow *window, int key, int scancode, int action, int mods)
{
    application->keyboard(key, scancode, action, mods);
}

int main(void)
{
    srand((unsigned int)time(NULL));

    GLFWwindow *window;

    if (!glfwInit())
        return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    window = glfwCreateWindow(windowWidth, windowHeight, "Final project", NULL, NULL);
    if (!window) {
        glfwTerminate();
        std::cout << "Failed to create a window" << std::endl;
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    glewExperimental = GL_TRUE;
    GLenum err = glewInit();
    if (err != GLEW_OK) {
        std::cout << "GLEW Error" << std::endl;
        return -1;
    }

    if (!GLEW_VERSION_3_3) {
        std::cout << "Brak OpenGL 3.3!" << std::endl;
        return -1;
    }

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glEnable(GL_CULL_FACE);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    glClearColor(0.2f, 0.2f, 0.2f, 1.f);

    glfwSetKeyCallback(window, keyboard);
    glfwSetFramebufferSizeCallback(window, resize_window);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330 core");

    ImGui::StyleColorsDark();

    application = std::make_unique<Application>(windowWidth, windowHeight, window);
    application->run();

    application.reset();

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwTerminate();

    return 0;
}
