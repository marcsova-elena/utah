#version 330 core

layout (location = 0) in vec3 pos_in;
layout (location = 2) in vec2 uv_in;
layout (location = 3) in vec3 normal_in;


uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform int worldSize;

const int travy_v_trsu = 20;

out vec3 normal;
out vec2 uv;

float rand(float n)
{
    return fract(sin(n) * 43758.5453123);
}

void main()
{
    float alpha = rand(gl_InstanceID);
	vec3 dislocation = vec3(rand(gl_InstanceID / travy_v_trsu / 1000.0) * worldSize*2 - worldSize + rand(gl_InstanceID  / 1000.0) * 5 - 2.5, 1 ,
	                        rand(gl_InstanceID / travy_v_trsu % 1000) * worldSize*2 - worldSize + rand(gl_InstanceID % 1000) * 5 - 2.5);
	mat4 rotate = mat4(cos(alpha), 0, -sin(alpha), 0,
	                   0, 1, 0, 0,
					   sin(alpha), 0, cos(alpha), 0,
					   dislocation.x, dislocation.y, dislocation.z, 1);

    gl_Position = projection * view * model * rotate * vec4(pos_in, 1.0);

	uv = uv_in;
}


/*int cislo_trsu = gl_InstanceID / travy_v_trsu;

float alpha = rand(gl_InstanceID) * 6.28;

mat4 rotate = mat4(cos(alpha), 0, -sin(alpha), 0,
					0,1, 0, 0,
					sin(alpha), 0, cos(alpha), 0,
					0, 0, 0, 1);

vec3 dislocation = vec3( rand(cislo_trsu) * 1000 - 500 + rand(gl_InstanceID) - 0.5 , 1 , rand(cislo_trsu % 1000) * 1000 - 500 + rand(gl_InstanceID) - 0.5);

gl_Position = projection * view * rotate * model * vec4(pos_in + dislocation, 1.0);
*/
