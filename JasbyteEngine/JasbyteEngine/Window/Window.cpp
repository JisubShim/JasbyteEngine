#include "Window.h"
#include <assert.h>
namespace Jasbyte
{
	Window::Window(const std::wstring& title, int width, int height)
		: m_instance(GetModuleHandleW(nullptr)), m_width(width), m_height(height)
	{
		// 윈도우 클래스 등록
		WNDCLASSEXW windowClass = {};
		windowClass.cbSize = sizeof(windowClass);
		windowClass.style = CS_HREDRAW | CS_VREDRAW;
		windowClass.lpfnWndProc = WndProc;
		windowClass.hInstance = m_instance;
		windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
		windowClass.lpszClassName = kClassName;
		RegisterClassExW(&windowClass);

		// 클라이언트 영역이 width x height가 되도록 테두리를 포함한 창 크기 계산
		const DWORD style = WS_OVERLAPPEDWINDOW;
		RECT rect = { 0, 0, width, height };
		AdjustWindowRect(&rect, style, FALSE);

		// 창 생성
		m_hwnd = CreateWindowExW(0, kClassName, title.c_str(), style,
			CW_USEDEFAULT, CW_USEDEFAULT, rect.right - rect.left, rect.bottom - rect.top,
			nullptr, nullptr, m_instance, nullptr);
		assert(m_hwnd != nullptr);

		ShowWindow(m_hwnd, SW_SHOW);
	}

	Window::~Window()
	{
		// 닫기 버튼으로 종료했다면 창이 이미 파괴된 상태
		if (IsWindow(m_hwnd))
		{
			DestroyWindow(m_hwnd);
		}
		UnregisterClassW(kClassName, m_instance);
	}

	bool Window::ProcessMessages()
	{
		MSG message = {};
		while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE))
		{
			if (message.message == WM_QUIT)
			{
				return false;
			}
			TranslateMessage(&message);
			DispatchMessageW(&message); // WndProc 호출
		}
		return true;
	}

	LRESULT Window::WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
	{
		switch (message)
		{
		case WM_DESTROY:
			// 메시지 큐에 WM_QUIT을 넣어 게임 루프 종료
			PostQuitMessage(0);
			return 0;
		}

		// 직접 처리하지 않는 메시지는 Windows 기본 동작에 맡김
		return DefWindowProcW(hwnd, message, wParam, lParam);
	}
}
