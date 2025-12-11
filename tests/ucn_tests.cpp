#include <catch2/catch_test_macros.hpp>
#include "ucn.h"

TEST_CASE("UCN is valid and can be constructed", "[ucn]") {
    const char* valid = "0011113966";
    REQUIRE(ucn::is_valid_ucn(valid)); 
    ucn u(valid);
    REQUIRE(std::string(u.to_string()) == valid);
}

TEST_CASE("Invalid UCN throws exception", "[ucn]") {
    const char* invalid = "1234567890"; 
    REQUIRE_FALSE(ucn::is_valid_ucn(invalid));
    REQUIRE_THROWS_AS(ucn(invalid), std::invalid_argument);
}

TEST_CASE("UCN comparison operators", "[ucn]") {
    ucn a("0011113966");
    ucn b("0011113966");
    ucn c("0544094453");

    REQUIRE(a == b);
    REQUIRE_FALSE(a == c);
    REQUIRE(a < c);
}
