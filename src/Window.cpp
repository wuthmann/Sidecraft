#include "headers/Window.h"
#include <raylib.h>

// Default constructor, windowed at 800x450
Window::Window()
    : width(800), height(450), title("raylib"), fullscreen(false) {
}

Window::~Window() {
    // Ensure raylib window is closed on destruct
    if (IsWindowReady()) {
        ::CloseWindow();
    }
}

// Initialize the window with given size, title, and fullscreen option
void Window::Initialize(int w, int h, const std::string &t, bool fs) {
    width = w;
    height = h;
    title = t;
    fullscreen = fs;
    InitWindow(width, height, title.c_str());
    if (fullscreen) ToggleFullscreen();
}

// Check if the window should close
bool Window::ShouldClose() const {
    return ::WindowShouldClose();
}

// Close the window
void Window::Close() {
    ::CloseWindow();
}

// Get the width of the window
int Window::GetWidth() const {
    return width;
}

// Get the height of the window
int Window::GetHeight() const {
    return height;
}

// Toggle fullscreen
void Window::ToggleFullscreen() {
    ::ToggleFullscreen();
    fullscreen = !fullscreen;
}