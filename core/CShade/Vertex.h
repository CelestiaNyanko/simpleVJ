#pragma once
#include "../externalLibs/glad.h"

namespace cVertex
{
	struct Vector3
	{
		Vector3() {};
		Vector3(float x, float y, float z);
		float x;
		float y;
		float z;
	};

	struct Color3
	{
		Color3() {};
		Color3(float r, float g, float b);
		float r;
		float g;
		float b;
	};
	
	struct UV2
	{
		UV2() {};
		UV2(float X, float Y);
		float uvX;
		float uvY;
	};

	struct Vertex
	{
		Vertex(Vector3 pos, Color3 color, UV2 uv);
		Vector3 position;
		Color3 color;
		UV2 uvCoord;
	};

	
}