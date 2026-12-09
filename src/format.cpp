#include "lunar/format.hpp"
#include "lunar/calendar.hpp"
#include "lunar/astro.hpp"
#include <ostream>
#include <cstdio>
#include <charconv>
#include <array>
#include <optional>
#include <iostream>

namespace lunar {

namespace {
template<typename T>
std::optional<T> parse_date(std::string_view s) {
    static_assert(std::is_same_v<T, lunar::SolarDate> || std::is_same_v<T, lunar::LunarDate>,
        "T must be SolarDate or LunarDate");

    const char* ptr = s.data();
    const char* end = s.data() + s.size();
    auto num = [&](int& out) {
        auto r = std::from_chars(ptr, end, out);
        if (r.ec != std::errc{}) return false;
        ptr = r.ptr;
        return true;
    };
    auto sep = [&] {
        if (ptr == end || (*ptr != '-' && *ptr != '/')) return false;
        ++ptr;
        return true;
    };

    int day = 0, month = 0, year = 0;
    bool isLeap = false;
    if (!num(day) || !sep() || !num(month)) return std::nullopt;
    if (ptr < end && (*ptr == 'L' || *ptr == 'l')) {
        isLeap = true;
        ++ptr;
    }
    if (!sep() || !num(year) || ptr != end) return std::nullopt;

    if constexpr (std::is_same_v<T, lunar::SolarDate>) {
        if (isLeap) {
            return std::nullopt;
        }
        return lunar::SolarDate{day, month, year};
    } else if constexpr (std::is_same_v<T, lunar::LunarDate>) {
        return lunar::LunarDate{day, month, year, isLeap};
    } else {
        return std::nullopt;
    }
}

std::string zodiac_sign(const SolarDate& solar, Language lang) {
    const int m = solar.month;
    const int d = solar.day;
    const bool en = (lang == Language::En);

    if ((m == 1 && d >= 20) || (m == 2 && d <= 18)) return en ? "Aquarius ♒" : "Bảo Bình ♒";
    if ((m == 2 && d >= 19) || (m == 3 && d <= 20)) return en ? "Pisces ♓" : "Song Ngư ♓";
    if ((m == 3 && d >= 21) || (m == 4 && d <= 19)) return en ? "Aries ♈" : "Bạch Dương ♈";
    if ((m == 4 && d >= 20) || (m == 5 && d <= 20)) return en ? "Taurus ♉" : "Kim Ngưu ♉";
    if ((m == 5 && d >= 21) || (m == 6 && d <= 21)) return en ? "Gemini ♊" : "Song Tử ♊";
    if ((m == 6 && d >= 22) || (m == 7 && d <= 22)) return en ? "Cancer ♋" : "Cự Giải ♋";
    if ((m == 7 && d >= 23) || (m == 8 && d <= 22)) return en ? "Leo ♌" : "Sư Tử ♌";
    if ((m == 8 && d >= 23) || (m == 9 && d <= 22)) return en ? "Virgo ♍" : "Xử Nữ ♍";
    if ((m == 9 && d >= 23) || (m == 10 && d <= 23)) return en ? "Libra ♎" : "Thiên Bình ♎";
    if ((m == 10 && d >= 24) || (m == 11 && d <= 22)) return en ? "Scorpio ♏" : "Bọ Cạp ♏";
    if ((m == 11 && d >= 23) || (m == 12 && d <= 21)) return en ? "Sagittarius ♐" : "Nhân Mã ♐";
    return en ? "Capricorn ♑" : "Ma Kết ♑";
}

constexpr std::array<const char*, 10> kCan = {
    "Giáp", "Ất", "Bính", "Đinh", "Mậu",
    "Kỷ", "Canh", "Tân", "Nhâm", "Quý"
};

constexpr std::array<const char*, 12> kChi = {
    "Tý", "Sửu", "Dần", "Mão", "Thìn", "Tỵ",
    "Ngọ", "Mùi", "Thân", "Dậu", "Tuất", "Hợi"
};

constexpr std::array<const char*, 7> kWeekdayVi = {
    "Chủ nhật", "Thứ hai", "Thứ ba", "Thứ tư",
    "Thứ năm", "Thứ sáu", "Thứ bảy"
};

constexpr std::array<const char*, 7> kWeekdayEn = {
    "Sunday", "Monday", "Tuesday", "Wednesday",
    "Thursday", "Friday", "Saturday"
};

constexpr std::array<const char*, 12> kMonthEn = {
    "January", "February", "March", "April", "May", "June",
    "July", "August", "September", "October", "November", "December"
};

constexpr std::array<const char*, 12> kMonthVi = {
    "Tháng 1", "Tháng 2", "Tháng 3", "Tháng 4", "Tháng 5", "Tháng 6",
    "Tháng 7", "Tháng 8","Tháng 9", "Tháng 10", "Tháng 11", "Tháng 12"
};

constexpr std::array<const char*, 7> kWeekdayAbbrEn = {
    "Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"
};
constexpr std::array<const char*, 7> kWeekdayAbbrVi = {
    "T2", "T3", "T4", "T5", "T6", "T7", "CN"
};

constexpr const char* Reset       = "\033[0m";
constexpr const char* Bold        = "\033[1m";
constexpr const char* Dim         = "\033[2m";
constexpr const char* Italic      = "\033[3m";
constexpr const char* Underline   = "\033[4m";

// Normal foreground
constexpr const char* Black       = "\033[0;30m";
constexpr const char* Red         = "\033[0;31m";
constexpr const char* Green       = "\033[0;32m";
constexpr const char* Yellow      = "\033[0;33m";
constexpr const char* Blue        = "\033[0;34m";
constexpr const char* Magenta     = "\033[0;35m";
constexpr const char* Cyan        = "\033[0;36m";
constexpr const char* White       = "\033[0;37m";

// Bold foreground
constexpr const char* BoldRed     = "\033[1;31m";
constexpr const char* BoldGreen   = "\033[1;32m";
constexpr const char* BoldYellow  = "\033[1;33m";
constexpr const char* BoldBlue    = "\033[1;34m";
constexpr const char* BoldMagenta = "\033[1;35m";
constexpr const char* BoldCyan    = "\033[1;36m";
constexpr const char* BoldWhite   = "\033[1;37m";

// Bright foreground
constexpr const char* Gray        = "\033[0;90m";
constexpr const char* BrightRed   = "\033[0;91m";
constexpr const char* BrightGreen = "\033[0;92m";
constexpr const char* BrightYellow= "\033[0;93m";
constexpr const char* BrightBlue  = "\033[0;94m";
constexpr const char* BrightMag   = "\033[0;95m";
constexpr const char* BrightCyan  = "\033[0;96m";
constexpr const char* BrightWhite = "\033[0;97m";

const char* weekday_label(int idx, Language lang) {
    const int safe_idx = ((idx % 7) + 7) % 7;
    return (lang == Language::En) ? kWeekdayEn[safe_idx] : kWeekdayVi[safe_idx];
}

std::string colorize(std::string_view text, const char* ansi_code, bool enabled) {
    if (!enabled || ansi_code == nullptr) return std::string(text);
    return std::string(ansi_code) + std::string(text) + Reset;
}

} // namespace

std::string get_month_label(int month, Language lang) {
    if (month < 1 || month > 12) return std::string{};
    return (lang == Language::En) ? kMonthEn[month - 1] : kMonthVi[month - 1];
}

std::string to_string(const SolarDate& solar_date) {
    char buf[32];
    const char* fmt = "%02d/%02d/%04d";
    int len = std::snprintf(buf, sizeof(buf), fmt, solar_date.day, solar_date.month, solar_date.year);
    if (len <= 0) return {};
    return std::string(buf, len);
}

std::string to_string(const LunarDate& lunar_date) {
    char buf[32];
    const char* fmt = (lunar_date.leap) ? "%02d/%02dL/%04d" : "%02d/%02d/%04d";
    int len = std::snprintf(buf, sizeof(buf), fmt, lunar_date.day, lunar_date.month, lunar_date.year);
    if (len <= 0) return {};
    return std::string(buf, len);
}

std::string to_string(const SolarTerm& solar_term) {
    return std::string(solar_term.name) + ": " + to_string(solar_term.date);
}

std::string to_string(const CanChi& canchi) {
    return std::string{kCan[canchi.can_idx]} + " " + std::string{kChi[canchi.chi_idx]};
}

std::ostream& operator<<(std::ostream& out, const SolarDate& solar_date) {
    out << to_string(solar_date);
    return out;
}

std::ostream& operator<<(std::ostream& out, const LunarDate& lunar_date) {
    out << to_string(lunar_date);
    return out;
}

std::ostream& operator<<(std::ostream& out, const SolarTerm& solar_term) {
    out << to_string(solar_term);
    return out;
}

std::optional<SolarDate> parse_solar(std::string_view str) {
    return parse_date<SolarDate>(str);
}

std::optional<LunarDate> parse_lunar(std::string_view str) {
    return parse_date<LunarDate>(str);
}

std::string to_string(const DateInfo& date_info, Format fmt) {
    const bool en = (fmt.lang == Language::En);
    const std::string leap_label = date_info.lunar.leap 
        ? (en ? " (leap)" : " (nhuận)")
        : std::string{};
    
    const std::string solar_line = std::string(weekday_label(date_info.weekday, fmt.lang))
        + " " + to_string(date_info.solar)
        + " (" + zodiac_sign(date_info.solar, fmt.lang) + ")";
    const std::string lunar_line = to_string(date_info.lunar)
        + " (" + to_string(date_info.day)
        + ", " + to_string(date_info.month) + leap_label
        + ", " + to_string(date_info.year)
        + ") - " + to_string(date_info.term);

    return colorize(solar_line, Green, fmt.color) + "\n" + colorize(lunar_line, Magenta, fmt.color);
}

std::string to_string(const Occurrence& occur, Format fmt) {
    const std::string name_part = colorize(occur.festival->name, Blue, fmt.color);
    const char* date_color = occur.festival->official ? Red : Green;
    const std::string date_part = colorize(to_string(occur.date), date_color, fmt.color);
    return name_part + "\t" + date_part;
}

std::string print_month_grid(int month, int year, double tz, Format fmt) {
    const int dim = days_in_month(month, year);
    if (dim == 0) {
        return std::string{};
    }
    const SolarDate first{1, month, year};
    int first_jdn = jdn_from_date(first);
    const int leading = (weekday_idx(first_jdn) + 6) % 7;
    const int total_used = leading + dim;
    const int trailing = (7 - (total_used % 7)) % 7;
    const int total_cells = total_used + trailing;
    const int num_rows = total_cells / 7;
    const int start_jdn = first_jdn - leading;
    constexpr int kCellW = 10;
    const std::string sep = " | ";
    const std::string header_row = 
        colorize( get_month_label(month, fmt.lang) 
            + std::string{"/"} + std::to_string(year), Yellow, fmt.color);
    std::string weekday_row = (fmt.lang == Language::En) ? "Wk  " : "Tuần";
    for(int c = 0; c < 7; ++c) {
        char b[16];
        std::snprintf(b, sizeof b, "%-*s", kCellW, (fmt.lang == Language::En ? kWeekdayAbbrEn[c] : kWeekdayAbbrVi[c] ));
        weekday_row += sep + b;
    }
    std::string week_rows = "";
    for(int r = 0; r < num_rows; ++r) {
        const int row_base_jdn = start_jdn + r * 7;
        const SolarDate thursday = date_from_jdn(row_base_jdn + 3);
        const int wk = week_number_of_year(thursday);
        char buf_wk[16];
        std::snprintf(buf_wk, sizeof buf_wk, "W%-3d", wk);
        std::string row = std::string(buf_wk);
        for(int c = 0; c < 7; c++) {
            const SolarDate s = date_from_jdn(row_base_jdn + c);
            const bool in_month = (s.year == year && s.month == month);
            std::string cell;
            if (in_month == false) {
                cell = std::string(kCellW, ' ');
            } else {
                const auto info = date_info(s, tz);
                if (info) {
                    char d[64], l[8];
                    std::snprintf(d, sizeof d, "%2d", s.day);
                    if (s.day == 1 || info->lunar.day == 1) {
                        std::snprintf(l, sizeof l, "%2d/%2d", info->lunar.day, info->lunar.month);
                        cell = colorize(d, Magenta, fmt.color) + " (" + colorize(l, Green, fmt.color) + ")";
                    } else {
                        std::snprintf(l, sizeof l, "%2d", info->lunar.day);
                        cell = colorize(d, Magenta, fmt.color) + " (" + colorize(l, Green, fmt.color) + ")   ";
                    }
                    //cell += colorize(std::to_string(s.day), Magenta, fmt.color) 
                    //    + "(" + colorize(std::to_string(info->lunar.day), Blue, fmt.color) + ")";
                }
            }
            row += sep + cell;
            //if (c < 6) {
            //    row += "|";
            //}
        }
        week_rows += row + "\n";
    }
    
    return header_row + "\n" + weekday_row + "\n" + week_rows; 
}

}
