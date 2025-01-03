#pragma once
#include "Tests/StutterTest.h"

namespace StutterTest
{
	class Test3DPyramid : public Test
	{
	public:
		Test3DPyramid();
		~Test3DPyramid() override;

		void OnUpdate(float InDeltaTime, GLFWwindow* InWindow) override;
		void OnRender() override;
		void OnImGuiRender() override;

	private:
		float m_ClearColor[4];
	};
}