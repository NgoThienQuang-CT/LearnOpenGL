//
// Created by ntquang on 5/31/26.
//

#ifndef CRACK_APPLICATION_H
#define CRACK_APPLICATION_H
#include <memory>

#include "gl/window.h"

class Application
{
public:
    Application();
    ~Application();
    void Run() const;

private:
    std::unique_ptr<gl::Window> window;

    void processInput() const;
};

#endif  // CRACK_APPLICATION_H
