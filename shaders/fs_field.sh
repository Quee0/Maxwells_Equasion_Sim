#version 410 core
out vec4 FragColor;
layout (location = 0) in vec3 aPos;
void main()
{
   FragColor = vec4(0.0f, 0.5f, 0.0f, 1.0f);
}