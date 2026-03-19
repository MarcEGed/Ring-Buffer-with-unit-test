#pragma once

#include <cstdint>
#include <cstddef>

class RingBuffer{
	private:
		uint8_t* buffer;
		size_t maxCount;
		size_t head; //next write pos
		size_t tail; //oldest data
		size_t size;
	public:
		explicit RingBuffer(size_t numOfMax);
		~RingBuffer();

		void write(uint8_t byte);
		bool read(uint8_t& out);
		bool isEmpty();
		bool isFull();
		size_t getSize();
		size_t getMaxCount();
		void clear();	
};
