#include "GameManager.h"
#include "Thistle2D/Application.h"

int main(void)
{
	th::AppSettings settings;
	tg::GameManager gameManager;
	settings.m_GameInterface = &gameManager;

	th::Application::Instance().Run(settings);
	return 0;
}
