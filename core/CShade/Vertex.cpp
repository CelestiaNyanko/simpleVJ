#include "Vertex.h"

// Vec3 constructor
cVertex::Vector3::Vector3(float x, float y, float z)
{
	this->x = x;
	this->y = y;
	this->z = z;
}


// Color3 constructor
cVertex::Color3::Color3(float r, float g, float b)
{
	this->r = r;
	this->g = g;
	this->b = b;
}

// UV2 constructor
cVertex::UV2::UV2(float x, float y)
{
	uvX = x;
	uvY = y;
}

// Vertex constructor

cVertex::Vertex::Vertex(Vector3 pos, Color3 color, UV2 uv)
{
	position = pos;
	this->color = color;
	uvCoord = uv;
}
