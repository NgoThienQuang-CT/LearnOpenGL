#include <print>

#include "application.h"
#include "gl/core.h"

int main()
{
    try {
        const Application app;
        app.Run();

    } catch (const std::exception& e) {
        std::println(stderr, "Crack Error: {}", e.what());
        gl::Terminate();
        return -1;
    }

    return 0;
}
