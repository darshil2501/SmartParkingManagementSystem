# Smart Parking Management System

A terminal-based Smart Parking Management System built in modern C++17, simulating real-world parking lot operations — slot allocation, ticketing, fee calculation, revenue tracking, and persistent file-based storage. Built to demonstrate strong Object-Oriented Programming fundamentals with a clean, modular, production-style architecture.

## Features

- **Vehicle Entry & Exit** — automatic slot allocation based on vehicle category (Bike / Car / Truck)
- **Dynamic Fee Calculation** — first-hour flat rate + per-hour billing with partial-hour rounding, exactly like real parking lots
- **Digital Ticketing** — unique ticket ID, entry/exit timestamps, and computed fee on every transaction
- **Persistent Storage** — all data survives program restarts and crashes via write-through file persistence (no database required)
- **Admin Panel** — password-protected access to revenue reports, live parking status, and full history
- **Vehicle Search** — look up any vehicle by number, whether currently parked or in history
- **Input Validation** — rejects duplicate entries, malformed number plates, and exit requests for unparked vehicles
- **Exception Safety** — the system never crashes; all runtime errors are caught and handled gracefully

## Technologies

| Category | Details |
|---|---|
| Language | C++17 |
| Compiler | g++ |
| Paradigm | Object-Oriented Programming |
| Storage | Flat-file persistence (`fstream`) |
| STL Used | `vector`, `unordered_map`, `string`, `chrono`, `algorithm`, `sstream` |
| Build | Single Makefile / direct g++ compilation |
| OS | Cross-platform (developed on Windows, POSIX-compatible) |

## OOP Concepts Demonstrated

- **Encapsulation** — private state with controlled access in every class
- **Inheritance** — `Car`, `Bike`, `Truck` derive from a common `Vehicle` base
- **Runtime Polymorphism** — virtual dispatch resolves the correct fee rate per vehicle type at runtime
- **Abstraction** — header/implementation separation across every module
- **RAII & Smart Pointers** — `unique_ptr` for safe, automatic vehicle object lifetime management
- **Const Correctness** — read-only methods marked `const` throughout
- **Pass by Reference** — used consistently to avoid unnecessary copies
- **Namespaces** — utility and fee-calculation logic scoped to avoid pollution

## Folder Structure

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
└── screenshots/      # Terminal screenshots for the README
```

## Installation

```bash
git clone https://github.com/<your-username>/SmartParkingManagementSystem.git
cd SmartParkingManagementSystem
```

## Compilation

```bash
g++ -std=c++17 -Wall -Iinclude main.cpp src/*.cpp -o parking_system
```

## Execution

```bash
./parking_system        # Linux / macOS
parking_system.exe      # Windows
```

Default admin password: `admin123` (change it immediately via the Admin Menu after first login).

## Sample Menu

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
```

## Fee Structure

| Vehicle | First Hour | Per Additional Hour (rounded up) |
|---|---|---|
| Bike | ₹20 | ₹10 |
| Car | ₹40 | ₹20 |
| Truck | ₹60 | ₹30 |

## Future Improvements

- Multi-floor parking support
- Reservation / pre-booking system
- SQLite-backed persistence layer
- REST API wrapper for a future web dashboard
- Unit test suite with Google Test

## License

This project is licensed under the MIT License — see [LICENSE](LICENSE) for details.

## Author

Darshil — Computer Engineering Student, Dhirubhai Ambani University
