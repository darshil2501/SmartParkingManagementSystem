#ifndef TRUCK_H
#define TRUCK_H

#include "Vehicle.h"

class Truck : public Vehicle {
public:
    Truck();
    explicit Truck(const std::string& number);

    std::string getVehicleType() const override;
    double getFirstHourRate() const override;
    double getPerHourRate() const override;
};

#endif
