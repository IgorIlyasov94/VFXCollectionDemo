#include "ProcessHandler.h"

Common::ProcessHandler::ProcessHandler()
{

}

Common::ProcessHandler::~ProcessHandler()
{

}

int Common::ProcessHandler::Run(Logic::MainLogic* mainLogic, HWND windowHandler)
{
	MSG message{};

	for (;;)
	{
		if (!mainLogic->NeedBackgroundUpdate())
			WaitMessage();

		while (PeekMessage(&message, nullptr, 0, 0, PM_REMOVE))
		{
			if (message.message == WM_QUIT)
				return static_cast<int>(message.wParam);

			TranslateMessage(&message);
			DispatchMessage(&message);
		}

		if (IsIconic(windowHandler))
		{
			WaitMessage();
			continue;
		}

		mainLogic->Update();
		mainLogic->Render();
	}
}
