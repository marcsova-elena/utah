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

const float offset = 1.0 / 300.0;

void kernelShading(float kernel[9])
{
    vec2 offsets[9] = vec2[](
	    vec2(-offset,  offset), // top-left
		vec2( 0.0f,    offset), // top-center
		vec2( offset,  offset), // top-right
		vec2(-offset,  0.0f),   // center-left
		vec2( 0.0f,    0.0f),   // center-center
		vec2( offset,  0.0f),   // center-right
		vec2(-offset, -offset), // bottom-left
		vec2( 0.0f,   -offset), // bottom-center
		vec2( offset, -offset)  // bottom-right
		);

    vec3 sampleTex[9];
	for(int i = 0; i < 9; i++)
	{
	    sampleTex[i] = vec3(texture(screenTexture, TexCoords.st + offsets[i]));
		}
	vec3 col = vec3(0.0);
	for(int i = 0; i < 9; i++)
	    col += sampleTex[i] * kernel[i];

    FragColor = vec4(col, 1.0);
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

    /* sharpen */
	/*float sharpenKernel[9] = float[]
	(
	    -1, -1, -1,
		-1,  9, -1,
		-1, -1, -1
	);
	kernelShading(sharpenKernel);*/

    /* blur */
	/*float blurKernel[9] = float[]
	(
	    1.0 / 16, 2.0 / 16, 1.0 / 16,
		2.0 / 16, 4.0 / 16, 2.0 / 16,
		1.0 / 16, 2.0 / 16, 1.0 / 16
	);
	kernelShading(blurKernel);*/

	/* defaultní obraz */
	//FragColor = texture(screenTexture, TexCoords);
	BrightColor = vec4(0, 0, 0, 1);
}
