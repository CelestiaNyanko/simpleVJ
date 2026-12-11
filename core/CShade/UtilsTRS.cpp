#include "UtilsTRS.hpp"

void cUtils::cNormalize(glm::vec3 &v) // normalize function which works by dividing the vector by its given magnitude to give 
{									 // length of one
	if (v == glm::vec3(0))
		return;
	float magnitude = sqrt(pow(v.x, 2) + pow(v.y, 2) + pow(v.z, 2));
	v = v / magnitude;
}	

void cUtils::cNormalize2(glm::vec2& v)
{
	if (v == glm::vec2(0))
		return;
	float magnitude = sqrt(pow(v.x, 2) + pow(v.y, 2));
	v = v / magnitude;
}

glm::mat4 cUtils::cTranslate(glm::vec3 v) // translate a given vector by adding to its components a certain ammount
{
	glm::mat4 m(1.0f, 0.0f, 0.0f, 0.0f,
				0.0f, 1.0f, 0.0f, 0.0f,
				0.0f, 0.0f, 1.0f, 0.0f,
				v.x, v.y, v.z, 1.0f);
	return m;
}

// create a rotation matrix out of quaternion math, rotates counter clockwise
glm::mat4 cUtils::cQuaternionRotation(float rads, glm::vec3 axis) // rads goes on to represent w the scalar part of the quaternion
{
	// check if the axis does not exist first before normalizing it (technically also done in cNormalize but that exists for other cases
	if (axis == glm::vec3(0.0f))
		return glm::mat4(1.0f);

	cNormalize(axis); // normalize the axis of rotation to a unit vector that will be multiplited by the sin of the input angle in radians
	float w = cos(rads / 2.0f); //angle divided in 2 because vector is multiplied from both sides
	axis *= sin(rads / 2.0f);
	// squares that will be used multiple times
	float xs = axis.x * axis.x;
	float ys = axis.y * axis.y;
	float zs = axis.z * axis.z;

	// quaternion rotation matrix that works from the rotation of p multiplied by quaternion q from both sides r(p) = q*p*q^-
	glm::mat4 m(1 - 2 * (ys + zs), 2 * ((axis.x * axis.y) + (w * axis.z)), 2 * ((axis.x * axis.z) - (w * axis.y)), 0.0,
				2 * ((axis.x * axis.y) - (w * axis.z)), 1 - 2 * (xs + zs), 2 * ((axis.y * axis.z) + (w * axis.x)), 0.0,
				2 * ((axis.x * axis.z) + (w * axis.y)), 2 * ((axis.y * axis.z) - (w * axis.x)), 1 - 2 * (xs + ys), 0.0,
										0.0,					0.0,								0.0,	   	   1.0);
				// matrix gotten from here: https://www.johndcook.com/blog/2025/05/07/quaternions-and-rotation-matrices/
	return m;
}

glm::mat4 cUtils::cScale(glm::vec3 v) // scale matrix (multiply vector by scalar)
{
	glm::mat4 m(v.x, 0.0f, 0.0f, 0.0f,
				0.0f, v.y, 0.0f, 0.0f,
				0.0f, 0.0f, v.z, 0.0f,
				0.0f, 0.0f, 0.0f, 1.0f);
	return m;
}

glm::mat4 cUtils::cTRS(glm::vec3 scaler, float radians, glm::vec3 axis, glm::vec3 translation) // multiply matrices in TRS order
{
	glm::mat4 TRS = cTranslate(translation) * (cQuaternionRotation(radians, axis) * cScale(scaler));
	return TRS;
}

// matrix math gotten here: https://www.johndcook.com/blog/2025/05/07/quaternions-and-rotation-matrices/ substitute q0-3 with qw-z