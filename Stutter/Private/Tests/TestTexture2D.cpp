#include "Tests/TestTexture2D.h"

#include "StutterElementBufferObject.h"
#include "StutterShader.h"
#include "StutterTexture.h"
#include "StutterVertexArrayObject.h"
#include "Indices/Indices.h"
#include "StutterCamera.h"

namespace StutterTest
{
	TestTexture2D::TestTexture2D()
		:	DefaultShaderProgram("Shaders/Shader.shader"),
			VBO(MiscIndices::VerticesPyramid, sizeof(MiscIndices::VerticesPyramid)),
			EBO(MiscIndices::IndicesPyramid, sizeof(MiscIndices::IndicesPyramid)),
			Texture("Resources/Textures/brick.png"),
			MainCamera(StutterConstants::Window::Width, StutterConstants::Window::Height, StutterConstants::Window::StartingCameraPosition)

	{
		/*StutterVertexArrayObject VAO1;*/
		VAO.Bind();

		//StutterVertexBufferObject VBO1(MiscIndices::VerticesPyramid, sizeof(MiscIndices::VerticesPyramid));
		//StutterElementBufferObject EBO1(MiscIndices::IndicesPyramid, sizeof(MiscIndices::IndicesPyramid));

		StutterVertexBufferLayout VertexBufferLayout;
		VertexBufferLayout.Push<float>(3);
		VertexBufferLayout.Push<float>(2);

		VAO.LinkVertexBufferObject(VBO, VertexBufferLayout);
		VAO.Unbind();
		VBO.Unbind();
		EBO.Unbind();

		Texture.Bind(0);
	}

	TestTexture2D::~TestTexture2D()
	{
	}

	void TestTexture2D::OnUpdate(float InDeltaTime, GLFWwindow* InWindow)
	{
		Test::OnUpdate(InDeltaTime, InWindow);

		MainCamera.ProcessInput(InWindow);
	}

	void TestTexture2D::OnRender()
	{
		Test::OnRender();

		// TODO: these 3 lines could be in ctor?
		DefaultShaderProgram.Activate();
		DefaultShaderProgram.SetUniform1I("U_Texture", 0);
		MainCamera.Matrix(45.f, 0.1f, 100.0f, DefaultShaderProgram, "CameraMatrix");

		Renderer.Draw(VAO, EBO, DefaultShaderProgram);
	}

	void TestTexture2D::OnImGuiRender()
	{
		Test::OnImGuiRender();
	}
}


