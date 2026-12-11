#include "MeshUtils.h"

cMesh::Vertex::Vertex(glm::vec3 pos, glm::vec3 normal, glm::vec2 UV)
{
	this->pos = pos;
	this->normal = normal;
	this->UV = UV;
}

void cMesh::MeshData::clearData()
{
	vertices.clear();
	indices.clear();
}

void cMesh::MeshData::createPlane(float width, float height, int subdivisions)
{
	int row, col;
	glm::vec3 position, normal;
	glm::vec2 UV;

	normal = glm::vec3(0.0f, 1.0f, 0.0f);
	
	// create vertices
	for (row = 0; row <= subdivisions; row++)
	{
		for (col = 0; col <= subdivisions; col++)
		{
			position.x = width * (((float)col / subdivisions) - 0.5);
			position.y = 0.0f;
			position.z = -height * (((float)row / subdivisions) - 0.5);

			UV.x = (float)col / subdivisions;
			UV.y = (float)row / subdivisions;

			Vertex newVert(position, normal, UV);

			vertices.push_back(newVert);
		}
	}

	// create indices
	float columns, start;
	
	columns = subdivisions + 1;

	for (row = 0; row < subdivisions; row++)
	{
		for (col = 0; col < subdivisions; col++)
		{
			start = row * columns + col;

			// bottom right triangle

			indices.push_back(start);

			indices.push_back(start + 1);

			indices.push_back(start + columns + 1);

			// top left tri

			indices.push_back(start + columns + 1);

			indices.push_back(start + columns);

			indices.push_back(start);
		}
	}
}

void cMesh::MeshData::createCube(float length, float width, float height, int subdivisions)
{
	int i, j, numVertices, numIndices;
	float rot90, pi;
	glm::vec4 translatedfinal;

	pi = cUtils::PI;
	rot90 = pi / 2;

	MeshData right, left, top, bottom, front, back;

	// create faces
	right.createPlane(length, height, subdivisions);
	left.createPlane(length, height, subdivisions);


	top.createPlane(width, length, subdivisions);
	bottom.createPlane(width, length, subdivisions);


	front.createPlane(width, height, subdivisions);
	back.createPlane(width, height, subdivisions);

	numVertices = right.vertices.size();
	numIndices = right.indices.size();
	// rotate and move faces
	for (i = 0; i < 6; i++)
	{
		if (i % 6 == 0 || i % 6 == 3) // right left
		{
			for (j = 0; j < numVertices; j++)
			{
				if (i % 6 == 0)
				{
					translatedfinal = glm::vec4(right.vertices[j].pos, 1.0);
				}
				else
				{
					translatedfinal = glm::vec4(left.vertices[j].pos, 1.0);
				}
					

				translatedfinal = cUtils::cQuaternionRotation(rot90, glm::vec3(0.0f, 1.0f, 0.0f)) * translatedfinal;
				translatedfinal = cUtils::cQuaternionRotation(-rot90, glm::vec3(0.0f, 0.0f, 1.0f)) * translatedfinal;

				if (i % 6 == 3)
					translatedfinal = cUtils::cQuaternionRotation(pi, glm::vec3(0.0f, 1.0f, 0.0f)) * translatedfinal;


				if (i % 6 == 0)
				{
					translatedfinal = cUtils::cTranslate(glm::vec3(width / 2, 0.0f, 0.0f)) * translatedfinal;
					right.vertices[j].pos = glm::vec3(translatedfinal);
					right.vertices[j].normal = glm::vec3(1.0f, 0.0f, 0.0f);

					vertices.push_back(right.vertices[j]);
				}
				else
				{
					translatedfinal = cUtils::cTranslate(glm::vec3(-width / 2, 0.0f, 0.0f)) * translatedfinal;
					left.vertices[j].pos = glm::vec3(translatedfinal);
					left.vertices[j].normal = glm::vec3(-1.0f, 0.0f, 0.0f);

					vertices.push_back(left .vertices[j]);
				}
			}
		}
		else if (i % 6 == 5 || i % 6 == 2) // top bottom
		{
			for (j = 0; j < numVertices; j++)
			{
				if (i % 6 == 5)
				{
					translatedfinal = glm::vec4(top.vertices[j].pos, 1.0);
				}
				else
				{
					translatedfinal = glm::vec4(bottom.vertices[j].pos, 1.0);
				}

				if (i % 6 == 2)
					translatedfinal = cUtils::cQuaternionRotation(pi, glm::vec3(1.0f, 0.0f, 0.0f)) * translatedfinal;


				if (i % 6 == 5)
				{
					translatedfinal = cUtils::cTranslate(glm::vec3(0.0f, height / 2, 0.0f)) * translatedfinal;
					top.vertices[j].pos = glm::vec3(translatedfinal);
					top.vertices[j].normal = glm::vec3(0.0f, 1.0f, 0.0f);

					vertices.push_back(top.vertices[j]);
				}
				else
				{
					translatedfinal = cUtils::cTranslate(glm::vec3(0.0f, -height / 2, 0.0f)) * translatedfinal;
					bottom.vertices[j].pos = glm::vec3(translatedfinal);
					bottom.vertices[j].normal = glm::vec3(0.0f, -1.0f, 0.0f);

					vertices.push_back(bottom.vertices[j]);
				}
			}
		}
		else // front back
		{
			for (j = 0; j < numVertices; j++)
			{
				if (i % 6 == 4)
				{
					translatedfinal = glm::vec4(front.vertices[j].pos, 1.0);
				}
				else
				{
					translatedfinal = glm::vec4(back.vertices[j].pos, 1.0);
				}

				translatedfinal = cUtils::cQuaternionRotation(rot90, glm::vec3(1.0f, 0.0f, 0.0f)) * translatedfinal;

				if (i % 6 == 1)
					translatedfinal = cUtils::cQuaternionRotation(pi, glm::vec3(0.0f, 1.0f, 0.0f)) * translatedfinal;


				if (i % 6 == 4)
				{
					translatedfinal = cUtils::cTranslate(glm::vec3(0.0f, 0.0f, length / 2)) * translatedfinal;
					front.vertices[j].pos = glm::vec3(translatedfinal);
					front.vertices[j].normal = glm::vec3(0.0f, 0.0f, 1.0f);

					vertices.push_back(front.vertices[j]);
				}
				else
				{
					translatedfinal = cUtils::cTranslate(glm::vec3(0.0f, 0.0f, -length / 2)) * translatedfinal;
					back.vertices[j].pos = glm::vec3(translatedfinal);
					back.vertices[j].normal = glm::vec3(0.0f, 0.0f, -1.0f);

					vertices.push_back(back.vertices[j]);
				}
			}
		}
	}

	// rotate and move faces
	for (i = 0; i < 6; i++)
	{
		if (i % 6 == 0 || i % 6 == 3) // right left
		{
			for (j = 0; j < numIndices; j++)
			{
				if (i % 6 == 0)
				{
					right.indices[j] += pow((subdivisions + 1), 2) * (i);
					indices.push_back(right.indices[j]);
				}
				else
				{
					left.indices[j] += pow((subdivisions + 1), 2) * (i);
					indices.push_back(left.indices[j]);
				}
			}
		}
		else if (i % 6 == 5 || i % 6 == 2) // top bottom
		{
			for (j = 0; j < numIndices; j++)
			{

				if (i % 6 == 5)
				{
					top.indices[j] += pow((subdivisions + 1), 2) * (i);
					indices.push_back(top.indices[j]);
				}
				else
				{
					bottom.indices[j] += pow((subdivisions + 1), 2) * (i);
					indices.push_back(bottom.indices[j]);
				}
			}
		}
		else // front back
		{
			for (j = 0; j < numIndices; j++)
			{

				if (i % 6 == 4)
				{
					front.indices[j] += pow((subdivisions + 1), 2) * (i);
					indices.push_back(front.indices[j]);
				}
				else
				{
					back.indices[j] += pow((subdivisions + 1), 2) * (i);
					indices.push_back(back.indices[j]);
				}
			}
		}
	}
}


