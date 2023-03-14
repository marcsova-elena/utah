#version 330

struct Material {
    vec3 ambient;
	vec3 diffuse;
	vec3 specular;
	float shininess;
};

struct Light {
    vec3 position;

    vec3 ambient;
	vec3 diffuse;
	vec3 specular;
};

in vec2 uv;
in vec3 normal;
in vec3 frag_pos;

layout (location = 0) out vec4 FragColor;
layout (location = 1) out vec4 BrightColor;

uniform vec3 viewPos;
uniform Material material;
uniform Light light;
uniform vec2 uv_resize = vec2(1, 1);

uniform sampler2D bricktex;
uniform sampler2D mosstex;

void main()
{
    //stinovani
	vec3 norm = normalize(normal*uv_resize); //normalizuj = z vektoru převeď na velikost 1
	vec3 lightDir = normalize(light.position - frag_pos); //směr světla
	float diff = max(dot(norm, lightDir), 0.0); //dot = skalární součin -> získám cosAlpha, max = vyberu to větší
	vec3 diffuse = diff * light.diffuse; //
	vec3 ambient = light.ambient; //ambientní světlo = všude stejné

    vec3 reflection = reflect(-light.position, norm); //vektor odrazu, reflect - reflektuje (zrcadlí) vektor okolo normálu
	vec3 viewDir = viewPos - frag_pos;
	float cosAlpha = max(dot(normalize(viewDir), normalize(reflection)), 0);

    vec3 specular = light.specular * pow(cosAlpha, 32);

    vec3 result = ambient + diffuse + specular;

    //moss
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

    FragColor = resultColor * vec4(result, 1.0);
	BrightColor = vec4(0, 0, 0, 1);
}
