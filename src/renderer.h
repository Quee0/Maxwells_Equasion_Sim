#include "vertex_buffer.h"
#include "vertex_array.h"
#include "index_buffer.h"
#include "shader.h"
#include "config.h"
#include "glm/gtc/matrix_transform.hpp"
#include "vector"

class renderer{
    private:
        glm::mat4 proj_mat = glm::ortho(0.0f, float(conf::WIN_WIDTH), 0.0f, float(conf::WIN_HEIGHT), -1.0f, 1.0f);

        shader m_grid_shader;

        //VAO'S
        vertex_array m_grid_va;

        //IBO'S
        index_buffer m_grid_ib;
        unsigned int m_grid_line_count;

    public:
        renderer(const char *vs_path, const char *fs_path);

        void grid_init(const unsigned int &width, const unsigned int &height, const unsigned int &w_density, const unsigned int &h_density);
        void grid_draw();
};