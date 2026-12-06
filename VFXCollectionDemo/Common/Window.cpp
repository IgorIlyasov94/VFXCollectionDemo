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
		return CreateWindowEx(WINDOW_EX_STYLES, WINDOW_CLASS_NAME, WINDOW_TITLE_NAME,
			Common::Window::WINDOW_STYLES, clientPlacement.left, clientPlacement.top, 0, 0,
			nullptr, nullptr, instance, nullptr);
	}

	void PlaceMainWindow(HWND windowHandler, const RECT& clientPlacement)
	{
		auto dpi = static_cast<int>(GetDpiForWindow(windowHandler));

		RECT windowPlacement
		{
			MulDiv(clientPlacement.left, dpi, USER_DEFAULT_SCREEN_DPI),
			MulDiv(clientPlacement.top, dpi, USER_DEFAULT_SCREEN_DPI),
			MulDiv(clientPlacement.right, dpi, USER_DEFAULT_SCREEN_DPI),
			MulDiv(clientPlacement.bottom, dpi, USER_DEFAULT_SCREEN_DPI)
		};

		AdjustWindowRectExForDpi(&windowPlacement, Common::Window::WINDOW_STYLES, false, WINDOW_EX_STYLES, dpi);

		SetWindowPos(windowHandler, nullptr, windowPlacement.left, windowPlacement.top,
			windowPlacement.right - windowPlacement.left, windowPlacement.bottom - windowPlacement.top,
			SWP_NOZORDER | SWP_NOACTIVATE);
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

	PlaceMainWindow(windowHandler, initialPlacement);

	ShowMainWindow(windowHandler, cmdShow);
}

Common::Window::~Window()
{
	DestroyWindow(windowHandler);
}

HWND Common::Window::GetHandler() const
{
	return windowHandler;
}
