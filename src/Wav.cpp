#include <fstream>
#include <cstring>
#include <iostream>
#include <format>
#include <chrono>
#include <iterator>
#include <cstdlib>
#include <cmath>
#include "Wav.h"

int Wav::toInt( std::string bytes ) {
	std::uint32_t integer{};
	for ( int i = 0; i < bytes.size(); i++ ) {
		integer |= std::to_integer<std::uint32_t>( std::byte( bytes[ i ] ) ) << i * 8;
	}
	return integer;
}

short Wav::toIntShort( std::string bytes ) {
	short integer{};

	integer |= std::to_integer< short > ( std::byte( bytes[ 0 ] ) );
	integer |= std::to_integer< short > ( std::byte( bytes[ 1 ] ) ) << 8;
	
	return integer;
}

long Wav::getTime() {
	using namespace std::chrono;
	return duration_cast< microseconds >( steady_clock::now(  ).time_since_epoch(  ) ).count(  );
}
long Wav::getSecs() {
	using namespace std::chrono;
	return duration_cast< milliseconds >( steady_clock::now(  ).time_since_epoch(  ) ).count(  );
}

Wav::Wav() {
	init();
	std::cout << "initialized" << std::endl;
}

void Wav::init() {
	std::ifstream file( "patient.wav", std::ios::binary );
	
	lines_ = std::string{
		std::istreambuf_iterator< char >{ file },
		std::istreambuf_iterator< char >{}
	};
	
	std::size_t riffPos = lines_.find( "RIFF" ) + strlen( "RIFF" );
	std::size_t fmtPos = lines_.find( "fmt" ) + strlen( "fmt" );
	dataPos_ = lines_.find( "data" ) + strlen( "data" ) + 4;

	int fileSize 		= toInt( lines_.substr( riffPos, 4 ) );

	int audioFormat 	= toInt( lines_.substr( fmtPos + 5, 2 ) );
	int channels		= toInt( lines_.substr( fmtPos + 7, 2 ) );
	int hz 				= toInt( lines_.substr( fmtPos + 9, 4 ) );
	int bytePerSec 		= toInt( lines_.substr( fmtPos + 13, 4 ) );
	blockAlign_			= toInt( lines_.substr( fmtPos + 17, 2 ) );
	int bitsPerSample 	= toInt( lines_.substr( fmtPos + 19, 2 ) );

	dataSize_ 			= toInt( lines_.substr( dataPos_ - 4, 4 ) );

	int frameCount = dataSize_ / blockAlign_;
	float duration = static_cast<float>( frameCount ) / hz;

	std::cout << "Wav reader\n"
	<< "Channels: " << channels << '\n'
	<< "Sample Rate: " << hz << '\n'
	<< "Bits per sample: " << bitsPerSample << '\n'
	<< "Block align: " << blockAlign_ << '\n'
	<< "Frame count: " << frameCount << '\n';
}

float Wav::rms() {
	float sqSum{};
	long sampleCount{};

	const long firstFrame = prevFrame_ * 44100 / 48000 * blockAlign_;
    const long lastFrame = frame_ * 44100 / 48000 * blockAlign_;
    for ( long i = firstFrame; i < lastFrame; i+=blockAlign_ ) {
    	short sample{ toIntShort( lines_.substr( dataPos_ + i, 2 ) ) };
		sqSum += sample * sample;
		sampleCount++;
    }

	if ( sampleCount == 0 ) return 0.0f;
	return std::sqrt( sqSum / sampleCount );
}

int Wav::handleFrames() {
	int maxSample{};
	const long firstFrame = prevFrame_ * 44100 / 48000 * blockAlign_;
	const long lastFrame = frame_ * 44100 / 48000 * blockAlign_;
	for ( long i = firstFrame; i < lastFrame; i+=blockAlign_ ) {
		short sample{ toIntShort( lines_.substr( dataPos_ + i, 2 ) ) };
		maxSample = std::max( maxSample, std::abs( static_cast< int >( sample ) ) );
	}
	return maxSample;
}

float Wav::getSample( long frame ) {
	if ( prevFrame_ == frame ) return max_;
	frame_ = frame; 
	max_ = rms();// / 32768.0f;
	if ( frame != prevFrame_ ) prevFrame_ = frame_;
	return max_;
}

//float Wav::getSample( int block ) {
//	if ( block + 2 > dataSize_ ) return 0;
//	return ( toIntShort( lines_.substr( dataPos_ + block, 2 ) ) ) / 32768.0f;
//}




















