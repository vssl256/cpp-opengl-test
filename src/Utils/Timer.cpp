#include "Timer.h"

#include <GLFW/glfw3.h>

namespace Utils {
	Timer::Timer()
	{
		currentTime_ 	= glfwGetTime();
		startTime_		= currentTime_;
	}

	void Timer::start()
	{
		currentTime_ = glfwGetTime();
	}

	void Timer::end()
	{
		deltaTime_ = glfwGetTime() - currentTime_;
		elapsedTime_ += deltaTime_;
		frames_++;
	}

	int Timer::getFPS()
	{
		const int fps = frames_ / elapsedTime_;
		frames_ = {};
		elapsedTime_ = {};
		return fps;
	}

	const double& Timer::getElapsedTime() const
	{
		return elapsedTime_;
	}

	const double& Timer::getDeltaTime() const
	{
		return deltaTime_;
	}

	const double& Timer::getStartTime() const
	{
		return startTime_;
	}	

	const double Timer::getRunningTime() const
	{
		return glfwGetTime() - startTime_;
	}

	const double Timer::getCurrentTime() const
	{
		return glfwGetTime();
	}
}
