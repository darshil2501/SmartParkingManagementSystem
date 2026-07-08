# Class Diagram (Textual)

```
                     ┌───────────────┐
                     │    Vehicle    │
                     ├───────────────┤
                     │ #vehicleNumber│
                     │ #ownerType    │
                     ├───────────────┤
                     │ +getVehicleType()      virtual │
                     │ +getFirstHourRate()    virtual │
                     │ +getPerHourRate()      virtual │
                     └───────┬───────┘
              ┌──────────────┼──────────────┐
              │              │              │
        ┌─────▼────┐   ┌─────▼────┐   ┌─────▼─────┐
        │   Bike   │   │    Car   │   │   Truck   │
        └──────────┘   └──────────┘   └───────────┘

┌────────────────┐      ┌──────────────────┐      ┌────────────────┐
│  ParkingSlot    │      │  ParkingTicket    │      │  FeeCalculator  │
├────────────────┤      ├──────────────────┤      ├────────────────┤
│ -slotNumber     │      │ -ticketId         │      │ (namespace)     │
│ -category       │      │ -vehicleNumber    │      │ +calculateFee() │
│ -occupied       │      │ -entryTime/ exit  │      └────────────────┘
│ -occupiedBy     │      │ -fee              │
└────────────────┘      └──────────────────┘

                ┌─────────────────────────┐
                │      ParkingManager      │  (Orchestrator)
                ├─────────────────────────┤
                │ -slots: vector<ParkingSlot>          │
                │ -parkedVehicles: unordered_map<...>  │
                │ -fileManager: FileManager&           │
                ├─────────────────────────┤
                │ +vehicleEntry()          │
                │ +vehicleExit()           │
                │ +printParkingStatus()    │
                │ +searchVehicle()         │
                └───────────┬─────────────┘
                            │ uses
                ┌───────────▼─────────────┐
                │      FileManager         │
                ├─────────────────────────┤
                │ +loadSlots() / saveSlots()          │
                │ +loadParkedVehicles() / save...()   │
                │ +appendToHistory() / loadHistory()  │
                │ +loadRevenue() / saveRevenue()      │
                └─────────────────────────┘

                ┌─────────────────────────┐
                │          Admin           │
                ├─────────────────────────┤
                │ -fileManager: FileManager&│
                │ -loggedIn: bool           │
                ├─────────────────────────┤
                │ +login() / logout()       │
                │ +changePassword()         │
                └─────────────────────────┘
```

## Relationships

- **Inheritance**: `Car`, `Bike`, `Truck` → `Vehicle`
- **Composition**: `ParkingManager` owns its `vector<ParkingSlot>` and `unordered_map<string, ParkingTicket>` — they cannot exist meaningfully outside a `ParkingManager`'s lifetime.
- **Association**: `ParkingManager` and `Admin` both hold a reference to a shared `FileManager` — they use it but do not own its lifetime.
- **Aggregation**: `ParkingTicket` references a vehicle number and type but does not own a `Vehicle` object directly (avoids tight coupling and simplifies file serialization).
