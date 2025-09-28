#include "shader.h"
#include <fstream>
#include <iostream>

shader::shader(const std::string &vs_path, const std::string &fs_path)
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

shader::~shader()
{
    glDeleteProgram(m_shader_id);
}

void shader::bind() const
{
    glUseProgram(m_shader_id);
}

void shader::unbind() const
{
    glUseProgram(0);
}

void shader::set_uniform_vec3(const char *name, const glm::vec3 &_vector)
{
    bind();
    unsigned int vector_id = glGetUniformLocation(m_shader_id, name);
    // glUniformMatrix4fv(matrix_id, 1, GL_FALSE, &matrix[0][0]);
    glUniform3fv(vector_id, 1, glm::value_ptr(_vector));
}

void shader::set_uniform_mat4(const char *name, const glm::mat4 &matrix)
{
    bind();
    unsigned int matrix_id = glGetUniformLocation(m_shader_id, name);
    glUniformMatrix4fv(matrix_id, 1, GL_FALSE, &matrix[0][0]);
}

void shader::set_uniform_float(const char *name, const float &_float)
{
    bind();
    unsigned int float_id = glGetUniformLocation(m_shader_id, name);
    glUniform1f(float_id, _float);
}

std::string shader::recive_shader_file(std::string path)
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

void shader::error_log(const unsigned int &id) const
{
    int success;
    glGetShaderiv(id, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        char infoLog[512];
        glGetShaderInfoLog(id, 512, nullptr, infoLog);
        std::cerr << "shader compilation error:\n" << infoLog << std::endl;
    }
}
