#ifndef BIKE_H
#define BIKE_H

#include "Vehicle.h"

class Bike : public Vehicle {
public:
    Bike();
    explicit Bike(const std::string& number);

    std::string getVehicleType() const override;
    double getFirstHourRate() const override;
    double getPerHourRate() const override;
};

#endif
