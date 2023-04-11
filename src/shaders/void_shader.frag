#version 330 core

//#define OCTAVES 6
#define NUM_OCTAVES 5

layout (location = 0) out vec4 FragColor;
layout (location = 1) out vec4 BrightColor;

uniform float angle;
uniform int num;	//color coded teleports based on connection

const float opacity = 0.65;

/*	SHADER FOR INSIDE OF A PORTAL	*/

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

float fbm(in vec2 uv)
{
    float v = 0.0;
	float a = 0.5;
	vec2 shift = vec2(100.0);
	// Rotate to reduce axial bias
	mat2 rot = mat2(cos(0.5), sin(0.5),
	        -sin(0.5), cos(0.5));
	for (int i = 0; i < NUM_OCTAVES; ++i)
	{
		v += a * noise(uv);
		uv = rot * uv * 2.0 + shift;
		a *= 0.5;
	}
	return v;
}

void main() {
	vec2 uv = gl_FragCoord.xy/200.0*3.;
	vec3 color = vec3(0.0);

    vec2 q = vec2(0.);
	q.x = fbm( uv + 0.00);
	q.y = fbm( uv + vec2(1.0));

    vec2 r = vec2(0.);
	r.x = fbm( uv + 1.0*q + vec2(1.7,9.2)+ 0.15*angle );
	r.y = fbm( uv + 1.0*q + vec2(8.3,2.8)+ 0.126*angle);

    float f = fbm(uv+r);

	/* modry base portal */
    /*color = mix(vec3(0.101961,0.619608,0.666667),
	            vec3(0.666667,0.666667,0.498039),
				clamp((f*f)*4.0,0.0,1.0));

    color = mix(color,
	            vec3(0,0,0.164706),
				clamp(length(q),0.0,1.0));

    color = mix(color,
	            vec3(0.666667,1,1),
				clamp(length(r.x),0.0,1.0));*/

	/* fialovy nether portal */
	/*color = mix(vec3(0.845,0.196,0.792),
	            vec3(0.625,0.101,0.596),
				clamp((f*f)*4.0,1.208,1.0));

    color = mix(color,
	        vec3(0.475,0.090,0.440),
			clamp(length(q),0.264,1.0));

    color = mix(color,
	        vec3(0.681,0.132,1.000),
			clamp(length(r.x),-0.104,1.0));*/

	if(num < 2)	//vybledla svetle modra
	{
		color = mix(vec3(0.101961,0.619608,0.666667),
		            vec3(0.666667,0.666667,0.498039),
		            clamp((f*f)*4.0,0.0,1.0));

		color = mix(color,
		            vec3(0,0,0.164706),
		            clamp(length(q),0.0,1.0));

		color = mix(color,
		            vec3(0.666667,1,1),
		            clamp(length(r.x),0.0,1.0));
	}
	else if(num < 4) //fialova - nether portal
	{
		color = mix(vec3(0.845,0.196,0.792),
		        vec3(0.625,0.101,0.596),
		        clamp((f*f)*4.0,1.208,1.0));

		color = mix(color,
		        vec3(0.475,0.090,0.440),
		        clamp(length(q),0.264,1.0));

		color = mix(color,
		        vec3(0.681,0.132,1.000),
		        clamp(length(r.x),-0.104,1.0));
	}
	else if(num < 6) //svetle zelena
	{
		color = mix(vec3(0.035,0.345,0.205),
		                vec3(0.259,0.420,0.041),
		                clamp((f*f)*3.944,0.0,1.0));

		    color = mix(color,
			            vec3(0.450,0.860,0.394),
			            clamp(length(q),0.0,1.0));

			color = mix(color,
			            vec3(0.107,0.770,0.018),
			            clamp(length(r.x),0.0,1.0));
			//uv += uv * abs(sin(angle*0.05)*3.0);	//dela takovy cool effect
	}
	else if(num < 8) //žlutá
	{
		color = mix(vec3(0.790,0.589,0.308),
		                vec3(0.667,0.576,0.285),
		                clamp((f*f)*4.0,0.0,1.0));

		    color = mix(color,
			            vec3(0.005,0.005,0.001),
			            clamp(length(q),0.0,1.0));

			color = mix(color,
			            vec3(1.000,0.983,0.170),
			            clamp(length(r.x),0.0,1.0));
	}
	else if(num < 10) //bílá
	{
		color = mix(vec3(0.575,0.569,0.569),
		                vec3(0.540,0.667,0.667),
		                clamp((f*f)*4.0,0.0,1.0));

		    color = mix(color,
			            vec3(0.222,0.230,0.218),
			            clamp(length(q),0.0,1.0));

			color = mix(color,
			            vec3(0.990,1.000,1.000),
			            clamp(length(r.x),0.0,1.0));
	}
	else	//červená
	{
		color = mix(vec3(0.465,0.084,0.093),
		                vec3(0.720,0.026,0.081),
		                clamp((f*f)*4.0,0.0,0.664));

		    color = mix(color,
			            vec3(0.180,0.076,0.143),
			            clamp(length(q),0.120,1.0));

			color = mix(color,
			            vec3(0.895,0.188,0.188),
			            clamp(length(r.x),0.680,1.0));
	}

	FragColor = vec4((f*f*f+.6*f*f+.5*f)*color,opacity);
	BrightColor = vec4(0, 0, 0, 1);
}
