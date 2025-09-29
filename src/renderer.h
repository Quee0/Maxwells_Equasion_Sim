#pragma once

#include "vertex_buffer.h"
#include "vertex_array.h"
#include "index_buffer.h"
#include "shader.h"
#include "config.h"
#include "glm/gtc/matrix_transform.hpp"
#include "cmath"
#include "vector"

struct camera_data
{
    float translation[2] = {0.0f, 0.0f};
    float rotationx = 0.0f;
    float rotationy = 0.0f;
    float rotationz = 0.0f;
    float scale = 1.0f;
};

struct mvector
{
    float pos[2] = {0.0f, 0.0f};
    float E[2] = {0.0f, 0.0f};
};

struct charge
{
    float pos[2] = {0.0f, 0.0f};
    float q = 0;
};

class renderer
{
    private:
        glm::mat4 view_mat = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, 0.0f));
        glm::mat4 proj_mat = glm::ortho(0.0f, float(conf::WIN_WIDTH), 0.0f, float(conf::WIN_HEIGHT), -float(conf::WIN_WIDTH), float(conf::WIN_WIDTH));
        
        std::vector<charge> m_charges;
        float m_intensity = 7.4e12;
        float m_radius_mod = 12.0f;
        float m_circle_step = 4.0f;

        std::vector<mvector> m_vector_field_data;
        std::vector<float> m_vector_vertecies;

        shader m_base_shader;
        shader m_grid_shader;
        shader m_field_shader;

        //VAO'S
        vertex_array m_grid_va;
        vertex_array m_charges_va;
        vertex_array m_field_va;

        //IBO'S
        index_buffer m_grid_ib;
        unsigned int m_grid_line_count;

    public:
        renderer(const char *vs_base_path, const char *fs_base_path, const char *vs_grid_path, const char *fs_grid_path, const char *vs_field_path, const char *fs_field_path);

        void update_view(camera_data &new_camera);
        void update_mouse_pos_camera(glm::vec2 &mouse);
        void update_mouse_charge(glm::vec2 &mouse, float _charge);
        void add_charge(const glm::vec2 charge_pos, float _charge);

        std::vector<charge>& get_charges();
        void delete_charge(unsigned int i);
        float* get_intensity();
        float* get_radius_mod();
        float* get_circle_step();

        void charges_draw(const bool &draw_mouse_charge);

        void grid_init(const unsigned int &width, const unsigned int &height, const unsigned int &w_density, const unsigned int &h_density);
        void grid_draw();

        void vector_field_init(const unsigned int &width, const unsigned int &height, const unsigned int &w_density, const unsigned int &h_density);
        void recalculate_vector_field();
        void vector_field_draw();
};