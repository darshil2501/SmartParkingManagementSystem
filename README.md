# 🚗 Smart Parking Management System

<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-17-00599C?style=flat-square&logo=cplusplus" alt="C++17">
  <img src="https://img.shields.io/badge/Platform-Cross--Platform-brightgreen?style=flat-square" alt="Platform">
  <img src="https://img.shields.io/badge/License-MIT-yellow?style=flat-square" alt="License">
  <img src="https://img.shields.io/badge/Build-Passing-success?style=flat-square" alt="Build">
  <img src="https://img.shields.io/badge/No%20Database-Flat%20Files-orange?style=flat-square" alt="No Database">
</p>

<p align="center">
  A terminal-based Smart Parking Management System built in modern C++17 — simulating real-world parking lot operations including automatic slot allocation, digital ticketing, dynamic fee billing, and persistent storage, all without a GUI, database, or external library.
</p>

---

## 📋 Table of Contents

- [Features](#-features)
- [Demo](#-demo)
- [Technologies](#-technologies)
- [OOP Concepts Demonstrated](#-oop-concepts-demonstrated)
- [Folder Structure](#-folder-structure)
- [Installation](#-installation)
- [Compilation](#-compilation)
- [Execution](#-execution)
- [Fee Structure](#-fee-structure)
- [Documentation](#-documentation)
- [Future Improvements](#-future-improvements)
- [License](#-license)
- [Author](#-author)

---

## ✨ Features

- 🚙 **Vehicle Entry & Exit** — automatic slot allocation by category (Bike / Car / Truck)
- 💰 **Dynamic Fee Calculation** — first-hour flat rate + per-hour billing with real-world partial-hour rounding
- 🎫 **Digital Ticketing** — unique ticket ID with entry/exit timestamps and computed fee
- 💾 **Persistent Storage** — write-through file persistence; data survives crashes and restarts, no database required
- 🔐 **Admin Panel** — password-protected access to revenue reports, live status, and full history
- 🔍 **Vehicle Search** — look up any vehicle by number, active or historical
- ✅ **Input Validation** — rejects duplicates, malformed plates, and invalid exits
- 🛡️ **Exception Safety** — the system never crashes; all runtime errors are caught gracefully

## 🎬 Demo

```
================================
     SMART PARKING SYSTEM
================================
1. Vehicle Entry
2. Vehicle Exit
3. Search Vehicle
4. Parking Status
5. Parking History
6. Revenue
7. Admin Login
8. Exit
================================
Enter choice: 1

================================
   VEHICLE ENTRY
================================
Enter Vehicle Number: GJ03AB1234
Select Vehicle Type:
  1. Bike
  2. Car
  3. Truck
Enter choice: 2

[SUCCESS] Vehicle parked successfully!
--------------------------------
  TICKET ID     : TKT00001
  VEHICLE NO.   : GJ03AB1234
  VEHICLE TYPE  : Car
  SLOT NUMBER   : 6
  ENTRY TIME    : 08-Jul-2026 10:00 AM
--------------------------------
```

> 📸 More screenshots available in [`/screenshots`](./screenshots)

## 🛠 Technologies

| Category | Details |
|---|---|
| Language | C++17 |
| Compiler | g++ (GCC / MinGW) |
| Paradigm | Object-Oriented Programming |
| Storage | Flat-file persistence (`fstream`) |
| STL Used | `vector`, `unordered_map`, `string`, `chrono`, `algorithm`, `sstream` |
| Build | Direct g++ compilation, no build system dependency |
| OS Support | Windows, Linux, macOS |

## 🧩 OOP Concepts Demonstrated

| Concept | Where |
|---|---|
| **Encapsulation** | Private state with controlled access in every class |
| **Inheritance** | `Car`, `Bike`, `Truck` derive from a common `Vehicle` base |
| **Runtime Polymorphism** | Virtual dispatch resolves the correct fee rate per vehicle type at runtime |
| **Abstraction** | Header/implementation separation across every module |
| **RAII / Smart Pointers** | `unique_ptr` manages vehicle object lifetime safely |
| **Const Correctness** | Read-only methods marked `const` throughout |
| **Pass by Reference** | Used consistently to avoid unnecessary copies |
| **Namespaces** | Utility and fee-calculation logic scoped to avoid pollution |

## 📁 Folder Structure

```
SmartParkingManagementSystem/
├── README.md
├── .gitignore
├── LICENSE
├── main.cpp
├── include/          # Class declarations (.h)
├── src/              # Class implementations (.cpp)
├── data/             # Runtime-generated persistent storage (.txt)
├── docs/             # Design documentation & diagrams
└── screenshots/      # Terminal screenshots
```

## ⚙️ Installation

```bash
git clone https://github.com/darshil2501/SmartParkingManagementSystem.git
cd SmartParkingManagementSystem
```

## 🔨 Compilation

```bash
g++ -std=c++17 -Wall -Iinclude main.cpp src/*.cpp -o parking_system
```

> **Windows (cmd) users:** if wildcard expansion doesn't work, list each `.cpp` file explicitly:
> ```bash
> g++ -std=c++17 -Wall -Iinclude main.cpp src/Vehicle.cpp src/Car.cpp src/Bike.cpp src/Truck.cpp src/ParkingSlot.cpp src/ParkingTicket.cpp src/ParkingManager.cpp src/FileManager.cpp src/FeeCalculator.cpp src/Admin.cpp src/Utility.cpp -o parking_system.exe
> ```

## ▶️ Execution

```bash
./parking_system        # Linux / macOS
parking_system.exe      # Windows
```

> Default admin password: `admin123` — change it via the Admin Menu after first login.

## 💵 Fee Structure

| Vehicle | First Hour | Per Additional Hour (rounded up) |
|---|---|---|
| 🏍️ Bike | ₹20 | ₹10 |
| 🚗 Car | ₹40 | ₹20 |
| 🚛 Truck | ₹60 | ₹30 |

## 📚 Documentation

Detailed design docs live in [`/docs`](./docs):
- [Class Diagram](./docs/ClassDiagram.md)
- [Flow Chart](./docs/FlowChart.md)
- [Design Explanation](./docs/DesignExplanation.md)
- [Project Report](./docs/ProjectReport.md)

## 🚀 Future Improvements

- [ ] Multi-floor parking support
- [ ] Reservation / pre-booking system
- [ ] SQLite-backed persistence layer
- [ ] REST API wrapper for a web dashboard
- [ ] Unit test suite with Google Test

## 📄 License

This project is licensed under the MIT License — see [LICENSE](LICENSE) for details.

## 👤 Author

**Darshil**
Computer Engineering Student, Dhirubhai Ambani University

<p align="left">
  <a href="https://github.com/darshil2501"><img src="https://img.shields.io/badge/GitHub-darshil2501-181717?style=flat-square&logo=github" alt="GitHub"></a>
</p>
