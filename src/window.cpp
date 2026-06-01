//
// Created by ntquang on 5/31/26.
//

#include "gl/window.h"

#include "gl/common.h"

namespace gl
{
Window::Window() : m_window(nullptr), m_width(0), m_height(0) {}

Window::~Window()
{
    if (m_window != nullptr) {
        glfwDestroyWindow(m_window);
    }
}

bool Window::Create(const int width, const int height, const char* title)
{
    m_width  = width;
    m_height = height;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    m_window = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (m_window == nullptr) {
        return false;
    }

    glfwMakeContextCurrent(m_window);
    glfwSetWindowUserPointer(m_window, this);
    glfwSetFramebufferSizeCallback(m_window, framebufferSizeCallback);

    return true;
}

void Window::MakeCurrentContext() const
{
    if (m_window != nullptr) {
        glfwMakeContextCurrent(m_window);
    }
}

bool Window::IsOpen() const
{
    return m_window != nullptr && !glfwWindowShouldClose(m_window);
}

bool Window::IsKeyPressed(const int key) const
{
    return m_window != nullptr && glfwGetKey(m_window, key) == GLFW_PRESS;
}

void Window::Update() const
{
    if (m_window == nullptr) {
        return;
    }

    glfwSwapBuffers(m_window);
    glfwPollEvents();
}

void Window::Close() const
{
    if (m_window != nullptr) {
        glfwSetWindowShouldClose(m_window, true);
    }
}

void Window::framebufferSizeCallback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);

    if (auto* window_ptr = static_cast<Window*>(glfwGetWindowUserPointer(window)); window_ptr != nullptr) {
        window_ptr->m_width  = width;
        window_ptr->m_height = height;
    }
}
}  // namespace gl