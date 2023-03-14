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
in vec2 uv;
in mat3 TBN;
in vec3 light_positionTan;
in vec3 viewPosTan;

uniform Material material = Material( vec3(0.275, 0.853, 0.34), vec3(0.275, 0.853, 0.34), vec3(0.275, 0.853, 0.34), 32);
uniform Light light = Light( vec3(0.75, 0.75, 0.75), vec3(0.5, 0.5, 0.5), vec3(1, 1, 1) );
uniform vec2 uv_resize = vec2(1, 1);

layout (location = 0) out vec4 FragColor;
layout (location = 1) out vec4 BrightColor;

uniform sampler2D texture_map;
uniform sampler2D normal_map;

vec4 texture_color;

/*	SHADER FOR SHADING EFFECT ON OBJECTS (ONLY ONE COLOR) WITH NORMAL MAP	*/

void main()
{
    texture_color = texture(normal_map, uv*uv_resize);
	normal2 = vec3(texture_color * 2 - 1);
	normal2 = normalize(normal2);

    vec3 norm = normalize(normal2); //normalizuj = z vektoru převeď na velikost 1
	vec3 lightDir = normalize(light_positionTan - frag_pos); //směr světla
	float diff = max(dot(norm, lightDir), 0.0); //dot = skalární součin -> získám cosAlpha, max = vyberu to větší
	vec3 diffuse = diff * vec3(texture2D(texture_map, uv * uv_resize)) * light.diffuse; //
	vec3 ambient = light.ambient * vec3(texture2D(texture_map, uv * uv_resize)); //ambientní světlo = všude stejné

    vec3 reflection = reflect(-light_positionTan, norm); //vektor odrazu, reflect - reflektuje (zrcadlí) vektor okolo normálu
	vec3 viewDir = viewPosTan - frag_pos;
	float cosAlpha = max(dot(normalize(viewDir), normalize(reflection)), 0);
	vec3 specular = light.specular * vec3(texture2D(texture_map, uv * uv_resize)) * pow(cosAlpha, material.shininess);

    vec3 result = ambient + diffuse + specular;

    FragColor = vec4(result, 1.0);
	BrightColor = vec4(0, 0, 0, 1);
}
