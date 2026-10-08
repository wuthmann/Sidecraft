#include <raylib.h>
#include <iostream>
#include "headers/SceneManager.h"

const int WINDOW_WIDTH = 1920;
const int WINDOW_HEIGHT = 1080;

int main(void)
{
	// Get monitor info and create window
    int monitor = GetCurrentMonitor();
    int monitorWidth = GetMonitorWidth(monitor);
    int monitorHeight = GetMonitorHeight(monitor);

    std::cout << "MONITOR:" << monitor << " " << monitorWidth << " " << monitorHeight << std::endl;

	// Create game scene manager, if it fails to initialize exit the program
    //TODO Colin double check if you get the "GLFW : failed to find selected monitor" error

    SceneManager manager;
    if (!manager.Initialize("Sidecraft", WINDOW_WIDTH, WINDOW_HEIGHT)) {
        return -1;
    }

    // Run the game manager
    manager.Run();
    
    return 0;
}