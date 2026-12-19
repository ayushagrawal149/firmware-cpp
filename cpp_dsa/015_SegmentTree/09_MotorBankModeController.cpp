/*
 * =============================================================================
 *  015_SegmentTree / Problem 09 : Motor Bank Mode Controller
 *  Source : Motion Control (Medium-Hard)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  A large conveyor system has N motor drives in a row (0 .. N-1). Each drive
 *  is in one of four control modes:
 *      OFF, TORQUE, VELOCITY, POSITION
 *  The PLC switches whole sections at once and the HMI shows statistics.
 *
 *  Design a MotorBank class (segment tree with lazy RANGE ASSIGN):
 *    setMode(l, r, mode)        every drive l..r switches to mode
 *    count(l, r, mode)          how many drives in l..r are in mode
 *    uniformMode(l, r)          the mode if ALL drives in l..r share it,
 *                               otherwise nullopt
 *    modeOf(i)
 *  Each node stores the count of each of the 4 modes in its range plus a
 *  lazy "assign" tag.
 *
 *  EXAMPLE  (N = 8, all OFF)
 *    setMode(0, 3, VELOCITY)
 *    setMode(2, 5, POSITION)        modes: V V P P P P O O
 *    count(0, 7, POSITION) = 4      count(0, 3, VELOCITY) = 2
 *    uniformMode(2, 5) = POSITION   uniformMode(0, 3) = nullopt
 *    setMode(0, 7, TORQUE)          count(0, 7, TORQUE) = 8
 *
 *  FOLLOW-UP
 *    Add firstInMode(from, mode): the first drive >= from in that mode, using
 *    the descent technique of 02_SpeedLimitRangeMin.
 *
 *  TARGET : O(log N) per operation (times the 4 modes)
 * =============================================================================
 */
