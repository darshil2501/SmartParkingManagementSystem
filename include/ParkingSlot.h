#ifndef PARKINGSLOT_H
#define PARKINGSLOT_H

#include <string>

class ParkingSlot {
private:
    int slotNumber;
    std::string vehicleCategory; // "Bike", "Car", "Truck"
    bool occupied;
    std::string occupiedByVehicleNumber;

public:
    ParkingSlot();
    ParkingSlot(int number, const std::string& category);

    int getSlotNumber() const;
    std::string getVehicleCategory() const;
    bool isOccupied() const;
    std::string getOccupiedByVehicleNumber() const;

    void occupy(const std::string& vehicleNumber);
    void release();
};

#endif
