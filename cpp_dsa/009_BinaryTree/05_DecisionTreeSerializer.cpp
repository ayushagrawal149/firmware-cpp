/*
 * =============================================================================
 *  009_BinaryTree / Problem 05 : Terrain Decision-Tree Serializer
 *  Source : Motion Planning / Perception (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  An off-road robot picks its speed limit from a terrain classifier: a
 *  binary DECISION TREE trained offline and flashed to the robot as text.
 *    internal node : "if features[f] <= threshold go left, else go right"
 *    leaf          : a terrain label
 *  Every internal node has exactly TWO children (a full binary tree).
 *
 *  Serialization format: tokens separated by single spaces, PRE-ORDER:
 *    internal node -> "N <featureIndex> <threshold>"
 *    leaf          -> "L <label>"
 *  Because the tree is full, no null markers are needed.
 *
 *  Implement:
 *    serialize(tree) -> string       (threshold printed with operator<<,
 *                                     so 10 -> "10", 0.5 -> "0.5")
 *    deserialize(string) -> tree     throw std::invalid_argument on malformed
 *                                     input: unknown tag, missing tokens,
 *                                     bad number, or TRAILING tokens
 *    classify(features) -> label     throw if a feature index is out of range
 *    depth(), leafCount()
 *
 *  EXAMPLE
 *    "N 0 0.5 L asphalt N 1 10 L gravel L rock"
 *         [roughness <= 0.5]
 *          /             \
 *      asphalt      [slope <= 10]
 *                    /         \
 *                 gravel       rock
 *    classify({0.3, 20}) = asphalt     classify({0.8, 5}) = gravel
 *    classify({0.8, 15}) = rock        depth = 3, leafCount = 3
 *    serialize(deserialize(s)) == s
 *    "N 0 0.5 L asphalt"  -> throw (right subtree missing)
 *    "L a L b"            -> throw (trailing tokens)
 *
 *  TARGET : O(n) serialize/deserialize, O(depth) classify
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. Polymorphic nodes:
//       class DecisionNode {
//       public:
//         virtual ~DecisionNode() = default;
//         virtual const std::string& classify(const std::vector<double>& f) const = 0;
//         virtual void serialize(std::ostream& out) const = 0;
//         virtual int depth() const = 0;
//         virtual int leafCount() const = 0;
//       };
//       class SplitNode : public DecisionNode { int feature_; double threshold_;
//                         std::unique_ptr<DecisionNode> left_, right_; ... };
//       class LeafNode  : public DecisionNode { std::string label_; ... };
//
//  2. class DecisionTree  - owns the root, offers the public API and the
//     static factory  static DecisionTree deserialize(const std::string&).
//
//  3. Tokenize the whole string first (std::istringstream >> token) into a
//     std::vector<std::string>, then parse recursively with an index that
//     you pass BY REFERENCE:
//       std::unique_ptr<DecisionNode> parse(const std::vector<std::string>& t,
//                                           std::size_t& i);
//     After parsing the root, if i != t.size() -> trailing tokens -> throw.
//
//  4. Number parsing: std::stoi / std::stod throw on garbage, but "12abc" is
//     accepted by them - check the `pos` out-parameter consumed everything.
//
//  5. Serialization separators: write a space BETWEEN tokens, not after the
//     last one, or the round-trip test fails on a trailing space.
//
//  6. Bonus: rewrite parse() iteratively with an explicit stack and compare.
// ----------------------------------------------------------------------------

#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

// Write your code below.
