#include <catch2/catch_test_macros.hpp>
#include <avionics/ring_buffer.hpp>

TEST_CASE("Verification minimale de la suite de tests", "[ring_buffer]") {
    constexpr int status = 1;
    REQUIRE(status == 1);
}

TEST_CASE("empty ringbuffer"){
    avionics::RingBuffer<int, 4> rb;
    REQUIRE(rb.empty());
    REQUIRE_FALSE(rb.full());
    REQUIRE(rb.size() == 0U);
    REQUIRE(rb.capacity() == 4U);
    REQUIRE(rb.pop() == std::nullopt);
}

TEST_CASE("Make sure that push return true everytime"){
    avionics::RingBuffer<int, 4> rb;
    REQUIRE(rb.push(10));
    REQUIRE(rb.push(20));
    REQUIRE(rb.push(30));
    REQUIRE(rb.size() == 3U);

    REQUIRE(rb.pop() == 10);
    REQUIRE(rb.pop() == 20);
    REQUIRE(rb.pop() == 30);
    REQUIRE(rb.empty());
}

TEST_CASE("testing saturation"){
    avionics::RingBuffer<int, 3> rb;
    REQUIRE(rb.push(1));
    REQUIRE(rb.push(2));
    REQUIRE(rb.push(3));
    REQUIRE(rb.full());
    REQUIRE(rb.size() == 3U);
    // ring is now full testing another push 
    REQUIRE_FALSE(rb.push(99));
    REQUIRE(rb.pop() == 1);
    REQUIRE(rb.pop() == 2);
    REQUIRE(rb.pop() == 3);
    REQUIRE(rb.empty());
}

TEST_CASE("testing loop executability"){
    avionics::RingBuffer<int, 3> rb;
    for (int i = 0; i < 10; ++i){
        REQUIRE(rb.push(i));
        REQUIRE(rb.pop() == i);
    }
    REQUIRE(rb.push(100));
    REQUIRE(rb.push(200));
    rb.clear();
    REQUIRE(rb.empty());
    REQUIRE(rb.size() == 0U);
}