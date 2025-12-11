#include <catch2/catch_test_macros.hpp>
#include "registration_plate.h"

TEST_CASE("registration_plate basic", "[registration_plate]") {
    registration_plate plate("A1234BC");
    REQUIRE(std::string(plate.to_string()) == "A1234BC");
}

TEST_CASE("Invalid registration_plate throws", "[registration_plate]") {
    REQUIRE_THROWS_AS(registration_plate("1234BCD"), std::invalid_argument);  
    REQUIRE_THROWS_AS(registration_plate("AA12BCD"), std::invalid_argument);  
    REQUIRE_THROWS_AS(registration_plate("A1234567"), std::invalid_argument); 
}
