#pragma once

#ifndef CSHADE_SHADER_H
#define CSHADE_SHADER_H

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include "Vertex.h"
#include "Image.h"
#include "UtilsTRS.hpp"
#include "../externalLibs/glad.h"
#include "../externalLibs/stb_image.h"
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

using namespace std;

namespace cShade
{

	

	class Shader
	{
	public:

		// constructor that reads and builds shader
		Shader(const char* vertexPath, const char* fragmentPath);
		
		// use/activate shader
		void use();

		unsigned int getID() { return ID; }
		
		// load texture
		unsigned int load2DTexture(const char* filePath, int minFilter, int magFilter, int wrapMode);
		unsigned int loadCubeMap(const char* right, const char* left, const char* top,
								 const char* bottom, const char* back, const char* front,
								 int minFilter, int magFilter);

		// untility uniform functions
		void setBool(const string& name, bool value) const;
		void setInt(const string& name, int value) const;
		void setFloat(const string& name, float value) const;
		void setVec2(const string& name, float *value) const;
		void setVec3(const string& name, float* value) const;
		void setMat4(const string& name, bool transpose, glm::mat4 value) const;


	private:
		
		// program ID
		unsigned int ID;

	};

	class InputHandler
	{
	public:

		static const int SCREEN_WIDTH = 1920;
		static const int SCREEN_HEIGHT = 1080;

		void processInput(GLFWwindow* window, float deltaT, bool& inoutBool);

		bool firstMouse = true;
	
		float fov = 103;
		float pitch = 0.0f;
		float yaw = 90.0f;
		float lastX = (float)SCREEN_WIDTH / 2.0f, lastY = (float)SCREEN_HEIGHT / 2.0f;

		glm::vec3 camera = glm::vec3(0.0f, 0.0f, -3.0f);
		glm::vec3 camFront = glm::vec3(0.0f, 0.0f, 1.0f);
		glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);
	};
}
#endif