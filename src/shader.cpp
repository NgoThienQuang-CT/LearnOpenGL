//
// Created by ntquang on 6/1/26.
//

#include "gl/shader.h"

#include <format>
#include <fstream>
#include <sstream>

#include "gl/common.h"

namespace gl
{
Shader::Shader(const char* vertex_path, const char* fragment_path)
{
    std::string vertex_code_tmp{}, fragment_code_tmp{};

    std::ifstream vertex_file{}, fragment_file{};
    vertex_file.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    fragment_file.exceptions(std::ifstream::failbit | std::ifstream::badbit);

    try {
        vertex_file.open(vertex_path);
        fragment_file.open(fragment_path);

        std::stringstream vertex_stream{}, fragment_stream{};
        vertex_stream << vertex_file.rdbuf();
        fragment_stream << fragment_file.rdbuf();

        vertex_file.close();
        fragment_file.close();

        vertex_code_tmp   = vertex_stream.str();
        fragment_code_tmp = fragment_stream.str();

    } catch (std::ifstream::failure& e) {
        std::string msg("ERROR::SHADER::CANNOT_READ_FILE: ");
        msg += e.what();
        throw std::runtime_error(msg);
    }

    const char* vertex_code{ vertex_code_tmp.c_str() };
    const char* fragment_code{ fragment_code_tmp.c_str() };

    unsigned int vertex{ glCreateShader(GL_VERTEX_SHADER) };
    glShaderSource(vertex, 1, &vertex_code, nullptr);
    glCompileShader(vertex);
    checkCompileErrors(vertex, "VERTEX");

    unsigned int fragment{ glCreateShader(GL_FRAGMENT_SHADER) };
    glShaderSource(fragment, 1, &fragment_code, nullptr);
    glCompileShader(fragment);
    checkCompileErrors(fragment, "FRAGMENT");

    m_shader = glCreateProgram();
    glAttachShader(m_shader, vertex);
    glAttachShader(m_shader, fragment);
    glLinkProgram(m_shader);
    checkCompileErrors(m_shader, "PROGRAM");

    glDeleteShader(vertex);
    glDeleteShader(fragment);
}

void Shader::Use() const
{
    glUseProgram(m_shader);
}

void Shader::SetBool(const std::string& name, const bool value) const
{
    glUniform1i(glGetUniformLocation(m_shader, name.c_str()), static_cast<int>(value));
}

void Shader::SetInt(const std::string& name, const int value) const
{
    glUniform1i(glGetUniformLocation(m_shader, name.c_str()), value);
}

void Shader::SetFloat(const std::string& name, const float value) const
{
    glUniform1f(glGetUniformLocation(m_shader, name.c_str()), value);
}

void Shader::checkCompileErrors(const unsigned int shader, const std::string& type) const
{
    int success{};
    char info_log[1024]{};
    if (type != "PROGRAM") {
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(shader, 1024, nullptr, info_log);
            std::string msg{ std::format("ERROR::SHADER::{}::COMPILED_FAILED\n", type) };
            msg += info_log;
            throw std::runtime_error(msg);
        }
    } else {
        glGetProgramiv(m_shader, GL_LINK_STATUS, &success);
        if (!success) {
            glGetProgramInfoLog(m_shader, 1024, nullptr, info_log);
            std::string msg{ std::format("ERROR::SHADER::{}::LINKING_FAILED\n", type) };
            msg += info_log;
            throw std::runtime_error(msg);
        }
    }
}
}  // namespace gl