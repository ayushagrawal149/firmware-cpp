#pragma once
#include <array>    // fixed-size table that owns the 4 state objects
#include <iostream> // logging transitions
#include <memory>   // std::unique_ptr for polymorphic states

// ---------------------------------------------------------------------------
// 1. INPUTS: everything the FSM reads each control cycle (sensors + driver)
// ---------------------------------------------------------------------------
struct VehicleInputs {
    bool   accButton    = false; // driver pressed ACC ON/OFF this cycle (edge event)
    bool   setButton    = false; // driver pressed SET to engage at current speed
    bool   brakePedal   = false; // driver touched brake -> ACC must disengage
    bool   leadDetected = false; // radar sees a vehicle ahead in our lane
    double gapMeters    = 999.0; // distance to that lead vehicle
};

// ---------------------------------------------------------------------------
// 2. STATE IDS: one enum value per state (cheap to compare, log, and return)
// ---------------------------------------------------------------------------
enum class StateId { Off, Standby, Cruising, Following, Count }; // Count = number of states

inline const char* toString(StateId s) {                 // pretty name for logs
    static const char* names[] = {"OFF", "STANDBY", "CRUISING", "FOLLOWING"};
    return names[static_cast<int>(s)];                   // enum value -> array index
}

constexpr double kFollowEnterGap = 60.0; // switch to FOLLOWING when lead closer than this
constexpr double kFollowExitGap  = 80.0; // go back to CRUISING only past this (hysteresis, avoids flicker)

// ---------------------------------------------------------------------------
// 3. STATE INTERFACE: every state implements the same 3 hooks
// ---------------------------------------------------------------------------
class State {
public:
    virtual ~State() = default;                              // safe delete through base pointer
    virtual StateId id() const = 0;                          // which state am I
    virtual void onEnter() {}                                // runs once when state becomes active
    virtual StateId update(const VehicleInputs& in) = 0;     // runs every cycle; returns NEXT state
    virtual void onExit() {}                                 // runs once when leaving the state
};

// ---------------------------------------------------------------------------
// 4. CONCRETE STATES: each owns its own behavior + its own outgoing transitions
// ---------------------------------------------------------------------------
class OffState : public State {
public:
    StateId id() const override { return StateId::Off; }
    void onEnter() override { std::cout << "    ACC system powered down\n"; }
    StateId update(const VehicleInputs& in) override {
        if (in.accButton) return StateId::Standby;           // ON pressed -> armed, not controlling yet
        return StateId::Off;                                 // otherwise stay off
    }
};

class StandbyState : public State {
public:
    StateId id() const override { return StateId::Standby; }
    void onEnter() override { std::cout << "    ACC armed, driver controls speed\n"; }
    StateId update(const VehicleInputs& in) override {
        if (in.accButton) return StateId::Off;                        // OFF pressed -> power down
        if (in.setButton && !in.brakePedal) return StateId::Cruising; // SET (no brake) -> engage
        return StateId::Standby;                                      // keep waiting
    }
};

class CruisingState : public State {
public:
    StateId id() const override { return StateId::Cruising; }
    void onEnter() override { std::cout << "    Holding driver's set speed\n"; }
    StateId update(const VehicleInputs& in) override {
        if (in.accButton)  return StateId::Off;                       // OFF has top priority
        if (in.brakePedal) return StateId::Standby;                   // driver override -> disengage
        if (in.leadDetected && in.gapMeters < kFollowEnterGap)
            return StateId::Following;                                // slower car ahead -> follow it
        return StateId::Cruising;                                     // road clear -> keep cruising
    }
};

class FollowingState : public State {
public:
    StateId id() const override { return StateId::Following; }
    void onEnter() override { std::cout << "    Matching lead vehicle speed, keeping gap\n"; }
    StateId update(const VehicleInputs& in) override {
        if (in.accButton)  return StateId::Off;                       // OFF has top priority
        if (in.brakePedal) return StateId::Standby;                   // driver override -> disengage
        if (!in.leadDetected || in.gapMeters > kFollowExitGap)
            return StateId::Cruising;                                 // lead gone/far -> resume set speed
        return StateId::Following;                                    // keep following
    }
    void onExit() override { std::cout << "    Released lead vehicle\n"; }
};

// ---------------------------------------------------------------------------
// 5. THE MACHINE: owns all states, tracks the current one, performs transitions
// ---------------------------------------------------------------------------
class AccFsm {
public:
    AccFsm() {
        states_[idx(StateId::Off)]       = std::make_unique<OffState>();       // build each state once
        states_[idx(StateId::Standby)]   = std::make_unique<StandbyState>();
        states_[idx(StateId::Cruising)]  = std::make_unique<CruisingState>();
        states_[idx(StateId::Following)] = std::make_unique<FollowingState>();
        current_ = StateId::Off;                                               // initial state
        get(current_).onEnter();                                               // enter initial state
    }

    void step(const VehicleInputs& in) {                 // call once per control cycle
        StateId next = get(current_).update(in);         // current state decides where to go
        if (next == current_) return;                    // no transition -> done
        std::cout << "  [" << toString(current_) << " -> " << toString(next) << "]\n";
        get(current_).onExit();                          // clean up old state
        current_ = next;                                 // switch
        get(current_).onEnter();                         // initialize new state
    }

    StateId current() const { return current_; }         // read-only access for callers

private:
    static size_t idx(StateId s) { return static_cast<size_t>(s); }   // enum -> array slot
    State& get(StateId s) { return *states_[idx(s)]; }                  // lookup state object

    std::array<std::unique_ptr<State>, static_cast<size_t>(StateId::Count)> states_; // one object per state
    StateId current_;                                                    // the active state
};
