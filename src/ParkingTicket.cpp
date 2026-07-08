#include "ParkingTicket.h"
#include "Utility.h"
#include <iostream>
#include <iomanip>
#include <sstream>

ParkingTicket::ParkingTicket()
    : ticketId(""), vehicleNumber(""), vehicleType(""), slotNumber(0),
      entryTime(0), exitTime(0), fee(0.0) {}

ParkingTicket::ParkingTicket(const std::string& ticketId, const std::string& vehicleNumber,
                              const std::string& vehicleType, int slotNumber, std::time_t entryTime)
    : ticketId(ticketId), vehicleNumber(vehicleNumber), vehicleType(vehicleType),
      slotNumber(slotNumber), entryTime(entryTime), exitTime(0), fee(0.0) {}

std::string ParkingTicket::getTicketId() const { return ticketId; }
std::string ParkingTicket::getVehicleNumber() const { return vehicleNumber; }
std::string ParkingTicket::getVehicleType() const { return vehicleType; }
int ParkingTicket::getSlotNumber() const { return slotNumber; }
std::time_t ParkingTicket::getEntryTime() const { return entryTime; }
std::time_t ParkingTicket::getExitTime() const { return exitTime; }
double ParkingTicket::getFee() const { return fee; }

void ParkingTicket::setExitTime(std::time_t t) { exitTime = t; }
void ParkingTicket::setFee(double amount) { fee = amount; }

std::string ParkingTicket::formatEntryTime() const {
    return Utility::formatTime(entryTime);
}

std::string ParkingTicket::formatExitTime() const {
    if (exitTime == 0) return "N/A";
    return Utility::formatTime(exitTime);
}

void ParkingTicket::printTicket() const {
    Utility::printLine();
    std::cout << "  TICKET ID     : " << ticketId << "\n";
    std::cout << "  VEHICLE NO.   : " << vehicleNumber << "\n";
    std::cout << "  VEHICLE TYPE  : " << vehicleType << "\n";
    std::cout << "  SLOT NUMBER   : " << slotNumber << "\n";
    std::cout << "  ENTRY TIME    : " << formatEntryTime() << "\n";
    if (exitTime != 0) {
        std::cout << "  EXIT TIME     : " << formatExitTime() << "\n";
        std::cout << "  FEE           : Rs. " << std::fixed << std::setprecision(2) << fee << "\n";
    }
    Utility::printLine();
}

std::string ParkingTicket::toFileString() const {
    std::ostringstream oss;
    oss << ticketId << "|" << vehicleNumber << "|" << vehicleType << "|"
        << slotNumber << "|" << entryTime << "|" << exitTime << "|" << fee;
    return oss.str();
}

ParkingTicket ParkingTicket::fromFileString(const std::string& line) {
    auto parts = Utility::split(line, '|');
    ParkingTicket t;
    if (parts.size() < 7) return t; // malformed line -> return empty ticket, caller should check
    t.ticketId = parts[0];
    t.vehicleNumber = parts[1];
    t.vehicleType = parts[2];
    t.slotNumber = std::stoi(parts[3]);
    t.entryTime = static_cast<std::time_t>(std::stol(parts[4]));
    t.exitTime = static_cast<std::time_t>(std::stol(parts[5]));
    t.fee = std::stod(parts[6]);
    return t;
}
