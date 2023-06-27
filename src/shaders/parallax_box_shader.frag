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

uniform Material material = Material( vec3(0.4, 0.3, 0.035), vec3(0.4, 0.3, 0.035), vec3(0.4, 0.3, 0.035), 16 );
uniform Light light = Light( vec3(0.5, 0.5, 0.5), vec3(0.2, 0.2, 0.2), vec3(0.2, 0.2, 0.2) );
uniform vec2 uv_resize = vec2(1, 1);

layout (location = 0) out vec4 FragColor;
layout (location = 1) out vec4 BrightColor;

uniform sampler2D bricktex;
uniform sampler2D normal_map;
uniform sampler2D depth_map;

uniform float height_scale = 0.05;
uniform bool discardEdges = false;

vec4 texture_color;

/*	SHADER FOR PARRALAX MAPPING - SEEMINGLY 3D EFFECT	*/

vec2 parallaxMapping(vec2 uv, vec3 viewDir)	//uv = texCoords

{

	// number of depth layers
	const float numLayers = 10;
	// calculate the size of each layer
	float layerDepth = 1.0 / numLayers;
	// depth of current layer
	float currentLayerDepth = 0.0;
	// the amount to shift the texture coordinates per layer (from vector P)
	vec2 P = viewDir.xy * height_scale;
	vec2 deltaTexCoords = P / numLayers;

	// get initial values
	vec2  currentTexCoords     = uv;
	float currentDepthMapValue = 1 - texture(depth_map, currentTexCoords).r;

	while(currentLayerDepth < currentDepthMapValue)
	{
		// shift texture coordinates along direction of P
		currentTexCoords -= deltaTexCoords;
		// get depthmap value at current texture coordinates
		currentDepthMapValue = 1 - texture(depth_map, currentTexCoords).r;
		// get depth of next layer
		currentLayerDepth += layerDepth;
	}

	// get texture coordinates before collision (reverse operations)
	vec2 prevTexCoords = currentTexCoords + deltaTexCoords;

	// get depth after and before collision for linear interpolation
	float afterDepth  = currentDepthMapValue - currentLayerDepth;
	float beforeDepth = 1 - texture(depth_map, prevTexCoords).r - currentLayerDepth + layerDepth;

	// interpolation of texture coordinates
	float weight = afterDepth / (afterDepth - beforeDepth);
	vec2 finalTexCoords = prevTexCoords * weight + currentTexCoords * (1.0 - weight);

	return finalTexCoords;
}

void main()
{
    new_uv = uv * uv_resize;

    vec3 viewDir = normalize(viewPosTan - frag_pos);

    //prepocitani vysky pixelu -> height map	//PARALAX MAPPING
	new_uv = parallaxMapping(new_uv, viewDir);

	if(discardEdges && (new_uv.x > uv_resize.x || new_uv.x < 0 || new_uv.y > uv_resize.y || new_uv.y < 0))
		discard;

	/* nekresli podlahu */
	if(normal.g < 0 && normal.g > - 2)
		discard;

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

	vec3 specular = light.specular * vec3(texture2D(bricktex, new_uv)) * pow(cosAlpha, material.shininess);

    vec3 result = ambient + diffuse + specular;




	FragColor = vec4(result, 1.0);
	BrightColor = vec4(0, 0, 0, 1);
}
