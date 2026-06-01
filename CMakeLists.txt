cmake_minimum_required(VERSION 4.2)
project(crack)

set(CMAKE_CXX_STANDARD 23)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

add_executable(crack
        src/main.cpp
        external/glad/glad.c
        include/gl/core.h
        src/core.cpp
        src/window.cpp
        include/gl/window.h
        include/gl/common.h
        src/application.cpp
        src/application.h
        src/shader.cpp
        include/gl/shader.h
)

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(${PROJECT_NAME} PRIVATE OpenGL::GL glfw)

add_custom_command(
        TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/shader
        ${CMAKE_CURRENT_BINARY_DIR}/shader
)