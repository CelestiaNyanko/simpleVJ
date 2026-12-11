#pragma once

#ifndef CSHADE_MESHUTILS_H
#define CSHADE_MESHUTILS_H

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>
#include "Vertex.h" 
#include "Image.h"
#include <cmath>
#include "UtilsTRS.hpp"
#include "../externalLibs/glad.h"
#include "../externalLibs/stb_image.h"
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/epsilon.hpp>

using namespace std;

namespace cMesh
{
	struct Vertex
	{
		Vertex(glm::vec3 pos, glm::vec3 normal, glm::vec2 UV);
		glm::vec3 pos;
		glm::vec3 normal;
		glm::vec2 UV;
	};

	struct MeshData
	{
		public:
			vector<Vertex> vertices;
			vector<unsigned int> indices;

			void clearData();

			void createPlane(float width, float height, int subdivisions);
			void createCube(float length, float width, float height, int subdivisions);
			void createCylinder(float height, float radius, int segments);
			void createSphere(float radius, int segments);

			friend bool operator==(const MeshData& lhs, const MeshData& rhs);
			friend bool operator!=(const cMesh::MeshData& lhs, const cMesh::MeshData& rhs);
	};

	

	class Mesh
	{
		public:
			Mesh(const MeshData& meshData);
			~Mesh();

			void draw(bool drawAsPoints);

	private:
		unsigned int mVAO, mVBO, mEBO;
		unsigned int mNVertices, mNIndices;
	};

	inline bool operator!=(const cMesh::MeshData& lhs, const cMesh::MeshData& rhs)
	{
		bool answer;

		answer = !operator==(lhs, rhs);

		return answer;
	}

	inline bool operator==(const cMesh::MeshData& lhs, const cMesh::MeshData& rhs)
	{
		int sizeVertsL, sizeVertsR, sizeIndiceL, sizeIndiceR, i;

		glm::vec3 epsilon(0.01);

		sizeVertsL = lhs.vertices.size();
		sizeVertsR = rhs.vertices.size();

		sizeIndiceL = lhs.indices.size();
		sizeIndiceR = rhs.indices.size();

		if (sizeVertsL == sizeVertsR && sizeIndiceL == sizeIndiceR)
		{
			for (i = 0; i < sizeVertsL; i++)
			{
				if (glm::any(glm::epsilonNotEqual(lhs.vertices[i].pos, rhs.vertices[i].pos, epsilon)))
				{
					return 0;
				}
			}

			for (i = 0; i < sizeIndiceL; i++)
			{
				if (lhs.indices[i] != rhs.indices[i])
				{
					return 0;
				}
			}
		}
		else
			return 0;

		return 1;
	}

}

#endif