void cMesh::MeshData::createCylinder(float height, float radius, int segments)
{
	int i;
	float topY, botY, circumfirence;
	topY = height / 2;
	botY = -topY;

	glm::vec3 position, normal;
	glm::vec2 UV;

	// add top vertex
	position = glm::vec3(0.0f, topY, 0.0f);
	normal = glm::vec3(0.0f, 1.0f, 0.0f);
	UV = glm::vec2(0.5f, 0.5f);

	Vertex topVert(position, normal, UV);


	position = glm::vec3(0.0f, botY, 0.0f);
	normal = glm::vec3(0.0f, -1.0f, 0.0f);
	UV = glm::vec2(0.5f, 0.5f);
	Vertex botVert(position, normal, UV);

	vertices.push_back(topVert);

	// add top ring (top)
	float thetaStep, theta;
	thetaStep = 2 * cUtils::PI / segments;
	circumfirence = 2 * cUtils::PI * radius;

	for (i = 0; i <= segments; i++)
	{
		theta = i * thetaStep;

		position.x = cos(theta) * radius;
		position.y = topY;
		position.z = sin(theta) * radius;

		normal = glm::vec3(0.0f, 1.0f, 0.0f);

		UV.x = (position.x / radius) / 2 + 0.5;
		UV.y = (position.z / radius) / 2 + 0.5;

		Vertex newVert(position, normal, UV);

		vertices.push_back(newVert);
	}

	// add top ring (side)
	for (i = 0; i <= segments; i++)
	{
		theta = i * thetaStep;

		position.x = cos(theta) * radius;

		position.y = topY;

		position.z = sin(theta) * radius;

		normal = position - topVert.pos;
		cUtils::cNormalize(normal);

		UV.x = theta / circumfirence;
		UV.y = 1.0f;

		Vertex newVert(position, normal, UV);

		vertices.push_back(newVert);
	}
	
	// add bot ring (side)

	for (i = 0; i <= segments; i++)
	{
		theta = i * thetaStep;

		position.x = cos(theta) * radius;
		position.y = botY;
		position.z = sin(theta) * radius;

		normal = position - botVert.pos;
		cUtils::cNormalize(normal);

		UV.x = theta / circumfirence;
		UV.y = 0.0f;

		Vertex newVert(position, normal, UV);

		vertices.push_back(newVert);
	}

	// add bot ring (bot)
	for (i = 0; i <= segments; i++)
	{
		theta = i * thetaStep;

		position.x = cos(theta) * radius;

		position.y = botY;

		position.z = sin(theta) * radius;

		normal = glm::vec3(0.0f, -1.0f, 0.0f);

		UV.x = (position.x / radius) / 2 + 0.5;
		UV.y = (position.z / radius) / 2 + 0.5;

		Vertex newVert(position, normal, UV);

		vertices.push_back(newVert);
	}

	vertices.push_back(botVert);

	// top ring indices

	int start, center, columns, sideStart;
	center = 0;
	start = center + 1;

	for (i = 0; i < segments; i++)
	{
		indices.push_back(start + i);
		indices.push_back(center);
		indices.push_back(start + i + 1);
	}

	sideStart = start + segments + 1;
	columns = segments + 1;

	for (i = 0; i <	columns - 1; i++)
	{
		start = sideStart + i;
		// triangle 1	

		indices.push_back(start);
		indices.push_back(start + 1);
		indices.push_back(start + columns);

		// triangle 2

		indices.push_back(start + columns + 1);
		indices.push_back(start + columns);
		indices.push_back(start + 1);
	}

	start = segments * 3.0f + 4;
	center = segments * 4.0f + 5;

	for (i = 0; i < segments; i++)
	{
		indices.push_back(start + i + 1);
		indices.push_back(center);
		indices.push_back(start + i);
	}
}

