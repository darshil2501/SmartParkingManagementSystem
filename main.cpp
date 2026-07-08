#include <iostream>
#include <memory>
#include <limits>
#include "ParkingManager.h"
#include "FileManager.h"
#include "Admin.h"
#include "Vehicle.h"
#include "Car.h"
#include "Bike.h"
#include "Truck.h"
#include "Utility.h"

namespace {
    const int TOTAL_BIKE_SLOTS = 5;
    const int TOTAL_CAR_SLOTS = 5;
    const int TOTAL_TRUCK_SLOTS = 3;
}

std::unique_ptr<Vehicle> createVehicle(const std::string& type, const std::string& number) {
    if (type == "1") return std::make_unique<Bike>(number);
    if (type == "2") return std::make_unique<Car>(number);
    if (type == "3") return std::make_unique<Truck>(number);
    return nullptr;
}

std::string readVehicleNumber(const std::string& prompt) {
    std::string number;
    std::cout << prompt;
    std::cin >> number;
    return Utility::toUpper(Utility::trim(number));
}

void handleVehicleEntry(ParkingManager& manager) {
    Utility::printHeader("VEHICLE ENTRY");
    std::string number = readVehicleNumber("Enter Vehicle Number (e.g. GJ03AB1234): ");

    std::cout << "Select Vehicle Type:\n";
    std::cout << "  1. Bike\n  2. Car\n  3. Truck\n";
    int choice = Utility::readIntInRange("Enter choice: ", 1, 3);

    auto vehicle = createVehicle(std::to_string(choice), number);
    if (!vehicle) {
        std::cout << "[ERROR] Invalid vehicle type selected.\n";
        return;
    }

    manager.vehicleEntry(number, std::move(vehicle));
}

void handleVehicleExit(ParkingManager& manager) {
    Utility::printHeader("VEHICLE EXIT");
    std::string number = readVehicleNumber("Enter Vehicle Number: ");

    ParkingTicket completed;
    if (manager.vehicleExit(number, completed)) {
        std::cout << "\n[SUCCESS] Vehicle exited. Final Bill:\n";
        completed.printTicket();
    }
}

void handleSearch(ParkingManager& manager) {
    Utility::printHeader("SEARCH VEHICLE");
    std::string number = readVehicleNumber("Enter Vehicle Number: ");
    manager.searchVehicle(number);
}

void handleAdminMenu(ParkingManager& manager, Admin& admin) {
    Utility::printHeader("ADMIN LOGIN");
    std::string password;
    std::cout << "Enter Admin Password: ";
    std::cin >> password;

    if (!admin.login(password)) {
        std::cout << "[ERROR] Incorrect password.\n";
        return;
    }

    bool inAdminMenu = true;
    while (inAdminMenu) {
        std::cout << "\n================================\n";
        std::cout << "        ADMIN MENU\n";
        std::cout << "================================\n";
        std::cout << "1. View Revenue\n";
        std::cout << "2. View Parking Status\n";
        std::cout << "3. View Parking History\n";
        std::cout << "4. Change Password\n";
        std::cout << "5. Logout\n";
        std::cout << "================================\n";
        int choice = Utility::readIntInRange("Enter choice: ", 1, 5);

        switch (choice) {
            case 1: manager.printRevenue(); break;
            case 2: manager.printParkingStatus(); break;
            case 3: manager.printHistory(); break;
            case 4: {
                std::string oldPass, newPass;
                std::cout << "Enter current password: ";
                std::cin >> oldPass;
                std::cout << "Enter new password: ";
                std::cin >> newPass;
                if (admin.changePassword(oldPass, newPass)) {
                    std::cout << "[SUCCESS] Password changed.\n";
                } else {
                    std::cout << "[ERROR] Current password incorrect.\n";
                }
                break;
            }
            case 5:
                admin.logout();
                inAdminMenu = false;
                std::cout << "Logged out.\n";
                break;
        }
    }
}

int main() {
    FileManager fileManager("data");
    ParkingManager manager(fileManager, TOTAL_BIKE_SLOTS, TOTAL_CAR_SLOTS, TOTAL_TRUCK_SLOTS);
    manager.loadState();
    Admin admin(fileManager);

    bool running = true;
    while (running) {
        std::cout << "\n================================\n";
        std::cout << "     SMART PARKING SYSTEM\n";
        std::cout << "================================\n";
        std::cout << "1. Vehicle Entry\n";
        std::cout << "2. Vehicle Exit\n";
        std::cout << "3. Search Vehicle\n";
        std::cout << "4. Parking Status\n";
        std::cout << "5. Parking History\n";
        std::cout << "6. Revenue\n";
        std::cout << "7. Admin Login\n";
        std::cout << "8. Exit\n";
        std::cout << "================================\n";

        int choice = Utility::readIntInRange("Enter choice: ", 1, 8);

        try {
            switch (choice) {
                case 1: handleVehicleEntry(manager); break;
                case 2: handleVehicleExit(manager); break;
                case 3: handleSearch(manager); break;
                case 4: manager.printParkingStatus(); break;
                case 5: manager.printHistory(); break;
                case 6: manager.printRevenue(); break;
                case 7: handleAdminMenu(manager, admin); break;
                case 8:
                    std::cout << "\nThank you for using Smart Parking System. Goodbye!\n";
                    running = false;
                    break;
            }
        } catch (const std::exception& e) {
            std::cout << "[FATAL ERROR CAUGHT] " << e.what() << "\n";
            std::cout << "The system recovered and will continue running.\n";
        }
    }

    return 0;
}
