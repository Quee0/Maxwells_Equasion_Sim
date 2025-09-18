#include "vertex_buffer.h"
#include "vertex_array.h"
#include "index_buffer.h"
#include "shader.h"
#include "config.h"
#include "glm/gtc/matrix_transform.hpp"
#include "vector"

class renderer{
    private:
        glm::mat4 view_mat = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, 0.0f));
        glm::mat4 proj_mat = glm::ortho(0.0f, float(conf::WIN_WIDTH), 0.0f, float(conf::WIN_HEIGHT), -1.0f, 1.0f);

        shader m_grid_shader;
        shader m_field_shader;

        //VAO'S
        vertex_array m_field_va;
        vertex_array m_grid_va;

        //IBO'S
        index_buffer m_grid_ib;
        unsigned int m_grid_line_count;

    public:
        renderer(const char *vs_grid_path, const char *fs_grid_path, const char *vs_field_path, const char *fs_field_path);

        void update_view(float (&new_translation)[2], float &new_rotation, float &new_scale);

        void grid_init(const unsigned int &width, const unsigned int &height, const unsigned int &w_density, const unsigned int &h_density);
        void grid_draw();

        void vector_field_init(const unsigned int &width, const unsigned int &height, const unsigned int &w_density, const unsigned int &h_density);
};