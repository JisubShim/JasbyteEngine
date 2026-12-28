#include <iostream>
#include <windows.h>
#include "Input.h"
#include <assert.h>

namespace Jasbyte
{
	Input* Input::s_instance = nullptr;

	Input::Input()
	{
		if (s_instance != nullptr)
		{
			std::cerr << "Input은 하나만 생성할 수 있습니다.\n";
			std::abort();
		}

		s_instance = this;
	}

	Input::~Input()
	{
		s_instance = nullptr;
	}

	bool Input::GetKeyDown(int keyCode) const
	{
		assert(keyCode >= 0 && keyCode < m_keyCount);
		return (m_keyInputStates[keyCode].m_isKeyDown) && (!m_keyInputStates[keyCode].m_wasKeyDown);
	}

	bool Input::GetKeyUp(int keyCode) const
	{
		assert(keyCode >= 0 && keyCode < m_keyCount);
		return (!m_keyInputStates[keyCode].m_isKeyDown) && (m_keyInputStates[keyCode].m_wasKeyDown);
	}

	bool Input::GetKey(int keyCode) const
	{
		assert(keyCode >= 0 && keyCode < m_keyCount);
		return m_keyInputStates[keyCode].m_isKeyDown;
	}

	void Input::ProcessInput(bool hasFocus)
	{
		for (int i = 0; i < m_keyCount; ++i)
		{
			m_keyInputStates[i].m_isKeyDown = hasFocus && (GetAsyncKeyState(i) & 0x8000) != 0;
		}
	}

	void Input::SavePreviousInput()
	{
		for (KeyState& state : m_keyInputStates)
		{
			state.m_wasKeyDown = state.m_isKeyDown;
		}
	}

	Input& Input::Instance()
	{
		assert(s_instance != nullptr);

		return *s_instance;
	}
}