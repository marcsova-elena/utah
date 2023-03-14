#version 330 core

struct Material {
    vec3 ambient;
	vec3 diffuse;
	vec3 specular;
	float shininess;
};

struct Light {
    vec3 ambient;
	vec3 diffuse;
	vec3 specular;
};

vec3 normal2;
in vec3 normal;
in vec3 frag_pos;
in vec3 light_positionTan;
in vec3 viewPosTan;
in vec2 uv;
in mat3 TBN;

vec2 new_uv;

uniform Material material = Material( vec3(0.937, 0.729, 0.035), vec3(0.937, 0.729, 0.035), vec3(0.937, 0.729, 0.035), 16);
uniform Light light = Light(vec3(0.7, 0.7, 0.7), vec3(0.55, 0.55, 0.55), vec3(1, 1, 1) );
uniform vec2 uv_resize = vec2(1, 1);

layout (location = 0) out vec4 FragColor;
layout (location = 1) out vec4 BrightColor;

uniform sampler2D bricktex;
uniform sampler2D mosstex;
uniform sampler2D normal_map;

uniform float height_scale = 0.05;

vec4 texture_color;

/*	SHADER FOR CLASSIC BOXES - BASE COLOR + SHADING + MOSSTEX + NORMALMAP	*/

void main()
{
    new_uv = uv * uv_resize;

    vec3 viewDir = normalize(viewPosTan - frag_pos);

    //prepocitani normal -> normal map
	texture_color = texture(normal_map, new_uv);
	normal2 = vec3(texture_color * 2 - 1);
	normal2 = normalize(normal2);

    //stinovani
	vec3 norm = normalize(normal2); //normal2izuj = z vektoru převeď na velikost 1
	vec3 lightDir = normalize(light_positionTan - frag_pos); //směr světla
	float diff = max(dot(norm, lightDir), 0.0); //dot = skalární součin -> získám cosAlpha, max = vyberu to větší
	vec3 diffuse = diff * light.diffuse; //
	vec3 ambient = light.ambient; //ambientní světlo = všude stejné

    vec3 reflection = reflect(-light_positionTan, norm); //vektor odrazu, reflect - reflektuje (zrcadlí) vektor okolo normálu
	float cosAlpha = max(dot(normalize(viewDir), normalize(reflection)), 0);

    vec3 specular = light.specular * pow(cosAlpha, material.shininess);

    vec3 result = ambient + diffuse + specular;

    //moss
	vec4 brickColor, mossColor, resultColor;
	brickColor = texture(bricktex, new_uv);
	mossColor = texture(mosstex, new_uv);

	/* nekresli podlahu */
	if(normal.g < 0 && normal.g > - 2)
		discard;

    if((normal.g > 0 && normal.g < 2) || mossColor.r < 0.1) /* když je málo mechu */
	    resultColor = brickColor;
	else
	{
	    float gb = 2;
		resultColor = brickColor - mossColor * vec4(0.75 / gb, 0.5 / gb, 0.75 / gb, 1);
	}

    FragColor = resultColor * vec4(result, 1.0);
	BrightColor = vec4(0, 0, 0, 1);
}
