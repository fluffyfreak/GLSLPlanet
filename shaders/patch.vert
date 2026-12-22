// Copyright © 2008-2012 Pioneer Developers. See AUTHORS.txt for details
// Licensed under the terms of the GPL v3. See licenses/GPL-3.txt

// Input vertex data, different for all executions of this shader.
in vec3 vertexPos;
in vec2 vertexUVs;

// Values that stay constant for the whole mesh.
uniform mat4 MVP;
uniform mat4 V;
uniform mat4 M;
uniform float radius;
uniform float heightscale;
uniform vec3 v0;
uniform vec3 v1;
uniform vec3 v2;
uniform vec3 v3;
uniform float fracStep;

uniform sampler2D texHeightmap; 

varying vec3 normal;
varying vec2 uv;

// in patch surface coords, [0,1]
// v[0] to v[3] are the corner vertices
vec3 GetSpherePoint(const float x, const float y) {
	return normalize(v0 + x*(1.0-y)*(v1-v0) + x*y*(v2-v0) + (1.0-x)*y*(v3-v0));
	//    normalize((V0 + x*(1.0-y)*(V1-V0) + x*y*(V2-V0) + (1.0-x)*y*(V3-V0)));
}

void main()
{
	uv = vertexUVs;

	// get the uv offsets
	float x = uv.x;
	float y = uv.y;
	float xn1 = x-fracStep;
	float xp1 = x+fracStep;
	float yn1 = y-fracStep;
	float yp1 = y+fracStep;

	// get the heights
	float hxn1y = 1.0;//(texture2D(texHeightmap, vec2(xn1,y)).x * heightscale) + 1.0;
	float hxp1y = 1.0;//(texture2D(texHeightmap, vec2(xp1,y)).x * heightscale) + 1.0;
	float hxyn1 = 1.0;//(texture2D(texHeightmap, vec2(x,yn1)).x * heightscale) + 1.0;
	float hxyp1 = 1.0;//(texture2D(texHeightmap, vec2(x,yp1)).x * heightscale) + 1.0;

	// normal
	vec3 x1 = GetSpherePoint(xn1,y) * hxn1y;
	vec3 x2 = GetSpherePoint(xp1,y) * hxp1y;
	vec3 y1 = GetSpherePoint(x,yn1) * hxyn1;
	vec3 y2 = GetSpherePoint(x,yp1) * hxyp1;

	vec3 xNormal = normalize(cross((x2-x1),(y2-y1)));

	// Normal of the the vertex, in camera space
	// Only correct if ModelMatrix does not scale the model ! Use its inverse transpose if not.
	normal = (V * M * vec4(xNormal,0)).xyz;

	vec3 p = GetSpherePoint(uv.x, uv.y); // p is wrong

	float height = (texture2D(texHeightmap, uv).x * heightscale) + 1.0;
	gl_Position = MVP * vec4(p * radius, 1.0);
} 
