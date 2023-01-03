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

uniform Material material;
uniform Light light;
uniform vec2 uv_resize = vec2(1, 1);

out vec4 FragColor;

uniform sampler2D bricktex;
uniform sampler2D normal_map;
uniform sampler2D height_map;

uniform float height_scale = 0.05;

vec4 texture_color;

vec2 parallaxMapping(vec2 uv, vec3 viewDir)
{
    float depth = 1 - texture(height_map, uv).r;
	vec2 pixel_shift = viewDir.xy / viewDir.z * depth * height_scale;
	return uv-pixel_shift;
}

void main()
{
    new_uv = uv * uv_resize;

    vec3 viewDir = normalize(viewPosTan - frag_pos);

    //prepocitani vysky pixelu -> height map	//PARALAX MAPPING
	new_uv = parallaxMapping(new_uv, viewDir);

    //prepocitani normal -> normal map
	texture_color = texture(normal_map, new_uv);
	normal2 = vec3(texture_color * 2 - 1);
	normal2 = normalize(normal2);

    //stinovani
	vec3 norm = normalize(normal2); //normalizuj = z vektoru převeď na velikost 1
	vec3 lightDir = normalize(light_positionTan - frag_pos); //směr světla
	float diff = max(dot(norm, lightDir), 0.0); //dot = skalární součin -> získám cosAlpha, max = vyberu to větší
	vec3 diffuse = diff * vec3(texture2D(bricktex, new_uv)) * light.diffuse; //
	vec3 ambient = light.ambient * vec3(texture2D(bricktex, new_uv)); //ambientní světlo = všude stejné

    vec3 reflection = reflect(-light_positionTan, norm); //vektor odrazu, reflect - reflektuje (zrcadlí) vektor okolo normálu
	float cosAlpha = max(dot(normalize(viewDir), normalize(reflection)), 0);

    vec3 specular = light.specular * vec3(texture2D(bricktex, new_uv)) * pow(cosAlpha, 2);

    vec3 result = ambient + diffuse + specular;

    FragColor = vec4(result, 1.0);
}
