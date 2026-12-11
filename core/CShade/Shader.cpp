#include "Shader.h"

cShade::Shader::Shader(const char* vertexPath, const char* fragmentPath)
{
	// 1. retrieve the vertex/fragment source code from filePath
	string vertexCode;
	string fragmentCode;
	ifstream vshaderFile;
	ifstream fshaderFile;
	// 2. ensure exeptions are throwable
	vshaderFile.exceptions(ifstream::failbit | ifstream::badbit);
	fshaderFile.exceptions(ifstream::failbit | ifstream::badbit);
	try
	{
		// open files
		vshaderFile.open(vertexPath);
		fshaderFile.open(fragmentPath);
		// read buffer content
		stringstream vshaderStream, fshaderStream;
		vshaderStream << vshaderFile.rdbuf();
		fshaderStream << fshaderFile.rdbuf();
		// close file handlers
		vshaderFile.close();
		fshaderFile.close();
		// convert stream to string
		vertexCode = vshaderStream.str();
		fragmentCode = fshaderStream.str();
	}
	catch(ifstream::failure e)
	{
		cout << "ERROR::SHADER::FILE_READ_UNSUCCESSFULLY" << endl;
	}
	const char* vShaderCode = vertexCode.c_str();
	const char* fShaderCode = fragmentCode.c_str();

	// compile shaders
	unsigned int vertex, fragment;
	int success;
	char infoLog[512];


	// compile shaders and print errors
	// vertex shader
	vertex = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertex, 1, &vShaderCode, NULL);
	glCompileShader(vertex);

	glGetShaderiv(vertex, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		glGetShaderInfoLog(vertex, 512, NULL, infoLog);
		cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << endl;
	}

	// fragment shader
	fragment = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragment, 1, &fShaderCode, NULL);
	glCompileShader(fragment);

	glGetShaderiv(fragment, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		glGetShaderInfoLog(fragment, 512, NULL, infoLog);
		cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << endl;
	}

	// shader program
	ID = glCreateProgram();
	glAttachShader(ID, vertex);
	glAttachShader(ID, fragment);
	glLinkProgram(ID);

	// print linking errors
	glGetProgramiv(ID, GL_LINK_STATUS, &success);
	if (!success) {
		glGetProgramInfoLog(ID, 512, NULL, infoLog);
		cout << "ERROR::PROGRAM::SHADERPROGRAM::COMPILATION_FAILED\n" << infoLog << endl;
	}

	// delete shaders after they are no longer needed
	glDeleteShader(vertex);
	glDeleteShader(fragment);
}

void cShade::Shader::use()
{
	glUseProgram(ID);
}

unsigned int cShade::Shader::load2DTexture(const char* filePath, int minFilter, int magFilter, int wrapMode)
{
	GLuint texture; // Texture buffer
	int width, height, numChannels;

	unsigned char* texture_Data = stbi_load(filePath , &width, &height, &numChannels, 4);
	if (texture_Data == nullptr)
	{
		printf(stbi_failure_reason());
		return 0;
	}

	glGenTextures(1, &texture);
	glBindTexture(GL_TEXTURE_2D, texture);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, minFilter);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, magFilter);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrapMode);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrapMode);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, texture_Data);
	glGenerateMipmap(GL_TEXTURE_2D);

	return texture;
}

// loads cube map in the same way that the above function for 2d textures just with loading 6 textures into a 3d map to sample from.
unsigned int cShade::Shader::loadCubeMap(const char* right, const char* left, const char* top,
										 const char* bottom, const char* back, const char* front,
										 int minFilter, int magFilter)
{
	int i;

	Image* faces[] =
	{
		new Image((string)right),
		new Image((string)left),
		new Image((string)top),
		new Image((string)bottom),
		new Image((string)back),
		new Image((string)front)
	};

	GLuint id;
	glGenTextures(1, &id);
	glBindTexture(GL_TEXTURE_CUBE_MAP, id);
	
	// 6 is number of faces
	for (i = 0; i < 6; i++)
	{
		Image* image = faces[i];
		if (image->getPixels() == nullptr)
		{
			cout << endl;
			cout << "open failed at " << i;
		}
		uint8_t* pixels = image->getPixels();

		glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGBA8, image->getWidth(), image->getHeight(), 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);

		delete image;
	}
	

	// set filter
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, minFilter);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, magFilter);

	//set wrap mode
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

	glGenerateMipmap(GL_TEXTURE_CUBE_MAP);
	return id;
}

void cShade::Shader::setBool(const string& name, bool value) const
{
	glUniform1i(glGetUniformLocation(ID, name.c_str()), (int)value);
}

void cShade::Shader::setInt(const string& name, int value) const
{
	glUniform1i(glGetUniformLocation(ID, name.c_str()), value);
}

void cShade::Shader::setFloat(const string& name, float value) const
{
	glUniform1f(glGetUniformLocation(ID, name.c_str()), value);
}

void cShade::Shader::setVec2(const string& name, float* value) const
{
	glUniform2fv(glGetUniformLocation(ID, name.c_str()), 1, value);
}

void cShade::Shader::setVec3(const string& name, float* value) const
{
	glUniform3fv(glGetUniformLocation(ID, name.c_str()), 1, value);
}

void cShade::Shader::setMat4(const string& name, bool transpose, glm::mat4 value) const
{									// glm::value_ptr allows you to input a glm type and get the pointers to the underlying values
	glUniformMatrix4fv(glGetUniformLocation(ID, name.c_str()), 1, transpose, glm::value_ptr(value));
}

void cShade::InputHandler::processInput(GLFWwindow* window, float deltaT, bool &inoutBool)
{
	bool unlocked = 1;
	float cameraSpeed = 2.5f * deltaT; // adjust accordingly
	if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
		cameraSpeed *= 2.0f;
	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
		camera += cameraSpeed * camFront;
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
		camera -= cameraSpeed * camFront;
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
		camera -= glm::normalize(glm::cross(camFront, up)) * cameraSpeed;
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
		camera += glm::normalize(glm::cross(camFront, up)) * cameraSpeed;
	if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
		camera -= cameraSpeed * up;
	if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
		camera += cameraSpeed * up;
	if (glfwGetKey(window, GLFW_KEY_U) == GLFW_PRESS)
		unlocked = unlocked % 1;
	if (unlocked)
		glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
	else
		glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	inoutBool = unlocked;
}

