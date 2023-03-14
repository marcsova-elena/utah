#version 330 core

layout (location = 0) out vec4 FragColor;
layout (location = 1) out vec4 BrightColor;

in vec2 TexCoords;

uniform sampler2D screenTexture;
uniform float time;

uniform int mirrored = 1;

float rand(float n)
{
	return fract(sin(n) * 43758.5453123);
}

void main()
{
	/* černobílý obraz */
//	float color = dot(vec3(texture(screenTexture, TexCoords)), vec3(0.25, 0.6, 0.15));
//	FragColor = vec4(color, color, color, 1);

	/* zelený obraz */
//	float color = dot(vec3(texture(screenTexture, TexCoords)), vec3(0.25, 0.6, 0.15));
//	color = smoothstep(0.15, 0.95, color) + rand(pow(TexCoords.x * 1000.0 * TexCoords.y + time * 100, 1.0 / 2));
//	FragColor = vec4(0, color, 0, 1);

	/* apokalypsa - černé čáry */
//	float color = dot(vec3(texture(screenTexture, TexCoords)), vec3(0.25, 0.6, 0.15));
//	color = (int(TexCoords.y * 1000) % 3 != 0) ? smoothstep(0.15, 0.95, color) + rand(pow(TexCoords.x * 1000.0 * TexCoords.y + time*100, 1.0 / 2)) / 5 : 0.0;
//	FragColor = vec4(0, color, 0, 1);

	/* noir obraz */
//	float color = dot(vec3(texture(screenTexture, TexCoords)), vec3(0.25, 0.6, 0.15));
//	color = smoothstep(0.15, 0.95, color);
//	FragColor = vec4(color, color, color, 1);

	/* inverzní obraz */
	//FragColor = 1 - texture(screenTexture, TexCoords);

	/* defaultní obraz */
	FragColor = texture(screenTexture, TexCoords);
	BrightColor = vec4(0, 0, 0, 1);
}
