#version 410 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in float strength;

out float brightness;

uniform mat4 u_mvp;

void main()
{
   brightness = strength;
   gl_Position = u_mvp * vec4(aPos.x, aPos.y, aPos.z, 1.0);
}