/*
 * =============================================================================
 *  003_LinkedList / Problem 06 : Teach-Pendant Undo/Redo History
 *  Source : Motion Control (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  When programming an industrial robot by hand, the operator jogs the arm
 *  and records poses with a teach pendant. The pendant keeps a history of
 *  recorded poses with undo / redo and named checkpoints.
 *
 *  Implement PoseHistory with a fixed capacity:
 *    record(pose)       add pose after the cursor; everything after the cursor
 *                       (the redo branch) is discarded; cursor moves to it.
 *                       If size exceeds capacity, drop the OLDEST pose.
 *    undo() / redo()    move the cursor; return false if not possible.
 *    current()          pose at the cursor (nullopt if history empty).
 *    checkpoint(name)   label the current pose.
 *    revertTo(name)     move the cursor to that pose; false if the label is
 *                       unknown OR its pose was discarded.
 *    poses()            all poses, oldest first (for tests).
 *
 *  EXAMPLE (capacity 3, poses named by a letter)
 *    record A, B, C            history A B [C]
 *    checkpoint("start") on C
 *    undo, undo                history [A] B C
 *    record D                  history A [D]          (B and C discarded)
 *    redo -> false
 *    revertTo("start") -> false (C was discarded)
 *    record E, F               history D E [F]        (A dropped, capacity 3)
 *
 *  TARGET : O(1) record/undo/redo/revertTo (excluding discarded nodes)
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. struct Pose { std::string name; double joints[6]; };   // or a vector
//
//  2. class PoseHistory
//       private:
//         struct Node { Pose pose; Node* prev; Node* next; std::string label; };
//         Node* head_ = nullptr;      // oldest
//         Node* tail_ = nullptr;      // newest
//         Node* cursor_ = nullptr;
//         std::size_t size_ = 0, capacity_;
//         std::unordered_map<std::string, Node*> checkpoints_;
//         void eraseNode(Node* n);    // unlink, remove its label, delete
//       public:
//         explicit PoseHistory(std::size_t capacity);
//         ~PoseHistory();
//         void record(const Pose& p);
//         bool undo();
//         bool redo();
//         std::optional<Pose> current() const;
//         void checkpoint(const std::string& name);
//         bool revertTo(const std::string& name);
//         std::vector<Pose> poses() const;
//
//  3. THE trap of this problem: checkpoints_ holds raw Node* pointers. Every
//     time you delete a node (redo branch or oldest pose) you must also erase
//     its entry from checkpoints_, otherwise revertTo() dereferences freed
//     memory. Storing the label inside the Node makes that erase O(1).
//
//  4. record() order of operations:
//       a) delete every node after cursor_
//       b) append the new node at tail_, cursor_ = new node
//       c) while size_ > capacity_: eraseNode(head_)
//
//  5. undo() on an empty history or at head_ returns false; the same for
//     redo() at tail_.
//
//  6. main(): replay the example step by step and check poses() and
//     current() after every step. Run it under AddressSanitizer
//     (-fsanitize=address) to prove there is no use-after-free.
// ----------------------------------------------------------------------------

#include <iostream>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

// Write your code below.
