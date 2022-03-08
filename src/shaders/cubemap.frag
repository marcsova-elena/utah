#version 330 core

in vec3 uv;

uniform samplerCube skybox;

out vec4 FragColor;

void main()
{
    FragColor = texture(skybox, uv);
}
