# Finite State Machine (FSM): Adaptive Cruise Control

Code: [fsm_example/acc_fsm.hpp](fsm_example/acc_fsm.hpp), [fsm_example/main.cpp](fsm_example/main.cpp)

## 1. The toy example: ACC with 4 states

| State | Meaning |
|---|---|
| **OFF** | ACC is powered down. The driver drives. |
| **STANDBY** | ACC is armed but not controlling. It waits for SET. |
| **CRUISING** | ACC holds the driver's set speed on an open road. |
| **FOLLOWING** | A slower car is ahead. ACC matches its speed and keeps a gap. |

The system is **always in exactly one state**. Only the active state's logic runs.

## 2. How the states are defined in C++

The code uses the **State pattern**, which has four parts:

1. **`enum class StateId`**: one ID per state. It is cheap to compare, log and return.
2. **`class State` (abstract)**: the shared interface. Every state has three hooks:
   - `onEnter()`: runs once when the machine enters the state (e.g., grab the throttle actuator)
   - `update(inputs) -> StateId`: runs every cycle. It does the state's work and **returns the next state**.
   - `onExit()`: runs once when the machine leaves the state (e.g., release the actuator)
3. **Concrete classes**: `OffState`, `StandbyState`, `CruisingState` and `FollowingState` each override `update()`.
4. **`struct VehicleInputs`**: the sensor and driver data that every state reads.

A state never holds a pointer to another state. It only returns a `StateId`, so the states stay decoupled.

## 3. How the states interact (transitions)

```
           accButton            SET && !brake            lead && gap<60
   OFF  ─────────────► STANDBY ───────────────► CRUISING ──────────────► FOLLOWING
        ◄─────────────         ◄─── brake ────           ◄──────────────
           accButton                                     lead gone || gap>80

   brake     : CRUISING/FOLLOWING ──► STANDBY
   accButton : any ON state       ──► OFF
```

| From | Condition (checked in priority order) | To |
|---|---|---|
| OFF | `accButton` | STANDBY |
| STANDBY | `accButton` | OFF |
| STANDBY | `setButton && !brakePedal` | CRUISING |
| CRUISING / FOLLOWING | `accButton` | OFF |
| CRUISING / FOLLOWING | `brakePedal` | STANDBY |
| CRUISING | `leadDetected && gap < 60` | FOLLOWING |
| FOLLOWING | `!leadDetected \|\| gap > 80` | CRUISING |

Key points:
- **The order of the `if` checks is the priority.** Safety and driver override (OFF, brake) come first.
- **Hysteresis**: the car enters FOLLOWING below 60 m but leaves only above 80 m. Without this gap, the state would flicker when the distance is about 60 m.
- The transition logic lives **inside each state**. The machine itself does not know the rules.

## 4. How the FSM is called and run

```cpp
AccFsm fsm;                         // builds the 4 states, enters OFF
while (running) {                   // e.g., a 100 ms control loop
    VehicleInputs in = readSensors();
    fsm.step(in);                   // one cycle
}
```

`AccFsm::step()` does the following:
1. It calls `current->update(in)`, and the active state returns the next `StateId`.
2. If the ID is the same as the current one, nothing else happens.
3. If it is different, the machine calls `current->onExit()`, switches `current_`, then calls `new->onEnter()`.

Build and run:
```
g++ -std=c++17 fsm_example/main.cpp -o fsm && ./fsm
```

## Interview talking points
- **Pros**: predictable, easy to verify and test, and maps cleanly to safety requirements (ISO 26262 likes explicit states).
- **Cons**: the number of transitions grows about N², and adding a state means editing other states. A fix for this is a **hierarchical FSM** (e.g., an `ON` superstate that owns the "brake → STANDBY" and "button → OFF" rules once).
- **Alternative implementation**: `enum` + `switch` in one function. It is simpler and has no heap or virtuals, so it is common in embedded or MISRA code. The State pattern scales better.
