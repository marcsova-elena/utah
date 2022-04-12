#version 330 core

layout (location = 0) in vec3 pos_in;
layout (location = 2) in vec2 uv_in;
layout (location = 3) in vec3 normal_in;


uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

int pocet_trsu = 100;
int travy_v_trsu = 20;

out vec3 normal;
out vec2 uv;


float rand(float n)
{
        return fract(sin(n) * 43758.5453123);
}

void main()
{
        int trs = gl_InstanceID % pocet_trsu;
        int cislo_travy = gl_InstanceID % travy_v_trsu;
        float alpha = rand(gl_InstanceID);
        mat4 rotate = mat4(cos(alpha), -sin(alpha), 0, 0,
                       0,1, 0, 0,
                       sin(alpha), cos(alpha), 0, 0,
                       0, 0, 0, 1);

        vec3 dislocation = vec3(rand(gl_InstanceID / 1000.0) * 100 - 50, 1 ,rand(gl_InstanceID % 1000) * 100 - 50);
        gl_Position = projection * view * rotate * model * vec4(pos_in + dislocation, 1.0);

	uv = uv_in;
}
