#version 410 core
out vec4 FragColor;

in vec3 ncolor;
in vec2 pos;

void main()
{
   FragColor = vec4(ncolor, 1.0f);
}