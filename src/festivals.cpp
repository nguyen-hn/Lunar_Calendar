#include "lunar/festivals.hpp"
#include "lunar/calendar.hpp"
#include "lunar/astro.hpp"
#include <charconv>
#include <algorithm>
#include <iostream>

namespace lunar {

namespace {
constexpr std::string_view kDefaultFestivals = R"(
    # name;cal;date;month;official;alias
    Tết Nguyên đán;lunar;1;1;y;nguyen dan
    Giỗ Tổ Hùng Vương;lunar;10;3;y;gio to|hung vuong
    Giải phóng miền nam;solar;30;4;y;giai phong mien nam
    Quốc tế lao động;solar;1;5;y;quoc te lao dong
    Ngày thương binh liệt sĩ;solar;27;7;y;ngay thuong binh liet si
    Trung thu;lunar;15;8;n;trung thu|tet trung thu
    Quốc khánh;solar;2;9;y;quoc khanh
    Ông Táo;lunar;23;12;n;ong cong ong tao
)";

constexpr std::string_view trim(std::string_view sv) {
    const auto first = sv.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return {};
    const auto last = sv.find_last_not_of(" \t\r\n");
    return sv.substr(first, last - first + 1);
}

std::vector<std::string_view> split(std::string_view sv, char delim) {
    std::vector<std::string_view> result;
    size_t start = 0;
    while (true) {
        size_t pos = sv.find(delim, start);
        if (pos == std::string_view::npos) {
            result.push_back(sv.substr(start));
            break;
        }
        result.push_back(sv.substr(start, pos - start));
        start = pos + 1;
    }
    return result;
}

int parse_int_strict(std::string_view sv, const char* name = "value") {
    if (sv.empty()) {
        return -1;
    }

    int value = 0;
    const auto [ptr, ec] = std::from_chars(sv.data(), sv.data() + sv.size(), value);
    if (ec == std::errc::invalid_argument) {
        std::cerr << "Invalid integer for " << name << ": " << std::string(sv) << std::endl;
        return -1;
    }
    if (ec == std::errc::result_out_of_range) {
        std::cerr << "Integer out of range for " << name << ": " << std::string(sv) << std::endl;
        return -1;
    }
    if (ptr != sv.data() + sv.size()) {
        std::cerr << "Trailing character in " << name << ": " << std::string(sv) << std::endl;
        return -1;
    }
    return value;
}

}

std::vector<Festival> parse_festivals(std::string_view str) {
    std::vector<Festival> festivals;
    for(std::string_view line: split(str, '\n')) {
        line = trim(line);
        if (line.empty() || (line[0] == '#')) continue;
        auto cols = split(line, ';');
        if (cols.size() < 6) continue;

        Festival f;
        f.name = std::string(trim(cols[0]));
        if (trim(cols[1]) == "solar") {
            f.rule = Rule::Solar;
        } else if (trim(cols[1]) == "lunar") {
            f.rule = Rule::Lunar;
        } else {
            f.rule = Rule::Special;
        }
        auto day_sv = trim(cols[2]);
        auto month_sv = trim(cols[3]);
        if ( (f.day = parse_int_strict(day_sv, "day")) == -1) {
            continue;
        }
        if ( (f.month = parse_int_strict(month_sv, "month")) == -1) {
            continue;
        }
        f.official = (trim(cols[4]) == "y" ? true: false);
        //std::from_chars(day_sv.data(), day_sv.data() + day_sv.size(), f.day);
        //std::from_chars(month_sv.data(), month_sv.data() + month_sv.size(), f.month);
        for(std::string_view alias: split(cols[5], '|')) {
            alias = trim(alias);
            f.aliases.push_back(std::string(alias));
        }
        festivals.push_back(std::move(f));
    }
    return festivals;
}

const std::vector<Festival>& default_festival() {
    static const std::vector<Festival> festivals = parse_festivals(kDefaultFestivals);
    return festivals;
}

const Festival* find_festival(std::string_view name_or_alias) {
    return nullptr;
}

std::vector<SolarDate> resolve(const Festival& f, int solar_year, double tz)
{
    if (f.rule == Rule::Solar) {
        SolarDate solar_date{f.day, f.month, solar_year};
        return is_valid(solar_date) ? std::vector<SolarDate>{SolarDate{f.day, f.month, solar_year}} : std::vector<SolarDate>{};
    }
    std::vector<SolarDate> result;
    if (f.rule == Rule::Lunar) {
        for (int year: {solar_year - 1, solar_year}) {
            auto solar_date = to_solar(LunarDate{f.day, f.month, year, false}, tz);
            if (solar_date.has_value() && (*solar_date).year == solar_year) {
                result.push_back(*solar_date);
            }
        }
    }

    return result;
}

std::vector<Occurrence> all_festivals(const std::vector<Festival>& festivals, int solar_year, double tz) {
    std::vector<Occurrence> occurrences;
    for(const auto& f: festivals) {
        std::vector<SolarDate> solar_dates = resolve(f, solar_year, tz);
        for(const auto& d: solar_dates) {
            Occurrence o{&f, d};
            occurrences.push_back(o);
        }
    }
    std::stable_sort(occurrences.begin(), occurrences.end(), [](const auto& a, const auto& b){
        return jdn_from_date(a.date) < jdn_from_date(b.date);
    });
    //auto last = std::unique(occurrences.begin(), occurrences.end(), [](const auto& a, const auto& b){
    //    return a.date == b.date;
    //});
    //occurrences.erase(last, occurrences.end());
    return occurrences;
}

std::vector<Festival> merge_festivals(std::vector<Festival> base, const std::vector<Festival>& extra) {
    for(const auto& f: extra) {
        auto it = std::find_if(base.begin(), base.end(),
                               [&](const Festival& b) { return b.name == f.name; });
        if (it != base.end()) *it = f;
        else base.push_back(f);
    }
    return base;
}

} // namespace lunar
