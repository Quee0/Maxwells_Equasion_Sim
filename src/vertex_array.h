#pragma once
#include "vertex_buffer.h"
#include <vector>
#include <typeinfo>

struct vertex_buffer_element{
    unsigned int type;
    unsigned int count;
    bool normalized;

    static unsigned int get_type_size(unsigned int size){
        switch(size){
            case GL_FLOAT: return 4;
            case GL_UNSIGNED_INT: return 4;
            default: return 0;
        }
    }
};

class vertex_buffer_layout{
    private:
        std::vector<vertex_buffer_element> m_elements;
        unsigned int m_stride = 0;
    public:

        template<typename type>
        void push(unsigned int count){
            unsigned int gltype;
            if(typeid(type)==typeid(float)){gltype = GL_FLOAT;}
            else if(typeid(type)==typeid(unsigned int)){gltype = GL_UNSIGNED_INT;}

            m_stride += count * sizeof(type);

            m_elements.push_back( {gltype, count, false} );
        }

        std::vector<vertex_buffer_element> get_elements() const {return m_elements;}
        unsigned int get_stride() const {return m_stride;}
};

class vertex_array{
    private:
        unsigned int m_vao;
        vertex_buffer m_vbo;
    public:
        vertex_array();
        ~vertex_array();
        
        void add_buffer(const vertex_buffer &vbo, const vertex_buffer_layout &layout);

        void bind();
        void unbind();
};