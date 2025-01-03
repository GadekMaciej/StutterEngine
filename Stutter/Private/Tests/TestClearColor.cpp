#include "Tests/TestClearColor.h"

#include "imgui.h"
#include "StutterMacros.h"

namespace StutterTest
{
	TestClearColor::TestClearColor()
		: m_ClearColor{0.2f, 0.3f, 0.8f, 1.f}
	{
	}

	TestClearColor::~TestClearColor()
	{
	}

	void TestClearColor::OnUpdate(float InDeltaTime, GLFWwindow* InWindow)
	{
		Test::OnUpdate(InDeltaTime, InWindow);
	}

	void TestClearColor::OnRender()
	{
		Test::OnRender();

		STUTTER_GL_CALL(glClearColor(m_ClearColor[0], m_ClearColor[1], m_ClearColor[2], m_ClearColor[3]))
		STUTTER_GL_CALL(glClear(GL_COLOR_BUFFER_BIT))
	}

	void TestClearColor::OnImGuiRender()
	{
		Test::OnImGuiRender();

		ImGui::ColorEdit4("Clear Color", m_ClearColor);
	}
}

