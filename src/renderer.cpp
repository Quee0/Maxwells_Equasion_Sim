#include "renderer.h"

renderer::renderer(const char *vs_base_path, const char *fs_base_path, const char *vs_grid_path, const char *fs_grid_path, const char *vs_field_path, const char *fs_field_path)
    : m_base_shader(vs_base_path, fs_base_path), m_grid_shader(vs_grid_path, fs_grid_path), m_field_shader(vs_field_path, fs_field_path)
{
    charge c;
    c.pos[0] = 0.0f;
    c.pos[1] = 0.0f;
    c.q = -1e-30;
    m_charges.push_back(c);
}

void renderer::update_proj(bool &flag_ortho)
{
    if(flag_ortho){ proj_mat = glm::ortho(0.0f, float(conf::WIN_WIDTH), 0.0f, float(conf::WIN_HEIGHT), -float(conf::WIN_WIDTH)*3, float(conf::WIN_WIDTH)*3);}
    else          { proj_mat = glm::perspective(glm::radians(45.0f), float(conf::WIN_WIDTH) / float(conf::WIN_HEIGHT), 0.0001f, 100000.0f);}
}

void renderer::update_view(camera_data &new_camera)
{
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(glm::mat4(1.0f), glm::vec3(new_camera.translation[0], new_camera.translation[1], new_camera.translation[2]));
    model = glm::rotate(model, glm::radians(new_camera.rotation[0]), glm::vec3(1.0f, 0.0f, 0.0f));
    model = glm::rotate(model, glm::radians(new_camera.rotation[1]), glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::rotate(model, glm::radians(new_camera.rotation[2]), glm::vec3(0.0f, 0.0f, 1.0f));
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

void renderer::update_mouse_charge(glm::vec2 &mouse, float _charge)
{
    if(m_charges.size()>=1){
        m_charges.at(0).pos[0] = mouse.x;
        m_charges.at(0).pos[1] = mouse.y;
        m_charges.at(0).q = _charge;
    };
}

void renderer::add_charge(const glm::vec2 charge_pos, float _charge)
{
    charge new_charge;
    new_charge.pos[0] = charge_pos.x;
    new_charge.pos[1] = charge_pos.y;
    new_charge.q = _charge;
    m_charges.push_back(new_charge);
}

std::vector<charge>& renderer::get_charges(){return m_charges;}
void renderer::delete_charge(unsigned int i){m_charges.erase(m_charges.begin() + i);}

float *renderer::get_intensity(){return &m_intensity;}
float *renderer::get_radius_mod(){return &m_radius_mod;}
float *renderer::get_circle_step(){return &m_circle_step;}

void renderer::charges_draw(const bool &draw_mouse_charge)
{if ((m_charges.size()>0 && draw_mouse_charge) || m_charges.size()>1 && !draw_mouse_charge){
    vertex_buffer charges_vb;
    vertex_buffer_layout layout;
    layout.push<float>(2);
    layout.push<float>(3);

    std::vector<charge> charges(m_charges);
    if(!draw_mouse_charge) charges.erase(charges.begin());

    float r = 1.0f;
    std::vector<float> vertecies;
    for(int i=0; i<charges.size(); i++)
    {
        vertecies.push_back(charges.at(i).pos[0]);
        vertecies.push_back(charges.at(i).pos[1]);

        if(charges.at(i).q>=0)
        {
            vertecies.push_back(1.0f);
            vertecies.push_back(0.0f);
            vertecies.push_back(0.0f);
        }
        if(charges.at(i).q<0)
        {
            vertecies.push_back(0.0f);
            vertecies.push_back(0.0f);
            vertecies.push_back(1.0f);
        }
        
        r = m_radius_mod*log10(abs(charges.at(i).q)*1e20 - 1);
        for(float fi=0.0f;fi<2*phys::pi;fi+=phys::pi/m_circle_step){
            vertecies.push_back(charges.at(i).pos[0] + r * cos(fi));
            vertecies.push_back(charges.at(i).pos[1] + r * sin(fi));

            vertecies.push_back(0.0f);
            vertecies.push_back(0.0f);
            vertecies.push_back(0.0f);
        }
        vertecies.pop_back();
        vertecies.pop_back();
        vertecies.pop_back();
        vertecies.pop_back();
        vertecies.pop_back();
    }

    std::vector<unsigned int> vert_ind;
    unsigned int el_per_o = (vertecies.size() / 5) / charges.size();
    for(int o=0; o<charges.size(); o++)
    {
        for(int i=1; i<el_per_o-1; i++)
        {
            vert_ind.push_back(o * el_per_o + 0);
            vert_ind.push_back(o * el_per_o + i);
            vert_ind.push_back(o * el_per_o + i + 1);
        }
        vert_ind.push_back(o * el_per_o + 0);
        vert_ind.push_back(o * el_per_o + el_per_o - 1);
        vert_ind.push_back(o * el_per_o + 1);
    }
    
    index_buffer ib;
    charges_vb.bind();
    charges_vb.load_data(vertecies.data(),vertecies.size() * sizeof(float), GL_DYNAMIC_DRAW);
    
    m_charges_va.add_buffer(charges_vb, layout);
    ib.bind();
    ib.load_data(vert_ind.data(), vert_ind.size());
    
    m_base_shader.bind();
    m_charges_va.bind();
    ib.bind();

    m_base_shader.set_uniform_mat4("u_mvp", proj_mat * view_mat);
    m_base_shader.set_uniform_float("u_time", glfwGetTime());
    glDrawElements(GL_TRIANGLES, vert_ind.size(), GL_UNSIGNED_INT, nullptr);
}}

void renderer::grid_init(const unsigned int &width, const unsigned int &height, const unsigned int &w_density, const unsigned int &h_density)
{
    std::vector<float> grid_vertex;

    for(int i=0; i<=width; i+=w_density)
    {    
        grid_vertex.push_back(float(i));
        grid_vertex.push_back(0.0f);
        grid_vertex.push_back(0.0f);
        grid_vertex.push_back(float(i));
        grid_vertex.push_back(float(height));
        grid_vertex.push_back(0.0f);
    }
    for(int i=0; i<=height; i+=h_density)
    {
        grid_vertex.push_back(0.0f);
        grid_vertex.push_back(float(i));
        grid_vertex.push_back(0.0f);
        grid_vertex.push_back(float(width));
        grid_vertex.push_back(float(i));
        grid_vertex.push_back(0.0f);
    }

    std::vector<unsigned int> grid_ind;
    for(int i=0;i<grid_vertex.size()/2;i++){
        grid_ind.push_back(i);
    }

    m_grid_line_count = grid_ind.size();

    vertex_buffer grid_vb; // grid

    vertex_buffer_layout layout;
    layout.push<float>(3);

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
    m_grid_shader.set_uniform_vec3("u_color", glm::vec3(0.08f, 0.08f, 0.08f));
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

void renderer::recalculate_vector_field()
{
    float mx;
    float my;
    float q;
    float px, py, Ex, Ey;

    float Ev;
    float r[2];
    float rv;

    for(int i=0; i<m_vector_field_data.size(); i++){
        px = m_vector_field_data.at(i).pos[0];
        py = m_vector_field_data.at(i).pos[1];

        Ex = 0;
        Ey = 0;
        for (int j = 0; j < m_charges.size(); j++)
        {
            mx = m_charges.at(j).pos[0];
            my = m_charges.at(j).pos[1];
            q = m_charges.at(j).q;

            r[0] = px - mx;
            r[1] = py - my;
            rv = sqrt(std::pow(r[0], 2) + std::pow(r[1], 2));
            Ev = (q) / (4 * phys::pi * phys::eps0);
            
            Ex += (Ev * r[0]) / std::pow(rv, 3);
            Ey += (Ev * r[1]) / std::pow(rv, 3);
        }

            m_vector_field_data.at(i).E[0] = Ex;
            m_vector_field_data.at(i).E[1] = Ey;
    }

    std::vector<float> new_vector_vertecies;
    float angh = 0;
    float strengthh = 0;
    glm::mat4 roth;
    glm::vec4 vroth;
    glm::vec4 post_vroth;
    float Pv, dot_prod, cross, cosfi;

    for (int i = 0; i < m_vector_field_data.size(); i++)
    {
        float Ex = m_vector_field_data.at(i).E[0];
        float Ey = m_vector_field_data.at(i).E[1];

        Ev = sqrt(std::pow(Ex, 2) + std::pow(Ey, 2));
        dot_prod = Ex*vm::P2[0] + Ey*vm::P2[1];
        cross = Ex*vm::P2[1] - Ey*vm::P2[0];
        
        // better arc cos
        angh = -atan2(cross, dot_prod);
        
        strengthh = abs(Ev);
        roth = glm::rotate(glm::scale(glm::mat4(1.0f),glm::vec3(1.0f,1.0f,1.0f)), angh, glm::vec3(0.0f, 0.0f, 1.0f));
        vroth = glm::vec4(vm::P2[0], vm::P2[1], 0.0f, 1.0f);
        post_vroth = roth * vroth;
        
        new_vector_vertecies.push_back(vm::P1[0]+m_vector_field_data.at(i).pos[0]);
        new_vector_vertecies.push_back(vm::P1[1]+m_vector_field_data.at(i).pos[1]);
        new_vector_vertecies.push_back(0.15f);
        new_vector_vertecies.push_back(post_vroth.x+m_vector_field_data.at(i).pos[0]);
        new_vector_vertecies.push_back(post_vroth.y+m_vector_field_data.at(i).pos[1]);
        new_vector_vertecies.push_back(strengthh*m_intensity);
    }
    m_vector_vertecies = new_vector_vertecies;

    vertex_buffer field_vb;
    vertex_buffer_layout layout;
    layout.push<float>(2);
    layout.push<float>(1);

    field_vb.load_data(m_vector_vertecies.data(), m_vector_vertecies.size() * sizeof(float), GL_DYNAMIC_DRAW);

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