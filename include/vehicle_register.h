#pragma once
#include "ucn.h"
#include "registration_plate.h"
#include <vector>
#include <map>
#include <iostream>


class vehicle_register{

    private:
        std::map<registration_plate, ucn> records;

    public:
        vehicle_register();

        void register_plate (registration_plate registration, ucn owner);
        void deregister_plate(registration_plate registration);
        
        std::vector<registration_plate> owned_vehicles(ucn person);

        friend std::ostream& operator<<(std::ostream& os, const vehicle_register& vehicle_r);
        friend std::istream& operator>>(std::istream& is, vehicle_register& vehicle_r);
};