/*
 * =============================================================================
 *  002_String / Problem 03 : NMEA GPS Sentence Framer + GGA Parser
 *  Source : Motion Planning / Localization (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  A GPS receiver streams NMEA-0183 text over UART one byte at a time:
 *
 *    $GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,M,,*47\r\n
 *
 *  Part A - NmeaFramer (byte stream -> sentences)
 *    push(char) returns a complete sentence when '\n' ends one.
 *      - '$' always starts a new sentence (discard any partial one).
 *      - '\r' is ignored. Bytes before the first '$' are ignored.
 *      - Sentences longer than 82 chars are dropped (buffer overflow guard).
 *      - The returned sentence includes '$' but not "\r\n".
 *
 *  Part B - NmeaParser
 *    validateChecksum: XOR of every char strictly between '$' and '*' must
 *      equal the two hex digits after '*'.
 *    split: split on ',' KEEPING empty fields ("a,,b" -> "a", "", "b").
 *    parseGga -> GpsFix, or std::nullopt when the sentence is not GGA, the
 *      checksum fails, a field is missing, or fix quality == 0 (no fix).
 *      GGA fields after the talker id:
 *        [1] UTC hhmmss  [2] lat ddmm.mmmm  [3] N/S  [4] lon dddmm.mmmm
 *        [5] E/W  [6] fix quality  [7] satellites  [8] HDOP  [9] altitude
 *      Degrees = dd + mm.mmmm / 60, negative for S and W.
 *
 *  EXAMPLE
 *    the sentence above -> lat 48.1173, lon 11.516667, quality 1,
 *                          8 satellites, HDOP 0.9, altitude 545.4 m
 *
 *  TARGET : O(n) per sentence, no std::regex
 * =============================================================================
 */

#include <cmath>
#include <iostream>
#include <optional>
#include <string>
#include <vector>

struct GpsFix {
    std::string utcTime;
    double latitudeDeg = 0.0;
    double longitudeDeg = 0.0;
    int fixQuality = 0;
    int satellites = 0;
    double hdop = 0.0;
    double altitudeM = 0.0;
};

class NmeaFramer {
public:
    std::optional<std::string> push(char c) {
        // TODO: implement the framing rules from Part A
        (void)c;
        return std::nullopt;
    }

private:
    static constexpr std::size_t kMaxSentenceLength = 82;
    std::string buffer_;
    bool inSentence_ = false;
};

class NmeaParser {
public:
    std::optional<GpsFix> parseGga(const std::string& sentence) const {
        // TODO 1: validateChecksum, else nullopt
        // TODO 2: take the body between '$' and '*', split on ','
        // TODO 3: fields[0] must end with "GGA" (GPGGA, GNGGA, ...)
        // TODO 4: convert fields; fixQuality == 0 -> nullopt
        (void)sentence;
        return std::nullopt;
    }

    static bool validateChecksum(const std::string& sentence) {
        // TODO: find '$' and '*', XOR the chars between, compare with hex digits
        (void)sentence;
        return false;
    }

    static std::vector<std::string> split(const std::string& body, char delimiter) {
        // TODO: keep empty fields
        (void)body;
        (void)delimiter;
        return {};
    }

private:
    // "4807.038", "N" -> 48.1173      "07030.600", "W" -> -70.51
    static double toDegrees(const std::string& value, const std::string& hemisphere) {
        // TODO: degrees are everything before the last two digits ahead of '.'
        (void)value;
        (void)hemisphere;
        return 0.0;
    }
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}
static bool near(double a, double b, double eps = 1e-4) { return std::fabs(a - b) < eps; }

int main() {
    const std::string north = "$GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,M,,*47";
    const std::string south = "$GPGGA,092750,3345.120,S,07030.600,W,2,10,1.1,12.0,M,30.1,M,,*77";
    const std::string noFix = "$GPGGA,092751,3345.120,S,07030.600,W,0,00,,,M,,M,,*5A";

    check(NmeaParser::validateChecksum(north), "valid checksum");
    check(!NmeaParser::validateChecksum(
              "$GPGGA,123519,4807.038,N,01131.000,E,1,09,0.9,545.4,M,46.9,M,,*47"),
          "corrupted sentence rejected");
    check(NmeaParser::split("a,,b", ',') == std::vector<std::string>{"a", "", "b"},
          "split keeps empty fields");

    NmeaParser parser;
    auto fix = parser.parseGga(north);
    check(fix && near(fix->latitudeDeg, 48.1173) && near(fix->longitudeDeg, 11.516667),
          "north/east coordinates");
    check(fix && fix->satellites == 8 && near(fix->altitudeM, 545.4) && fix->utcTime == "123519",
          "satellites, altitude, time");

    auto sw = parser.parseGga(south);
    check(sw && near(sw->latitudeDeg, -33.752) && near(sw->longitudeDeg, -70.51),
          "south/west are negative");
    check(!parser.parseGga(noFix), "fix quality 0 rejected");
    check(!parser.parseGga("$GPRMC,123519,A*00"), "non-GGA rejected");

    NmeaFramer framer;
    const std::string stream = "noise$GPG$" + north.substr(1) + "\r\n";
    std::vector<std::string> sentences;
    for (char ch : stream) {
        if (auto s = framer.push(ch)) sentences.push_back(*s);
    }
    check(sentences.size() == 1 && sentences[0] == north, "framer restarts on '$'");
    return 0;
}
