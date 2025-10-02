//Include the standard C++ headers  

#include <stdio.h>

#include "Application.h"

int main(void)
{
	Application* app = new Application();
	if(!app->Initialize())
		exit(EXIT_FAILURE);

	app->CreateShaders();
	app->CreateModels();
	app->Run();

	exit(EXIT_SUCCESS);
}