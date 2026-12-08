#include "headers/SceneManager.h"
#include "headers/Scene.h"
#include "headers/Timer.h"
#include "headers/Window.h"
#include "headers/StartMenuScene.h"
#include "headers/GameScene.h"
#include "headers/ControlsScene.h"
#include "headers/Player.h"
#include <raylib.h>
#include <algorithm>

// Default to not running, nullptrs, windowed, 60FPS
SceneManager::SceneManager()
    : currentScene(nullptr), timer(nullptr), window(nullptr),
      fps(60), isRunning(false), fullScreen(false) {
}

// Destructor
SceneManager::~SceneManager() {
    if (currentScene) {
        delete currentScene;
        currentScene = nullptr;
    }
    if (timer) {
        delete timer;
        timer = nullptr;
    }
    if (window) {
        if (IsWindowReady()) window->Close();
        delete window;
        window = nullptr;
    }
}

// Initialize the window/timer and start menu, return false on failure
bool SceneManager::Initialize(const std::string &name_, int width_, int height_) {
    window = new Window();
    window->Initialize(width_, height_, name_, fullScreen);

    timer = new Timer();
    SetTargetFPS(fps);

	// Start StartMenu, if it fails, return false
    if (!BuildNewScene(SCENE_NUMBER::StartMenu)) return false;

	// If StartMenu scene is built successfully, set isRunning to true, return true
    isRunning = true;
    return true;

    
}

void SceneManager::Run() {
    // Make sure window and timer are good
    if (!window || !timer) return;

	//Main loop, check flag and that window is still open
    while (isRunning && !window->ShouldClose()) {

		// Get delta time and handle events
        //clamp to avoid physics issues when frame drops (when saving)
		float dt = std::clamp(timer->GetDelta(), 0.0f, 0.1f);
        HandleEvents();


        if (currentScene) {
			// Update the current scene using delta time
            currentScene->Update(dt);

            // Check for requested scene change
            // If quit is requested close window and exit loop
			// If a new scene is requested, build it
			// If no scene change is requested, continue with current scene
            SCENE_NUMBER next = currentScene->RequestedScene();
            if (next == SCENE_NUMBER::Quit) {
                isRunning = false;
                if (window) window->Close();
                break;
            } else if (next != SCENE_NUMBER::None) {
                BuildNewScene(next);
            }

            // Render
            currentScene->Draw();
        }
    }

    // Exit loop
    isRunning = false;
}

void SceneManager::HandleEvents() {
    // Pass input to current scene
    if (currentScene) {
        currentScene->HandleInput();
    }
}

bool SceneManager::BuildNewScene(SCENE_NUMBER scene_) {
    // Delete current scene
    if (currentScene) {
        delete currentScene;
        currentScene = nullptr;
    }

    // Make scene based on enum
	// *** MUST ADD NEW SCENES HERE ***
    switch (scene_) {
    case SCENE_NUMBER::StartMenu:
        currentScene = new StartMenuScene();
        break;
    case SCENE_NUMBER::Game:
        currentScene = new GameScene();
        break;
    case SCENE_NUMBER::Controls:
        currentScene = new ControlsScene();
        break;
    default:
        // None or unknown: do not create a scene
        return false;
    }

	// Initialize the new scene, if it fails delete and return false
    if (currentScene) {
        if (!currentScene->Initialize()) {
            delete currentScene;
            currentScene = nullptr;
            return false;
        }
    }

    return true;
}
