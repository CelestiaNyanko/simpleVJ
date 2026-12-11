#pragma once

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include "Vertex.h"
#include "../externalLibs/glad.h"
#include "../externalLibs/stb_image.h"
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

using namespace std;

class Image
{
private:
	int width;
	int height;
	int channels;

	uint8_t* pixels;
public:
	Image(const std::string& filename) { pixels = stbi_load(filename.c_str(), &width, &height, &channels, 4); 
										if (pixels == nullptr) { printf(stbi_failure_reason()); } }

	~Image() { stbi_image_free(pixels); }

	int getWidth() const { return width; }
	int getHeight() const { return height; }

	int getChannels() const { return channels; }

	uint8_t* getPixels() const { return pixels; }
};

// Code is from this video tutorial(line below) on cube mapping this is the class i've reconstructed from the video to store images
// https://www.youtube.com/watch?v=Ytd9zdesF3E