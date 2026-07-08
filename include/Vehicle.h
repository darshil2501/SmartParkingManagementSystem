#ifndef VEHICLE_H
#define VEHICLE_H

#include <string>

// Base class representing a generic vehicle.
// Not a pure abstract class: provides sensible defaults so that
// a "generic" vehicle type is a valid, meaningful fallback.
class Vehicle {
protected:
    std::string vehicleNumber;   // e.g. GJ03AB1234
    std::string ownerType;       // display label, e.g. "Vehicle"

public:
    Vehicle();
    explicit Vehicle(const std::string& number);
    virtual ~Vehicle();

    // Accessors
    std::string getVehicleNumber() const;
    void setVehicleNumber(const std::string& number);

    // Virtual interface - overridden by derived classes
    virtual std::string getVehicleType() const;
    virtual double getFirstHourRate() const;
    virtual double getPerHourRate() const;

    // Validates the vehicle number format (basic Indian plate pattern check)
    static bool isValidNumberFormat(const std::string& number);
};

#endif
