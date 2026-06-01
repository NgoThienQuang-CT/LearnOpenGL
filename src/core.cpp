//
// Created by ntquang on 5/31/26.
//

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glad/glad.h>

namespace gl
{
bool Init()
{
    return glfwInit();
}

bool LoadFunction()
{
    return gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress));
}

void Terminate()
{
    glfwTerminate();
}
}  // namespace gl