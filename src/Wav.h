#pragma once

#include <cstring>

class Wav {
	int toInt( std::string );
	short toIntShort( std::string );
	void init();
	int handleFrames();
	float rms();
	std::string lines_{};
	std::size_t dataPos_{};
	std::size_t dataSize_{};
	short blockAlign_{};
	long frame_{};
	long prevFrame_{};
	float max_{};

public:
	Wav();
	float getSample( long frame );
	static long getTime();
	static long getSecs();
};
