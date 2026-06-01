//
// Created by ntquang on 6/1/26.
//

#ifndef CRACK_SHADER_H
#define CRACK_SHADER_H
#include <string>

namespace gl
{
class Shader
{
public:
    unsigned int m_shader;

    Shader(const char* vertex_path, const char* fragment_path);

    void Use() const;

    // Set the value of bool variable in shader program
    void SetBool(const std::string& name, bool value) const;

    // Set the value of int variable in shader program
    void SetInt(const std::string& name, int value) const;

    // Set the value of float variable in shader program
    void SetFloat(const std::string& name, float value) const;

private:
    void checkCompileErrors(unsigned int shader, const std::string& type) const;
};
}  // namespace gl

#endif  // CRACK_SHADER_H
