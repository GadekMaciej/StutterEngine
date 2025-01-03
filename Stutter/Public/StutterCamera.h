#pragma once

#include <string>

#include "glm/vec3.hpp"

class StutterShader;
struct GLFWwindow;

class StutterCamera
{
public:
	StutterCamera();
	StutterCamera(int32_t InWidth, int32_t InHeight, glm::vec3 InPosition);
	void Matrix(float InFOVDegreeRange, float InNearPlane, float InFarPlane, StutterShader& InShader, const std::string& InUniform);
	void ProcessInput(GLFWwindow* InWindow);
private:
	glm::vec3 Position;
	glm::vec3 Orientation = glm::vec3(0.f, 0.f, -1.f);
	glm::vec3 UpDirection = glm::vec3(0.f, 1.f, 0.f);

	int32_t Width = 0;
	int32_t Height = 0;

	float Speed = 0.1f;
	float Sensitivity = 100.f;

};

