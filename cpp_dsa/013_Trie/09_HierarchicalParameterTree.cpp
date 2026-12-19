/*
 * =============================================================================
 *  013_Trie / Problem 09 : Hierarchical Parameter Namespace
 *  Source : Motion Control (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  A robot arm's configuration lives in a path-like namespace, similar to a
 *  file system or the ROS parameter server:
 *      /arm/joint1/pid/kp = 12.5
 *      /arm/joint1/pid/ki = 0.3
 *      /arm/joint2/limit  = 2.9
 *      /base/max_speed    = 1.2
 *
 *  Design a ParameterTree class (a trie over path SEGMENTS):
 *    set(path, value)       creates intermediate nodes; a node may hold a
 *                           value AND have children
 *    get(path) -> optional<double>
 *    list(path)             names of the immediate children, sorted
 *    dump(path)             every (fullPath, value) in the subtree, sorted
 *                           by path
 *    removeSubtree(path)    delete the node and everything below it; return
 *                           how many VALUES were removed
 *  Path rules: must start with '/', no empty segments ("//"), no trailing
 *  '/', except the root itself which is "/". Invalid paths throw.
 *
 *  EXAMPLE  (the four parameters above)
 *    get("/arm/joint1/pid/kp")   = 12.5
 *    get("/arm/joint1")          = nullopt (exists, but holds no value)
 *    list("/arm")                = [joint1, joint2]
 *    list("/")                   = [arm, base]
 *    dump("/arm/joint1")         = [(/arm/joint1/pid/ki, 0.3),
 *                                   (/arm/joint1/pid/kp, 12.5)]
 *    removeSubtree("/arm/joint1") = 2;  list("/arm") = [joint2]
 *    set("arm/x", 1)             -> throws (no leading '/')
 *
 *  TARGET : O(depth * log fan-out) per set/get; dump/remove O(subtree size)
 * =============================================================================
 */
