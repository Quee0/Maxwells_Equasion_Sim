#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <string>
#include "glm/glm.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "glm/gtc/matrix_transform.hpp"

class shader
{
    private:
        std::string m_vertex_shader_path;
        std::string m_fragment_shader_path;
        unsigned int m_shader_id;    
    public:
        shader(const std::string &vs_path, const std::string &fs_path);
        ~shader();

        std::string recive_shader_file(std::string path);
        void error_log(const unsigned int &id) const;
        void bind() const;
        void unbind() const;

        void set_uniform_vec3(const char *name, const glm::vec3 &_vector);
        void set_uniform_mat4(const char *name, const glm::mat4 &matrix);
        void set_uniform_float(const char *name, const float &_float);
};