#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <string>
#include <vector>

class index_buffer{
    private:
        unsigned int m_ibo;
        unsigned int m_count;
    public:
        index_buffer();
        ~index_buffer();

        void load_data(const void *data, unsigned int count);

        void bind() const;
        void unbind() const;
};