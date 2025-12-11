#include <iostream>
#include "ucn.h"
#include "registration_plate.h"
#include "vehicle_register.h"

int main() {
    ucn owner("0011113966");

    registration_plate plate1("A1234BC");
    registration_plate plate2("B5678CD");

    vehicle_register vr;
    vr.register_plate(plate1, owner);
    vr.register_plate(plate2, owner);

    std::cout << "=== All registrations ===\n";
    std::cout << vr;

    std::cout << "\n=== Owned by " << owner.to_string() << " ===\n";
    auto plates = vr.owned_vehicles(owner);
    for (const auto& p : plates) {
        std::cout << p << "\n";
    }

    std::cout << "\n=== Deregistering A1234BC ===\n";
    vr.deregister_plate(plate1);

    std::cout << "\n=== All registrations after deregistration ===\n";
    std::cout << vr;

    return 0;
}
