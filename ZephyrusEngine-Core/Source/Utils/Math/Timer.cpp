#include "pch.h"
#include "Timer.h"
#include <thread>

using namespace std::chrono;

namespace Zephyrus
{
    float Timer::deltaTime = 0.0f;
    unsigned int Timer::mFPS = 0;
    unsigned int Timer::mFrameCount = 0;
    unsigned int Timer::mFrameTime = 0;
    float Timer::mDtMsDebug = 0.0f;

    steady_clock::time_point Timer::mLastFrame = steady_clock::now();
    steady_clock::time_point Timer::mLastFPSUpdate = steady_clock::now();


    unsigned int Timer::ComputeDeltaTime()
    {
        auto now = steady_clock::now();
        auto dt = duration<double>(now - mLastFrame).count();
        mLastFrame = now;

        deltaTime = static_cast<float>(std::min(dt, MAX_DT / 1000.0));

        ++mFrameCount;

        auto sinceFpsUpdate = duration_cast<milliseconds>(now - mLastFPSUpdate).count();

        if (sinceFpsUpdate <= 30)
        {
            mDtMsDebug = deltaTime * 1000;
        }

        if (sinceFpsUpdate >= 1000)
        {
            mFPS = mFrameCount;
            mFrameCount = 0;
            mLastFPSUpdate = now;
        }

        return static_cast<unsigned int>(dt * 1000.0);
    }

    void Timer::DelayTime()
    {
        using dsec = duration<double>;

        auto frameDuration = duration_cast<steady_clock::duration>(dsec{ 1.0 / MAX_FPS });

        static auto m_EndFrame = steady_clock::now() + frameDuration;

        std::this_thread::sleep_until(m_EndFrame);

        m_EndFrame += frameDuration;

        auto now = steady_clock::now();
        if (m_EndFrame < now)
        {
            m_EndFrame = now + frameDuration;
        }
    }
}