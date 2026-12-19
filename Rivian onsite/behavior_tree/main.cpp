#include "bt_core.hpp"
#include <algorithm> // std::min / std::max for speed clamping
#include <iostream>  // logging

using namespace bt;

// ---------------------------------------------------------------------------
// Blackboard: shared memory that every node reads/writes (the "world state")
// ---------------------------------------------------------------------------
struct Blackboard {
    bool   accEngaged   = false; // driver has ACC turned on and set
    bool   leadDetected = false; // radar sees a vehicle ahead
    double gapMeters    = 999.0; // distance to lead vehicle
    double leadSpeed    = 0.0;   // lead vehicle speed (m/s)
    double setSpeed     = 30.0;  // driver's chosen cruise speed (m/s)
    double egoSpeed     = 25.0;  // our current speed (m/s)
};

const char* toString(Status s) {                                   // pretty status for logs
    return s == Status::Success ? "SUCCESS" : s == Status::Failure ? "FAILURE" : "RUNNING";
}

double approach(double v, double target, double step) {            // move v toward target by <= step
    return v < target ? std::min(v + step, target) : std::max(v - step, target);
}

// ---------------------------------------------------------------------------
// Build the ACC tree. Priority = left-to-right order under the root Fallback.
//
//   ? ACC_Root
//   |-- -> EmergencyBrake : [GapCritical?]            -> (FullBrake)
//   |-- -> FollowLead     : [Engaged?] [LeadClose?]   -> (MatchLeadSpeed)
//   |-- -> Cruise         : [Engaged?]                -> (HoldSetSpeed)
//   |-- (DriverControl)                                  always succeeds
// ---------------------------------------------------------------------------
NodePtr buildAccTree(Blackboard& bb) {                             // lambdas capture bb by reference
    return sel("ACC_Root", children(

        seq("EmergencyBrake", children(                            // behavior 1: highest priority (safety)
            cond("GapCritical?", [&] { return bb.leadDetected && bb.gapMeters < 15.0; }),
            act("FullBrake", [&] {
                bb.egoSpeed = std::max(0.0, bb.egoSpeed - 8.0);    // hard decel this tick
                std::cout << "    action: FullBrake       ego=" << bb.egoSpeed << "\n";
                return bb.egoSpeed > 0 ? Status::Running : Status::Success; // Running until stopped
            }))),

        seq("FollowLead", children(                                // behavior 2: slower car ahead
            cond("Engaged?",   [&] { return bb.accEngaged; }),
            cond("LeadClose?", [&] { return bb.leadDetected && bb.gapMeters < 60.0; }),
            act("MatchLeadSpeed", [&] {
                bb.egoSpeed = approach(bb.egoSpeed, bb.leadSpeed, 2.0); // track lead speed
                std::cout << "    action: MatchLeadSpeed  ego=" << bb.egoSpeed << "\n";
                return Status::Running;                            // continuous control never "finishes"
            }))),

        seq("Cruise", children(                                    // behavior 3: open road
            cond("Engaged?", [&] { return bb.accEngaged; }),
            act("HoldSetSpeed", [&] {
                bb.egoSpeed = approach(bb.egoSpeed, bb.setSpeed, 2.0); // track set speed
                std::cout << "    action: HoldSetSpeed    ego=" << bb.egoSpeed << "\n";
                return Status::Running;
            }))),

        act("DriverControl", [&] {                                 // behavior 4: fallback, ACC passive
            std::cout << "    action: DriverControl   ego=" << bb.egoSpeed << "\n";
            return Status::Success;
        })
    ));
}

// ---------------------------------------------------------------------------
// Run: update the blackboard from "sensors", then tick the root, every cycle
// ---------------------------------------------------------------------------
int main() {
    Blackboard bb;                                   // shared world state
    NodePtr root = buildAccTree(bb);                 // tree is built once

    struct Sensors { bool engaged, lead; double gap, leadSpeed; };
    std::vector<Sensors> drive = {                   // one entry per 100 ms tick
        {false, false, 999,  0}, // t0: ACC off                      -> DriverControl
        {true,  false, 999,  0}, // t1: driver engages ACC           -> HoldSetSpeed
        {true,  false, 999,  0}, // t2: open road                    -> HoldSetSpeed
        {true,  true,   50, 22}, // t3: slower car 50 m ahead        -> MatchLeadSpeed
        {true,  true,   45, 22}, // t4: still following              -> MatchLeadSpeed
        {true,  true,   12,  0}, // t5: lead slams brakes, 12 m      -> FullBrake (Running)
        {true,  true,   10,  0}, // t6: still too close              -> FullBrake (Running)
        {true,  false, 999,  0}, // t7: lead swerves away            -> HoldSetSpeed
        {false, false, 999,  0}, // t8: driver turns ACC off         -> DriverControl
    };

    for (size_t t = 0; t < drive.size(); ++t) {      // the control loop
        const Sensors& s = drive[t];
        bb.accEngaged   = s.engaged;                 // 1) write fresh sensor data to blackboard
        bb.leadDetected = s.lead;
        bb.gapMeters    = s.gap;
        bb.leadSpeed    = s.leadSpeed;

        std::cout << "t" << t << ":\n";
        Status st = root->tick();                    // 2) tick from the root, tree picks behavior
        std::cout << "    root = " << toString(st) << "\n";
    }
    return 0;
}
