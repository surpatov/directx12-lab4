#include "game_timer.h"

GameTimer::GameTimer()
{
    __int64 countsPerSec = 0;

    QueryPerformanceFrequency(
        reinterpret_cast<LARGE_INTEGER*>(&countsPerSec)
    );

    m_secondsPerCount = 1.0 / static_cast<double>(countsPerSec);
}

float GameTimer::TotalTime() const
{
    if (m_stopped)
    {
        return static_cast<float>(
            ((m_stopTime - m_pausedTime) - m_baseTime)
            * m_secondsPerCount
            );
    }

    return static_cast<float>(
        ((m_currTime - m_pausedTime) - m_baseTime)
        * m_secondsPerCount
        );
}

float GameTimer::DeltaTime() const
{
    return static_cast<float>(m_deltaTime);
}

void GameTimer::Reset()
{
    __int64 currTime = 0;

    QueryPerformanceCounter(
        reinterpret_cast<LARGE_INTEGER*>(&currTime)
    );

    m_baseTime = currTime;
    m_prevTime = currTime;
    m_stopTime = 0;
    m_pausedTime = 0;
    m_stopped = false;
}

void GameTimer::Start()
{
    __int64 startTime = 0;

    QueryPerformanceCounter(
        reinterpret_cast<LARGE_INTEGER*>(&startTime)
    );

    if (m_stopped)
    {
        m_pausedTime += (startTime - m_stopTime);

        m_prevTime = startTime;
        m_stopTime = 0;
        m_stopped = false;
    }
}

void GameTimer::Stop()
{
    if (!m_stopped)
    {
        __int64 currTime = 0;

        QueryPerformanceCounter(
            reinterpret_cast<LARGE_INTEGER*>(&currTime)
        );

        m_stopTime = currTime;
        m_stopped = true;
    }
}

void GameTimer::Tick()
{
    if (m_stopped)
    {
        m_deltaTime = 0.0;
        return;
    }

    __int64 currTime = 0;

    QueryPerformanceCounter(
        reinterpret_cast<LARGE_INTEGER*>(&currTime)
    );

    m_currTime = currTime;

    m_deltaTime =
        (m_currTime - m_prevTime) * m_secondsPerCount;

    m_prevTime = m_currTime;

    if (m_deltaTime < 0.0)
    {
        m_deltaTime = 0.0;
    }
}
