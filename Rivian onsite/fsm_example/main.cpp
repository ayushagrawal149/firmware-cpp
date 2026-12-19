#include "acc_fsm.hpp"
#include <vector> // scripted list of inputs

int main() {
    AccFsm fsm;                                  // constructs all states, starts in OFF

    // Scripted drive: one VehicleInputs per 100 ms control cycle.
    // Fields: {accButton, setButton, brakePedal, leadDetected, gapMeters}
    std::vector<VehicleInputs> drive = {
        {false, false, false, false, 999}, // t0: nothing happens            -> OFF
        {true,  false, false, false, 999}, // t1: driver presses ACC ON      -> STANDBY
        {false, true,  false, false, 999}, // t2: driver presses SET         -> CRUISING
        {false, false, false, true,  120}, // t3: lead car far away          -> stay CRUISING
        {false, false, false, true,   50}, // t4: lead car closes to 50 m    -> FOLLOWING
        {false, false, false, true,   70}, // t5: gap 70 m (inside hysteresis) -> stay FOLLOWING
        {false, false, false, false, 999}, // t6: lead car changes lane      -> CRUISING
        {false, false, true,  false, 999}, // t7: driver taps brake          -> STANDBY
        {true,  false, false, false, 999}, // t8: driver presses ACC OFF     -> OFF
    };

    for (size_t t = 0; t < drive.size(); ++t) {  // the "control loop"
        std::cout << "t" << t << ":\n";
        fsm.step(drive[t]);                      // feed this cycle's inputs, maybe transition
        std::cout << "  state = " << toString(fsm.current()) << "\n";
    }
    return 0;
}
