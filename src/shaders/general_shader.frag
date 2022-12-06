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

vec3 normal2;
in vec3 normal;
in vec3 frag_pos;
in vec2 uv;
in mat3 TBN;

uniform vec3 viewPos;
uniform Material material;
uniform Light light;
uniform vec2 uv_resize;

out vec4 FragColor;

uniform sampler2D texture_map;
uniform sampler2D metalic_map;
uniform sampler2D normal_map;

vec4 texture_color;

void main()
{
    texture_color = texture(normal_map, uv*uv_resize);
	normal2 = vec3(texture_color * 2 - 1);
	normal2 = normalize(TBN * normal2);

    vec3 norm = normalize(normal2); //normalizuj = z vektoru převeď na velikost 1
	vec3 lightDir = normalize(light.position - frag_pos); //směr světla
	float diff = max(dot(norm, lightDir), 0.0); //dot = skalární součin -> získám cosAlpha, max = vyberu to větší
	vec3 diffuse = diff * vec3(texture2D(texture_map, uv * uv_resize)) * light.diffuse; //
	vec3 ambient = light.ambient * vec3(texture2D(texture_map, uv * uv_resize)); //ambientní světlo = všude stejné

    vec3 reflection = reflect(-light.position, norm); //vektor odrazu, reflect - reflektuje (zrcadlí) vektor okolo normálu
	vec3 viewDir = viewPos - frag_pos;
	float cosAlpha = max(dot(normalize(viewDir), normalize(reflection)), 0);

    vec3 metalColor = vec3(texture(metal_map, uv));
	vec3 specular = light.specular * vec3(texture2D(texture_map, uv * uv_resize)) * pow(cosAlpha, 32) * metalColor;

    vec3 result = ambient + diffuse + specular;

    FragColor = vec4(result, 1.0);
}
