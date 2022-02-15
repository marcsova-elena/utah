#version 330

varying vec3 color;
varying vec2 uv;

uniform sampler2D texture_map;

out vec4 FragColor;

void main()
{
	FragColor = vec4(1, 1, 1, 1);
}
