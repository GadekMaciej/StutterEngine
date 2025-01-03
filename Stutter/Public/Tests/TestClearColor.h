#pragma once
#include "Tests/StutterTest.h"

namespace StutterTest
{
	class TestClearColor : public Test
	{
	public:
		TestClearColor();
		~TestClearColor() override;

		void OnUpdate(float InDeltaTime, GLFWwindow* InWindow) override;
		void OnRender() override;
		void OnImGuiRender() override;

	private:
		float m_ClearColor[4];
	};
}