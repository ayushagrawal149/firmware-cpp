/*
 * =============================================================================
 *  008_HashTable / Problem 09 : Time-Indexed Robot State Store
 *  Source : Motion Planning / State Estimation (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  A robot's middleware stores the history of many named signals
 *  ("odom.x", "imu.yaw", "arm.joint3") so that late-arriving sensor data can
 *  be matched with the robot state AT the sensor's timestamp.
 *
 *  Design a StateHistoryStore class:
 *    set(key, value, t)      timestamps for one key are strictly increasing;
 *                            throw std::invalid_argument otherwise
 *    get(key, t)             value with the LARGEST timestamp <= t,
 *                            or nullopt if none (or unknown key)
 *    getRange(key, t1, t2)   all values with t1 <= timestamp <= t2, in order
 *    prune(beforeT)          free memory: drop old samples of EVERY key, but
 *                            keep, per key, the last sample at or before
 *                            beforeT, so that get(key, t) for t >= beforeT
 *                            still answers correctly
 *    size()                  total stored samples
 *
 *  EXAMPLE
 *    set("x", 1.0, 10)  set("x", 1.5, 20)  set("x", 2.0, 30)
 *    get("x", 15) -> 1.0     get("x", 20) -> 1.5     get("x", 5) -> nullopt
 *    getRange("x", 5, 20) -> [1.0, 1.5]
 *    prune(25)  -> the sample at t=10 is dropped, t=20 is KEPT
 *                  (it is the answer for get("x", 25))
 *    get("x", 25) -> 1.5     size() -> 2
 *  (The set/get part is LeetCode 981, Time Based Key-Value Store.)
 *
 *  TARGET : O(1) amortised set, O(log n) get, O(log n + k) getRange,
 *           prune O(total removed + number of keys)
 * =============================================================================
 */
