#include "Tests/StutterTestMenu.h"

#include "imgui.h"

namespace StutterTest
{
	StutterTestMenu::StutterTestMenu(Test*& InCurrentTestPtr)
		: m_CurrentTest(InCurrentTestPtr)
	{
	}

	void StutterTestMenu::OnImGuiRender()
	{
		Test::OnImGuiRender();

		for (auto [TestName, TestCreationFunction] : m_Tests)
		{
			if (ImGui::Button(TestName.c_str()))
			{
				m_CurrentTest = TestCreationFunction();
			}
		}
	}
}

