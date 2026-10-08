#pragma once

#include <string>

class Window {
public:
    Window();
    ~Window();

    void Initialize(int width, int height, const std::string &title, bool fullscreen = false);
    bool ShouldClose() const;
    void Close();
    int GetWidth() const;
    int GetHeight() const;
    void ToggleFullscreen();

private:
	// Attributes for size, title, and fullscreen state
    int width;
    int height;
    std::string title;
    bool fullscreen;
};