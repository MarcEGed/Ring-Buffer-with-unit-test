#include <gtest/gtest.h>
#include "../src/ring_buffer.h"
/*
To write tests, split into:

- normal working condition tests	(normal input, normal conditions)
- edge cases tests					(wrong sizes, empty arrays, huge values, etc)
- invalid input tests 				(wrong types, null pointers)
- consistency/states tests			(is everything still correct after X operations)
*/



//basic tests
TEST(RingBufferTest, StartsEmpty) {
    RingBuffer rb(4);
    EXPECT_TRUE(rb.isEmpty());
    EXPECT_FALSE(rb.isFull());
    EXPECT_EQ(rb.getSize(), 0);
}

TEST(RingBufferTest, CapacityIsCorrect) {
    RingBuffer rb(4);
    EXPECT_EQ(rb.getMaxCount(), 4);
}

//write and read tests
TEST(RingBufferTest, WriteAndReadSingleByte) {
    RingBuffer rb(4);
    rb.write(0xAB);

    uint8_t out = 0;
    EXPECT_TRUE(rb.read(out));
    EXPECT_EQ(out, 0xAB);
}

TEST(RingBufferTest, MaintainsFIFOOrder) {
    RingBuffer rb(4);
    rb.write(1);
    rb.write(2);
    rb.write(3);

    uint8_t out;
    rb.read(out); EXPECT_EQ(out, 1);
    rb.read(out); EXPECT_EQ(out, 2);
    rb.read(out); EXPECT_EQ(out, 3);
}

TEST(RingBufferTest, ReadFromEmptyReturnsFalse) {
    RingBuffer rb(4);
    uint8_t out;
    EXPECT_FALSE(rb.read(out));
}

//full buffer tests
TEST(RingBufferTest, DetectsWhenFull) {
    RingBuffer rb(3);
    rb.write(1);
    rb.write(2);
    rb.write(3);
    EXPECT_TRUE(rb.isFull());
}

TEST(RingBufferTest, OverwritesOldestWhenFull) {
    RingBuffer rb(3);
    rb.write(1);
    rb.write(2);
    rb.write(3);
    rb.write(4); //overwrites 1

    uint8_t out;
    rb.read(out); EXPECT_EQ(out, 2);
    rb.read(out); EXPECT_EQ(out, 3);
    rb.read(out); EXPECT_EQ(out, 4);
}

TEST(RingBufferTest, SizeStaysAtCapacityOnOverflow) {
    RingBuffer rb(3);
    rb.write(1);
    rb.write(2);
    rb.write(3);
    rb.write(4);
    EXPECT_EQ(rb.getSize(), 3);
}

//clear tests
TEST(RingBufferTest, ClearResetsBuffer) {
    RingBuffer rb(4);
    rb.write(1);
    rb.write(2);
    rb.clear();

    EXPECT_TRUE(rb.isEmpty());
    EXPECT_EQ(rb.getSize(), 0);
}

TEST(RingBufferTest, CanWriteAfterClear) {
    RingBuffer rb(4);
    rb.write(1);
    rb.clear();
    rb.write(42);

    uint8_t out;
    rb.read(out);
    EXPECT_EQ(out, 42);
}

//wraparound tests
TEST(RingBufferTest, HandlesWraparound) {
    RingBuffer rb(3);
    rb.write(1);
    rb.write(2);
    rb.write(3);

    uint8_t out;
    rb.read(out);  //consume 1
    rb.write(4);   //wraps around

    rb.read(out); EXPECT_EQ(out, 2);
    rb.read(out); EXPECT_EQ(out, 3);
    rb.read(out); EXPECT_EQ(out, 4);
}
