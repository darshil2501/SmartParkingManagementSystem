# Project Report — Smart Parking Management System

## Objective
Simulate a real-world parking management system entirely in the terminal using C++17, demonstrating strong Object-Oriented Programming design, STL usage, and file-based persistence — without any GUI, database, or external library.

## Scope
- Vehicle entry/exit lifecycle with automatic slot allocation
- Dynamic, vehicle-type-based fee calculation with real-world partial-hour rounding
- Persistent, crash-safe storage using flat files
- Admin authentication and reporting (revenue, history, live status)
- Input validation covering duplicate entries, malformed plates, full lots, and missing records

## Technology Stack
- **Language:** C++17
- **Compiler:** g++ (GCC)
- **STL Containers Used:** `vector`, `unordered_map`, `string`
- **STL Utilities Used:** `<chrono>`/`<ctime>` for timestamps, `<algorithm>` where applicable, `<sstream>` for serialization, `<iomanip>` for formatted output
- **Persistence:** `<fstream>`-based flat files, pipe-delimited

## Test Summary

| Test Case | Expected Output | Actual Output | Result |
|---|---|---|---|
| Vehicle Entry (valid Car) | Slot allocated, ticket generated | Slot 6 allocated, TKT00001 generated | PASS |
| Duplicate Vehicle Entry | Rejected with error | "[ERROR] Vehicle already parked" | PASS |
| Invalid Plate Format | Rejected with error | "[ERROR] Invalid vehicle number format" | PASS |
| Vehicle Exit (valid) | Duration + fee calculated, slot freed | Fee Rs.40.00 for <1hr Car, slot freed | PASS |
| Exit for Unparked Vehicle | Rejected with error | "[ERROR] Vehicle not found in parking lot" | PASS |
| Parking Lot Full (category) | Entry rejected | "[ERROR] No free slots available for category: Bike" | PASS |
| Search — Parked Vehicle | Found, ticket displayed | Ticket displayed correctly | PASS |
| Search — Historical Vehicle | Found in history | Historical record displayed | PASS |
| Search — Unknown Vehicle | Not found message | "[NOT FOUND]" message shown | PASS |
| Admin Login (correct password) | Access granted | Admin menu displayed | PASS |
| Admin Login (incorrect password) | Access denied | "[ERROR] Incorrect password" | PASS |
| Data Persistence Across Restart | State identical after relaunch | Confirmed identical slot/ticket state | PASS |
| Revenue Accumulation | Running total updates correctly | Rs.40.00 recorded after one transaction | PASS |

## Conclusion
All core modules (Vehicle, Parking, Ticket, Fee, Admin, Report) were implemented, tested, and verified against real-world parking scenarios. The system compiles cleanly with `-Wall` and zero warnings, handles all specified edge cases gracefully, and persists data reliably across restarts — meeting all stated project requirements.
