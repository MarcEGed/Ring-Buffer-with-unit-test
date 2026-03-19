#include "ring_buffer.h"

RingBuffer::RingBuffer(size_t numOfMax){
	maxCount = numOfMax;
	head = 0;
	tail = 0;
	size = 0;
	
	buffer = new uint8_t[maxCount];
}

RingBuffer::~RingBuffer(){
	delete[] buffer;
}

void RingBuffer::write(uint8_t byte){
	buffer[head] = byte;
	head = (head+1) % maxCount;

	if (size == maxCount) tail = (tail+1) % maxCount;
	else size++;	
}

bool RingBuffer::read(uint8_t& out){
	if (size == 0) return false;
	out = buffer[tail];
	tail = (tail+1) % maxCount;
	size--;
	return true;
}

bool RingBuffer::isEmpty(){
    if (size == 0) return true;
    return false;
}

bool RingBuffer::isFull(){
    if (size == maxCount) return true;
    return false;
}

size_t RingBuffer::getSize(){
	return size;
}

size_t RingBuffer::getMaxCount(){
    return maxCount;
}

void RingBuffer::clear(){
    head = 0;
    tail = 0;
    size = 0;
}
