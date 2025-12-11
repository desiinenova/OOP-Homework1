#include <iostream>
#include <cstring>
#include "registration_plate.h"

registration_plate::registration_plate(const char* plate){

    if(std::strlen(plate) != 7 && std::strlen(plate) != 8) {
        throw std::invalid_argument("Invalid registration plate!");
    }
    for (int i = 0; i < std::strlen(plate) - 6; i++) {
        if (plate[i] < 'A' || plate[i] > 'Z') {
            throw std::invalid_argument("Invalid prefix in registration plate");
        }
    }

    for (int i = std::strlen(plate) - 6; i < std::strlen(plate) - 2; i++) {
        if (plate[i] < '0' || plate[i] > '9') {
            throw std::invalid_argument("Invalid number in registration plate");
        }
    }

    for (int i = std::strlen(plate) - 2; i < std::strlen(plate); i++) {
        if (plate[i] < 'A' || plate[i] > 'Z') {
            throw std::invalid_argument("Invalid suffix in registration plate");
        }
    }

    reg_plate = new char[std::strlen(plate) + 1];  
    std::strcpy(reg_plate, plate);
}

registration_plate::~registration_plate() {
    delete[] reg_plate;
    reg_plate = nullptr;
}

registration_plate::registration_plate(const registration_plate& other) {
    reg_plate = new char[std::strlen(other.reg_plate) + 1];
    std::strcpy(reg_plate, other.reg_plate);
}

registration_plate& registration_plate::operator=(const registration_plate& other) {
    if (this != &other) {
        delete[] reg_plate;
        reg_plate = new char[std::strlen(other.reg_plate) + 1];
        std::strcpy(reg_plate, other.reg_plate);
    }
    return *this;
}

const char* registration_plate::to_string() const {
    return reg_plate;
 }
 
bool registration_plate::operator<(const registration_plate& other_plate) const {
    return std::strcmp(this->reg_plate, other_plate.reg_plate) < 0;
}

bool registration_plate::operator==(const registration_plate& other_plate) const {
    return std::strcmp(this->reg_plate, other_plate.reg_plate) == 0;
}

std::ostream& operator<<(std::ostream& os, const registration_plate& plate) {
    return os << plate.to_string(); 
}

std::istream& operator>>(std::istream& is, registration_plate& plate) {
    std::string input;
    is >> input;

    try {
        plate = registration_plate(input.c_str());
    } catch (const std::invalid_argument& e) {
        is.setstate(std::ios::failbit); 
    }

    return is;
}