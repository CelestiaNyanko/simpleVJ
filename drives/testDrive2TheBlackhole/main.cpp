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
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
using namespace cShade;
using namespace cVertex;
using namespace std;

const int SCREEN_WIDTH[2] = { 1280, 1920 };
const int SCREEN_HEIGHT[2] = { 720, 1080 };

const char* VERTEX_FILE_PATH = "assets/VertexShader.vert";
const char* FRAGMENT_FILE_PATH = "assets/BlackholeShader.frag";


int main() {
	// uniform values
	cAudio::AudioAccumulator audioTest;

	float randomValue = rand();
	float resArr[2] = { SCREEN_WIDTH[0], SCREEN_HEIGHT[0]};
	float galaxyColor[3] = { 0.1f, 0.4f, 0.45f};
	printf("Initializing...");
	if (!glfwInit()) {
		printf("GLFW failed to init!");
		return 1;	
	}
	GLFWwindow* window = glfwCreateWindow(SCREEN_WIDTH[1], SCREEN_HEIGHT[1], "Simple VJ", NULL, NULL);
	if (window == NULL) {
		printf("GLFW failed to create window");
		return 1;
	}
	glfwMakeContextCurrent(window);
	if (!gladLoadGL(glfwGetProcAddress)) {
		printf("GLAD Failed to load GL headers");
		return 1;
	}
	
	const GLubyte* s = glGetString(GL_RENDERER);
	printf("Renderer: %s\n", (const char*)s);
	//Initialization goes here!

	// imGUI

	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGui_ImplGlfw_InitForOpenGL(window, true);
	ImGui_ImplOpenGL3_Init();
	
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

	// manages memory buffers holding frames and sends them to be displayed
	unsigned int FBO;
	glGenFramebuffers(1, &FBO);

	glBindFramebuffer(GL_FRAMEBUFFER, FBO);

	unsigned int texturefbo;
	glGenTextures(1, &texturefbo);
	glBindTexture(GL_TEXTURE_2D, texturefbo);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, SCREEN_WIDTH[1], SCREEN_HEIGHT[1], 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texturefbo, 0);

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

	GLuint skyboxCube;
	GLuint noiseTex;
	GLuint audioVisual;
	skyboxCube = sShader.loadCubeMap("assets/px.png", "assets/nx.png", "assets/py.png", "assets/ny.png", "assets/pz.png", "assets/nz.png", GL_LINEAR_MIPMAP_NEAREST, GL_LINEAR);
	noiseTex = sShader.load2DTexture("assets/contrastNoise.png", GL_NEAREST_MIPMAP_NEAREST, GL_LINEAR, GL_REPEAT);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_CUBE_MAP, skyboxCube);
	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, noiseTex);


	HRESULT hr;
	hr = audioTest.initializeData();
	cout << std::hex << hr << endl;

	float kickGain = 0.07f;
	float bassGain = 0.35f;
	float midGain = 4.0f;
	float hMidGain = 15.76f;
	float trebGain = 45.0f;
	float deltaKick1 = 0, deltaKick2 = 0, deltaKick3 = 0, deltaKick4 = 0;
	float timeSinceKick1, timeSinceKick2, timeSinceKick3, timeSinceKick4;

	string freqs[4] = { "bass", "mid", "hMid", "treb" };
	float gains[4] = { bassGain, midGain, hMidGain, trebGain };

	string deltas[4] = { "delta1", "delta2", "delta3", "delta4" };
	float kicks[4] = { deltaKick1, deltaKick2, deltaKick3, deltaKick4 };
	float timeSince[4] = { timeSinceKick1 = 0, timeSinceKick2 = 0, timeSinceKick3 = 0, timeSinceKick4 = 0 };
	int hitLastFrame = 0;

	float outmag = 0;
	float kickmag = 0;
	int i,j = 0;

	int audioN = audioTest.getN();
	int channels = audioTest.getChannels();
	float* audioPoints = new float[audioN];
	
	glGenTextures(1, &audioVisual);
	glBindTexture(GL_TEXTURE_1D, audioVisual);
	glTexParameteri(GL_TEXTURE_1D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_1D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_1D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexImage1D(GL_TEXTURE_1D, 0, GL_R32F, audioN, 0, GL_RED, GL_FLOAT, NULL);

	glActiveTexture(GL_TEXTURE2);
	glBindTexture(GL_TEXTURE_1D, audioVisual);

	// uniforms

	float ifBh = 1.1;
	float ifMask = 1.1;
	float ifMultMask = 0.0;
	float ifSky = 1.1;
	
	bool bIfBh = 1.1;
	bool bIfMask = 1.1;
	bool bIfMultMask = 0.0;
	bool bIfSky = 1.1;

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

		// the audio floats update the image's red channel and I can read from it later
		if (audioTest.sampleAmmount() / channels >= audioN)
		{
			audioPoints = audioTest.getSample();
			
			glActiveTexture(GL_TEXTURE2);
			glBindTexture(GL_TEXTURE_1D, audioVisual);

			glTexSubImage1D(GL_TEXTURE_1D, 0, 0, audioN, GL_RED, GL_FLOAT, audioPoints); //updates the image data without re-allocating space every frame
			cout << endl;
			cout << glGetError();
		}
		
		audioTest.freqAnalysis();
		// im out here building a texture from floating point data lets go
		kickmag = audioTest.normalizeFrequency(cAudio::KICK, kickGain);
		//cout << "KICKMAG: " << audioTest.getMagnitude(cAudio::KICK) << endl;
		//cout << "kick:" << kickmag << endl;
		
		for (i = 1; i <= 4; i++)
		{
			outmag = audioTest.normalizeFrequency((cAudio::Frequency)i, gains[i-1]);

			//cout << freqs[i - 1] << ":" << outmag << endl;

			sShader.setFloat(freqs[i-1], outmag);
			cout << audioPoints[i] << endl;

			if (i == 1 && kickmag / 0.98f >= 1.0f && kicks[i-1] >= 0.1666666667)
			{
				timeSince[j % 4] = time;
				j++;
			}

			kicks[i-1] = time - timeSince[i - 1];

			sShader.setFloat(deltas[i - 1], kicks[i-1]);
		}
		sShader.setInt("_sky", 0);
		sShader.setInt("_fluidNoise", 1);
		sShader.setInt("_audioPoints", 2);

		// set scene
		sShader.setFloat("_ifBh", ifBh);
		sShader.setFloat("_ifSky", ifSky);
		sShader.setFloat("_ifMask", ifMask);
		sShader.setFloat("_ifMultMask", ifMultMask);

		sShader.setFloat("random", randomValue);
		sShader.setVec3("mainColor", galaxyColor);
		sShader.setVec2("RESOLUTION", resArr);
		sShader.setFloat("_Time", time);

		glBindVertexArray(VAO);
		//glDrawArrays(GL_TRIANGLES, 0, 3);
		// Wireframe Mode v v v
		//glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

		//draw the scene at a lower resolution because my laptop hates me!!
		// (I'm just an unoptimized programmer)
		glBindFramebuffer(GL_DRAW_FRAMEBUFFER, FBO);
		glViewport(0, 0, SCREEN_WIDTH[0], SCREEN_HEIGHT[0]);
	
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, NULL);
		glViewport(0, 0, SCREEN_WIDTH[1], SCREEN_HEIGHT[1]);
		glBindFramebuffer(GL_READ_FRAMEBUFFER, FBO);
		glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
		glBlitFramebuffer(							 // copy from one buffer to the screen buffer so I can upscale and my PC doesnt explode (laptops amiright)
			0, 0, SCREEN_WIDTH[0], SCREEN_HEIGHT[0],
			0, 0, SCREEN_WIDTH[1], SCREEN_HEIGHT[1],
			GL_COLOR_BUFFER_BIT, GL_LINEAR
		);

		// Draw ImGui
		ImGui_ImplGlfw_NewFrame();
		ImGui_ImplOpenGL3_NewFrame();
		ImGui::NewFrame();

		// Settings window
		ImGui::Begin("FPS");
		float fps = ImGui::GetIO().Framerate;
		ImGui::Text("FPS: %.1f", fps);
		// set scene
		if (ImGui::Checkbox("BH Scene", &bIfBh))
		{
			if (bIfBh)
			{
				ifBh = 1.1f;
			}
			else
			{
				ifBh = 0.0f;
			}
		}

		if (ImGui::Checkbox("Skybox Scene", &bIfSky))
		{
			if (bIfSky && bIfBh)
			{
				ifSky = 1.1f;
			}
			else
			{
				ifSky = 0.0f;
			}
		}

		if (ImGui::Checkbox("Mask Scene", &bIfMask))
		{
			if (bIfMask)
			{
				ifMask = 1.1f;
			}
			else
			{
				ifMask = 0.0f;
			}
		}

		if (ImGui::Checkbox("Mask + Scene", &bIfMultMask))
		{
			if (bIfMultMask && ifMask)
			{
				ifMultMask = 1.1f;
			}
			else
			{
				ifMultMask = 0.0f;
			}
		}

		ImGui::End();

		// Render gui
		ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

		glfwSwapBuffers(window);

		if (hr != S_OK)
		{
			cout << std::hex << hr << endl;
			break;
		}
	}

	glDeleteFramebuffers(1, &FBO);
	printf("Shutting down...");
}