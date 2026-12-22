#ifndef MAPPING_69_H
#define MAPPING_69_H

#include "mapping_base.h"

namespace Mapping69 {

static constexpr const char* MAPPING_NAME = "69cm qlockthree 11x11";
static constexpr const char* MAPPING_ID = "69cm";
static constexpr const char* MAPPING_LANGUAGE = "DE";
static constexpr uint16_t MAPPING_TOTAL_LEDS = 125;
static constexpr const char* MAPPING_DESCRIPTION = "69cm German qlockthree with 11x11 grid, weekdays, and 4 corner dots";

// Serpentine LED layout (bottom=row10, top=row0):
// Row 0  (L→R): LED(col) = 112 + col   [112..122]
// Row 1  (R→L): LED(col) = 111 - col   [111..101]
// Row 2  (L→R): LED(col) =  90 + col   [ 90..100]
// Row 3  (R→L): LED(col) =  89 - col   [ 89.. 79]
// Row 4  (L→R): LED(col) =  68 + col   [ 68.. 78]
// Row 5  (R→L): LED(col) =  67 - col   [ 67.. 57]
// Row 6  (L→R): LED(col) =  46 + col   [ 46.. 56]
// Row 7  (R→L): LED(col) =  45 - col   [ 45.. 35]
// Row 8  (L→R): LED(col) =  24 + col   [ 24.. 34]
// Row 9  (R→L): LED(col) =  23 - col   [ 23.. 13]
// Row 10 (L→R): LED(col) =   1 + col   [  1.. 11]
// Corner dots: 0 (BL), 12 (BR), 123 (TR), 124 (TL)
//
// Grid:
// Row 0:  E  S  M  I  S  T  E  F  Ü  N  F
// Row 1:  Z  E  H  N  Z  W  A  N  Z  I  G
// Row 2:  D  R  E  I  V  I  E  R  T  E  L
// Row 3:  V  O  R  D  M  D  F  N  A  C  H
// Row 4:  H  A  L  B  M  E  L  F  Ü  N  F
// Row 5:  E  I  N  S  E  D  E  Z  W  E  I
// Row 6:  D  R  E  I  P  M  J  V  I  E  R
// Row 7:  S  E  C  H  S  N  L  A  C  H  T
// Row 8:  S  I  E  B  E  N  Z  W  Ö  L  F
// Row 9:  Z  E  H  N  E  U  N  S  U  H  R
// Row 10: O  D  M  D  M  D  F  S  S  U  G

static const WordMapping BASE_WORDS[] = {
    {"ES",  112, 2, false},   // Row 0, cols 0-1
    {"IST", 115, 3, false},   // Row 0, cols 3-5
};

static const WordMapping HOUR_WORDS[] = {
    {"ZWÖLF",  30, 5, false},  // Row 8  L→R, cols 6-10
    {"EINS",   64, 4, false},  // Row 5  R→L, cols 0-3
    {"ZWEI",   57, 4, false},  // Row 5  R→L, cols 7-10
    {"DREI",   46, 4, false},  // Row 6  L→R, cols 0-3
    {"VIER",   53, 4, false},  // Row 6  L→R, cols 7-10
    {"FÜNF",   75, 4, false},  // Row 4  L→R, cols 7-10
    {"SECHS",  41, 5, false},  // Row 7  R→L, cols 0-4
    {"SIEBEN", 24, 6, false},  // Row 8  L→R, cols 0-5
    {"ACHT",   35, 4, false},  // Row 7  R→L, cols 7-10
    {"NEUN",   17, 4, false},  // Row 9  R→L, cols 3-6
    {"ZEHN",   20, 4, false},  // Row 9  R→L, cols 0-3
    {"ELF",    73, 3, false},  // Row 4  L→R, cols 5-7
};

static const WordMapping MINUTE_WORDS[] = {
    {"FÜNF",        119, 4,  false},  // Row 0  L→R, cols 7-10
    {"ZEHN",        108, 4,  false},  // Row 1  R→L, cols 0-3
    {"VIERTEL",      94, 7,  false},  // Row 2  L→R, cols 4-10
    {"ZWANZIG",     101, 7,  false},  // Row 1  R→L, cols 4-10
    {"DREIVIERTEL",  90, 11, false},  // Row 2  L→R, cols 0-10
    {"HALB",         68, 4,  false},  // Row 4  L→R, cols 0-3
};

static const WordMapping CONNECTOR_WORDS[] = {
    {"VOR",  87, 3, false},  // Row 3  R→L, cols 0-2
    {"NACH", 79, 4, false},  // Row 3  R→L, cols 7-10
    {"UHR",  13, 3, false},  // Row 9  R→L, cols 8-10
};

static const uint8_t MINUTE_DOTS[] = {124, 123, 12, 0};

static constexpr uint8_t STATUS_LED_WIFI   = 11;   // Row 10, col 10 (G)
static constexpr uint8_t STATUS_LED_SYSTEM = 10;   // Row 10, col  9 (U)

static const uint8_t STARTUP_SEQUENCE[] = {
    1,  2,  3,  4,  5,  6,  7,  8,  9,  10,  11,
    23, 22, 21, 20, 19, 18, 17, 16, 15, 14,  13,
    24, 25, 26, 27, 28, 29, 30, 31, 32, 33,  34,
    45, 44, 43, 42, 41, 40, 39, 38, 37, 36,  35,
    46, 47, 48, 49, 50, 51, 52, 53, 54, 55,  56,
    67, 66, 65, 64, 63, 62, 61, 60, 59, 58,  57,
    68, 69, 70, 71, 72, 73, 74, 75, 76, 77,  78,
    89, 88, 87, 86, 85, 84, 83, 82, 81, 80,  79,
    90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100,
   111,110,109,108,107,106,105,104,103,102, 101,
   112,113,114,115,116,117,118,119,120,121, 122,
};

static constexpr uint16_t STARTUP_SEQUENCE_LENGTH = sizeof(STARTUP_SEQUENCE) / sizeof(STARTUP_SEQUENCE[0]);

// Weekday LEDs — Row 10 L→R: O D M D M D F S S U G (cols 2-8)
// Mo=col2(LED3), Di=col3(LED4), Mi=col4(LED5), Do=col5(LED6), Fr=col6(LED7), Sa=col7(LED8), So=col8(LED9)
static const WordMapping WEEKDAY_WORDS[] = {
    {"M", 3, 1, false},   // Monday    (Montag)
    {"D", 4, 1, false},   // Tuesday   (Dienstag)
    {"M", 5, 1, false},   // Wednesday (Mittwoch)
    {"D", 6, 1, false},   // Thursday  (Donnerstag)
    {"F", 7, 1, false},   // Friday    (Freitag)
    {"S", 8, 1, false},   // Saturday  (Samstag)
    {"S", 9, 1, false},   // Sunday    (Sonntag)
};

static const WordMapping SPECIAL_WORDS[] = {
    {"HAPPY",    112, 5, false},  // Row 0, cols 0-4
    {"BIRTHDAY",  68, 8, false},  // Row 4, cols 0-7
};

// +---------+---------------------------+
// | Minutes | Display                   |
// +---------+---------------------------+
// | 00-04   | ES IST X UHR              |
// | 05-09   | ES IST FÜNF NACH X        |
// | 10-14   | ES IST ZEHN NACH X        |
// | 15-19   | ES IST VIERTEL NACH X     |
// | 20-24   | ES IST ZWANZIG NACH X     |
// | 25-29   | ES IST FÜNF VOR HALB X+1  |
// | 30-34   | ES IST HALB X+1           |
// | 35-39   | ES IST FÜNF NACH HALB X+1 |
// | 40-44   | ES IST ZWANZIG VOR X+1    |
// | 45-49   | ES IST DREIVIERTEL X+1    |
// | 50-54   | ES IST ZEHN VOR X+1       |
// | 55-59   | ES IST FÜNF VOR X+1       |
// +---------+---------------------------+

inline bool shouldShowBaseWords() { return true; }

inline uint8_t getHourWordIndex(uint8_t hour, uint8_t minute) {
    if (minute >= 25) hour = (hour + 1) % 24;
    return hour % 12;
}

inline int8_t getMinuteWordIndex(uint8_t minute) {
    if (minute >=  5 && minute < 10) return 0;   // FÜNF
    if (minute >= 10 && minute < 15) return 1;   // ZEHN
    if (minute >= 15 && minute < 20) return 2;   // VIERTEL
    if (minute >= 20 && minute < 25) return 3;   // ZWANZIG
    if (minute >= 25 && minute < 40) return 5;   // HALB
    if (minute >= 40 && minute < 45) return 3;   // ZWANZIG (vor)
    if (minute >= 45 && minute < 50) return 4;   // DREIVIERTEL
    if (minute >= 50 && minute < 55) return 1;   // ZEHN (vor)
    if (minute >= 55)                return 0;   // FÜNF (vor)
    return -1;
}

inline int8_t getMinutePrefixWordIndex(uint8_t minute) {
    if (minute >= 25 && minute < 30) return 0;   // FÜNF vor halb
    if (minute >= 35 && minute < 40) return 0;   // FÜNF nach halb
    return -1;
}

inline int8_t getConnectorWordIndex(uint8_t minute) {
    if (minute <   5) return 2;   // UHR
    if (minute <  25) return 1;   // NACH
    if (minute <  30) return 0;   // VOR  (fünf vor halb)
    if (minute <  35) return -1;  // —    (halb)
    if (minute <  40) return 1;   // NACH (fünf nach halb)
    if (minute <  45) return 0;   // VOR  (zwanzig vor)
    if (minute <  50) return -1;  // —    (dreiviertel)
    return 0;                     // VOR  (zehn/fünf vor)
}

inline uint8_t getMinuteDots(uint8_t minute) { return minute % 5; }

inline bool isHalfPast(uint8_t minute) { return minute >= 25 && minute < 35; }

inline bool isDreiViertel(uint8_t minute) { return minute >= 45 && minute < 50; }

inline uint8_t getWeekdayIndex(uint8_t weekday) {
    if (weekday == 0) return 6;  // Sunday
    return weekday - 1;
}

inline bool shouldShowWeekday() { return true; }

} // namespace Mapping69

#endif // MAPPING_69_H
