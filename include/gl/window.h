//
// Created by ntquang on 5/31/26.
//

#ifndef CRACK_WINDOW_H
#define CRACK_WINDOW_H

#include "common.h"

namespace gl
{
class Window
{
public:
    Window();
    ~Window();
    Window(const Window& other)            = delete;
    Window& operator=(const Window& other) = delete;

    [[nodiscard]]
    bool Create(int width, int height, const char* title);
    [[maybe_unused]]
    void MakeCurrentContext() const;
    [[nodiscard]]
    bool IsOpen() const;
    [[nodiscard]]
    bool IsKeyPressed(int key) const;
    void Update() const;
    void Close() const;

private:
    GLFWwindow* m_window;
    int m_width;
    int m_height;

    static void framebufferSizeCallback(GLFWwindow* window, int width, int height);
};
}  // namespace gl

#endif  // CRACK_WINDOW_H