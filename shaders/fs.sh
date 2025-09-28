#version 410 core
out vec4 FragColor;

in vec3 ncolor;
in vec2 pos;

uniform float u_time;

void main()
{
   float phase = (pos.x + pos.y)/2;
   FragColor = vec4(ncolor*(sin(u_time*5 + phase*300)+2.0f)/2.0f, 1.0f);
}