#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <string>
#include <vector>

class vertex_buffer{
    private:
        unsigned int m_vbo;
    public:
        vertex_buffer();
        ~vertex_buffer();

        void load_data(const void *data, unsigned int size, GLenum use);

        void bind() const;
        void unbind() const;
};