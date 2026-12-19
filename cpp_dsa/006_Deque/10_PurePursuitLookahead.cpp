/*
 * =============================================================================
 *  006_Deque / Problem 10 : Pure-Pursuit Look-Ahead Window
 *  Source : Motion Planning / Path Tracking (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  Pure pursuit is the classic path-tracking controller for cars and mobile
 *  robots. Each control cycle it:
 *    1. finds the TARGET POINT: the first point on the path, ahead of the
 *       robot, at distance exactly Ld (look-ahead distance) from the robot,
 *    2. expresses it in the robot frame (x forward, y left),
 *    3. commands curvature  kappa = 2 * y_local / Ld^2.
 *
 *  The path can be 100 000 points long and the controller runs at 100 Hz,
 *  so it must NOT scan the whole path every cycle. Keep a DEQUE window of
 *  path points that are "in play":
 *    - pop_front points the robot has passed (a point is passed once the
 *      NEXT point is closer to the robot than it is)
 *    - push_back points from the path until the last point in the window is
 *      at least Ld away from the robot (or the path ends)
 *    - the target point lies on the first window segment that crosses the
 *      circle of radius Ld: solve the line-circle intersection on that segment
 *    - if the path end is closer than Ld, the target is the path's last point
 *
 *  Design a PurePursuitTracker class:
 *    constructor(path, lookahead)
 *    update(x, y, heading) -> { targetX, targetY, curvature }
 *    windowSize()          -> points currently in the deque
 *    finished()            -> true when the robot is within a tolerance of
 *                             the final point
 *
 *  EXAMPLE
 *    path = (0,0) (1,0) (2,0) ... (10,0),  Ld = 2
 *    robot at (0.2, 0.5), heading 0
 *    target = (0.2 + sqrt(3.75), 0) = (2.1365, 0)
 *    y_local = -0.5  ->  curvature = 2 * (-0.5) / 4 = -0.25  (turn right)
 *
 *  TARGET : amortised O(1) per update when the robot makes progress
 *           (each path point enters and leaves the deque once)
 * =============================================================================
 */
