#version 330 core

layout (location = 0) out vec4 FragColor;
layout (location = 1) out vec4 BrightColor;

in vec2 uv;
in vec3 viewPosTan;
in vec3 frag_pos;
in vec4 clipSpace;

uniform float angle;

uniform sampler2D reflectionMap;
uniform sampler2D refractionMap;

void main()
{
    vec2 ndc = clipSpace.xy/clipSpace.w / 2 + 0.5;
	vec4 reflection = texture(reflectionMap, ndc);
	vec4 refraction = texture(refractionMap, ndc);

    if(reflection.a < 0.1) discard;

    FragColor = mix(reflection, refraction, 0*dot(normalize(viewPosTan - frag_pos), vec3(0, 1, 0)));
	BrightColor = vec4(0, 0, 0, 0);
}
