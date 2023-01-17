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

uniform vec3 viewPos;
uniform Material material;
uniform Light light; 

out vec4 FragColor;

void main(){

    vec3 pos = normalize(light.position - frag_pos); //svetelny vektor
    vec3 viewVec = normalize(viewPos - frag_pos);

    vec3 norm = normalize(normal); //normala
    
    float angle = max(dot(pos,norm), 0.0);

    float alpha = pow(max(dot(viewVec,reflect(-pos,norm)), 0.0), material.shininess);

    FragColor = vec4(
                light.ambient * material.ambient +
                light.diffuse * material.diffuse * angle +
                material.specular * light.specular * alpha,
                1.0);
}
