#include "vertex_buffer.h"

vertex_buffer::vertex_buffer(const void *data, unsigned int size, GLenum use)
{
    glGenBuffers(1, &m_vbo);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    load_data(data, size, use);
}

vertex_buffer::~vertex_buffer(){
    glDeleteBuffers(1, &m_vbo);
}

void vertex_buffer::load_data(const void *data, unsigned int size, GLenum use)
{
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, size, data, use);
}

void vertex_buffer::bind() const
{
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
}

void vertex_buffer::unbind() const
{
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}