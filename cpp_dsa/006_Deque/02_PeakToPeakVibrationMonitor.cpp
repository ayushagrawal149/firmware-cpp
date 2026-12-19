/*
 * =============================================================================
 *  006_Deque / Problem 02 : Peak-to-Peak Vibration Monitor
 *  Source : Motion Control / Condition Monitoring (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  A spindle's accelerometer is sampled at 10 kHz. Chatter is detected by the
 *  PEAK-TO-PEAK amplitude (max - min) over the last W samples. A single noisy
 *  window must not trip the machine, so the alarm is raised only when the
 *  peak-to-peak value exceeds the threshold on `persistence` CONSECUTIVE
 *  samples.
 *
 *  Implement PeakToPeakMonitor with two monotonic deques (one for the max,
 *  one for the min) so that every operation is amortised O(1):
 *    push(sample)
 *    max(), min(), peakToPeak()   - over the last min(W, pushed) samples;
 *                                   max()/min() throw std::logic_error when empty
 *    alarm()                      - true while the last `persistence` pushes
 *                                   all had peakToPeak() > threshold
 *    count()                      - samples currently inside the window
 *
 *  EXAMPLE  (W = 3, threshold = 4.5, persistence = 2)
 *    push   window     max min  p2p   alarm
 *    1      [1]         1   1    0    false
 *    5      [1 5]       5   1    4    false
 *    2      [1 5 2]     5   1    4    false
 *    8      [5 2 8]     8   2    6    false   (1st over)
 *    3      [2 8 3]     8   2    6    true    (2nd over)
 *    3      [8 3 3]     8   3    5    true
 *    3      [3 3 3]     3   3    0    false
 *
 *  TARGET : amortised O(1) per push, O(1) per query, O(W) memory
 * =============================================================================
 */

#include <cmath>
#include <deque>
#include <iostream>
#include <stdexcept>
#include <string>

class PeakToPeakMonitor {
public:
    PeakToPeakMonitor(std::size_t window, double threshold, std::size_t persistence)
        : window_(window), threshold_(threshold), persistence_(persistence) {}

    void push(double sample) {
        // TODO 1: expire entries whose index <= nextIndex_ - window_ from BOTH deques
        //         (careful with unsigned underflow while nextIndex_ < window_)
        // TODO 2: maxQ_: pop_back while back.value <= sample, then push_back
        // TODO 3: minQ_: pop_back while back.value >= sample, then push_back
        // TODO 4: ++nextIndex_, update overCount_ (reset to 0 when not over)
        (void)sample;
    }

    double max() const {
        // TODO
        return 0.0;
    }

    double min() const {
        // TODO
        return 0.0;
    }

    double peakToPeak() const {
        // TODO: 0 when empty
        return 0.0;
    }

    bool alarm() const {
        // TODO
        return false;
    }

    std::size_t count() const {
        // TODO: min(nextIndex_, window_)
        return 0;
    }

private:
    struct Entry {
        std::size_t index;
        double value;
    };

    std::size_t window_;
    double threshold_;
    std::size_t persistence_;
    std::deque<Entry> maxQ_;   // values decreasing front -> back
    std::deque<Entry> minQ_;   // values increasing front -> back
    std::size_t nextIndex_ = 0;
    std::size_t overCount_ = 0;
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}
static bool near(double a, double b) { return std::fabs(a - b) < 1e-9; }

int main() {
    PeakToPeakMonitor m(3, 4.5, 2);

    bool threw = false;
    try { m.max(); } catch (const std::logic_error&) { threw = true; }
    check(threw, "max() on empty throws");

    const double samples[] = {1, 5, 2, 8, 3, 3, 3};
    const double expMax[]  = {1, 5, 5, 8, 8, 8, 3};
    const double expMin[]  = {1, 1, 1, 2, 2, 3, 3};
    const bool   expAlarm[] = {false, false, false, false, true, true, false};

    bool maxOk = true, minOk = true, alarmOk = true;
    for (int i = 0; i < 7; ++i) {
        m.push(samples[i]);
        maxOk = maxOk && near(m.max(), expMax[i]);
        minOk = minOk && near(m.min(), expMin[i]);
        alarmOk = alarmOk && (m.alarm() == expAlarm[i]);
    }
    check(maxOk, "window max sequence");
    check(minOk, "window min sequence");
    check(alarmOk, "alarm with persistence");
    check(near(m.peakToPeak(), 0.0) && m.count() == 3, "final window");

    PeakToPeakMonitor big(1000, 1.0, 1);
    for (int i = 0; i < 5000; ++i) big.push(std::sin(i * 0.01));
    check(big.count() == 1000 && big.peakToPeak() > 0.0, "long stream stays bounded");
    return 0;
}
