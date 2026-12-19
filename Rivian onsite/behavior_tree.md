# Behavior Tree (BT): Adaptive Cruise Control

Code: [behavior_tree/bt_core.hpp](behavior_tree/bt_core.hpp) (BT library), [behavior_tree/main.cpp](behavior_tree/main.cpp) (ACC tree + loop)

## 1. The toy example: the same ACC, with 4 behaviors

| Behavior | When it runs |
|---|---|
| **EmergencyBrake** | The lead car is closer than 15 m. This is the highest priority. |
| **FollowLead** | ACC is engaged and a lead car is closer than 60 m. |
| **Cruise** | ACC is engaged and the road is open. |
| **DriverControl** | ACC is not engaged. This is the default. |

A BT has **no stored "current state"**. Every tick, the tree is re-evaluated from the root, and the
active behavior is simply **the first branch whose conditions pass**. Priority is the left-to-right order.

## 2. How the "states" (nodes) are defined in C++

Everything is a `Node` with one method, `Status tick()`. It returns `Success`, `Failure` or `Running`.

| Node type | Class | Role |
|---|---|---|
| Leaf | `Condition` | Asks a question such as "Gap critical?". It returns only Success or Failure. |
| Leaf | `Action` | Commands the car, e.g. "FullBrake". It can return `Running` across many ticks. |
| Composite | `Sequence` (→) | **AND**: it ticks children in order and stops at the first child that does not succeed. |
| Composite | `Fallback` / Selector (?) | **OR**: it tries children in priority order and stops at the first child that does not fail. |

The leaf logic is a lambda (`std::function`) that reads and writes a shared **Blackboard** struct
(gap, speeds, engaged flag). The blackboard is how nodes "talk" to each other.

## 3. How they interact

```
? ACC_Root                                   (Fallback: first non-Failure wins)
├── → EmergencyBrake : [GapCritical?]           → (FullBrake)
├── → FollowLead     : [Engaged?] [LeadClose?]  → (MatchLeadSpeed)
├── → Cruise         : [Engaged?]               → (HoldSetSpeed)
└── (DriverControl)                                always Success
```

Walkthrough of one tick when a lead car is 50 m ahead:
1. The root Fallback ticks **EmergencyBrake**. `GapCritical?` fails, so the Sequence fails and the Fallback moves on.
2. It ticks **FollowLead**. `Engaged?` succeeds, `LeadClose?` succeeds, and `MatchLeadSpeed` runs and returns `Running`.
3. The Fallback sees `Running`, stops and returns `Running`. Cruise and DriverControl are **not** ticked.

There are **no explicit transitions**. If the gap drops to 12 m on the next tick, EmergencyBrake simply
wins step 1 and preempts FollowLead. Switching behaviors is a side effect of re-evaluating
conditions in priority order.

## 4. How the BT is called and run

```cpp
Blackboard bb;
NodePtr root = buildAccTree(bb);   // build the tree once
while (running) {                  // e.g., a 100 ms control loop
    updateBlackboard(bb);          // 1) write fresh sensor data
    root->tick();                  // 2) tick the root; the status propagates back up
}
```

Build and run:
```
g++ -std=c++17 behavior_tree/main.cpp -o bt && ./bt
```

## FSM vs BT (the likely interview question)

| | FSM | Behavior Tree |
|---|---|---|
| Memory | Stores the current state | Stateless; re-evaluated from the root every tick |
| Transitions | Explicit, written in every state | Implicit, from priority order and conditions |
| Adding a behavior | Edit the transitions of other states (about N²) | Insert one subtree where its priority belongs |
| Reuse | Hard | Subtrees are modular and reusable |
| Verification | Easy to enumerate every state and transition | Harder to reason about exhaustively |
| Typical use | Mode management (ACC modes, gear, charging, door locks) | Task or decision logic (robotics, planners, Nav2, games) |

In practice they are often **combined**: an FSM handles high-level modes (OFF / STANDBY / ENGAGED), and a
BT decides what to do inside the ENGAGED mode.

Notes on this minimal implementation:
- The composites are **reactive** (memoryless). They restart from the first child every tick, so
  higher-priority branches can always preempt. Real libraries (BehaviorTree.CPP) also offer
  `SequenceWithMemory` and `halt()` to cleanly stop a preempted `Running` action.
- Decorators (Inverter, Retry, Timeout) are the other common node type, and they are omitted here for brevity.
