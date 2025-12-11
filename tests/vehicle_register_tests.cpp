#include <catch2/catch_test_macros.hpp>
#include "vehicle_register.h"

TEST_CASE("vehicle_register basic", "[vehicle_register]") {
    ucn owner("0011113966");
    registration_plate plate("A1234BC");

    vehicle_register vr;
    vr.register_plate(plate, owner);

    auto result = vr.owned_vehicles(owner);
    REQUIRE(result.size() == 1);
    REQUIRE(result[0] == plate);
}

TEST_CASE("vehicle_register prevents double registration", "[vehicle_register]") {
    ucn owner1("0011113966");
    ucn owner2("0544094453"); 

    registration_plate plate("A1234BC");

    vehicle_register vr;
    vr.register_plate(plate, owner1);
    REQUIRE_THROWS_AS(vr.register_plate(plate, owner2), std::invalid_argument);
}


TEST_CASE("vehicle_register deregistration works", "[vehicle_register]") {
    ucn owner("0011113966");
    registration_plate plate("A1234BC");

    vehicle_register vr;
    vr.register_plate(plate, owner);
    vr.deregister_plate(plate);

    auto result = vr.owned_vehicles(owner);
    REQUIRE(result.empty());
}
