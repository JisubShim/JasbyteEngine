#include "TestActor.h"
#include "Input/Input.h"
#include "Engine/Engine.h"
#include <iostream>
#include <windows.h>

namespace Jasbyte
{
	void TestActor::Tick(float deltaTime)
	{
		Actor::Tick(deltaTime);

		if (Input::Instance().GetKeyDown(VK_ESCAPE))
		{
			Engine::Instance().Quit();
		}

		if (Input::Instance().GetKeyDown('A'))
		{
			std::cout << "A GetKeyDown\n";
		}

		if (Input::Instance().GetKey('A'))
		{
			std::cout << "A GetKey\n";
		}

		if (Input::Instance().GetKeyUp('A'))
		{
			std::cout << "A GetKeyUp\n";
		}
	}
}