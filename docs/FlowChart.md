# System Workflows

## Vehicle Entry Flow

```
Start
  │
  ▼
Enter Vehicle Number
  │
  ▼
Validate Number Plate Format ──(invalid)──► Show Error ──► End
  │ (valid)
  ▼
Check Duplicate (already parked?) ──(yes)──► Show Error ──► End
  │ (no)
  ▼
Select Vehicle Type (Bike/Car/Truck)
  │
  ▼
Find Free Slot for Category ──(none free)──► Show "Lot Full" Error ──► End
  │ (found)
  ▼
Capture Entry Time (chrono)
  │
  ▼
Generate Unique Ticket ID
  │
  ▼
Mark Slot OCCUPIED
  │
  ▼
Save Slots + Save Parked Vehicles (write-through to disk)
  │
  ▼
Display Ticket to User
  │
  ▼
End
```

## Vehicle Exit Flow

```
Start
  │
  ▼
Enter Vehicle Number
  │
  ▼
Search in Active Parked Map ──(not found)──► Show Error ──► End
  │ (found)
  ▼
Capture Exit Time (chrono)
  │
  ▼
Calculate Duration = Exit - Entry
  │
  ▼
Calculate Fee (first hour flat + ceil(remaining hours) × rate)
  │
  ▼
Free the Slot
  │
  ▼
Remove from Active Map, Append to History
  │
  ▼
Update Total Revenue
  │
  ▼
Save Slots + Save Parked Vehicles + Save History + Save Revenue
  │
  ▼
Display Final Bill
  │
  ▼
End
```
