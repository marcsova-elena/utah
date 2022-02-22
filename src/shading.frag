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
uniform float angle;
uniform vec2 uv_resize;

out vec4 FragColor;

uniform sampler2D texture_map;

void main()
{
	vec3 norm = normalize(normal); //normalizuj = z vektoru převeď na velikost 1
	vec3 lightDir = normalize(light.position - frag_pos); //směr světla
	float diff = max(dot(norm, lightDir), 0.0); //dot = skalární součin -> získám cosAlpha, max = vyberu to větší
	vec3 diffuse = diff * material.diffuse * light.diffuse; //
	vec3 ambient = light.ambient * material.ambient; //ambientní světlo = všude stejné

	vec3 reflection = reflect(-light.position, norm); //vektor odrazu, reflect - reflektuje (zrcadlí) vektor okolo normálu
	vec3 viewDir = viewPos - frag_pos;
	float cosAlpha = max(dot(normalize(viewDir), normalize(reflection)), 0);

	vec3 specular = light.specular * material.specular * pow(cosAlpha, 32);

	vec3 result = ambient + diffuse + specular;
	FragColor = vec4(result, 1.0);

        /*float s_x = angle;
        float s_y = angle;
        float r = 0.2;
        /*if(pow(uv.x - (sin(uv.x))/2, 2) + pow(uv.y - cos(s_y)/2, 2) < 0.04){
            FragColor = vec4(0.5,0.2, 0.3,0); //zmen barvu
        }
        else{
            FragColor = texture2D(texture_map, uv*uv_resize);
        }*/

        //FragColor = mix(texture2D(texture_map, uv), vec4(0.5,0.2, 0.3,0), abs(sin(angle))); //zmena na cervenou barvu
        FragColor = texture2D(texture_map, uv);
}
