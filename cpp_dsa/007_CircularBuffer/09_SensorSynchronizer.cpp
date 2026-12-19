/*
 * =============================================================================
 *  007_CircularBuffer / Problem 09 : IMU / Wheel-Odometry Time Synchronizer
 *  Source : Motion Planning / State Estimation (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  A mobile robot fuses a 1 kHz IMU with 100 Hz wheel odometry. Wheel
 *  samples arrive late (CAN latency), so for each wheel sample at time t the
 *  estimator needs the IMU yaw rate AT time t, interpolated from the recent
 *  IMU history.
 *
 *  The IMU history is a fixed-capacity circular buffer of (t, yawRate),
 *  timestamps strictly increasing; when full, new samples overwrite the
 *  oldest.
 *
 *  Design an ImuHistory / SensorSynchronizer pair:
 *    addImu(t, yawRate)          throw if t is not strictly increasing
 *    query(t) -> result with one of three statuses:
 *        Ok      value linearly interpolated between the two IMU samples
 *                around t (exact match returns that sample)
 *        TooOld  t is before the oldest sample still in the buffer
 *        NotYet  t is after the newest sample (the caller should retry)
 *
 *  The lookup must be a BINARY SEARCH over the ring in logical (time) order:
 *  logical index i lives at physical index (head + i) % capacity. Do not
 *  copy the ring into a temporary vector.
 *
 *  EXAMPLE  (capacity 4)
 *    addImu(0, 0) addImu(1, 10) addImu(2, 20) addImu(3, 30)
 *    query(2.5) -> Ok 25      query(3) -> Ok 30      query(3.5) -> NotYet
 *    addImu(4, 40) addImu(5, 50)      (buffer now holds t = 2..5)
 *    query(1.5) -> TooOld     query(4.25) -> Ok 42.5
 *
 *  TARGET : O(1) addImu, O(log capacity) query, no allocation after construction
 * =============================================================================
 */
