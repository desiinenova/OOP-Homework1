#include <iostream>
#include <cstring>
#include "vehicle_register.h"

vehicle_register::vehicle_register() {}

void vehicle_register::register_plate(registration_plate registration, ucn owner) {
    auto record_for_registration = records.find(registration);

    if (record_for_registration != records.end()) {
        if (!(record_for_registration->second == owner)) {
            throw std::invalid_argument("This plate is already registered to another person!");
        }
    } else {
        records[registration] = owner;
    }
}

void vehicle_register::deregister_plate(registration_plate registration) {
    auto record_for_registration = records.find(registration);
    if (record_for_registration == records.end()) {
        throw std::invalid_argument("Attempt of erasing an unexisting registration!");
    }
    records.erase(record_for_registration);
}

std::vector<registration_plate> vehicle_register::owned_vehicles(ucn person) {
    std::vector<registration_plate> result;

    for (const auto& [plate, owner] : records) {
        if (owner == person) {
            result.push_back(plate);
        }
    }

    return result;
}

std::ostream& operator<<(std::ostream& os, const vehicle_register& vehicle_r) {
    for (const auto& [plate, owner] : vehicle_r.records) {
        os << owner << " " << plate << '\n';
    }
    return os;
}

std::istream& operator>>(std::istream& is, vehicle_register& vehicle_r) {
    std::string ucn_str, plate_str;

    while (is >> ucn_str >> plate_str) {
        try {
            ucn owner(ucn_str.c_str());
            registration_plate plate(plate_str.c_str());
            vehicle_r.register_plate(plate, owner);
        } 
        catch (const std::exception& e) {
            std::cerr << "Invalid line: " << ucn_str << " " << plate_str << " – " << e.what() << "\n";
        }
    }

    return is;
}