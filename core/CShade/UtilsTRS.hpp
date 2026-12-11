#pragma once

#include <glm/glm.hpp>

namespace cUtils
{
	const float PI = 3.1415926535897932384626433832795028841971693993751058209749445923078164062862089986280348253421170679f;

	void cNormalize(glm::vec3 &v);

	void cNormalize2(glm::vec2& v);

	glm::mat4 cTranslate(glm::vec3 v);

	glm::mat4 cQuaternionRotation(float rads, glm::vec3 axis);

	glm::mat4 cScale(glm::vec3 v);

	glm::mat4 cTRS(glm::vec3 scaler, float radians, glm::vec3 axis, glm::vec3 translation);

}