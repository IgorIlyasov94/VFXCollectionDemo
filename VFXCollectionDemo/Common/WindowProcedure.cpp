#include "WindowProcedure.h"
#include "Window.h"

namespace
{
	using Common::Logic::MainLogic;

	constexpr LPARAM ALT_DOWN_FLAG = 1ll << 29;
	constexpr LPARAM KEY_REPEAT_FLAG = 1ll << 30;

	bool isSizing = false;
	uint32_t appliedWidth = 0u;
	uint32_t appliedHeight = 0u;
	uint32_t pendingWidth = 0u;
	uint32_t pendingHeight = 0u;
	RECT lastWindowRect{};

	void ApplySize(MainLogic* mainLogic, HWND windowHandler, uint32_t width, uint32_t height)
	{
		if (width == 0u || height == 0u || (width == appliedWidth && height == appliedHeight))
			return;

		if (mainLogic != nullptr)
			mainLogic->OnResize(width, height, windowHandler);

		appliedWidth = width;
		appliedHeight = height;
	}

	void EnterFullscreen(HWND windowHandler)
	{
		MONITORINFO monitorInfo{};
		monitorInfo.cbSize = sizeof(MONITORINFO);
		GetMonitorInfo(MonitorFromWindow(windowHandler, MONITOR_DEFAULTTONEAREST), &monitorInfo);

		const auto& monitorRect = monitorInfo.rcMonitor;

		GetWindowRect(windowHandler, &lastWindowRect);

		DWORD borderlessStyles = ~(WS_CAPTION | WS_MAXIMIZEBOX | WS_MINIMIZEBOX | WS_SYSMENU | WS_THICKFRAME);

		SetWindowLong(windowHandler, GWL_STYLE, Common::Window::WINDOW_STYLES & borderlessStyles);
		SetWindowPos(windowHandler, HWND_TOPMOST, monitorRect.left, monitorRect.top,
			monitorRect.right - monitorRect.left, monitorRect.bottom - monitorRect.top,
			SWP_FRAMECHANGED | SWP_NOACTIVATE);
		ShowWindow(windowHandler, SW_MAXIMIZE);
	}

	void ExitFullscreen(HWND windowHandler)
	{
		SetWindowLong(windowHandler, GWL_STYLE, Common::Window::WINDOW_STYLES);
		SetWindowPos(windowHandler, HWND_NOTOPMOST, lastWindowRect.left, lastWindowRect.top,
			lastWindowRect.right - lastWindowRect.left, lastWindowRect.bottom - lastWindowRect.top,
			SWP_FRAMECHANGED | SWP_NOACTIVATE);
		ShowWindow(windowHandler, SW_NORMAL);
	}

	bool OnSysKeyDown(MainLogic* mainLogic, HWND windowHandler, WPARAM wParam, LPARAM lParam)
	{
		auto isAltEnter = wParam == VK_RETURN && (lParam & ALT_DOWN_FLAG) != 0;

		if (!isAltEnter)
			return false;

		if (mainLogic == nullptr || (lParam & KEY_REPEAT_FLAG) != 0)
			return true;

		if (mainLogic->ToggleFullscreen())
			EnterFullscreen(windowHandler);
		else
			ExitFullscreen(windowHandler);

		return true;
	}

	void OnKeyDown(MainLogic* mainLogic, WPARAM wParam, LPARAM lParam)
	{
		if ((lParam & KEY_REPEAT_FLAG) != 0)
			return;

		if (wParam == VK_ESCAPE)
			PostQuitMessage(0);
		else if (wParam == VK_SPACE && mainLogic != nullptr)
			mainLogic->SwitchToNextScene();
	}

	void OnSize(MainLogic* mainLogic, HWND windowHandler, WPARAM wParam, LPARAM lParam)
	{
		if (wParam == SIZE_MINIMIZED)
			return;

		pendingWidth = LOWORD(lParam);
		pendingHeight = HIWORD(lParam);

		if (!isSizing)
			ApplySize(mainLogic, windowHandler, pendingWidth, pendingHeight);
	}

	void OnExitSizeMove(MainLogic* mainLogic, HWND windowHandler)
	{
		isSizing = false;

		ApplySize(mainLogic, windowHandler, pendingWidth, pendingHeight);
	}

	void UpdateAndRender(MainLogic* mainLogic)
	{
		if (mainLogic == nullptr)
			return;

		mainLogic->Update();
		mainLogic->Render();
	}
}

WNDPROC Common::WindowProcedure::Get()
{
	return &Procedure;
}

void Common::WindowProcedure::CreateMenuBar(HWND windowHandler)
{
	HMENU menuBar = CreateMenu();
	AppendMenuW(menuBar, MF_SEPARATOR, 0, nullptr);
	SetMenu(windowHandler, menuBar);
}

LRESULT Common::WindowProcedure::Procedure(HWND windowHandler, UINT message, WPARAM wParam, LPARAM lParam)
{
	auto mainLogic = reinterpret_cast<Logic::MainLogic*>(GetWindowLongPtr(windowHandler, GWLP_USERDATA));

	switch (message)
	{
		//case WM_CREATE:
		//{
		//	LPCREATESTRUCT createStruct = reinterpret_cast<LPCREATESTRUCT>(lParam);
		//	SetWindowLongPtr(windowHandler, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(createStruct->lpCreateParams));
		//
		//	CreateMenuBar(windowHandler);
		//
		//	return 0;
		//}
		case WM_SYSKEYDOWN:
			if (OnSysKeyDown(mainLogic, windowHandler, wParam, lParam))
				return 0;

			return DefWindowProc(windowHandler, message, wParam, lParam);

		case WM_SYSCOMMAND:
			if ((wParam & 0xfff0u) == SC_KEYMENU)
				return 0;

			return DefWindowProc(windowHandler, message, wParam, lParam);

		case WM_KEYDOWN:
			OnKeyDown(mainLogic, wParam, lParam);
			return 0;

		case WM_KEYUP:
			return 0;

		case WM_SIZE:
			OnSize(mainLogic, windowHandler, wParam, lParam);
			return 0;

		case WM_ENTERSIZEMOVE:
			isSizing = true;
			return 0;

		case WM_EXITSIZEMOVE:
			OnExitSizeMove(mainLogic, windowHandler);
			return 0;

		case WM_ERASEBKGND:
			UpdateAndRender(mainLogic);
			return 1;

		case WM_PAINT:
			UpdateAndRender(mainLogic);
			return 0;

		case WM_SETFOCUS:
			if (mainLogic != nullptr)
				mainLogic->OnSetFocus(windowHandler);

			return 0;

		case WM_KILLFOCUS:
			if (mainLogic != nullptr)
				mainLogic->OnLostFocus(windowHandler);

			return 0;

		case WM_CLOSE:
		case WM_DESTROY:
			PostQuitMessage(0);
			return 0;

		default:
			return DefWindowProc(windowHandler, message, wParam, lParam);
	}
}
