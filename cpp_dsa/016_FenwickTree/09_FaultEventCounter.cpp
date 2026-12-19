/*
 * =============================================================================
 *  016_FenwickTree / Problem 09 : Fault Event Counter (Offline 2D Counting)
 *  Source : Motion Control / Diagnostics (Medium-Hard)
 *  Tier   : DESCRIPTION ONLY - interview mode, design everything yourself
 * =============================================================================
 *
 *  DESCRIPTION
 *  After a test drive, the diagnostics tool loads every drive-fault event of
 *  the vehicle: (timestamp in microseconds up to 10^12, severity 1..5). The
 *  reliability team then runs many queries of the form
 *      count(t1, t2, minSeverity)
 *          = number of events with t1 <= t <= t2 AND severity >= minSeverity
 *
 *  All events and all queries are known up front (OFFLINE). Design a
 *  FaultEventCounter class that answers them all in O((E + Q) log E):
 *    - COMPRESS timestamps to ranks 1..E (they are up to 10^12, a Fenwick
 *      tree cannot be indexed by them directly)
 *    - sort events by severity DESCENDING and queries by minSeverity
 *      DESCENDING
 *    - sweep: before answering a query, insert (add 1 at its time rank)
 *      every event with severity >= the query's minSeverity; the answer is a
 *      Fenwick range sum over the time ranks of [t1, t2]
 *    - return answers in the ORIGINAL query order
 *  Converting a 2D condition into "sweep one dimension, Fenwick the other"
 *  is one of the most useful offline techniques.
 *
 *  EXAMPLE
 *    events: (100,2) (250,5) (300,1) (420,4) (500,5) (610,3)
 *    count(200, 500, 4)  = 3      (250, 420, 500)
 *    count(0, 1000, 5)   = 2
 *    count(301, 419, 1)  = 0
 *    count(100, 300, 1)  = 3
 *
 *  TARGET : O((E + Q) log E)
 * =============================================================================
 */
