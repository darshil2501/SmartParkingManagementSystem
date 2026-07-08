#include "Vehicle.h"
#include <regex>

Vehicle::Vehicle() : vehicleNumber(""), ownerType("Vehicle") {}

Vehicle::Vehicle(const std::string& number) : vehicleNumber(number), ownerType("Vehicle") {}

Vehicle::~Vehicle() {}

std::string Vehicle::getVehicleNumber() const {
    return vehicleNumber;
}

void Vehicle::setVehicleNumber(const std::string& number) {
    vehicleNumber = number;
}

std::string Vehicle::getVehicleType() const {
    return "Generic";
}

double Vehicle::getFirstHourRate() const {
    return 15.0; // default fallback rate
}

double Vehicle::getPerHourRate() const {
    return 10.0; // default fallback rate
}

bool Vehicle::isValidNumberFormat(const std::string& number) {
    // Basic Indian-style plate check: 2 letters, 2 digits, 1-3 letters, 4 digits
    // Example: GJ03AB1234
    static const std::regex pattern("^[A-Za-z]{2}[0-9]{2}[A-Za-z]{1,3}[0-9]{4}$");
    return std::regex_match(number, pattern);
}
