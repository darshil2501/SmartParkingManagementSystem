#ifndef PARKINGMANAGER_H
#define PARKINGMANAGER_H

#include <string>
#include <vector>
#include <unordered_map>
#include <memory>
#include "ParkingSlot.h"
#include "ParkingTicket.h"
#include "FileManager.h"
#include "Vehicle.h"

class ParkingManager {
private:
    std::vector<ParkingSlot> slots;
    std::unordered_map<std::string, ParkingTicket> parkedVehicles; // key = vehicle number
    FileManager& fileManager;
    double totalRevenue;
    long ticketCounter;

    // Finds index of a free slot for a given category, or -1 if none
    int findFreeSlotIndex(const std::string& category);
    std::string generateTicketId();

public:
    ParkingManager(FileManager& fm, int totalBike, int totalCar, int totalTruck);

    // Loads all persisted state into memory
    void loadState();

    // Core operations
    bool vehicleEntry(const std::string& vehicleNumber, std::unique_ptr<Vehicle> vehicle);
    bool vehicleExit(const std::string& vehicleNumber, ParkingTicket& completedTicket);
    bool isVehicleParked(const std::string& vehicleNumber) const;

    // Reporting
    void printParkingStatus() const;
    void printHistory() const;
    void printRevenue() const;
    bool searchVehicle(const std::string& vehicleNumber) const;

    double getTotalRevenue() const;
};

#endif
