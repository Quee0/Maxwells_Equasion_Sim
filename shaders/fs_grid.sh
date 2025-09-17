#version 410 core
out vec4 FragColor;
layout (location = 0) in vec3 aPos;
void main()
{
   FragColor = vec4(0.8078f, 0.8314f, 0.8549f, 1.0f);
}