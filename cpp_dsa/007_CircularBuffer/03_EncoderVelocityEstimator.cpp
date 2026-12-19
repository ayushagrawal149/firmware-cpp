/*
 * =============================================================================
 *  007_CircularBuffer / Problem 03 : Encoder Velocity Estimator
 *  Source : Motion Control (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  A quadrature encoder is read through a 16-bit HARDWARE counter that wraps
 *  around (65535 -> 0 when moving forward, 0 -> 65535 when moving backward).
 *  Each sample also carries a 32-bit microsecond timestamp that wraps too
 *  (every ~71.6 minutes).
 *
 *  Velocity is estimated over a window of the last N samples stored in a
 *  CIRCULAR BUFFER:
 *        velocity = (pos_newest - pos_oldest) / (t_newest - t_oldest)
 *
 *  Implement EncoderVelocityEstimator:
 *    addSample(tUs, rawCount)
 *        - unwrap the 16-bit count: the signed step between two samples is
 *              static_cast<int16_t>(static_cast<uint16_t>(raw - lastRaw))
 *          (valid while the shaft moves less than 32768 counts per sample).
 *          The inner cast matters: uint16_t operands are PROMOTED to int
 *          before the subtraction, so 4 - 65530 is -65526, not 10.
 *        - the first sample defines position 0
 *        - store {tUs, unwrapped position} in the ring, overwriting the oldest
 *    velocityCountsPerSec()  nullopt with fewer than 2 samples
 *        - time difference must use UNSIGNED 32-bit subtraction so it stays
 *          correct across the timestamp wrap
 *    unwrappedPosition()     position of the newest sample
 *    size()                  samples currently in the window (<= N)
 *
 *  EXAMPLE  (window N = 4)
 *    t(us):   0     1000   2000   3000          counts: 0, 10, 20, 30
 *    velocity = 30 counts / 0.003 s = 10000 counts/s
 *    counter wrap:  65530 -> 4    is a step of +10
 *    reverse wrap:  3 -> 65533    is a step of -6
 *    timestamp wrap: 4294966296 -> 0  is 1000 us
 *
 *  TARGET : O(1) per sample and per query, O(N) memory, no heap after construction
 * =============================================================================
 */

#include <cmath>
#include <cstdint>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

class EncoderVelocityEstimator {
public:
    explicit EncoderVelocityEstimator(std::size_t windowSamples) : ring_(windowSamples) {
        if (windowSamples < 2) throw std::invalid_argument("window must hold >= 2 samples");
    }

    void addSample(std::uint32_t tUs, std::uint16_t rawCount) {
        // TODO 1: unwrap rawCount into pos_ (first sample -> 0)
        // TODO 2: write {tUs, pos_} at index (head_ + count_) % N if not full,
        //         otherwise overwrite the oldest (at head_) and advance head_
        (void)tUs;
        (void)rawCount;
    }

    std::optional<double> velocityCountsPerSec() const {
        // TODO: oldest = ring_[head_], newest = ring_[(head_ + count_ - 1) % N]
        return std::nullopt;
    }

    std::int64_t unwrappedPosition() const { return pos_; }

    std::size_t size() const { return count_; }

private:
    struct Sample {
        std::uint32_t tUs = 0;
        std::int64_t pos = 0;
    };

    std::vector<Sample> ring_;     // allocated once in the constructor
    std::size_t head_ = 0;         // oldest sample
    std::size_t count_ = 0;
    std::uint16_t lastRaw_ = 0;
    bool hasLast_ = false;
    std::int64_t pos_ = 0;
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}
static bool near(double a, double b) { return std::fabs(a - b) < 1e-6; }

int main() {
    EncoderVelocityEstimator est(4);
    est.addSample(0, 0);
    check(!est.velocityCountsPerSec(), "one sample -> no velocity");
    est.addSample(1000, 10);
    est.addSample(2000, 20);
    est.addSample(3000, 30);
    auto v = est.velocityCountsPerSec();
    check(v && near(*v, 10000.0) && est.size() == 4, "steady velocity");

    est.addSample(4000, 70);   // window now t = 1000..4000, pos 10..70
    v = est.velocityCountsPerSec();
    check(v && near(*v, 20000.0) && est.size() == 4, "oldest sample overwritten");

    EncoderVelocityEstimator wrap(2);
    wrap.addSample(0, 65530);
    wrap.addSample(1000, 4);
    v = wrap.velocityCountsPerSec();
    check(wrap.unwrappedPosition() == 10 && v && near(*v, 10000.0), "counter wrap forward");
    wrap.addSample(2000, 65534);   // step from 4 to 65534 is -6
    check(wrap.unwrappedPosition() == 4, "counter wrap backward");

    EncoderVelocityEstimator clock(2);
    clock.addSample(4294966296u, 100);
    clock.addSample(0u, 110);
    v = clock.velocityCountsPerSec();
    check(v && near(*v, 10000.0), "timestamp wrap");
    return 0;
}
