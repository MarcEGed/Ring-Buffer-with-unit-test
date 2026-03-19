# Ring Buffer

A fixed-size buffer implementation in C++, similiar to the data structure used for something like UART.
Stores `uint8_t`.

## Features
- Ring Buffer data structure (FIFO)
- Unit tests using Google Test
- locv usage to make sure the unit tests cover the code (explained in COVERAGE.md)

## Build
For building on Ubuntu:
Dependencies: `cmake`, `g++`, `libgtest-dev`
```bash
mkdir build && cd build
cmake ..
make ``


## Run Tests
``bash
./tests/test_ring_buffer
```

## Coverage Report
![Coverage Report](docs/lcov.png)
