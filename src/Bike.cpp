#include "Bike.h"

Bike::Bike() : Vehicle() {}

Bike::Bike(const std::string& number) : Vehicle(number) {}

std::string Bike::getVehicleType() const {
    return "Bike";
}

double Bike::getFirstHourRate() const {
    return 20.0;
}

double Bike::getPerHourRate() const {
    return 10.0;
}
