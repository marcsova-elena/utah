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

uniform sampler2D texture_map;

uniform vec3 viewPos;
uniform Material material;
uniform Light light;

out vec4 FragColor;

void main()
{
    vec3 pos = normalize(light.position - frag_pos);    //rozdil mezi svetlem a pixelem normalizovane
    vec3 norm = normalize(normal);  //normalizovana normala :)

    float diff = max(dot(norm, pos), 0.0);  //cos uhlu mezi normalou a rozdilem s a p

    vec3 reflection = reflect(-light.position, norm);   //odraz svetla
    vec3 viewer = (viewPos - frag_pos);
    float specAlpha = max(dot(normalize(reflection), normalize(viewer)), 0.0);  //uhel mezi pozorovatelem a odrazem
    specAlpha = pow(specAlpha, material.shininess); //jak leskly predmet je

    vec3 specular = diff > 0 ? light.specular * material.specular * specAlpha : vec3(0);
	vec3 ambient = light.ambient * vec3(texture2D(texture_map, uv)) * material.ambient;
	vec3 diffuse = light.diffuse * vec3(texture2D(texture_map, uv)) * diff * material.diffuse;

	FragColor = vec4(ambient + diffuse + specular, 1);
}
