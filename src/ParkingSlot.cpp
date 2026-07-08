#include "ParkingSlot.h"

ParkingSlot::ParkingSlot() : slotNumber(0), vehicleCategory(""), occupied(false), occupiedByVehicleNumber("") {}

ParkingSlot::ParkingSlot(int number, const std::string& category)
    : slotNumber(number), vehicleCategory(category), occupied(false), occupiedByVehicleNumber("") {}

int ParkingSlot::getSlotNumber() const {
    return slotNumber;
}

std::string ParkingSlot::getVehicleCategory() const {
    return vehicleCategory;
}

bool ParkingSlot::isOccupied() const {
    return occupied;
}

std::string ParkingSlot::getOccupiedByVehicleNumber() const {
    return occupiedByVehicleNumber;
}

void ParkingSlot::occupy(const std::string& vehicleNumber) {
    occupied = true;
    occupiedByVehicleNumber = vehicleNumber;
}

void ParkingSlot::release() {
    occupied = false;
    occupiedByVehicleNumber = "";
}
