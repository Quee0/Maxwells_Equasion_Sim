#version 410 core
out vec4 FragColor;
layout (location = 0) in vec3 aPos;

uniform vec3 u_color;

void main()
{
   FragColor = vec4(u_color, 1.0f);
}