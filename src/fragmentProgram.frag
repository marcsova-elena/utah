#version 120

varying vec3 color;
varying vec2 uv;

uniform float angle;

void main()
{
    float dist_from_center = length(vec2(0.5, 0.5) - uv) / (sqrt(2) * 0.5);
    float wave_coef = sin(dist_from_center * 6.28 * 10 + angle / 360.0 * 6.28 * 4) / 2.0 + 0.5;
    wave_coef *= wave_coef;

  //  gl_FragColor = vec4(color * wave_coef + (1.0 - color) * (1.0 - wave_coef), 1);

    gl_FragColor = vec4(color, 1.0);
}

