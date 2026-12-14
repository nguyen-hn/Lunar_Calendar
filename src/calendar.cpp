#include "lunar/astro.hpp"
#include "lunar/calendar.hpp"
#include "lunar/solar_terms.hpp"
#include <chrono>

namespace lunar {

namespace {
bool is_leap_year(int yyyy) {
    return (yyyy % 4 == 0 && yyyy % 100 != 0) || (yyyy % 400 == 0);
}

int get_lunar_month11(int yy, double tz) {
    int k, off, nm, sunLong;
    off = jdn_from_date(SolarDate{31, 12, yy}) - 2415021;
    k = static_cast<int>(off / 29.530588853);
    nm = new_moon_day(k, tz);
    sunLong = sun_sector(nm, tz); // sun longitude at local midnight
    if (sunLong >= 9) {
        nm = new_moon_day(k-1, tz);
    }
    return nm;
}

int get_leap_month_offset(int a11, double tz) {
    int k, last, arc, i;
    k = static_cast<int>((a11 - 2415021.076998695) / 29.530588853 + 0.5);
    last = 0;
    i = 1; // We start with the month following lunar month 11
    arc = sun_sector(new_moon_day(k+i, tz), tz);
    do {
        last = arc;
        i++;
        arc = sun_sector(new_moon_day(k+i, tz), tz);
    } while (arc != last && i < 14);
    return i-1;
}

CanChi year_canchi(int lunar_year) {
    int can_idx = ((lunar_year + 6) % 10 + 10) % 10;
    int chi_idx = ((lunar_year + 8) % 12 + 12) % 12;
    return CanChi{can_idx, chi_idx};
}

CanChi month_canchi(int lunar_year, int lunar_month) {
    int chi_idx = (lunar_month + 1) % 12;
    int year_can_idx = ((lunar_year + 6) % 10 + 10) % 10;
    int first_month_can_idx = ((year_can_idx % 5) * 2 + 2) % 10;
    int can_idx = (first_month_can_idx + (lunar_month - 1)) % 10;
    return CanChi{can_idx, chi_idx};
}

CanChi day_canchi(const int jdn) {
    int can_idx = static_cast<int>(((jdn + 9) % 10 + 10) % 10);
    int chi_idx = static_cast<int>(((jdn + 1) % 12 + 12) % 12);
    return CanChi{can_idx, chi_idx};
}


long long iso_week1_monday_jdn(int year) {
    const long long jan4_jdn = jdn_from_date(SolarDate{4, 1, year});
    const int iso_weekday_0_mon = static_cast<int>(((jan4_jdn % 7) + 7) % 7);
    return jan4_jdn - iso_weekday_0_mon;
}

} // namespace

int weekday_idx(int jdn) {
    return static_cast<int>(((jdn + 1) % 7 + 7) % 7);
}

bool is_valid(SolarDate d) {
    if (d.year < 1 || d.month < 1 || d.month > 12 || d.day < 1)
        return false;
    const int max_day = days_in_month(d.month, d.year);
    return max_day > 0 && d.day <= max_day;
}

bool is_valid(LunarDate d) {
    if (d.year < 1 || d.month < 1 || d.month > 12 || d.day < 1 || d.day > 30) return false;
    return true;
}

int days_in_month(int month, int year) {
    if (month < 1 || month > 12) return 0;
    constexpr int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && is_leap_year(year)) {
        return 29;
    }
    return daysInMonth[month - 1];
}

std::optional<LunarDate> to_lunar(SolarDate d, double tz) {
    if (! is_valid(d) ) return std::nullopt;
    int k, dayNumber, monthStart, a11, b11, lunarDay, lunarMonth, lunarYear, lunarLeap;
    int yy = d.year;
    dayNumber = jdn_from_date(d);
    k = static_cast<int>((dayNumber - 2415021.076998695) / 29.530588853);
    monthStart = new_moon_day(k+1, tz);
    while (monthStart > dayNumber) {
        --k;
        monthStart = new_moon_day(k + 1, tz);
    }
    a11 = get_lunar_month11(yy, tz);
    b11 = a11;
    if (a11 >= monthStart) {
        lunarYear = yy;
        a11 = get_lunar_month11(yy-1, tz);
    } else {
        lunarYear = yy+1;
        b11 = get_lunar_month11(yy+1, tz);
    }
    lunarDay = dayNumber-monthStart+1;
    int diff = static_cast<int>((monthStart - a11)/29);
    lunarLeap = 0;
    lunarMonth = diff+11;
    if (b11 - a11 > 365) {
        int leapMonthDiff = get_leap_month_offset(a11, tz);
        if (diff >= leapMonthDiff) {
            lunarMonth = diff + 10;
            if (diff == leapMonthDiff) {
                lunarLeap = 1;
            }
        }
    }
    if (lunarMonth > 12) {
        lunarMonth = lunarMonth - 12;
    }
    if (lunarMonth >= 11 && diff < 4) {
        lunarYear -= 1;
    }
    return LunarDate{lunarDay, lunarMonth, lunarYear, lunarLeap != 0};
}

