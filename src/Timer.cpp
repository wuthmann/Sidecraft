#include "headers/Timer.h"

Timer::Timer() {
    Restart();
}

// Restart the timer
void Timer::Restart() {
    last = std::chrono::steady_clock::now();
}

// Get the time in seconds since the last Restart or GetDelta call
float Timer::GetDelta() {
    auto now = std::chrono::steady_clock::now();
    std::chrono::duration<float> diff = now - last;
    last = now;
    return diff.count();
}