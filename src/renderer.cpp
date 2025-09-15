#include "renderer.h"

renderer::renderer(const char *vs_path, const char *fs_path)
    : m_shader(vs_path, fs_path), m_grid_shader(conf::VERTEX_GRID_SHADER_PATH, conf::FRAGMENT_GRID_SHADER_PATH)
{
    GLfloat vertecies[] =
        {
            -0.5f, -0.5f * float(sqrt(3)) / 3,
            0.5f, -0.5f * float(sqrt(3)) / 3,
            0.0f, 0.5f * float(sqrt(3)) * 2 / 3,
            -0.5f, 0.7f};

    unsigned int indexes[] =
        {
            0, 1, 2, 3, 2, 1
        };

    vertex_buffer_layout layout;
    layout.push<float>(2);

    m_vb.load_data(&vertecies, sizeof(vertecies), GL_STATIC_DRAW);
    m_vb.bind();

    m_va.add_buffer(m_vb, layout);

    m_ib.load_data(&indexes, (sizeof(indexes) / sizeof(indexes[0])));
    m_ib.bind();
}

void renderer::grid_init(const unsigned int &width, const unsigned int &height, const unsigned int &w_density, const unsigned int &h_density)
{
    std::vector<float> grid_vertex;

    for(int i=0; i<width; i+=w_density)
    {    
        grid_vertex.push_back(float(i));
        grid_vertex.push_back(0.0f);
        grid_vertex.push_back(float(i));
        grid_vertex.push_back(float(height));
    }
    for(int i=0; i<height; i+=h_density)
    {
        grid_vertex.push_back(0.0f);
        grid_vertex.push_back(float(i));
        grid_vertex.push_back(float(width));
        grid_vertex.push_back(float(i));
    }

    std::vector<unsigned int> grid_ind;
    for(int i=0;i<grid_vertex.size()/2;i++){
        grid_ind.push_back(i);
    }

    m_grid_line_count = grid_ind.size();

    vertex_buffer_layout layout;
    layout.push<float>(2);

    m_grid_vb.load_data(grid_vertex.data(), grid_vertex.size()*sizeof(float), GL_STATIC_DRAW);

    m_grid_va.add_buffer(m_grid_vb, layout);

    m_grid_ib.load_data(grid_ind.data(), m_grid_line_count);
    m_grid_ib.bind();

    m_grid_shader.set_uniform_mat4("u_proj", proj_mat);
    
    m_grid_shader.unbind();
    m_grid_va.unbind();
    m_grid_vb.unbind();
    m_grid_ib.unbind();
}

void renderer::grid_draw()
{
    m_grid_vb.bind();
    m_grid_va.bind();
    m_grid_ib.bind();
    m_grid_shader.bind();
    glDrawElements(GL_LINES, m_grid_line_count, GL_UNSIGNED_INT, nullptr);
}

void renderer::draw()
{
    m_vb.bind();
    m_va.bind();
    m_ib.bind();
    m_shader.bind();
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
}
