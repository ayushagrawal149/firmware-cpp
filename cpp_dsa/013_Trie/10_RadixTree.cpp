/*
 * =============================================================================
 *  013_Trie / Problem 10 : Radix Tree (Compressed Trie) for Firmware Lookup Tables
 *  Source : Motion Control firmware (Hard)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  A motion controller looks up named waypoints and stations ("dock_a",
 *  "door", "drive"...) on a microcontroller with very little RAM. A plain
 *  trie wastes a node per character. A RADIX TREE compresses every chain of
 *  single-child nodes into ONE edge labelled with a whole string.
 *
 *  Design a RadixTree class:
 *    insert(key)        may SPLIT an existing edge: inserting "door" next to
 *                       "dock_a" splits the edge "dock_a" into "do" + "ck_a"
 *    contains(key)      exact match
 *    startsWith(prefix) true if any key starts with prefix (the prefix may end
 *                       in the MIDDLE of an edge label)
 *    erase(key)         false if absent. Afterwards, MERGE a node back into
 *                       its parent edge when it is not a key and has exactly
 *                       one child, so the tree stays compressed
 *    nodeCount()        nodes excluding the root
 *    keys()             all keys, sorted
 *
 *  EXAMPLE
 *    insert dock_a, dock_b, door, drive
 *
 *      (root) --"d"--> * --"o"--> * --"ck_"--> * --"a"--> [dock_a]
 *                      |          |                \--"b"--> [dock_b]
 *                      |          \--"or"--> [door]
 *                      \--"rive"--> [drive]
 *
 *    nodeCount() = 7   (a plain trie needs 13 nodes for the same keys)
 *    contains("dock")  = false      startsWith("doc") = true
 *    erase("dock_b")   -> the "ck_" node now has one child and is not a key,
 *                         so it merges: "o" node --"ck_a"--> [dock_a]
 *    nodeCount() = 5
 *
 *  TARGET : O(key length) per operation (plus the child lookup per node)
 * =============================================================================
 */
