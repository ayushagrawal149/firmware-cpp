/*
 * =============================================================================
 *  005_Queue / Problem 04 : AGV Fleet Task Dispatcher
 *  Source : Motion Planning / Fleet Management (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  Transport tasks for a fleet of R identical automated guided vehicles
 *  (AGVs) arrive over time and wait in ONE first-come-first-served queue.
 *  Each task has: id, arrival time, pickup station, drop station.
 *
 *  Travel model (stations are integers on a 1D aisle):
 *    driving time = |from - to| time units
 *    a task's duration = drive from the AGV's current station to pickup
 *                        + drive from pickup to drop
 *
 *  Dispatch rule, applied to tasks in queue order:
 *    the task goes to the AGV that can START it earliest, where an AGV can
 *    start at max(task arrival, time the AGV becomes free). Ties -> the AGV
 *    whose station is closest to the pickup, then the smallest AGV id.
 *  The AGV ends at the drop station.
 *
 *  Report, per task: AGV id, start time, finish time, waiting time
 *  (start - arrival); plus the average wait and the makespan (last finish).
 *
 *  EXAMPLE  (R = 2, both AGVs start at station 0, free at time 0)
 *    T1 arrives 0, 0 -> 5      T2 arrives 1, 2 -> 4
 *    T3 arrives 2, 5 -> 1      T4 arrives 3, 4 -> 6
 *
 *    T1 -> AGV0 start 0, drive 0->0->5,      finish 5   (AGV0 at 5)
 *    T2 -> AGV1 start 1, drive 0->2->4 = 4,  finish 5   (AGV1 at 4)
 *    T3 -> both free at 5; AGV0 is AT 5     -> start 5, 5->5->1 = 4, finish 9
 *    T4 -> AGV1 free at 5, AGV0 at 9        -> AGV1 start 5, 4->4->6, finish 7
 *    waits = 0, 0, 3, 2   average = 1.25   makespan = 9
 *
 *  CONSTRAINTS
 *    1 <= R <= 64, up to 10^5 tasks, arrival times non-decreasing
 *
 *  TARGET : O(tasks * R). (011_Heap revisits this with a priority queue.)
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. struct Task { int id; long arrival; int pickup; int drop; };
//     struct Assignment { int taskId; int agvId; long start; long finish; long wait; };
//
//  2. class Agv
//       private: int id_; int station_; long freeAt_;
//       public:  long earliestStart(const Task& t) const;
//                long durationFor(const Task& t) const;
//                Assignment execute(const Task& t);   // updates station_/freeAt_
//
//  3. class FleetDispatcher
//       public:
//         FleetDispatcher(int agvCount, int startStation);
//         void submit(const Task& t);               // pushes into std::queue<Task>
//         std::vector<Assignment> dispatchAll();     // drains the queue
//         double averageWait() const;
//         long makespan() const;
//       private:
//         std::vector<Agv> fleet_;
//         std::queue<Task> pending_;
//         std::vector<Assignment> done_;
//         const Agv& chooseAgv(const Task& t) const;   // applies the tie rules
//
//  4. Express the tie rules as a tuple comparison:
//       std::make_tuple(earliestStart, distanceToPickup, id) -> smallest wins.
//
//  5. Keep time as integer `long` - no floating point in schedulers.
//
//  6. main(): run the example and check every assignment; then a single-AGV
//     fleet (pure FIFO) and a burst of tasks all arriving at time 0.
// ----------------------------------------------------------------------------

#include <cstdlib>
#include <iostream>
#include <queue>
#include <tuple>
#include <vector>

// Write your code below.
