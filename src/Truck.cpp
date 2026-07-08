#include "Truck.h"

Truck::Truck() : Vehicle() {}

Truck::Truck(const std::string& number) : Vehicle(number) {}

std::string Truck::getVehicleType() const {
    return "Truck";
}

double Truck::getFirstHourRate() const {
    return 60.0;
}

double Truck::getPerHourRate() const {
    return 30.0;
}
