#version 330 core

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

in vec3 normal;
in vec3 frag_pos;
in vec2 uv;

uniform vec3 viewPos;
uniform Material material;
uniform Light light;
uniform vec2 uv_resize;

out vec4 FragColor;

uniform sampler2D texture_map;
uniform sampler2D border_map;

void main()
{
	vec3 norm = normalize(normal); //normalizuj = z vektoru převeď na velikost 1
	vec3 lightDir = normalize(light.position - frag_pos); //směr světla
	float diff = max(dot(norm, lightDir), 0.0); //dot = skalární součin -> získám cosAlpha, max = vyberu to větší
	vec3 diffuse = diff * vec3(texture2D(texture_map, uv * uv_resize)) * light.diffuse; //
	vec3 ambient = light.ambient * vec3(texture2D(texture_map, uv * uv_resize)); //ambientní světlo = všude stejné

	vec3 reflection = reflect(-light.position, norm); //vektor odrazu, reflect - reflektuje (zrcadlí) vektor okolo normálu
	vec3 viewDir = viewPos - frag_pos;
	float cosAlpha = max(dot(normalize(viewDir), normalize(reflection)), 0);

	vec3 borderColor = vec3(texture(border_map, uv));
	vec3 specular = light.specular * vec3(texture2D(texture_map, uv * uv_resize)) * pow(cosAlpha, 32) * borderColor;



	vec3 result = ambient + diffuse + specular;

	FragColor = vec4(result, 1.0);
}
