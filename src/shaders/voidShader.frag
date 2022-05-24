#version 330 core

//#define OCTAVES 6
#define NUM_OCTAVES 5

in vec2 uv;

out vec4 FragColor;

uniform float angle;

float random(in vec2 uv)
{
    return fract(sin(dot(uv, vec2(12.9898, 78.233))) * 43758.5453123);
}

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
#define NUM_OCTAVES 5

float fbm(in vec2 st)
{
    float v = 0.0;
	float a = 0.5;
	vec2 shift = vec2(100.0);
	// Rotate to reduce axial bias
	mat2 rot = mat2(cos(0.5), sin(0.5),
	        -sin(0.5), cos(0.5));
	for (int i = 0; i < NUM_OCTAVES; ++i)
	{
	    v += a * noise(st);
		st = rot * st * 2.0 + shift;
		a *= 0.5;
	}
	return v;
}

void main() {
    vec2 uv = gl_FragCoord.xy/200.0*3.;
	// uv += uv * abs(sin(u_time*0.1)*3.0);	//kdyztak odkomentovat
	vec3 color = vec3(0.0);

    vec2 q = vec2(0.);
	q.x = fbm( uv + 0.00);
	q.y = fbm( uv + vec2(1.0));

    vec2 r = vec2(0.);
	r.x = fbm( uv + 1.0*q + vec2(1.7,9.2)+ 0.15*angle );
	r.y = fbm( uv + 1.0*q + vec2(8.3,2.8)+ 0.126*angle);

    float f = fbm(uv+r);

    /*color = mix(vec3(0.101961,0.619608,0.666667),
	            vec3(0.666667,0.666667,0.498039),
				clamp((f*f)*4.0,0.0,1.0));

    color = mix(color,
	            vec3(0,0,0.164706),
				clamp(length(q),0.0,1.0));

    color = mix(color,
	            vec3(0.666667,1,1),
				clamp(length(r.x),0.0,1.0));*/
	color = mix(vec3(0.845,0.196,0.792),
	            vec3(0.625,0.101,0.596),
				clamp((f*f)*4.0,1.208,1.0));

    color = mix(color,
	        vec3(0.475,0.090,0.440),
			clamp(length(q),0.264,1.0));

    color = mix(color,
	        vec3(0.681,0.132,1.000),
			clamp(length(r.x),-0.104,1.0));


    gl_FragColor = vec4((f*f*f+.6*f*f+.5*f)*color,1.);
}
