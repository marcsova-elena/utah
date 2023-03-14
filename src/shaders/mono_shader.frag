#version 330 core

layout (location = 0) out vec4 FragColor;
layout (location = 1) out vec4 BrightColor;

uniform vec3 color;

void main()
{
	FragColor = vec4(color, 1);
	FragColor = vec4(0, 0, 0, 1);
}
