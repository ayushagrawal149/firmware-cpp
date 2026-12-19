/*
 * =============================================================================
 *  015_SegmentTree / Problem 08 : Shared Conveyor Slot Booker (Sparse Segment Tree)
 *  Source : Motion Planning / Scheduling (Hard)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  Several pick-and-place robots share one conveyor that can carry at most
 *  C parts at the same time. A robot books the conveyor for a half-open time
 *  window [start, end). A booking is accepted only if, after adding it, no
 *  instant has more than C overlapping bookings; otherwise it is rejected
 *  and changes nothing.
 *
 *  Times go up to 10^9 and bookings arrive ONLINE (you cannot pre-collect all
 *  coordinates to compress them). Design a ConveyorBooker class using a
 *  DYNAMIC (sparse) segment tree over [0, 10^9):
 *    - nodes are created only when an update needs to go inside them
 *    - each node stores the max overlap in its range and a lazy "add" tag
 *    - book(start, end) = query max on [start, end); if max + 1 > C reject,
 *      else range-add +1 on [start, end)
 *    - cancel(start, end) for a previously ACCEPTED booking: range-add -1
 *    - nodeCount() so you can see the memory stays O(bookings * log range)
 *
 *  EXAMPLE  (C = 2)
 *    book(10, 20) -> true      book(50, 60) -> true
 *    book(10, 40) -> true      book(5, 15)  -> false   (3 overlaps at 10..15)
 *    book(5, 10)  -> true      book(25, 55) -> true
 *  (With C = 2 this is LeetCode 731, My Calendar II.)
 *
 *  CONSTRAINTS
 *    up to 10^5 bookings, 0 <= start < end <= 10^9
 *
 *  TARGET : O(log range) per booking; memory O(bookings * log range)
 * =============================================================================
 */
