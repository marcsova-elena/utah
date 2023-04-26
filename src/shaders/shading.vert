#version 330 core

layout (location = 0) in vec3 pos_in;
layout (location = 2) in vec2 uv_in;
layout (location = 3) in vec3 normal_in;
layout (location = 4) in vec3 tangent_in;
layout (location = 5) in vec3 bitangent_in;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform vec3 viewPos;
uniform vec3 light_position;

out vec3 normal;
out vec3 frag_pos;
out vec3 world_frag_pos;
out vec2 uv;
out mat3 TBN;
out vec3 viewPosTan;
out vec3 light_positionTan;
out vec4 clipSpace;

void main()
{
	gl_Position = projection * view * model * vec4(pos_in, 1.0);
	world_frag_pos = vec3(model * vec4(pos_in, 1.0));

	normal = mat3(transpose(inverse(model))) * normal_in;


	/* vlajka - když zakomentujem, tak to kreslí úplně odporný hnusy */
	uv = uv_in;

    vec3 T = normalize(vec3(model * vec4(tangent_in,   0.0)));
	vec3 B = normalize(vec3(model * vec4(bitangent_in, 0.0)));
	vec3 N = normalize(vec3(model * vec4(normal_in,    0.0)));
	TBN = transpose(mat3(T, B, N));

    light_positionTan = TBN * light_position;
	viewPosTan = TBN * viewPos;
	frag_pos = TBN * world_frag_pos;
	clipSpace = gl_Position;

}
