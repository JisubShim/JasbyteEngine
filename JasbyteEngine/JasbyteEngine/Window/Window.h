#pragma once
#include <Windows.h>
#include <string>

namespace Jasbyte
{
	// Win32 창의 생성과 파괴, 메시지 처리를 담당한다.
	class Window
	{
	public:
		// width, height는 테두리를 제외한 클라이언트 영역의 크기이다.
		Window(const std::wstring& title, int width, int height);
		~Window();

		// 창 핸들을 소유하므로 복사하지 않는다.
		Window(const Window&) = delete;
		Window& operator=(const Window&) = delete;

		// 쌓인 메시지를 모두 처리한다. 종료 메시지를 받으면 false를 반환한다.
		bool ProcessMessages();

		HWND GetHandle() const { return m_hwnd; }
		int GetWidth() const { return m_width; }
		int GetHeight() const { return m_height; }

		// 사용자가 현재 이 창을 사용 중인지 여부를 반환한다.
		bool HasFocus() const { return GetForegroundWindow() == m_hwnd; }

	private:
		// 창에 온 메시지를 처리한다. Windows가 호출하는 콜백 함수이다.
		static LRESULT CALLBACK WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);

	private:
		// 윈도우 클래스 이름
		static constexpr const wchar_t* kClassName = L"Jasbyte Window";

		// 실행 파일의 인스턴스 핸들
		HINSTANCE m_instance = nullptr;

		// 창 핸들
		HWND m_hwnd = nullptr;

		// 클라이언트 영역 크기
		int m_width = 0;
		int m_height = 0;
	};
}