#version 330 core

#define OCTAVES 6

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
uniform Material material = Material( vec3(0.937, 0.729, 0.035), vec3(0.937, 0.729, 0.035), vec3(0.937, 0.729, 0.035), 32);
uniform Light light = Light(vec3(0, 0, 0), vec3(0.75, 0.75, 0.75), vec3(0.3, 0.3, 0.3), vec3(1, 1, 1) );
uniform vec2 uv_resize = vec2(1, 1);

layout (location = 0) out vec4 FragColor;
layout (location = 1) out vec4 BrightColor;

float random(in vec2 uv)
{
    return fract(sin(dot(uv, vec2(12.9898, 78.233))) * 43758.5453123);
}

/*	PROCEDURALLY GENERATED SHADER FOR MARBLE	*/

// Based on Morgan McGuire @morgan3d
float noise(in vec2 uv)
{
    vec2 i = floor(uv);
	vec2 f = fract(uv);

    // Four corners in 2D of a tile
	float a = random(i);
	float b = random(i + vec2(1.0, 0.0));
	float c = random(i + vec2(0.0, 1.0));
	float d = random(i + vec2(1.0, 1.0));

    vec2 u = f * f * (3.0 - 2.0 * f); // u = smoothstep(0.,1.,f);

    return mix(a, b, u.x) +
	     (c - a) * u.y * (1.0 - u.x) +
		 (d - b) * u.y * u.x;
}

float fbm(in vec2 uv)
{
    float value = 0.0;
	float amplitud = .5;
	float frequency = 0.;

    for(int i = 0; i < OCTAVES; i++)
	{
	    value += amplitud * noise(uv);
		uv *= 2.;
		amplitud *= .5;
	}
	return value;
}

float edge(float v, float center, float edge0, float edge1)
{
    return 1.0 - smoothstep(edge0, edge1, abs(v - center));
}

void main()
{
    //stinovani
	vec3 norm = normalize(normal); //normalizuj = z vektoru převeď na velikost 1
	vec3 lightDir = normalize(light.position - frag_pos); //směr světla
	float diff = max(dot(norm, lightDir), 0.0); //dot = skalární součin -> získám cosAlpha, max = vyberu to větší
	vec3 diffuse = diff * light.diffuse; //
	vec3 ambient = light.ambient; //ambientní světlo = všude stejné
	//vec3 ambient = light.ambient * vec3(texture2D(texture_map, uv*uv_resize)); //ambientní světlo = všude stejné

    vec3 reflection = reflect(-light.position, norm); //vektor odrazu, reflect - reflektuje (zrcadlí) vektor okolo normálu
	vec3 viewDir = viewPos - frag_pos;
	float cosAlpha = max(dot(normalize(viewDir), normalize(reflection)), 0);

	vec3 specular = light.specular * pow(cosAlpha, material.shininess);

    vec3 result = ambient + diffuse + specular;

    //marble
	float v0 = edge(fbm(uv * 18.0), 0.5, 0.0, 0.2);
	float v1 = smoothstep(0.5, 0.51, fbm(uv * 14.0));
	float v2 = edge(fbm(uv * 14.0), 0.5, 0.0, 0.05);
	float v3 = edge(fbm(uv * 14.0), 0.5, 0.0, 0.25);

    vec3 col = vec3(1.0);
	col -= v0 * 0.75;
	col = mix(col, vec3(0.97), v1);
	col = mix(col, vec3(0.51), v2);
	col -= v3 * 0.2;

    FragColor = vec4(vec3(col),1.0) * vec4(result, 1.0);
	BrightColor = vec4(0, 0, 0, 1);
}
