#version 410 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 color;

out vec3 ncolor;
out vec2 pos;

uniform mat4 u_mvp;

void main()
{
   ncolor = color;

   vec4 handler = u_mvp * vec4(aPos.x, aPos.y, aPos.z, 1.0f);
   pos.x = handler.x;
   pos.y = handler.y;

   gl_Position = handler;
}