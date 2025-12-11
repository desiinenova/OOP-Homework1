#pragma once
#include <iostream>
#include <cstring>

class registration_plate{
    private:
        char* reg_plate;

    public:
        registration_plate(const char*);
        
        ~registration_plate();
        registration_plate(const registration_plate& other);
        registration_plate& operator=(const registration_plate& other);


        const char* to_string() const;

        bool operator<(const registration_plate& other_plate) const;
        bool operator==(const registration_plate& other_plate) const;

        friend std::ostream& operator<<(std::ostream& os, const registration_plate& plate);
        friend std::istream& operator>>(std::istream& is, registration_plate& plate);
};