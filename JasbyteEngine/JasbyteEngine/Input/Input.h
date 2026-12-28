#pragma once

#include "Core/Core.h"

namespace Jasbyte
{
	// 입력 관련 기능
	class JASBYTE_API Input
	{
		friend class Engine;

		// 키 입력 상태
		struct KeyState
		{
			// 현재 프레임에 키가 눌렸는지
			bool m_isKeyDown = false;

			// 이전 프레임에 키가 눌렸는지
			bool m_wasKeyDown = false;
		};

	public:
		Input();
		~Input();

		// <이전 프레임에 키가 안눌림 && 현재 프레임에 키가 눌림> 일때 호출한다.
		bool GetKeyDown(int keyCode) const;

		// <이전 프레임에 키가 눌림 && 현재 프레임에 키가 안눌림> 일때 호출한다.
		bool GetKeyUp(int keyCode) const;

		// 현재 프레임에 키가 눌리면 호출한다.
		bool GetKey(int keyCode) const;

		// Input 싱글톤 객체를 반환한다.
		static Input& Instance();

	private:
		// 현재 프레임에 키 입력이 눌렸는지 여부를 확인한다.
		void ProcessInput(bool hasFocus);

		// 현재 프레임의 입력 상태를 이전 프레임 상태로 저장한다.
		void SavePreviousInput();

	private:
		// 키 개수
		const int m_keyCount = 256;

		// 키 입력 상태 관리 배열
		KeyState m_keyInputStates[256] = { };

		// 입력 싱글톤 객체
		static Input* s_instance;
	};
}