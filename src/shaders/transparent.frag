#version 450

in vec2 uv;
out vec4 FragColor;

uniform sampler2D diffuse_map;

void main()
{
	vec4 texColor = texture(diffuse_map, uv);
	if(texColor.a < 0.1)
		discard;
	FragColor = texColor;
}
