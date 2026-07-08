#ifndef CAR_H
#define CAR_H

#include "Vehicle.h"

class Car : public Vehicle {
public:
    Car();
    explicit Car(const std::string& number);

    std::string getVehicleType() const override;
    double getFirstHourRate() const override;
    double getPerHourRate() const override;
};

#endif
