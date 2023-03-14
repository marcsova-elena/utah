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

uniform Material material = Material( vec3(0.937, 0.729, 0.035), vec3(0.937, 0.729, 0.035), vec3(0.937, 0.729, 0.035), 8);
uniform Light light = Light( vec3(0.75, 0.75, 0.75), vec3(0.5, 0.5, 0.5), vec3(1, 1, 1));
uniform vec2 uv_resize = vec2(1, 1);

layout (location = 0) out vec4 FragColor;
layout (location = 1) out vec4 BrightColor;

uniform sampler2D texture_map;
uniform sampler2D metal_map;
uniform sampler2D normal_map;

vec4 texture_color;

/*	BASE COLOR + SHADING + METALMAP + NORMALMAP	*/

void main()
{
    new_uv = uv * uv_resize;

    texture_color = texture(normal_map, new_uv);
	normal2 = vec3(texture_color * 2 - 1);
	normal2 = normalize(normal2);

    vec3 norm = normalize(normal2); //normalizuj = z vektoru převeď na velikost 1
	vec3 lightDir = normalize(light_positionTan - frag_pos); //směr světla
	float diff = max(dot(norm, lightDir), 0.0); //dot = skalární součin -> získám cosAlpha, max = vyberu to větší
	vec3 diffuse = diff * vec3(texture2D(texture_map, new_uv)) * light.diffuse; //
	vec3 ambient = light.ambient * vec3(texture2D(texture_map, new_uv)); //ambientní světlo = všude stejné

    vec3 reflection = reflect(-light_positionTan, norm); //vektor odrazu, reflect - reflektuje (zrcadlí) vektor okolo normálu
	vec3 viewDir = viewPosTan - frag_pos;
	float cosAlpha = max(dot(normalize(viewDir), normalize(reflection)), 0);

    vec3 metalColor = vec3(texture(metal_map, new_uv));
	vec3 specular = light.specular * vec3(texture2D(texture_map, new_uv)) * pow(cosAlpha, material.shininess) * metalColor;

    vec3 result = ambient + diffuse + specular;

	FragColor = vec4(result, 1.0);
	BrightColor = vec4(0, 0, 0, 1);
}
