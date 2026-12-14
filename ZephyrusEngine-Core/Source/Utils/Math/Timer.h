#pragma once

#include <algorithm>
#include <chrono>
#include <algorithm>

namespace Zephyrus
{
	/// Represents the timer of the game loop.
	class Timer
	{
	private:
		const static unsigned int MAX_FPS = 60;
		const static unsigned int FRAME_DELAY = 1000 / MAX_FPS;
		/// The maximum delta time, in milliseconds.
		const static unsigned int MAX_DT = 50;

		static unsigned int mFrameCount;

		/// The time when the last Fps update occured.
		static std::chrono::steady_clock::time_point mLastFPSUpdate;
		/// The time when the last frame started.
		static std::chrono::steady_clock::time_point mLastFrame;

		/// The time needed to run the loop.
		static unsigned int mFrameTime;

	public:
		/// Constructs a timer.
		Timer() = default;
		Timer(const Timer&) = delete;
		Timer& operator=(const Timer&) = delete;

		/// Computes the delta time of the frame.
		/// @return The real duration of the frame in milliseconds, without the cap.
		static unsigned int ComputeDeltaTime();
		/// Delays the frame to cap the frame rate.
		static void DelayTime();

		/// The delta time of the last frame, in seconds, capped to the maximum delta time.
		static float deltaTime;
		/// The delta time in milliseconds, only for debug display.
		/// Do not use it in critical functions.
		static float mDtMsDebug;
		static unsigned int mFPS;

	};
}


