#pragma once

#include <chrono>

class Timer {
public:
    Timer();
    void Restart();
    float GetDelta();

private:
	// Updates when restarted or GetDelta is called.
    std::chrono::steady_clock::time_point last;
};