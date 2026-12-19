/*
 * =============================================================================
 *  008_HashTable / Problem 04 : Typed Parameter Server for Motor Drives
 *  Source : Motion Control (Medium)
 *  Tier   : HINTS ONLY - build the code structure yourself from the hints
 * =============================================================================
 *
 *  DESCRIPTION
 *  A robot exposes hundreds of tunable parameters ("arm.max_vel",
 *  "wheel.left.kp", "safety.enabled", "drive.mode"). Tools change them at
 *  runtime; controllers must react to changes.
 *
 *  Implement ParameterServer:
 *    declare(name, defaultValue [, min, max])
 *        value types: int, double, bool, std::string.
 *        min/max only for int/double. Declaring twice -> throw.
 *    set(name, value) -> Result
 *        NotFound       unknown name
 *        TypeMismatch   value type differs from the declared type
 *                       (exception: an int may be assigned to a double param)
 *        OutOfRange     outside [min, max]
 *        Ok             stored; subscribers are notified ONLY IF the value
 *                       actually changed
 *    get<T>(name)       typed read; throw on unknown name or wrong type
 *    subscribe(name, callback) -> SubscriptionId
 *    unsubscribe(id)
 *    names(prefix)      all names starting with prefix, sorted
 *
 *  EXAMPLE
 *    declare("arm.max_vel", 1.0, 0.0, 2.0)
 *    subscribe("arm.max_vel", cb)
 *    set("arm.max_vel", 2.5)   -> OutOfRange
 *    set("arm.max_vel", 1.5)   -> Ok, cb(1.5) called
 *    set("arm.max_vel", 1.5)   -> Ok, cb NOT called (no change)
 *    set("arm.max_vel", true)  -> TypeMismatch
 *    set("arm.max_vel", 2)     -> Ok (int widened to double), cb(2.0)
 *    set("unknown", 1)         -> NotFound
 *
 *  TARGET : O(1) average declare/set/get; callbacks O(subscribers of that name)
 * =============================================================================
 */

// ----------------------------------------------------------------------------
//  HINTS - build the structure yourself
// ----------------------------------------------------------------------------
//  1. using ParamValue = std::variant<int, double, bool, std::string>;
//     enum class SetResult { Ok, NotFound, TypeMismatch, OutOfRange };
//     using Callback = std::function<void(const std::string&, const ParamValue&)>;
//
//  2. struct Parameter {
//       ParamValue value;
//       std::optional<double> min, max;
//       std::vector<std::pair<SubscriptionId, Callback>> subscribers;
//     };
//
//  3. class ParameterServer
//       private:
//         std::unordered_map<std::string, Parameter> params_;
//         std::unordered_map<SubscriptionId, std::string> subOwner_;  // id -> name
//         SubscriptionId nextId_ = 1;
//       public:
//         void declare(const std::string&, ParamValue def,
//                      std::optional<double> min = {}, std::optional<double> max = {});
//         SetResult set(const std::string&, ParamValue v);
//         template <typename T> T get(const std::string&) const;
//         SubscriptionId subscribe(const std::string&, Callback);
//         bool unsubscribe(SubscriptionId);
//         std::vector<std::string> names(const std::string& prefix) const;
//
//  4. Type checks: v.index() == stored.index(). For the int -> double
//     widening, check std::holds_alternative<int>(v) and convert.
//
//  5. subOwner_ lets unsubscribe find the right parameter in O(1) instead of
//     scanning every parameter - a second hash map as an INDEX.
//
//  6. names(prefix) has to scan (unordered_map has no order). Mention in a
//     comment which container would make prefix queries fast
//     (std::map + lower_bound, or a trie - see 013_Trie/09).
//
//  7. Callback safety: copy the subscriber list before invoking callbacks, so
//     a callback that unsubscribes itself does not invalidate your loop.
// ----------------------------------------------------------------------------

#include <functional>
#include <iostream>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>
#include <variant>
#include <vector>

// Write your code below.
