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
	if(normal.g > 0 && normal.g < 2)
	    resultColor = brickColor;
	else if(mossColor.r < 0.7)
		resultColor = brickColor;
	else
	{
		resultColor = mossColor * vec4(0, 0.2, 0, 1);
	}
	FragColor = resultColor;
}
