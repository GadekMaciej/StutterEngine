#pragma once
#include "StutterCamera.h"
#include "StutterElementBufferObject.h"
#include "StutterRenderer.h"
#include "StutterShader.h"
#include "StutterTest.h"
#include "StutterTexture.h"
#include "StutterVertexArrayObject.h"
#include "StutterConstants.h"

class StutterCamera;

namespace StutterTest
{
	class TestTexture2D : public Test
	{
	public:
		TestTexture2D();
		~TestTexture2D();
		void OnUpdate(float InDeltaTime, GLFWwindow* InWindow) override;
		void OnRender() override;
		void OnImGuiRender() override;


	private:
		StutterShader DefaultShaderProgram;
		StutterVertexArrayObject VAO;
		StutterVertexBufferObject VBO;
		StutterElementBufferObject EBO;
		StutterTexture Texture;

		// TODO: should this renderer instance really be here?
		StutterRenderer Renderer;

		// creating camera
		StutterCamera MainCamera;

	};
}


