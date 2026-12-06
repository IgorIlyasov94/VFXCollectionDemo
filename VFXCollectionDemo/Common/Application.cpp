#include "Application.h"
#include "ProcessHandler.h"

Common::Application::Application(HINSTANCE instance, int cmdShow)
{
	RECT initialPlacement{ 20, 50, 1024, 768 };

	window = new Window(instance, cmdShow, initialPlacement, &WindowProcedure);

	RECT clientPlacement{};
	GetClientRect(window->GetHandler(), &clientPlacement);

	mainLogic = new Logic::MainLogic(clientPlacement, window->GetHandler(), false);

	SetWindowLongPtr(window->GetHandler(), GWLP_USERDATA, reinterpret_cast<LONG_PTR>(mainLogic));
}

Common::Application::~Application()
{
	SetWindowLongPtr(window->GetHandler(), GWLP_USERDATA, 0);

	delete mainLogic;
	delete window;
}

int Common::Application::Run()
{
	ProcessHandler processHandler{};
	return processHandler.Run(mainLogic, window->GetHandler());
}
