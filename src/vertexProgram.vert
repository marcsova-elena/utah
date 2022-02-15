#version 120

attribute vec3 pos_in;
attribute vec3 color_in;
attribute vec2 uv_in;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

varying vec3 color;
varying vec2 uv;

void main()
{
    gl_Position = projection * view * model * vec4(pos_in, 1);
    uv = uv_in;

    //color = color_in;
    color = vec3(1.0, 1.0, 1.0); //slunce je bílý


}
