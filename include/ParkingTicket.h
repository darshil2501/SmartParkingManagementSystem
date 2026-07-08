#ifndef PARKINGTICKET_H
#define PARKINGTICKET_H

#include <string>
#include <ctime>

class ParkingTicket {
private:
    std::string ticketId;
    std::string vehicleNumber;
    std::string vehicleType;
    int slotNumber;
    std::time_t entryTime;
    std::time_t exitTime;   // 0 until vehicle exits
    double fee;             // 0 until vehicle exits

public:
    ParkingTicket();
    ParkingTicket(const std::string& ticketId, const std::string& vehicleNumber,
                  const std::string& vehicleType, int slotNumber, std::time_t entryTime);

    // Accessors
    std::string getTicketId() const;
    std::string getVehicleNumber() const;
    std::string getVehicleType() const;
    int getSlotNumber() const;
    std::time_t getEntryTime() const;
    std::time_t getExitTime() const;
    double getFee() const;

    // Mutators (used at exit time)
    void setExitTime(std::time_t t);
    void setFee(double amount);

    // Display helpers
    std::string formatEntryTime() const;
    std::string formatExitTime() const;
    void printTicket() const;

    // Serialization for file storage: pipe-delimited line
    std::string toFileString() const;
    static ParkingTicket fromFileString(const std::string& line);
};

#endif
