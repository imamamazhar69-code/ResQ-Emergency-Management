# ResQ — Emergency & Ambulance Management System

A mobile-sized desktop prototype built with **C++17** and **Qt Widgets** for managing emergency calls, ambulance dispatch, active incident workflows, fleet readiness, and hospital ER capacity.

## Screens & Features

1. **Splash Screen** — Branded launch screen that automatically transitions to sign-in.
2. **Staff Login** — Role picker (`Dispatcher`, `Driver`, `Paramedic`, `ER desk`) with a 4-digit PIN keypad (demo PIN: `1234`).
3. **Control Room Dashboard** — Live summary of emergencies, average response time, available units, free ER beds, quick actions, alerts needing attention, and recent incidents.
4. **New Emergency Intake** — Caller details, location, incident type, severity selector (`P1 Critical`, `P2 Serious`, `P3 Minor`), patient count, consciousness/breathing checks (automatically escalates to `P1` if unconscious or not breathing normally), and notes.
5. **Smart Dispatch** — Sorts ambulances by ETA and recommends the fastest available unit (preferring `ALS` units for `P1` emergencies).
6. **Active Incidents** — Tracks each case through the full lifecycle:
   `Waiting → Dispatched → En route → On scene → Transporting → At hospital → Closed`
   and keeps assigned ambulance status automatically synchronized.
7. **Ambulance Fleet** — Monitors unit status, crew, fuel, and oxygen levels with low-oxygen safety checks before returning out-of-service units to active duty.
8. **Hospitals & ER Beds** — Displays hospital status (`Accepting`, `Busy`, `Diverting`), distance/ETA, available ER beds, specialities, and one-tap pre-alerts for active cases.

## Tech Stack

- **Language:** C++17
- **Framework:** Qt Widgets (`core`, `gui`, `widgets`)
- **Build System:** qmake (`ResQ.pro`)

## Getting Started

### Build with Qt Creator
1. Open `ResQ.pro` in **Qt Creator**.
2. Select a Qt 5 or Qt 6 desktop kit.
3. Build and run the project.

### Build from the Command Line
```bash
qmake ResQ.pro
make        # or nmake / mingw32-make on Windows
./ResQ      # or ResQ.exe on Windows
```

### Demo Credentials
- **Demo PIN:** `1234` (works for any selected staff role)

## Project Structure

```text
ResQ/
├── ResQ.pro     # qmake project configuration
├── main.cpp     # Full Qt Widgets UI and application logic
├── .gitignore   # Excludes Qt build artifacts and binaries
└── README.md    # Project documentation
```

## Team Members

| Name | Registration Number |
| --- | --- |
| Hania Khalid | `260201077` |
| Fatima Faheem | `260201070` |
| Imama Mazhar | `260201047` |

## Notes

This prototype uses preloaded sample data in memory to demonstrate end-to-end emergency dispatch workflows.
