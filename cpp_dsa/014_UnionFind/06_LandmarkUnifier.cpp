/*
 * =============================================================================
 *  014_UnionFind / Problem 06 : Multi-Robot Landmark Unifier (Map Merging)
 *  Source : Motion Planning / Multi-Robot SLAM (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  Three robots mapped the same building independently. Each named its
 *  landmarks locally: "R1:L3", "R2:L7", ... A place-recognition module then
 *  reports CORRESPONDENCES: pairs of local landmarks believed to be the same
 *  physical landmark. Correspondences are transitive.
 *
 *  Implement LandmarkUnifier:
 *    addLandmark(name)                 register a landmark (also implicit in
 *                                      addCorrespondence)
 *    addCorrespondence(a, b)
 *    globalId(name)                    global landmark id (see numbering)
 *    members(globalId)                 sorted local names in that group
 *    conflicts()                       groups that contain TWO OR MORE
 *                                      landmarks from the SAME robot - a robot
 *                                      cannot see one landmark under two ids,
 *                                      so at least one correspondence is
 *                                      wrong. Return the global ids, sorted.
 *  Numbering: order the groups by their lexicographically smallest member;
 *  the first group gets global id 0, the next 1, and so on. Ids are
 *  recomputed whenever they are queried after a change.
 *
 *  EXAMPLE
 *    (R1:L1, R2:L5)  (R2:L5, R3:L2)  (R1:L2, R2:L6)  (R3:L2, R1:L3)
 *    addLandmark(R3:L9)
 *    groups:  {R1:L1, R1:L3, R2:L5, R3:L2} -> global 0   (smallest R1:L1)
 *             {R1:L2, R2:L6}               -> global 1
 *             {R3:L9}                      -> global 2
 *    globalId("R3:L2") = 0
 *    conflicts() = [0]       (group 0 contains R1:L1 and R1:L3)
 *
 *  TARGET : O(alpha) per correspondence; numbering O(n log n) when recomputed
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. class StringDsu - a union-find over strings:
//       std::unordered_map<std::string, int> idOf_;  std::vector<std::string> names_;
//       plus the usual parent_/size_ arrays; int intern(const std::string&).
//
//  2. class LandmarkUnifier
//       private:
//         StringDsu dsu_;
//         mutable bool dirty_ = true;
//         mutable std::vector<std::vector<std::string>> groups_;   // by global id
//         mutable std::unordered_map<int, int> rootToGlobal_;
//         void rebuild() const;     // recompute groups_ when dirty_
//         static std::string robotOf(const std::string& name);   // "R1:L3" -> "R1"
//       public:
//         void addLandmark(const std::string&);
//         void addCorrespondence(const std::string&, const std::string&);
//         int globalId(const std::string&) const;      // throws if unknown
//         std::vector<std::string> members(int) const;
//         std::vector<int> conflicts() const;
//
//  3. rebuild(): bucket every name by find(name); sort each bucket; sort the
//     buckets by their first element; assign ids. Mark dirty_ = true in
//     every mutating method so the work is only done when needed (lazy
//     evaluation, "mutable" members for caching inside const methods).
//
//  4. Conflict check: inside each group, count names per robot prefix with a
//     std::set<std::string>; a repeat -> conflict.
//
//  5. Bad input: a name without ':' -> throw std::invalid_argument.
// ----------------------------------------------------------------------------

#include <algorithm>
#include <iostream>
#include <set>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

// Write your code below.
