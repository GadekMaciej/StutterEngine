#pragma once

struct GLFWwindow;
namespace StutterTest
{
	class Test
	{
	public:
		Test() {}
		virtual ~Test() {}

		virtual void OnUpdate(float InDeltaTime, GLFWwindow* Window) {}
		virtual void OnRender() {}
		virtual void OnImGuiRender() {}
	};
}