std::optional<SolarDate> to_solar(LunarDate d, double tz) {
    int k, a11, b11, off, leapOff, leapMonth, monthStart;
    int lunarDay = d.day, lunarMonth = d.month, lunarYear = d.year;
    bool lunarLeap = d.leap;
    if (lunarMonth < 11) {
        a11 = get_lunar_month11(lunarYear - 1, tz);
        b11 = get_lunar_month11(lunarYear, tz);
    } else {
        a11 = get_lunar_month11(lunarYear, tz);
        b11 = get_lunar_month11(lunarYear + 1, tz);
    }
    off = lunarMonth - 11;
    if (off < 0) {
        off += 12;
    }
    if (b11 - a11 > 365) {
        leapOff = get_leap_month_offset(a11, tz);
        leapMonth = leapOff - 2;
        if (leapMonth < 0) {
            leapMonth += 12;
        }
        if (lunarLeap != 0 && lunarMonth != leapMonth) {
            return std::nullopt;
        } else if (lunarLeap != 0 || off >= leapOff) {
            off += 1;
        }
    }
    if (b11 - a11 <= 365 && lunarLeap) return std::nullopt;
    k = static_cast<int>(std::floor(0.5 + (a11 - 2415021.076998695) / 29.530588853));
    monthStart = new_moon_day(k+off, tz);
    int nextMonthStart = new_moon_day(k + off + 1, tz);
    if (lunarDay < 1 || lunarDay > nextMonthStart - monthStart) return std::nullopt;
    return date_from_jdn(monthStart + lunarDay - 1);
}

std::optional<DateInfo> date_info(const SolarDate& solar_date, double tz) {
    int jdn = jdn_from_date(solar_date);
    auto l = to_lunar(solar_date, tz);
    if (l.has_value()) {
        LunarDate lunar_date = *l;
        int week_idx = weekday_idx(jdn);
        CanChi canchi_day = day_canchi(jdn);
        CanChi canchi_month = month_canchi(lunar_date.year, lunar_date.month);
        CanChi canchi_year = year_canchi(lunar_date.year);

        return DateInfo {solar_date, lunar_date, week_idx, canchi_day, canchi_month, canchi_year
            , term_of(solar_date, tz)
        };
    } else {
        return std::nullopt;
    }
}

std::optional<DateInfo> date_info(const LunarDate& lunar_date, double tz) {
    if (auto s = to_solar(lunar_date, tz)) return date_info(*s, tz);
    return std::nullopt;
}

IsoWeekInfo iso_week_of_year(const SolarDate& solar_date) {
    const int jdn = jdn_from_date(solar_date);
    int week_year = solar_date.year;
    int week1_jdn = iso_week1_monday_jdn(week_year);

    if (jdn < week1_jdn) {
        week_year = solar_date.year - 1;
        week1_jdn = iso_week1_monday_jdn(week_year);
    } else {
        const int next_week1_jdn = iso_week1_monday_jdn(solar_date.year + 1);
        if (jdn >= next_week1_jdn) {
            week_year = solar_date.year + 1;
            week1_jdn = next_week1_jdn;
        }
    }
    const int week = static_cast<int>((jdn - week1_jdn)/7) + 1;
    return IsoWeekInfo{week_year, week};
}

int week_number_of_year(const SolarDate& solar_date) {
    return iso_week_of_year(solar_date).week;
}

SolarDate today(double tz) {
    const auto now = std::chrono::system_clock::now();
    const auto offset = std::chrono::duration_cast<std::chrono::seconds>(
            std::chrono::duration<double, std::ratio<3600>>{tz});
    auto local_now = now + offset;
    const std::time_t t = std::chrono::system_clock::to_time_t(local_now);
    std::tm tm_local{};
    gmtime_r(&t, &tm_local);
    return lunar::SolarDate{tm_local.tm_mday, tm_local.tm_mon + 1, tm_local.tm_year + 1900};
    using namespace std::chrono;
    const double unix_days = duration<double, std::ratio<86400>>(
        system_clock::now().time_since_epoch()).count();
    return date_from_jdn(static_cast<int>(std::floor(unix_days + 2440587.5 + tz/24 + 0.5)));
}

} // namespace lunar
