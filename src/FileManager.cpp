#include "FileManager.h"
#include "Utility.h"
#include <fstream>
#ifdef _WIN32
    #include <direct.h>
    #define MKDIR(path) _mkdir(path)
#else
    #include <sys/stat.h>
    #define MKDIR(path) mkdir(path, 0755)
#endif
#include <iostream>

namespace {
    const std::string PARKED_FILE = "parkedVehicles.txt";
    const std::string HISTORY_FILE = "parkingHistory.txt";
    const std::string SLOTS_FILE = "slots.txt";
    const std::string REVENUE_FILE = "revenue.txt";
    const std::string ADMIN_FILE = "admin.txt";
}

FileManager::FileManager(const std::string& dataDirectory) : dataDir(dataDirectory) {}

void FileManager::initializeDataFiles(int totalBikeSlots, int totalCarSlots, int totalTruckSlots) {
    // Create data directory if it does not exist (portable-ish approach)
    MKDIR(dataDir.c_str());

    std::string parkedPath = dataDir + "/" + PARKED_FILE;
    std::string historyPath = dataDir + "/" + HISTORY_FILE;
    std::string slotsPath = dataDir + "/" + SLOTS_FILE;
    std::string revenuePath = dataDir + "/" + REVENUE_FILE;
    std::string adminPath = dataDir + "/" + ADMIN_FILE;

    // Create empty files only if they do not already exist, so we never
    // overwrite previous session data on restart.
    std::ifstream checkParked(parkedPath);
    if (!checkParked.good()) {
        std::ofstream(parkedPath).close();
    }
    checkParked.close();

    std::ifstream checkHistory(historyPath);
    if (!checkHistory.good()) {
        std::ofstream(historyPath).close();
    }
    checkHistory.close();

    std::ifstream checkRevenue(revenuePath);
    if (!checkRevenue.good()) {
        std::ofstream rev(revenuePath);
        rev << "0.0";
        rev.close();
    }
    checkRevenue.close();

    std::ifstream checkAdmin(adminPath);
    if (!checkAdmin.good()) {
        std::ofstream adm(adminPath);
        adm << "admin123"; // default password, changeable via Admin module
        adm.close();
    }
    checkAdmin.close();

    std::ifstream checkSlots(slotsPath);
    bool slotsExist = checkSlots.good();
    checkSlots.close();
    if (!slotsExist) {
        std::ofstream slotsOut(slotsPath);
        int slotNum = 1;
        for (int i = 0; i < totalBikeSlots; i++, slotNum++)
            slotsOut << slotNum << "|Bike|0|\n";
        for (int i = 0; i < totalCarSlots; i++, slotNum++)
            slotsOut << slotNum << "|Car|0|\n";
        for (int i = 0; i < totalTruckSlots; i++, slotNum++)
            slotsOut << slotNum << "|Truck|0|\n";
        slotsOut.close();
    }
}

std::unordered_map<std::string, ParkingTicket> FileManager::loadParkedVehicles() {
    std::unordered_map<std::string, ParkingTicket> result;
    std::ifstream in(dataDir + "/" + PARKED_FILE);
    std::string line;
    while (std::getline(in, line)) {
        line = Utility::trim(line);
        if (line.empty()) continue;
        ParkingTicket t = ParkingTicket::fromFileString(line);
        if (!t.getVehicleNumber().empty()) {
            result[t.getVehicleNumber()] = t;
        }
    }
    return result;
}

void FileManager::saveParkedVehicles(const std::unordered_map<std::string, ParkingTicket>& parked) {
    std::ofstream out(dataDir + "/" + PARKED_FILE, std::ios::trunc);
    for (const auto& pair : parked) {
        out << pair.second.toFileString() << "\n";
    }
}

void FileManager::appendToHistory(const ParkingTicket& ticket) {
    std::ofstream out(dataDir + "/" + HISTORY_FILE, std::ios::app);
    out << ticket.toFileString() << "\n";
}

std::vector<ParkingTicket> FileManager::loadHistory() {
    std::vector<ParkingTicket> result;
    std::ifstream in(dataDir + "/" + HISTORY_FILE);
    std::string line;
    while (std::getline(in, line)) {
        line = Utility::trim(line);
        if (line.empty()) continue;
        ParkingTicket t = ParkingTicket::fromFileString(line);
        if (!t.getVehicleNumber().empty()) {
            result.push_back(t);
        }
    }
    return result;
}

std::vector<ParkingSlot> FileManager::loadSlots() {
    std::vector<ParkingSlot> result;
    std::ifstream in(dataDir + "/" + SLOTS_FILE);
    std::string line;
    while (std::getline(in, line)) {
        line = Utility::trim(line);
        if (line.empty()) continue;
        auto parts = Utility::split(line, '|');
        if (parts.size() < 3) continue; // corrupted line, skip defensively
        int number = std::stoi(parts[0]);
        std::string category = parts[1];
        bool occupied = (parts[2] == "1");
        ParkingSlot slot(number, category);
        if (occupied && parts.size() >= 4 && !parts[3].empty()) {
            slot.occupy(parts[3]);
        }
        result.push_back(slot);
    }
    return result;
}

void FileManager::saveSlots(const std::vector<ParkingSlot>& slots) {
    std::ofstream out(dataDir + "/" + SLOTS_FILE, std::ios::trunc);
    for (const auto& slot : slots) {
        out << slot.getSlotNumber() << "|" << slot.getVehicleCategory() << "|"
            << (slot.isOccupied() ? "1" : "0") << "|"
            << slot.getOccupiedByVehicleNumber() << "\n";
    }
}

double FileManager::loadRevenue() {
    std::ifstream in(dataDir + "/" + REVENUE_FILE);
    double revenue = 0.0;
    if (in.good()) {
        in >> revenue;
    }
    return revenue;
}

void FileManager::saveRevenue(double revenue) {
    std::ofstream out(dataDir + "/" + REVENUE_FILE, std::ios::trunc);
    out << revenue;
}

std::string FileManager::loadAdminPassword() {
    std::ifstream in(dataDir + "/" + ADMIN_FILE);
    std::string password;
    if (in.good()) {
        std::getline(in, password);
    }
    return Utility::trim(password);
}

void FileManager::saveAdminPassword(const std::string& newPassword) {
    std::ofstream out(dataDir + "/" + ADMIN_FILE, std::ios::trunc);
    out << newPassword;
}
