#pragma once
#include <functional>
#include <string>
#include <vector>

#include "Tests/StutterTest.h"

namespace StutterTest
{
	class StutterTestMenu : public Test
	{
	public:
		StutterTestMenu(Test*& InCurrentTestPtr);
		~StutterTestMenu() {}
		void OnImGuiRender() override;

		// TODO: create a failsafe to only take T of class StutterTest::Test types
		template <typename T>
		void RegisterTest(const std::string& InTestName)
		{
			m_Tests.push_back(std::make_pair(InTestName, []() { return new T(); }));
		}

	private:
		Test*& m_CurrentTest;
		std::vector<std::pair<std::string, std::function<Test*()>>> m_Tests;
	};
}


