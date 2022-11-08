#version 330

in vec2 uv;
in vec3 normal;
out vec4 FragColor;

uniform sampler2D bricktex;
uniform sampler2D mosstex;

void main()
{
	vec4 brickColor, mossColor, resultColor;
	brickColor = texture(bricktex, uv);
	mossColor = texture(mosstex, uv);

	if((normal.g > 0 && normal.g < 2) || mossColor.r < 0.1) /* když je málo mechu */
		resultColor = brickColor;
	else
	{
		float gb = 2;
		resultColor = brickColor - mossColor * vec4(0.75/gb, 0.5/gb, 0.75/gb, 1);
	}

	FragColor = resultColor;
}
