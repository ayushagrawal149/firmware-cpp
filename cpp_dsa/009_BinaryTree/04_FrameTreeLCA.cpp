/*
 * =============================================================================
 *  009_BinaryTree / Problem 04 : Robot Frame Tree - Lowest Common Ancestor
 *  Source : Motion Planning / Kinematics (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  A robot's coordinate frames form a tree rooted at "world" (like ROS tf).
 *  In this robot every frame has at most two child frames:
 *
 *                     world
 *                    /     \
 *                 base     dock
 *                /    \
 *            torso    wheel_l
 *           /     \
 *         arm     head
 *         /       /   \
 *    gripper   lidar  camera
 *
 *  To transform a point from frame A to frame B you go UP from A to their
 *  LOWEST COMMON ANCESTOR, then DOWN to B. Implement:
 *    lca(a, b)          the lowest common ancestor frame
 *    path(a, b)         frame names from a to b through the LCA, inclusive
 *    distance(a, b)     number of edges on that path
 *  Unknown frame names -> throw std::invalid_argument.
 *
 *  Solve LCA TWO ways and check they agree:
 *    1. Recursive from the root, no parent pointers (LeetCode 236 style).
 *    2. Parent pointers + depths: lift the deeper node, then lift both.
 *
 *  EXAMPLES
 *    lca(gripper, lidar)   = torso
 *    path(gripper, lidar)  = gripper arm torso head lidar     distance 4
 *    lca(wheel_l, gripper) = base                              distance 4
 *    lca(dock, camera)     = world
 *    lca(camera, camera)   = camera                            distance 0
 *    lca(head, lidar)      = head   (a frame is its own ancestor)
 *
 *  TARGET : method 1 O(n) per query; method 2 O(depth) per query
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. struct Frame {
//       std::string name;
//       Frame* parent = nullptr;
//       std::unique_ptr<Frame> left, right;   // children own memory
//       int depth = 0;
//     };
//
//  2. class FrameTree
//       public:
//         explicit FrameTree(const std::string& rootName);
//         void addChild(const std::string& parent, const std::string& child);
//                      // throws if parent unknown, child exists, or parent full
//         const Frame* lcaRecursive(const std::string& a, const std::string& b) const;
//         const Frame* lcaParent(const std::string& a, const std::string& b) const;
//         std::vector<std::string> path(const std::string& a, const std::string& b) const;
//         int distance(const std::string& a, const std::string& b) const;
//       private:
//         std::unique_ptr<Frame> root_;
//         std::unordered_map<std::string, Frame*> index_;   // name -> node
//         const Frame* find(const std::string& name) const; // throws
//         static const Frame* lcaRec(const Frame* node, const Frame* a, const Frame* b);
//
//  3. lcaRec(node, a, b):
//       if node is null, a or b -> return node
//       l = lcaRec(node->left), r = lcaRec(node->right)
//       both non-null -> node is the LCA; otherwise return the non-null one
//
//  4. path(a, b): collect a, a->parent, ... up to the LCA; collect b's chain
//     up to (not including) the LCA; reverse the second part and append.
//
//  5. distance = depth(a) + depth(b) - 2 * depth(lca). Set depth in addChild.
//
//  6. main(): build the tree above, run every example with BOTH lca methods.
// ----------------------------------------------------------------------------

#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

// Write your code below.
