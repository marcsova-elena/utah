 
float random(in vec2 uv)
{
	return fract(sin(dot(uv, vec2(12.9898, 78.233))) * 43758.5453123);
}

//FragColor = vec4(vec3(random(uv)), 1.0);

// Based on Morgan McGuire @morgan3d
// https://www.shadertoy.com/view/4dS3Wd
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


void main(){
	FragColor = vec4(vec3(noise(uv * 20)), 1.0);
}

