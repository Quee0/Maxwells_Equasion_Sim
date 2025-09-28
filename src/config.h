#pragma once

struct conf
{
    static constexpr const int WIN_WIDTH = 800;
    static constexpr const int WIN_HEIGHT = 800;
    static constexpr const char *WIN_NAME = "Hello World!";
    static constexpr const char *VERTEX_BASE_SHADER_PATH = "../shaders/vs.sh";
    static constexpr const char *VERTEX_GRID_SHADER_PATH = "../shaders/vs_grid.sh";
    static constexpr const char *VERTEX_FIELD_SHADER_PATH = "../shaders/vs_field.sh";
    static constexpr const char *FRAGMENT_BASE_SHADER_PATH = "../shaders/fs.sh";
    static constexpr const char *FRAGMENT_GRID_SHADER_PATH = "../shaders/fs_grid.sh";
    static constexpr const char *FRAGMENT_FIELD_SHADER_PATH = "../shaders/fs_field.sh";
};

struct phys{
    static constexpr const double eps0 = 8.85418781e-12;
    static constexpr const double pi = 3.14159265359;
    static constexpr const double electron_value = -1.602e-19;
};

struct vm
{
    static constexpr const float P1[2] = {0.0f, 0.0f};
    static constexpr const float P2[2] = {25.0f, 0.0f};
};