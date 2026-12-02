#include "lunar/format.hpp"
#include <ostream>
#include <cstdio>
#include <charconv>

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

std::string zodiac_sign(const SolarDate& solar) {
    const int m = solar.month;
    const int d = solar.day;

    if ((m == 1 && d >= 20) || (m == 2 && d <= 18)) return "Bảo Bình ♒";
    if ((m == 2 && d >= 19) || (m == 3 && d <= 20)) return "Song Ngư ♓";
    if ((m == 3 && d >= 21) || (m == 4 && d <= 19)) return "Bạch Dương ♈";
    if ((m == 4 && d >= 20) || (m == 5 && d <= 20)) return "Kim Ngưu ♉";
    if ((m == 5 && d >= 21) || (m == 6 && d <= 21)) return "Song Tử ♊";
    if ((m == 6 && d >= 22) || (m == 7 && d <= 22)) return "Cự Giải ♋";
    if ((m == 7 && d >= 23) || (m == 8 && d <= 22)) return "Sư Tử ♌";
    if ((m == 8 && d >= 23) || (m == 9 && d <= 22)) return "Xử Nữ ♍";
    if ((m == 9 && d >= 23) || (m == 10 && d <= 23)) return "Thiên Bình ♎";
    if ((m == 10 && d >= 24) || (m == 11 && d <= 22)) return "Bọ Cạp ♏";
    if ((m == 11 && d >= 23) || (m == 12 && d <= 21)) return "Nhân Mã ♐";
    return "Ma Kết ♑";
}

constexpr std::array<const char*, 10> kCan = {
    "Giáp", "Ất", "Bính", "Đinh", "Mậu",
    "Kỷ", "Canh", "Tân", "Nhâm", "Quý"
};

constexpr std::array<const char*, 12> kChi = {
    "Tý", "Sửu", "Dần", "Mão", "Thìn", "Tỵ",
    "Ngọ", "Mùi", "Thân", "Dậu", "Tuất", "Hợi"
};

constexpr std::array<const char*, 7> kWeekdayFull = {
    "Chủ nhật", "Thứ hai", "Thứ ba", "Thứ tư",
    "Thứ năm", "Thứ sáu", "Thứ bảy"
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

std::string to_string(const DateInfo& date_info, bool color) {
    std::string date_info_str = 
        (color ? std::string(Green) : "")
        + kWeekdayFull[date_info.weekday] + std::string(" ") + to_string(date_info.solar)
        + " (" + zodiac_sign(date_info.solar) + ")"
        + (color ? std::string(Reset) : "")
        + "\n" 
        +(color ? std::string(Magenta) : "") 
        + to_string(date_info.lunar) + " (" + to_string(date_info.day)
        + ", " + to_string(date_info.month) + (date_info.lunar.leap ? "(nhuận)" : std::string("") )
        + ", " + to_string(date_info.year)
        + 
        + ") - " + to_string(date_info.term)
        + (color ? std::string(Reset) : "");
    return date_info_str;
}

std::string to_string(const Occurrence& occur, bool color) {
    std::string occur_str = (color ? std::string(Blue): "")
        + occur.festival->name
        + (color ? std::string(Reset): "")
        + "\t" + (color ? (occur.festival->official ? std::string(Red) : std::string(Green) ) : "")
        + to_string(occur.date) + (color ? std::string(Reset): "");
    return occur_str;
}

}
