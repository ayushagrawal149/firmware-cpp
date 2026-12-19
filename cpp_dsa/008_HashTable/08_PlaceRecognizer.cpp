/*
 * =============================================================================
 *  008_HashTable / Problem 08 : Loop-Closure Place Recognizer (Inverted Index)
 *  Source : Motion Planning / SLAM (Medium)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  A SLAM system stores KEYFRAMES; each keyframe is described by the set of
 *  landmark ids (visual words) it observed. When the robot returns to a
 *  place it has seen before, it must recognise it (LOOP CLOSURE) so the map
 *  can be corrected.
 *
 *  Design a PlaceRecognizer class:
 *    addKeyframe(keyframeId, landmarkIds)
 *        keyframe ids are increasing; landmark ids may repeat inside one call
 *        (count each landmark once per keyframe)
 *    queryCandidates(landmarkIds, minShared, excludeRecent)
 *        previous keyframes sharing at least minShared DISTINCT landmarks
 *        with the query, EXCLUDING the excludeRecent most recently added
 *        keyframes (they are trivially similar - the robot just left them).
 *        Sorted by shared count descending, then keyframe id ascending.
 *
 *  Scanning every keyframe is O(keyframes * landmarks). Use an INVERTED
 *  INDEX: unordered_map<landmarkId, vector<keyframeId>>, then count votes
 *  per keyframe in a second hash map, touching only keyframes that share at
 *  least one landmark.
 *
 *  EXAMPLE
 *    KF0 {1,2,3,4}   KF1 {3,4,5}   KF2 {5,6,7}   KF3 {7,8,9}
 *    queryCandidates({1,2,3,9}, minShared 2, excludeRecent 1)
 *      KF3 is excluded (most recent); KF0 shares {1,2,3} -> 3;
 *      KF1 shares {3} -> 1 (below minShared)
 *      -> [(KF0, 3)]
 *
 *  CONSTRAINTS
 *    up to 10^5 keyframes, ~200 landmarks per keyframe, 10^6 landmark ids
 *
 *  TARGET : query cost proportional to the total length of the posting lists
 *           of the query's landmarks, not to the number of keyframes
 * =============================================================================
 */
