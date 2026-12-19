/*
 * =============================================================================
 *  013_Trie / Problem 05 : Pub/Sub Topic Router with Wildcards
 *  Source : Robotics middleware (Medium-Hard)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  Robot software components talk over topics such as
 *  "robot/arm/joint1/position". Subscribers may use MQTT-style wildcards:
 *    '+'  matches exactly ONE level            "robot/arm/+/position"
 *    '#'  matches ZERO OR MORE trailing levels "robot/#" (must be the LAST
 *         level of the pattern; "robot/#" also matches "robot" itself)
 *  Levels are separated by '/'.
 *
 *  Implement TopicRouter:
 *    subscribe(pattern, subscriberId)    throw std::invalid_argument for an
 *                                        invalid pattern ("a/#/b", "a/b#",
 *                                        "a+/b", empty level "a//b")
 *    unsubscribe(pattern, subscriberId)  false if not subscribed
 *    match(topic) -> sorted, de-duplicated subscriber ids
 *
 *  EXAMPLE
 *    S1 "robot/arm/+/position"      S2 "robot/#"
 *    S3 "robot/arm/joint1/position" S4 "+/base/velocity"      S5 "#"
 *
 *    match("robot/arm/joint1/position") = [S1, S2, S3, S5]
 *    match("robot/base/velocity")       = [S2, S4, S5]
 *    match("drone/base/velocity")       = [S4, S5]
 *    match("robot")                     = [S2, S5]
 *
 *  TARGET : match cost proportional to the number of trie nodes that can
 *           match, NOT to the total number of subscriptions
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. A trie whose edges are LEVEL STRINGS:
//       struct Node {
//         std::unordered_map<std::string, std::unique_ptr<Node>> children;
//         std::set<std::string> subscribers;   // patterns ending here
//       };
//     '+' and '#' are stored as ordinary child keys "+" and "#".
//
//  2. class TopicRouter
//       public:
//         void subscribe(const std::string& pattern, const std::string& id);
//         bool unsubscribe(const std::string& pattern, const std::string& id);
//         std::vector<std::string> match(const std::string& topic) const;
//       private:
//         static std::vector<std::string> split(const std::string& s);   // on '/'
//         static void validatePattern(const std::vector<std::string>& levels);
//         void matchRec(const Node* n, const std::vector<std::string>& levels,
//                       std::size_t i, std::set<std::string>& out) const;
//
//  3. matchRec at level i:
//       - a "#" child of n matches everything from here: add its subscribers
//         (this is also why "robot/#" matches "robot")
//       - if i == levels.size(): add n's subscribers, return
//       - recurse into the child named levels[i] (exact) AND the "+" child
//
//  4. Validation: '#' only as a whole level and only last; '+' only as a
//     whole level; no empty levels.
//
//  5. Use std::set for the output to de-duplicate (one subscriber can match
//     through several patterns), then copy to a vector.
// ----------------------------------------------------------------------------

#include <iostream>
#include <memory>
#include <set>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

// Write your code below.
