# Design Explanation

## Why this architecture?

The project separates concerns into distinct classes, each with a single responsibility:

| Class | Responsibility |
|---|---|
| `Vehicle` (+ `Car`/`Bike`/`Truck`) | Represents a vehicle and its own fee-rate data. Demonstrates inheritance and runtime polymorphism. |
| `ParkingSlot` | Represents one physical slot and its occupancy state. |
| `ParkingTicket` | A data-holder for a single parking transaction (composition, not behavior-heavy). |
| `FeeCalculator` | Pure, stateless billing logic — isolated so pricing rules can change independently. |
| `FileManager` | The only class that touches `fstream` directly — centralizes all persistence. |
| `ParkingManager` | The orchestrator — coordinates slots, tickets, fees, and file I/O without doing any of those jobs itself. |
| `Admin` | A separate actor with its own responsibilities (auth, password management) — unrelated to core parking logic. |
| `Utility` | Stateless helper functions shared across the codebase (namespace, not a class — no state to encapsulate). |

## Key Design Decisions

**1. `Vehicle` is a regular base class, not a pure abstract class.**
This allows a generic/default vehicle rate to exist as a meaningful fallback rather than forcing every possible vehicle type to be fully known ahead of time. Runtime polymorphism, inheritance, and virtual dispatch are all still fully demonstrated — the only difference is that `Vehicle` *could* be instantiated directly (though the application logic never actually does this).

**2. Write-through persistence instead of "save on exit."**
Every mutating operation (entry, exit, password change) immediately writes to disk. This means a power failure or crash loses at most the single in-progress operation — never the full session's data. This is a deliberate trade-off: slightly more disk I/O per operation, in exchange for near-zero data loss risk. Given this system's small dataset size, the I/O cost is negligible.

**3. `unordered_map<string, ParkingTicket>` for active vehicles.**
Lookup by vehicle number happens on every exit and search — O(1) average-case lookup is significantly better than scanning a vector, especially as the number of parked vehicles grows.

**4. `vector<ParkingSlot>` for slots.**
Slots are few (a handful to a few hundred in a real lot), iterated over often for status display, and rarely searched by anything other than "first free slot of category X" — a vector with a linear scan is simple, cache-friendly, and appropriate here. Using a more complex structure would be premature optimization.

**5. Pipe-delimited flat files instead of CSV or JSON.**
No external libraries are allowed, and writing a full CSV/JSON parser by hand would add complexity without real benefit at this scale. A simple, well-documented delimiter format keeps `FileManager` easy to read, debug, and extend.

**6. Exception handling in `main()`, not scattered everywhere.**
Input validation (bad menu choice, bad vehicle format) is handled with normal control flow and clear error messages, since these are expected user-facing conditions — not truly exceptional. A `try/catch` wraps the main loop as a final safety net against anything unexpected, satisfying the "never crash" requirement without over-engineering exception usage into every function.

## Limitations (openly documented)

- Admin password is stored in plaintext in `admin.txt` — acceptable for a terminal learning project, but would need hashing (e.g. bcrypt) in any real deployment.
- No concurrent access support — this is a single-user, single-process terminal application.
- No multi-floor / multi-lot support in this version (listed as a future improvement).
