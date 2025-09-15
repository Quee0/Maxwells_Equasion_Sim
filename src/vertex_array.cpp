#include "vertex_array.h"

vertex_array::vertex_array()
{
    glGenVertexArrays(1, &m_vao);
    glBindVertexArray(m_vao);
}

vertex_array::~vertex_array(){
    glDeleteVertexArrays(1, &m_vao);
}

void vertex_array::add_buffer(const vertex_buffer &vbo, const vertex_buffer_layout layout)
{
    bind();
    vbo.bind();
    const auto& elements = layout.get_elements();
    unsigned int offset = 0;
    for(int i=0; i < elements.size(); i++){
        const auto& element = elements[i]; 
        glEnableVertexAttribArray(i);
        glVertexAttribPointer(i, element.count, element.type, element.normalized, layout.get_stride(), (const void*)(intptr_t)offset);
        offset += vertex_buffer_element::get_type_size(element.type) * element.count;
    }
}

void vertex_array::bind()
{
    glBindVertexArray(m_vao);
}

void vertex_array::unbind()
{
    glBindVertexArray(0);
}