#ifndef ENUMS_H
#define ENUMS_H

#include <string>

using namespace std;

enum class PitchSize { FIVE, SEVEN, ELEVEN };
enum class PlayerPosition { GOALKEEPER, DEFENDER, MIDFIELDER, FORWARD };
enum class Weekday { SATURDAY, SUNDAY, MONDAY, TUESDAY, WEDNESDAY, THURSDAY, FRIDAY };
enum class BookingStatus { CONFIRMED, CANCELLED };

namespace enumdetail {

// True for space, tab, carriage return and new line.
inline bool isSpaceChar(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

// Trim spaces at both ends and turn the text to lower case (no <cctype> needed).
inline string normalize(const string& s) {
    int b = 0, e = (int)s.size();
    while (b < e && isSpaceChar(s[b])) ++b;
    while (e > b && isSpaceChar(s[e - 1])) --e;
    string r;
    for (int i = b; i < e; ++i) {
        char c = s[i];
        if (c >= 'A' && c <= 'Z') c = (char)(c - 'A' + 'a');
        r += c;
    }
    return r;
}

// Returns the 0-based index for a menu number (1..count) or a name that
// matches one of names[] (any letter case). Returns -1 if nothing matches.
inline int findIndex(const string& text, const string names[], int count) {
    string t = normalize(text);
    if (t.empty()) return -1;
    bool allDigits = true;
    for (int i = 0; i < (int)t.size(); ++i)
        if (t[i] < '0' || t[i] > '9') allDigits = false;
    if (allDigits) {
        if (t.size() > 3) return -1;
        int n = 0;
        for (int i = 0; i < (int)t.size(); ++i) n = n * 10 + (t[i] - '0');
        return (n >= 1 && n <= count) ? n - 1 : -1;
    }
    for (int i = 0; i < count; ++i)
        if (t == names[i]) return i;
    return -1;
}

} // namespace enumdetail

// ---------------------------- PitchSize ------------------------------
inline string pitchSizeToString(PitchSize s) {
    switch (s) {
        case PitchSize::FIVE:   return "5-a-side";
        case PitchSize::SEVEN:  return "7-a-side";
        case PitchSize::ELEVEN: return "11-a-side";
    }
    return "Unknown";
}

inline PitchSize stringToPitchSize(const string& text, bool* ok = nullptr) {
    const PitchSize all[] = { PitchSize::FIVE, PitchSize::SEVEN, PitchSize::ELEVEN };
    const string names[] = { "five", "seven", "eleven" };
    const string shown[] = { "5-a-side", "7-a-side", "11-a-side" };
    int i = enumdetail::findIndex(text, names, 3);
    if (i < 0) i = enumdetail::findIndex(text, shown, 3);
    if (ok) *ok = (i >= 0);
    return (i >= 0) ? all[i] : all[0];
}

// -------------------------- PlayerPosition ---------------------------
inline string positionToString(PlayerPosition p) {
    switch (p) {
        case PlayerPosition::GOALKEEPER: return "Goalkeeper";
        case PlayerPosition::DEFENDER:   return "Defender";
        case PlayerPosition::MIDFIELDER: return "Midfielder";
        case PlayerPosition::FORWARD:    return "Forward";
    }
    return "Unknown";
}

inline PlayerPosition stringToPosition(const string& text, bool* ok = nullptr) {
    const PlayerPosition all[] = { PlayerPosition::GOALKEEPER, PlayerPosition::DEFENDER,
                                   PlayerPosition::MIDFIELDER, PlayerPosition::FORWARD };
    const string names[] = { "goalkeeper", "defender", "midfielder", "forward" };
    int i = enumdetail::findIndex(text, names, 4);
    if (ok) *ok = (i >= 0);
    return (i >= 0) ? all[i] : all[0];
}

// ----------------------------- Weekday -------------------------------
inline string weekdayToString(Weekday d) {
    switch (d) {
        case Weekday::SATURDAY:  return "Saturday";
        case Weekday::SUNDAY:    return "Sunday";
        case Weekday::MONDAY:    return "Monday";
        case Weekday::TUESDAY:   return "Tuesday";
        case Weekday::WEDNESDAY: return "Wednesday";
        case Weekday::THURSDAY:  return "Thursday";
        case Weekday::FRIDAY:    return "Friday";
    }
    return "Unknown";
}

inline Weekday stringToWeekday(const string& text, bool* ok = nullptr) {
    const Weekday all[] = { Weekday::SATURDAY, Weekday::SUNDAY, Weekday::MONDAY,
                            Weekday::TUESDAY, Weekday::WEDNESDAY, Weekday::THURSDAY,
                            Weekday::FRIDAY };
    const string names[] = { "saturday", "sunday", "monday", "tuesday",
                                  "wednesday", "thursday", "friday" };
    int i = enumdetail::findIndex(text, names, 7);
    if (ok) *ok = (i >= 0);
    return (i >= 0) ? all[i] : all[0];
}

// True only for the seven declared weekday values.
inline bool isValidWeekday(Weekday d) {
    switch (d) {
        case Weekday::SATURDAY:
        case Weekday::SUNDAY:
        case Weekday::MONDAY:
        case Weekday::TUESDAY:
        case Weekday::WEDNESDAY:
        case Weekday::THURSDAY:
        case Weekday::FRIDAY:
            return true;
    }
    return false;
}

// -------------------------- BookingStatus ----------------------------
inline string statusToString(BookingStatus s) {
    switch (s) {
        case BookingStatus::CONFIRMED: return "CONFIRMED";
        case BookingStatus::CANCELLED: return "CANCELLED";
    }
    return "Unknown";
}

inline BookingStatus stringToStatus(const string& text, bool* ok = nullptr) {
    const BookingStatus all[] = { BookingStatus::CONFIRMED, BookingStatus::CANCELLED };
    const string names[] = { "confirmed", "cancelled" };
    int i = enumdetail::findIndex(text, names, 2);
    if (ok) *ok = (i >= 0);
    return (i >= 0) ? all[i] : all[0];
}

#endif // ENUMS_H

#endif
