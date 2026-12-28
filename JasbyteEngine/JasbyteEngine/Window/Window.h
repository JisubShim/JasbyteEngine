#pragma once
#include <Windows.h>
#include <string>

namespace Jasbyte
{
	class Window
	{
	public:
		Window(const std::wstring& title, int width, int height);
		~Window();

		Window(const Window&) = delete;
		Window& operator=(const Window&) = delete;

		// 쌓인 메시지를 모두 처리한다. 창이 닫히면 false를 반환한다.
		bool ProcessMessages();

		HWND GetHandle() const { return m_hwnd; }
		int GetWidth() const { return m_width; }
		int GetHeight() const { return m_height; }

		bool HasFocus() const { return GetForegroundWindow() == m_hwnd; }

	private:
		static LRESULT CALLBACK WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);

	private:
		static constexpr const wchar_t* kClassName = L"Jasbyte Window";

		HINSTANCE m_instance = nullptr;
		HWND m_hwnd = nullptr;
		int m_width = 0;
		int m_height = 0;
	};
}