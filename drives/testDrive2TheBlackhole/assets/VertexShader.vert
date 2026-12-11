#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;
layout (location = 2) in vec2 aUV;

uniform float _Time;
uniform vec2 RESOLUTION;
uniform float random;
uniform vec3 mainColor;

out float TIME;
out vec3 vertexColor;
out vec2 UV;
out vec2 res;
out vec3 gasCol;
out float fRand;

void main()
{
	UV = aUV;
	vec3 pos = aPos;
	gl_Position = vec4(pos, 1.0);
	vertexColor = aColor;
	TIME = _Time;
	res = RESOLUTION;
	gasCol = mainColor;
	fRand = random;
}