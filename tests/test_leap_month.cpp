// Test tháng nhuận (lịch Việt Nam, UTC+7 trừ khi ghi khác)
#include "lunar/calendar.hpp"
#include "lunar/astro.hpp"
#include <cstdio>

using namespace lunar;

static int fails = 0;
#define CHECK(cond, ...)                                    \
    do {                                                    \
        if (!(cond)) {                                      \
            ++fails;                                        \
            std::printf("FAIL %s:%d: ", __FILE__, __LINE__); \
            std::printf(__VA_ARGS__);                       \
            std::printf("\n");                              \
        }                                                   \
    } while (0)

// Trả về tháng nhuận của năm âm `y` (1..12), 0 nếu không nhuận, -1 nếu có >1 tháng nhuận (lỗi).
static int leap_month_of(int y, double tz) {
    int found = 0;
    for (int m = 1; m <= 12; ++m) {
        if (to_solar(LunarDate{1, m, y, true}, tz)) {
            if (found) return -1;
            found = m;
        }
    }
    return found;
}

static bool same(SolarDate a, SolarDate b) {
    return a.day == b.day && a.month == b.month && a.year == b.year;
}

// 1. Năm nào nhuận tháng mấy
static void test_leap_month_number() {
    struct { int year, month; } table[] = {
        {1982, 4}, {1985, 2}, {1987, 7}, {1990, 5}, {1993, 3}, {1995, 8}, {1998, 5},
        {2001, 4}, {2004, 2}, {2006, 7}, {2009, 5}, {2012, 4}, {2014, 9},
        {2017, 6}, {2020, 4}, {2023, 2}, {2025, 6}, {2028, 5}, {2031, 3},
        {2033, 11}, {2036, 6},
    };
    for (auto t : table) {
        int got = leap_month_of(t.year, 7.0);
        CHECK(got == t.month, "năm %d: muốn nhuận tháng %d, được %d", t.year, t.month, got);
    }
    // Năm không nhuận: không tháng nào được nhận leap = true
    for (int y : {2018, 2019, 2021, 2022, 2024, 2026, 2027}) {
        int got = leap_month_of(y, 7.0);
        CHECK(got == 0, "năm %d không nhuận, nhưng được tháng %d", y, got);
    }
}

// 2. Đúng năm có nhuận nhưng hỏi sai tháng → nullopt
static void test_wrong_leap_month() {
    CHECK(!to_solar(LunarDate{1, 3, 2023, true}, 7.0), "2023 nhuận tháng 2, không có 3 nhuận");
    CHECK(!to_solar(LunarDate{1, 5, 2025, true}, 7.0), "2025 nhuận tháng 6, không có 5 nhuận");
    CHECK(!to_solar(LunarDate{15, 8, 2024, true}, 7.0), "2024 không nhuận");
}

// 3. Ngày bắt đầu tháng thường và tháng nhuận (hai chiều)
static void test_leap_month_start() {
    struct { int year, month; SolarDate regular, leap; } table[] = {
        {2012, 4, {21, 4, 2012}, {21, 5, 2012}},
        {2014, 9, {24, 9, 2014}, {24, 10, 2014}},
        {2017, 6, {24, 6, 2017}, {23, 7, 2017}},
        {2020, 4, {23, 4, 2020}, {23, 5, 2020}},
        {2023, 2, {20, 2, 2023}, {22, 3, 2023}},
        {2025, 6, {25, 6, 2025}, {25, 7, 2025}},
    };
    for (auto t : table) {
        auto reg = to_solar(LunarDate{1, t.month, t.year, false}, 7.0);
        auto lp  = to_solar(LunarDate{1, t.month, t.year, true}, 7.0);
        CHECK(reg && same(*reg, t.regular), "1/%d/%d thường: sai ngày bắt đầu", t.month, t.year);
        CHECK(lp && same(*lp, t.leap), "1/%d/%d nhuận: sai ngày bắt đầu", t.month, t.year);

        // Chiều ngược: ngày đầu tháng nhuận → leap = true
        LunarDate l = *to_lunar(t.leap, 7.0);
        CHECK(l.day == 1 && l.month == t.month && l.year == t.year && l.leap,
              "%02d/%02d/%d phải là 1/%d nhuận, được %d/%d%s",
              t.leap.day, t.leap.month, t.leap.year, t.month, l.day, l.month, l.leap ? "L" : "");

        // Ngày trước đó là ngày cuối của tháng THƯỜNG cùng số (29 hoặc 30)
        LunarDate prev = *to_lunar(date_from_jdn(jdn_from_date(t.leap) - 1), 7.0);
        CHECK(prev.month == t.month && !prev.leap && (prev.day == 29 || prev.day == 30),
              "ngày trước 1/%d nhuận %d phải là cuối tháng %d thường, được %d/%d%s",
              t.month, t.year, t.month, prev.day, prev.month, prev.leap ? "L" : "");
    }
}

// 4. Múi giờ đổi tháng nhuận: 1984/1985
//    VN (UTC+7): 1984 không nhuận, 1985 nhuận tháng 2.
//    TQ (UTC+8): 1984 nhuận tháng 10, 1985 không nhuận.
static void test_timezone_changes_leap() {
    CHECK(leap_month_of(1984, 7.0) == 0, "1984 VN không nhuận");
    CHECK(leap_month_of(1985, 7.0) == 2, "1985 VN nhuận tháng 2");
    CHECK(leap_month_of(1984, 8.0) == 10, "1984 TQ nhuận tháng 10");
    CHECK(leap_month_of(1985, 8.0) == 0, "1985 TQ không nhuận");
    // 1987: VN nhuận tháng 7 (đã đối chiếu uhm.vn), TQ nhuận tháng 6
    CHECK(leap_month_of(1987, 7.0) == 7, "1987 VN nhuận tháng 7");
    CHECK(leap_month_of(1987, 8.0) == 6, "1987 TQ nhuận tháng 6");
}

// 5. Tính chất 1900..2100
//    - mỗi năm nhiều nhất một tháng nhuận
//    - năm nhuận dài 383..385 ngày (13 tháng), năm thường 353..355 ngày (12 tháng)
//    - khoảng 7 năm nhuận mỗi 19 năm (chu kỳ Meton) → 201 năm có ~74 năm nhuận
static void test_properties() {
    int leap_years = 0;
    for (int y = 1900; y <= 2100; ++y) {
        int lm = leap_month_of(y, 7.0);
        CHECK(lm >= 0, "năm %d có hơn một tháng nhuận", y);
        if (lm > 0) ++leap_years;

        auto tet      = to_solar(LunarDate{1, 1, y, false}, 7.0);
        auto tet_next = to_solar(LunarDate{1, 1, y + 1, false}, 7.0);
        if (!tet || !tet_next) {
            CHECK(false, "không tính được Tết %d hoặc %d", y, y + 1);
            continue;
        }
        int len = jdn_from_date(*tet_next) - jdn_from_date(*tet);
        if (lm > 0)
            CHECK(len >= 383 && len <= 385, "năm %d nhuận nhưng dài %d ngày", y, len);
        else
            CHECK(len >= 353 && len <= 355, "năm %d thường nhưng dài %d ngày", y, len);
    }
    CHECK(leap_years >= 73 && leap_years <= 75, "1900..2100 có %d năm nhuận, mong ~74", leap_years);
}

int main() {
    test_leap_month_number();
    test_wrong_leap_month();
    test_leap_month_start();
    test_timezone_changes_leap();
    test_properties();
    if (fails == 0) std::printf("test_leap_month: OK\n");
    return fails ? 1 : 0;
}
