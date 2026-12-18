#pragma once

#include <Windows.h>

class GameTimer
{
public:
    GameTimer();

    float TotalTime() const;
    float DeltaTime() const;

    void Reset();
    void Start();
    void Stop();
    void Tick();

private:
    double m_secondsPerCount = 0.0;
    double m_deltaTime = -1.0;

    __int64 m_baseTime = 0;
    __int64 m_pausedTime = 0;
    __int64 m_stopTime = 0;
    __int64 m_prevTime = 0;
    __int64 m_currTime = 0;

    bool m_stopped = false;
};