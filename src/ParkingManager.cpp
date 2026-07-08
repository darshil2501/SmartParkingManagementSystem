#include "ParkingManager.h"
#include "FeeCalculator.h"
#include "Utility.h"
#include "Car.h"
#include "Bike.h"
#include "Truck.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <ctime>
#include <sstream>

ParkingManager::ParkingManager(FileManager& fm, int totalBike, int totalCar, int totalTruck)
    : fileManager(fm), totalRevenue(0.0), ticketCounter(0) {
    fileManager.initializeDataFiles(totalBike, totalCar, totalTruck);
}

void ParkingManager::loadState() {
    slots = fileManager.loadSlots();
    parkedVehicles = fileManager.loadParkedVehicles();
    totalRevenue = fileManager.loadRevenue();

    // Ticket counter should continue from history size so IDs stay unique
    auto history = fileManager.loadHistory();
    ticketCounter = static_cast<long>(history.size() + parkedVehicles.size());
}

int ParkingManager::findFreeSlotIndex(const std::string& category) {
    for (size_t i = 0; i < slots.size(); i++) {
        if (slots[i].getVehicleCategory() == category && !slots[i].isOccupied()) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

std::string ParkingManager::generateTicketId() {
    ticketCounter++;
    std::ostringstream oss;
    oss << "TKT" << std::setfill('0') << std::setw(5) << ticketCounter;
    return oss.str();
}

bool ParkingManager::vehicleEntry(const std::string& vehicleNumber, std::unique_ptr<Vehicle> vehicle) {
    // Validation 1: duplicate vehicle already parked
    if (parkedVehicles.find(vehicleNumber) != parkedVehicles.end()) {
        std::cout << "\n[ERROR] Vehicle " << vehicleNumber << " is already parked.\n";
        return false;
    }

    // Validation 2: invalid number plate format
    if (!Vehicle::isValidNumberFormat(vehicleNumber)) {
        std::cout << "\n[ERROR] Invalid vehicle number format. Expected format: GJ03AB1234\n";
        return false;
    }

    std::string category = vehicle->getVehicleType();
    int slotIdx = findFreeSlotIndex(category);

    // Validation 3: parking full for this category
    if (slotIdx == -1) {
        std::cout << "\n[ERROR] No free slots available for category: " << category << "\n";
        return false;
    }

    std::time_t now = std::time(nullptr);
    std::string ticketId = generateTicketId();

    slots[slotIdx].occupy(vehicleNumber);

    ParkingTicket ticket(ticketId, vehicleNumber, category, slots[slotIdx].getSlotNumber(), now);
    parkedVehicles[vehicleNumber] = ticket;

    // Persist immediately (write-through) so no data is lost on crash/power loss
    fileManager.saveSlots(slots);
    fileManager.saveParkedVehicles(parkedVehicles);

    std::cout << "\n[SUCCESS] Vehicle parked successfully!\n";
    ticket.printTicket();
    return true;
}

bool ParkingManager::vehicleExit(const std::string& vehicleNumber, ParkingTicket& completedTicket) {
    auto it = parkedVehicles.find(vehicleNumber);
    if (it == parkedVehicles.end()) {
        std::cout << "\n[ERROR] Vehicle " << vehicleNumber << " not found in parking lot.\n";
        return false;
    }

    ParkingTicket ticket = it->second;
    std::time_t now = std::time(nullptr);
    long durationMinutes = FeeCalculator::calculateDurationMinutes(ticket.getEntryTime(), now);

    // Reconstruct a lightweight Vehicle object purely to read its rate table
    std::unique_ptr<Vehicle> vehiclePtr;
    if (ticket.getVehicleType() == "Car") vehiclePtr = std::make_unique<Car>(vehicleNumber);
    else if (ticket.getVehicleType() == "Bike") vehiclePtr = std::make_unique<Bike>(vehicleNumber);
    else if (ticket.getVehicleType() == "Truck") vehiclePtr = std::make_unique<Truck>(vehicleNumber);
    else vehiclePtr = std::make_unique<Vehicle>(vehicleNumber);

    double fee = FeeCalculator::calculateFee(*vehiclePtr, durationMinutes);

    ticket.setExitTime(now);
    ticket.setFee(fee);

    // Free the slot
    for (auto& slot : slots) {
        if (slot.getSlotNumber() == ticket.getSlotNumber()) {
            slot.release();
            break;
        }
    }

    // Move record: remove from active map, append to history, update revenue
    parkedVehicles.erase(it);
    totalRevenue += fee;

    fileManager.saveSlots(slots);
    fileManager.saveParkedVehicles(parkedVehicles);
    fileManager.appendToHistory(ticket);
    fileManager.saveRevenue(totalRevenue);

    completedTicket = ticket;
    return true;
}

bool ParkingManager::isVehicleParked(const std::string& vehicleNumber) const {
    return parkedVehicles.find(vehicleNumber) != parkedVehicles.end();
}

void ParkingManager::printParkingStatus() const {
    Utility::printHeader("PARKING STATUS");
    int freeCount = 0, occupiedCount = 0;
    for (const auto& slot : slots) {
        std::cout << "Slot " << std::setw(3) << slot.getSlotNumber()
                  << " [" << std::setw(5) << slot.getVehicleCategory() << "] : "
                  << (slot.isOccupied() ? ("OCCUPIED (" + slot.getOccupiedByVehicleNumber() + ")") : "FREE")
                  << "\n";
        if (slot.isOccupied()) occupiedCount++; else freeCount++;
    }
    Utility::printLine();
    std::cout << "Total Slots: " << slots.size() << " | Free: " << freeCount << " | Occupied: " << occupiedCount << "\n";
}

void ParkingManager::printHistory() const {
    Utility::printHeader("PARKING HISTORY");
    auto history = fileManager.loadHistory();
    if (history.empty()) {
        std::cout << "No completed parking records yet.\n";
        return;
    }
    for (const auto& t : history) {
        std::cout << t.getTicketId() << " | " << t.getVehicleNumber() << " | " << t.getVehicleType()
                  << " | In: " << t.formatEntryTime() << " | Out: " << t.formatExitTime()
                  << " | Fee: Rs. " << std::fixed << std::setprecision(2) << t.getFee() << "\n";
    }
}

void ParkingManager::printRevenue() const {
    Utility::printHeader("REVENUE REPORT");
    std::cout << "Total Revenue Collected: Rs. " << std::fixed << std::setprecision(2) << totalRevenue << "\n";
    auto history = fileManager.loadHistory();
    std::cout << "Total Vehicles Served  : " << history.size() << "\n";
}

bool ParkingManager::searchVehicle(const std::string& vehicleNumber) const {
    auto it = parkedVehicles.find(vehicleNumber);
    if (it != parkedVehicles.end()) {
        std::cout << "\n[FOUND] Vehicle is currently parked.\n";
        it->second.printTicket();
        return true;
    }

    auto history = fileManager.loadHistory();
    for (const auto& t : history) {
        if (t.getVehicleNumber() == vehicleNumber) {
            std::cout << "\n[FOUND] Vehicle found in history.\n";
            t.printTicket();
            return true;
        }
    }

    std::cout << "\n[NOT FOUND] Vehicle " << vehicleNumber << " has no record.\n";
    return false;
}

double ParkingManager::getTotalRevenue() const {
    return totalRevenue;
}
