add_executable(test_ring_buffer test_ring_buffer.cpp)

target_link_libraries(test_ring_buffer
    ring_buffer
    GTest::GTest
    GTest::Main
)

include(GoogleTest)
gtest_discover_tests(test_ring_buffer)
