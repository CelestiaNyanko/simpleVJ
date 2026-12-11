#include <iostream>
#include <stdio.h>
#include <math.h>
#include <CShade/Shader.h>
#include <CShade/Vertex.h>
#include <CShade/AudioAccumulator.h>

#include <externalLibs/stb_image.h>
#include <externalLibs/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <kiss_fftr.h>
using namespace cShade;
using namespace cVertex;
using namespace std;

const int SCREEN_WIDTH = 1920;
const int SCREEN_HEIGHT = 1080;

const char* VERTEX_FILE_PATH = "assets/VertexShader.vert";
const char* FRAGMENT_FILE_PATH = "assets/FragmentShader.frag";


int main() {
	// uniform values
	cAudio::AudioAccumulator audioTest;

	float randomValue = rand();
	float resArr[2] = { SCREEN_WIDTH, SCREEN_HEIGHT };
	float galaxyColor[3] = { 0.1f, 0.4f, 0.45f};
	printf("Initializing...");
	if (!glfwInit()) {
		printf("GLFW failed to init!");
		return 1;	
	}
	GLFWwindow* window = glfwCreateWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Hello Triangle", NULL, NULL);
	if (window == NULL) {
		printf("GLFW failed to create window");
		return 1;
	}
	glfwMakeContextCurrent(window);
	if (!gladLoadGL(glfwGetProcAddress)) {
		printf("GLAD Failed to load GL headers");
		return 1;
	}
	//Initialization goes here!
	
	// first vertices
	Vector3 positions[4] = {
		{-1.0f, -1.0f,0.0f}, // 0
		{1.0f,-1.0f,0.0f}, // 1
		{1.0f, 1.0f, 0.0f}, // 2
		{-1.0f, 1.0f, 0.0f} // 3
	};

	unsigned short indices[6]
	{
		0, 1, 2, // triangle 1
		0, 2, 3 // triangle 2;
	};

	Color3 colors[4] = {
		{0.0f, 1.0f, 1.0f},
		{1.0f, 0.0f, 1.0f},
		{1.0f, 1.0f, 0.0f},
		{1.0f, 1.0f, 1.0f}
	};

	UV2 uvs[4]
	{
		{0.0f, 0.0f},
		{1.0f, 0.0f},
		{1.0f, 1.0f},
		{0.0f, 1.0f}
	};

	Vertex vertices[4] = {
		{positions[0], colors[0], uvs[0]},
		{positions[1], colors[1], uvs[1]},
		{positions[2], colors[2], uvs[2]},
		{positions[3], colors[3], uvs[3]}
	};


	Vector3 positions2[4] = {
		{-1.0f, -1.0f,0.1f}, // 0
		{1.0f,-1.0f,0.1f}, // 1
		{1.0f, 1.0f, 0.1f}, // 2
		{-1.0f, 1.0f, 0.1f} // 3
	};

	unsigned short indices2[6]
	{
		0, 1, 2, // triangle 1
		0, 2, 3 // triangle 2;
	};

	Color3 colors2[4] = {
		{0.0f, 1.0f, 1.0f},
		{1.0f, 0.0f, 1.0f},
		{1.0f, 1.0f, 0.0f},
		{1.0f, 1.0f, 1.0f}
	};

	UV2 uvs2[4]
	{
		{0.0f, 0.0f},
		{1.0f, 0.0f},
		{1.0f, 1.0f},
		{0.0f, 1.0f}
	};

	Vertex vertices2[4] = {
		{positions2[0], colors2[0], uvs2[0]},
		{positions2[1], colors2[1], uvs2[1]},
		{positions2[2], colors2[2], uvs2[2]},
		{positions2[3], colors2[3], uvs2[3]}
	};

	unsigned int VBO;
	glGenBuffers(1, &VBO);

	unsigned int VAO;
	glGenVertexArrays(1, &VAO);

	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	// position attribute
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
	glEnableVertexAttribArray(0);
	// color attribute
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));
	glEnableVertexAttribArray(1);
	// UV coordinates
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, uvCoord));
	glEnableVertexAttribArray(2);

	GLuint EBO; // Element buffer
	glGenBuffers(1, &EBO);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);


	Shader sShader(VERTEX_FILE_PATH, FRAGMENT_FILE_PATH);
	sShader.use();

	HRESULT hr;
	hr = audioTest.initializeData();
	cout << std::hex << hr << endl;

	float bassGain = 1.15f;
	float midGain = 2.25f;
	float hMidGain = 10.76f;
	float trebGain = 37.0f;

	string freqs[4] = { "bassTest", "midTest", "hMidTest", "trebTest" };
	float gains[4] = { bassGain, midGain, hMidGain, trebGain };
	float outmag;
	int i;
	

	//Render loop
	while (!glfwWindowShouldClose(window)) {
		glfwPollEvents();
		//Clear framebuffer
		glClearColor(0.3f, 0.4f, 0.9f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);
		const float time = (float)glfwGetTime();
		//Drawing happens here!
		glPointSize(8);

		audioTest.recordAudio();
		audioTest.freqAnalysis();
		
		for (i = 1; i <= 4; i++)
		{
			outmag = audioTest.normalizeFrequency((cAudio::Frequency)i, gains[i-1]);

			cout << freqs[i - 1] << ":" << outmag << endl;

			sShader.setFloat(freqs[i-1], outmag);
		}
		sShader.setFloat("random", randomValue);
		sShader.setVec3("mainColor", galaxyColor);
		sShader.setVec2("RESOLUTION", resArr);
		sShader.setFloat("_Time", time);

		glBindVertexArray(VAO);
		//glDrawArrays(GL_TRIANGLES, 0, 3);
		// Wireframe Mode v v v
		//glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, NULL);
		glfwSwapBuffers(window);

		if (hr != S_OK)
		{
			cout << std::hex << hr << endl;
			break;
		}
	}
	printf("Shutting down...");
}