#include "shader.h"
#include <fstream>
#include <iostream>

Shader::Shader(const std::string &vs_path, const std::string &fs_path)
{
    std::string source_handler;
    const char* src;
    m_vertex_shader_path = vs_path;
    m_fragment_shader_path = fs_path;

    unsigned int vertex_shader = glCreateShader(GL_VERTEX_SHADER);
    source_handler = recive_shader_file(vs_path);
    src = source_handler.c_str();
    glShaderSource(vertex_shader, 1, &src, NULL);
    glCompileShader(vertex_shader);
    error_log(vertex_shader);
    
    unsigned int fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
    source_handler = recive_shader_file(fs_path);
    src = source_handler.c_str();
    glShaderSource(fragment_shader, 1, &src, NULL);
    glCompileShader(fragment_shader);
    error_log(fragment_shader);

    m_shader_id = glCreateProgram();
    glAttachShader(m_shader_id, vertex_shader);
    glAttachShader(m_shader_id, fragment_shader);
    glLinkProgram(m_shader_id);
    glValidateProgram(m_shader_id);

    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);
}

Shader::~Shader()
{
    glDeleteProgram(m_shader_id);
}

void Shader::bind() const
{
    glUseProgram(m_shader_id);
}

void Shader::unbind() const
{
    glUseProgram(0);
}

std::string Shader::recive_shader_file(std::string path)
{
    std::ifstream file(path);
    std::string output = "";
    std::string line = "";
    bool flag;

    while (!file.eof())
    {
        getline(file, line);
        if (!file.eof())
        {
            line += "\n";
        }
        output += line;
    }
    file.close();
    return output;
}

void Shader::error_log(const unsigned int &id) const
{
    int success;
    glGetShaderiv(id, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        char infoLog[512];
        glGetShaderInfoLog(id, 512, nullptr, infoLog);
        std::cerr << "Shader compilation error:\n" << infoLog << std::endl;
    }
}
