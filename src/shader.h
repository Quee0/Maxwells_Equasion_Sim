#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <string>

class Shader
{
    private:
        std::string m_vertex_shader_path;
        std::string m_fragment_shader_path;
        unsigned int m_shader_id;    
    public:
        Shader(const std::string &vs_path, const std::string &fs_path);
        ~Shader();

        std::string recive_shader_file(std::string path);
        void error_log(const unsigned int &id) const;
        void bind() const;
        void unbind() const;

};