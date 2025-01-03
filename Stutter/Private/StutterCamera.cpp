#include "StutterCamera.h"


#include "StutterShader.h"
#include <GLFW/glfw3.h>

#include "glm/glm.hpp"
#include<glm/gtc/type_ptr.hpp>
#include "glm/ext/matrix_transform.hpp"
#define GLM_ENABLE_EXPERIMENTAL
#include "glm/gtx/vector_angle.hpp"
#include <glm/gtx/rotate_vector.hpp>



StutterCamera::StutterCamera()
	: Width(0), Height(0), Speed(0.1f), Sensitivity(100.f)
{
}

StutterCamera::StutterCamera(int32_t InWidth, int32_t InHeight, glm::vec3 InPosition)
	: Position(InPosition), Width(InWidth), Height(InHeight), Speed(0.1f), Sensitivity(100.f)
{
}

void StutterCamera::Matrix(float InFOVDegreeRange, float InNearPlane, float InFarPlane, StutterShader& InShader,
	const std::string& InUniform)
{
	glm::mat4 View = glm::mat4(1.f);
	glm::mat4 Projection = glm::mat4(1.f);

	View = glm::lookAt(Position, Position + Orientation, UpDirection);
	Projection = glm::perspective(glm::radians(45.f), 800.f / 600.f, 0.1f, 100.f);

	InShader.SetUniformMat4(InUniform, Projection * View);
}

void StutterCamera::ProcessInput(GLFWwindow* InWindow)
{
	// Movement and strafe
	if (glfwGetKey(InWindow, GLFW_KEY_W) == GLFW_PRESS)
	{
		Position += Speed * Orientation;
	}
	if (glfwGetKey(InWindow, GLFW_KEY_A) == GLFW_PRESS)
	{
		Position += Speed * -glm::normalize(glm::cross(Orientation, UpDirection));
	}
	if (glfwGetKey(InWindow, GLFW_KEY_S) == GLFW_PRESS)
	{
		Position += Speed * -Orientation;
	}
	if (glfwGetKey(InWindow, GLFW_KEY_D) == GLFW_PRESS)
	{
		Position += Speed * glm::normalize(glm::cross(Orientation, UpDirection));
	}
	if (glfwGetKey(InWindow, GLFW_KEY_SPACE) == GLFW_PRESS)
	{
		Position += Speed * UpDirection;
	}
	if (glfwGetKey(InWindow, GLFW_KEY_Q) == GLFW_PRESS)
	{
		Position += Speed * -UpDirection;
	}

	if (glfwGetKey(InWindow, GLFW_KEY_E) == GLFW_PRESS)
	{
		glfwSetInputMode(InWindow, GLFW_CURSOR, GLFW_CURSOR_HIDDEN);
		double MouseX;
		double MouseY;
		glfwGetCursorPos(InWindow, &MouseX, &MouseY);

		float RotX = Sensitivity * static_cast<float>(MouseY - (Height / 2)) / Height;
		float RotY = Sensitivity * static_cast<float>(MouseX - (Width / 2)) / Width;


		glm::vec3 newOrientation = glm::rotate(Orientation, glm::radians(-RotX), glm::normalize(glm::cross(Orientation, UpDirection)));

		// Calculates upcoming vertical change in the Orientation
		// Decides whether or not the next vertical Orientation is legal or not
		if (abs(glm::angle(newOrientation, UpDirection) - glm::radians(90.0f)) <= glm::radians(85.0f))
		{
			Orientation = newOrientation;
		}
		
		// Rotates the Orientation left and right
		Orientation = glm::rotate(Orientation, glm::radians(-RotY), UpDirection);

		// Sets mouse cursor to the middle of the screen so that it doesn't end up roaming around
		glfwSetCursorPos(InWindow, (Width / 2), (Height / 2));

	}
	if (glfwGetKey(InWindow, GLFW_MOUSE_BUTTON_LEFT) == GLFW_RELEASE)
	{
		glfwSetInputMode(InWindow, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
	}

}
