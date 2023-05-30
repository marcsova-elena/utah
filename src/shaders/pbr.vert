#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 2) in vec2 aTexCoords;
layout (location = 3) in vec3 aNormal;
layout (location = 4) in vec3 aTangent;
layout (location = 5) in vec3 aBitanget;

out vec2 TexCoords;
out vec3 Normal;
out vec3 FragPos;

out vec3 viewPosTan;
out vec3 fragPosTan;

out float gl_ClipDistance[1];

out vec3 lightPosTan;

uniform mat4 projection;
uniform mat4 view;
uniform mat4 model;

uniform vec3 lightPos;
uniform vec3 viewPos;
uniform vec4 clipPlane;

void main()
{
    TexCoords = aTexCoords;	//uv
	FragPos = vec3(model * vec4(aPos, 1.0));
	Normal = mat3(model) * aNormal;

    vec3 T = normalize(vec3(model * vec4(aTangent,   0.0)));
	vec3 B = normalize(vec3(model * vec4(aBitanget,  0.0)));
	vec3 N = normalize(vec3(model * vec4(aNormal,    0.0)));
	mat3 TBN = transpose(mat3(T, B, N));

    lightPosTan = TBN * lightPos;
	viewPosTan = TBN * viewPos;
	fragPosTan = TBN * FragPos;

    gl_Position =  projection * view * vec4(FragPos, 1.0);
	gl_ClipDistance[0] = dot(model * vec4(aPos, 1.0), clipPlane);
}
