#include <raylib.h>
#include "headers/SceneManager.h"

int main(void)
{
	// Get monitor info and create window
    int monitor = GetCurrentMonitor();
    int monitorWidth = GetMonitorWidth(monitor);
    int monitorHeight = GetMonitorHeight(monitor);

    // Run at 60fps
    SetTargetFPS(60);

	// Create game scene manager, if it fails to initialize exit the program
    SceneManager manager;
    if (!manager.Initialize("Sidecraft", monitorWidth, monitorHeight)) {
        return -1;
    }

    // Run the game manager
    manager.Run();
    
    return 0;
}