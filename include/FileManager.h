#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <string>
#include <vector>
#include <unordered_map>
#include "ParkingTicket.h"
#include "ParkingSlot.h"

// Centralizes all file I/O so other classes never touch fstream directly.
class FileManager {
private:
    std::string dataDir;

public:
    explicit FileManager(const std::string& dataDirectory = "data");

    // Ensures data directory and default files exist
    void initializeDataFiles(int totalBikeSlots, int totalCarSlots, int totalTruckSlots);

    // Active (currently parked) vehicles
    std::unordered_map<std::string, ParkingTicket> loadParkedVehicles();
    void saveParkedVehicles(const std::unordered_map<std::string, ParkingTicket>& parked);

    // History of completed tickets
    void appendToHistory(const ParkingTicket& ticket);
    std::vector<ParkingTicket> loadHistory();

    // Slots
    std::vector<ParkingSlot> loadSlots();
    void saveSlots(const std::vector<ParkingSlot>& slots);

    // Revenue (single running total, stored as plain text number)
    double loadRevenue();
    void saveRevenue(double revenue);

    // Admin credentials (username|password, plaintext for simplicity - documented limitation)
    std::string loadAdminPassword();
    void saveAdminPassword(const std::string& newPassword);
};

#endif