void cMesh::MeshData::createSphere(float radius, int segments)
{
	int col, row;
	float thetaStep, phiStep, phi, theta;
	thetaStep = 2 * cUtils::PI / segments;
	phiStep = cUtils::PI / segments;

	glm::vec3 position, normal;
	glm::vec2 UV;

	for (row = 0; row <= segments; row++)
	{
		phi = row * phiStep;
		for (col = 0; col <= segments; col++)
		{
			theta = col * thetaStep;

			position.x = radius * cos(theta) * sin(phi);
			position.y = radius * cos(phi);
			position.z = radius * sin(theta) * sin(phi);
		
			UV.x = (float)col / segments;
			UV.y = (float)row / segments;

			normal = glm::normalize(position);

			Vertex newVert(position, normal, UV);
			vertices.push_back(newVert);
		}
	}

	int columns = segments + 1, start;

	for (row = 0; row < segments; row++)
	{
		for (col = 0; col < segments; col++)
		{
			start = row * columns + col;

			// triangle 1

			indices.push_back(start);
			indices.push_back(start + 1);
			indices.push_back(start + columns);

			// triangle 2

			indices.push_back(start + columns);
			indices.push_back(start + 1);
			indices.push_back(start + columns + 1);
		}
	}
}

cMesh::Mesh::Mesh(const MeshData& meshData)
{
	// Generate buffers and arrays
	glGenBuffers(1, &mVBO);
	
	glGenVertexArrays(1, &mVAO);

	glGenBuffers(1, &mEBO);

	glBindVertexArray(mVAO);
	glBindBuffer(GL_ARRAY_BUFFER, mVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(Vertex) * meshData.vertices.size(), meshData.vertices.data(), GL_STATIC_DRAW);

	//Position attribute
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), ((void*)offsetof(Vertex, pos)));
	glEnableVertexAttribArray(0);

	//Normals
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
	glEnableVertexAttribArray(1);

	// UV coordinates
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, UV));
	glEnableVertexAttribArray(2);

	// Indices
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mEBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int) * meshData.indices.size(), meshData.indices.data(), GL_STATIC_DRAW);

	mNVertices = meshData.vertices.size();
	mNIndices = meshData.indices.size();
}

cMesh::Mesh::~Mesh()
{
	glad_glDeleteVertexArrays(1, &mVAO);
	glDeleteBuffers(1, &mVBO);
	glDeleteBuffers(1, &mEBO);

	mNVertices = 0;
	mNIndices = 0;
}

void cMesh::Mesh::draw(bool drawAsPoints)
{
	glBindVertexArray(mVAO);
	if (drawAsPoints)
		glDrawArrays(GL_POINTS, 0, mNVertices);
	else
		glDrawElements(GL_TRIANGLES, mNIndices, GL_UNSIGNED_INT, 0);
}
