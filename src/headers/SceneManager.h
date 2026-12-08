#pragma once

#include <string>

// *** MUST ADD NEW SCENES HERE ***
enum class SCENE_NUMBER : int {
    None = -1,
    StartMenu = 0,
    Game = 1,
    Quit = 2,
    Controls = 3
};

// Forward declarations
class Scene;
class Timer;
class Window;

class SceneManager {
public:
    SceneManager();
    ~SceneManager();

    // Main loop
    void Run();

    // Initialize window
    bool Initialize(const std::string &name_, int width_, int height_);

    // Get inputs to the scene.
    void HandleEvents();

private:
    // Create and switch to a new scene. Returns false on failure.
    bool BuildNewScene(SCENE_NUMBER scene_);

private:
    Scene* currentScene;
    Timer* timer;
    Window* window;

    // Only positive FPS values
    unsigned int fps;
    bool isRunning;
    bool fullScreen;
};