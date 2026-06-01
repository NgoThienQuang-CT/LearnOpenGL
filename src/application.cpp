//
// Created by ntquang on 5/31/26.
//
#include "application.h"

#include "gl/core.h"
#include "gl/shader.h"

Application::Application()
{
    if (!gl::Init()) {
        throw std::runtime_error("Failed to initialize Graphics Library Framework (GLFW)");
    }

    window = std::make_unique<gl::Window>();
    if (!window->Create(800, 600, "Crack")) {
        throw std::runtime_error("Failed to create window");
    }

    if (!gl::LoadFunction()) {
        throw std::runtime_error("Failed to load OpenGL function pointer (GLAD)");
    }
}

Application::~Application()
{
    window.reset();
    gl::Terminate();
}

void Application::Run() const
{
    const gl::Shader shader("shader/shader.vert", "shader/shader.frag");

    // clang-format off
    constexpr float vertices[] = {
        // positions         // colors
         0.5f, -0.5f, 0.0f,  1.0f, 0.0f, 0.0f,   // bottom right
        -0.5f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f,   // bottom left
         0.0f,  0.5f, 0.0f,  0.0f, 0.0f, 1.0f    // top
    };
    // clang-format on

    unsigned int VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), nullptr);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), reinterpret_cast<void*>(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(VAO);

    shader.Use();

    while (window->IsOpen()) {
        processInput();

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        window->Update();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

void Application::processInput() const
{
    if (window->IsKeyPressed(GLFW_KEY_ESCAPE)) {
        window->Close();
    }
}