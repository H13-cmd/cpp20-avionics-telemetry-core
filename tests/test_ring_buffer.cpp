#include <catch2/catch_test_macros.hpp>

TEST_CASE("Verification minimale de la suite de tests", "[ring_buffer]") {
    constexpr int status = 1;
    REQUIRE(status == 1);
}