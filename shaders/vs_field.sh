#version 410 core

layout (location = 0) in vec3 aPos;

uniform mat4 u_proj;
uniform mat4 u_vector_pos;

void main()
{
   gl_Position = u_proj * vec4(aPos.x, aPos.y, aPos.z, 1.0);
}