#include "Car.h"

Car::Car() : Vehicle() {}

Car::Car(const std::string& number) : Vehicle(number) {}

std::string Car::getVehicleType() const {
    return "Car";
}

double Car::getFirstHourRate() const {
    return 40.0;
}

double Car::getPerHourRate() const {
    return 20.0;
}
