#version 410 core
out vec4 FragColor;
layout (location = 0) in vec3 aPos;
void main()
{
   FragColor = vec4(1.0f, 0.3f, 0.02f, 1.0f);
}