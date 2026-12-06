#pragma once

#include "Includes.h"

namespace Common
{
	class Window
	{
	public:
		Window(HINSTANCE instance, int cmdShow, const RECT& initialPlacement, WNDPROC windowProc);
		~Window() = default;

		HWND GetHandler() const;

		static constexpr DWORD WINDOW_STYLES = WS_OVERLAPPEDWINDOW;

	private:
		Window(const Window&) = delete;
		Window(Window&&) = delete;
		Window& operator=(const Window&) = delete;
		Window& operator=(Window&&) = delete;

		HWND windowHandler;
	};
}
