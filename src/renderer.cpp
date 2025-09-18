#include "renderer.h"

renderer::renderer(const char *vs_grid_path, const char *fs_grid_path, const char *vs_field_path, const char *fs_field_path)
    : m_grid_shader(vs_grid_path, fs_grid_path), m_field_shader(vs_field_path, fs_field_path)
{
}

void renderer::update_view(float (&new_translation)[2], float &new_rotation, float &new_scale)
{
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(glm::mat4(1.0f), glm::vec3(new_translation[0], new_translation[1], 0.0f));
    model = glm::rotate(model, glm::radians(new_rotation), glm::vec3(0.0f, 0.0f, 1.0f));
    model = glm::scale(model, glm::vec3(new_scale, new_scale, 1.0f));
    view_mat = model;
}

void renderer::grid_init(const unsigned int &width, const unsigned int &height, const unsigned int &w_density, const unsigned int &h_density)
{
    std::vector<float> grid_vertex;

    for(int i=0; i<=width; i+=w_density)
    {    
        grid_vertex.push_back(float(i));
        grid_vertex.push_back(0.0f);
        grid_vertex.push_back(float(i));
        grid_vertex.push_back(float(height));
    }
    for(int i=0; i<=height; i+=h_density)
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

    vertex_buffer grid_vb; // grid

    vertex_buffer_layout layout;
    layout.push<float>(2);

    grid_vb.load_data(grid_vertex.data(), grid_vertex.size()*sizeof(float), GL_STATIC_DRAW);

    m_grid_va.add_buffer(grid_vb, layout);

    m_grid_ib.load_data(grid_ind.data(), m_grid_line_count);
    m_grid_ib.bind();

    m_grid_shader.set_uniform_mat4("u_mvp", proj_mat * view_mat);
    
    m_grid_shader.unbind();
    m_grid_va.unbind();
    grid_vb.unbind();
    m_grid_ib.unbind();
}

void renderer::grid_draw()
{
    m_grid_va.bind();
    m_grid_ib.bind();
    m_grid_shader.bind();
    m_grid_shader.set_uniform_mat4("u_mvp", proj_mat * view_mat);
    glDrawElements(GL_LINES, m_grid_line_count, GL_UNSIGNED_INT, nullptr);
}

void renderer::vector_field_init(const unsigned int &width, const unsigned int &height, const unsigned int &w_density, const unsigned int &h_density)
{
    float vector_model[] = {
        0.0f, 0.0f, 
        0.0f, 1.0f
    };

    
    
}
