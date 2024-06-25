#version 330 core

layout (location = 0) out vec4 FragColor;
layout (location = 1) out vec4 BrightColor;

in vec2 uv;
in vec3 viewPosTan;
in vec3 world_frag_pos;
in vec4 clipSpace;

uniform float angle;
uniform vec3 viewPos;

uniform sampler2D reflectionMap;
uniform sampler2D refractionMap;

float random(in vec2 uv)
{
    return fract(sin(dot(uv, vec2(12.9898, 78.233))) * 43758.5453123);
}

/*	PROCEDURALLY GENERATED SHADER FOR MARBLE	*/

// Based on Morgan McGuire @morgan3d
float noise(in vec2 uv)
{
    vec2 i = floor(uv);
	vec2 f = fract(uv);

    // Four corners in 2D of a tile
	float a = random(i);
	float b = random(i + vec2(1.0, 0.0));
	float c = random(i + vec2(0.0, 1.0));
	float d = random(i + vec2(1.0, 1.0));

    vec2 u = f * f * (3.0 - 2.0 * f); // u = smoothstep(0.,1.,f);

    return mix(a, b, u.x) +
	     (c - a) * u.y * (1.0 - u.x) +
		 (d - b) * u.y * u.x;
}

void main()
{
    vec2 ndc = clipSpace.xy/clipSpace.w / 2 + 0.5;
	//ndc += noise(ndc * 50 + angle) / 200;
	vec4 reflection = texture(reflectionMap, ndc);
	vec4 refraction = texture(refractionMap, ndc);

    if(reflection.a < 0.1) discard;

    FragColor = mix(reflection, refraction, dot(normalize(viewPos - world_frag_pos), vec3(0, 1, 0)));
	BrightColor = vec4(0, 0, 0, 0);
}
