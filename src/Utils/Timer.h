#pragma once

namespace Utils {
	class Timer {
		double currentTime_{};
		double startTime_{};
		double deltaTime_{};
		double elapsedTime_{};
		int frames_{};
	public:
		Timer();
		void start();
		void end();
		int getFPS();
		const double& getElapsedTime() const;
		const double& getDeltaTime() const;
		const double& getStartTime() const;
		const double getRunningTime() const;
		const double getCurrentTime() const;
	};
}
