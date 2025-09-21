#include "renderer.h"
#include <iostream>

renderer::renderer(const char *vs_grid_path, const char *fs_grid_path, const char *vs_field_path, const char *fs_field_path)
    : m_grid_shader(vs_grid_path, fs_grid_path), m_field_shader(vs_field_path, fs_field_path)
{
}

void renderer::update_view(camera_data &new_camera)
{
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(glm::mat4(1.0f), glm::vec3(new_camera.translation[0], new_camera.translation[1], 0.0f));
    model = glm::rotate(model, glm::radians(new_camera.rotation), glm::vec3(0.0f, 0.0f, 1.0f));
    model = glm::scale(model, glm::vec3(new_camera.scale, new_camera.scale, 1.0f));
    view_mat = model;
}

void renderer::update_mouse_pos_camera(glm::vec2 &mouse)
{
    glm::vec4 new_mouse(mouse.x, mouse.y, 0.0f, 1.0f);
    new_mouse = glm::inverse(view_mat) * new_mouse;
    mouse.x = new_mouse.x;
    mouse.y = new_mouse.y;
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
    std::vector<mvector> new_vector_field_data;

    mvector handler;
    for(int i=0; i<=width; i+=w_density)
    {
        for(int j=0; j<=height; j+=h_density){
            handler.pos[0] = i;
            handler.pos[1] = j;
            new_vector_field_data.push_back(handler);
        }
    }
    m_vector_field_data = new_vector_field_data;
}

void renderer::recalculate_vector_field(const int &mx, const int &my)
{
    float q = 1e-20;
    float px, py, Ex, Ey;
    
    float Ev;
    float r[2];
    float rv;

    for(int i=0; i<m_vector_field_data.size(); i++){
        px = m_vector_field_data.at(i).pos[0];
        py = m_vector_field_data.at(i).pos[1];

        r[0] = px - mx; r[1] = py - my;
        rv = sqrt(std::pow(r[0],2) + std::pow(r[1],2));
        Ev = (q)/(4*phys::pi*phys::eps0);

        Ex = (Ev*r[0])/std::pow(rv,3);
        Ey = (Ev*r[1])/std::pow(rv,3);

        m_vector_field_data.at(i).E[0] = Ex;
        m_vector_field_data.at(i).E[1] = Ey;
    }

    std::vector<float> new_vector_vertecies;
    float angh = 0;
    float strengthh = 0;
    glm::mat4 roth;
    glm::vec4 vroth;
    glm::vec4 post_vroth;
    float Pv, dot_prod, cosfi;

    for (int i = 0; i < m_vector_field_data.size(); i++)
    {
        float Ex = m_vector_field_data.at(i).E[0];
        float Ey = m_vector_field_data.at(i).E[1];

        Ev = sqrt(std::pow(Ex, 2) + std::pow(Ey, 2));
        Pv = sqrt(std::pow(vm::P2[0], 2) + std::pow(vm::P2[1], 2));
        dot_prod = Ex*vm::P2[0] + Ey*vm::P2[1];

        cosfi = dot_prod/(Pv*Ev);

        if(my>m_vector_field_data.at(i).pos[1]){ angh = -acos(cosfi);}
        else                                   { angh =  acos(cosfi);}
        

        
        strengthh = Ev;
        roth = glm::rotate(glm::mat4(1.0f), angh, glm::vec3(0.0f, 0.0f, 1.0f));
        vroth = glm::vec4(vm::P2[0], vm::P2[1], 0.0f, 1.0f);
        post_vroth = roth * vroth;
        
        new_vector_vertecies.push_back(vm::P1[0]+m_vector_field_data.at(i).pos[0]);
        new_vector_vertecies.push_back(vm::P1[1]+m_vector_field_data.at(i).pos[1]);
        new_vector_vertecies.push_back(0.25f);
        new_vector_vertecies.push_back(post_vroth.x+m_vector_field_data.at(i).pos[0]);
        new_vector_vertecies.push_back(post_vroth.y+m_vector_field_data.at(i).pos[1]);
        new_vector_vertecies.push_back(strengthh/(7e5*q));
    }
    m_vector_vertecies = new_vector_vertecies;

    vertex_buffer field_vb;
    vertex_buffer_layout layout;
    layout.push<float>(2);
    layout.push<float>(1);

    field_vb.load_data(m_vector_vertecies.data(), m_vector_vertecies.size() * sizeof(float), GL_STATIC_DRAW);

    m_field_va.add_buffer(field_vb, layout);

    m_field_shader.set_uniform_mat4("u_mvp", proj_mat * view_mat);

    m_field_shader.unbind();
    m_field_va.unbind();
    field_vb.unbind();
}

void renderer::vector_field_draw()
{
    m_field_va.bind();
    m_field_shader.bind();
    m_field_shader.set_uniform_mat4("u_mvp", proj_mat * view_mat);
    glDrawArrays(GL_LINES,0 ,m_vector_field_data.size()*2);
}