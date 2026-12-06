#include "Window.h"

namespace
{
	constexpr auto WINDOW_CLASS_NAME = L"VFX Collection Demo";
	constexpr auto WINDOW_TITLE_NAME = L"VFX Collection Demo";
	constexpr DWORD WINDOW_EX_STYLES = WS_EX_APPWINDOW | WS_EX_NOREDIRECTIONBITMAP;

	void RegisterWindowClass(HINSTANCE instance, WNDPROC windowProc)
	{
		WNDCLASSEX windowClass{};
		windowClass.cbSize = sizeof(WNDCLASSEX);
		windowClass.style = CS_HREDRAW | CS_VREDRAW;
		windowClass.lpfnWndProc = windowProc;
		windowClass.hInstance = instance;
		windowClass.hIcon = LoadIcon(instance, IDI_APPLICATION);
		windowClass.hCursor = LoadCursor(nullptr, IDC_ARROW);
		windowClass.lpszClassName = WINDOW_CLASS_NAME;
		windowClass.hIconSm = LoadIcon(instance, IDI_APPLICATION);
		windowClass.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

		RegisterClassEx(&windowClass);
	}

	HWND CreateMainWindow(HINSTANCE instance, const RECT& clientPlacement)
	{
		RECT windowPlacement = clientPlacement;
		AdjustWindowRectEx(&windowPlacement, Common::Window::WINDOW_STYLES, false, WINDOW_EX_STYLES);

		auto width = windowPlacement.right - windowPlacement.left;
		auto height = windowPlacement.bottom - windowPlacement.top;

		return CreateWindowEx(WINDOW_EX_STYLES, WINDOW_CLASS_NAME, WINDOW_TITLE_NAME,
			Common::Window::WINDOW_STYLES, windowPlacement.left, windowPlacement.top, width, height,
			nullptr, nullptr, instance, nullptr);
	}

	void ShowMainWindow(HWND windowHandler, int cmdShow)
	{
		ShowWindow(windowHandler, cmdShow);
		UpdateWindow(windowHandler);

		SetForegroundWindow(windowHandler);
		SetFocus(windowHandler);

		ShowCursor(true);
	}
}

Common::Window::Window(HINSTANCE instance, int cmdShow, const RECT& initialPlacement, WNDPROC windowProc)
	: windowHandler{}
{
	RegisterWindowClass(instance, windowProc);

	windowHandler = CreateMainWindow(instance, initialPlacement);

	ShowMainWindow(windowHandler, cmdShow);
}

HWND Common::Window::GetHandler() const
{
	return windowHandler;
}
