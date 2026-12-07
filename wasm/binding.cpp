#include <emscripten/bind.h>
#include <string>
#include <sstream>

#include "lunar/astro.hpp"
#include "lunar/calendar.hpp"
#include "lunar/format.hpp"

namespace {
std::string escape_json(const std::string& s) {
    std::ostringstream out;
    for(unsigned char c: s) {
        switch(c) {
            case '"': out << "\\\""; break;
            case '\\': out << "\\\\"; break;
            case '\n': out << "\\n"; break;
            case '\r': out << "\\r"; break;
            case '\t': out << "\\t"; break;
            default: out << static_cast<char>(c); break;
        }
    }
    return out.str();
}

std::string format_date_from_solar(int day, int month, int year, const std::string& lang_str) {
    const auto info = lunar::date_info(lunar::SolarDate{day, month, year}, 7.0);
    if (info) {
        lunar::Format fmt;
        fmt.lang  = (lang_str == "en") ? lunar::Language::En : lunar::Language::Vi;
        fmt.color = false;
        return lunar::to_string(*info, fmt);
    }
    return std::string{};
}

std::string get_month_grid_json(int month, int year, double tz, const std::string& lang_str) {
    const int dim = lunar::days_in_month(month, year);
    if (dim == 0) {
        return "{}";
    }

    const lunar::Language lang = (lang_str == "en") ? lunar::Language::En : lunar::Language::Vi;
    const lunar::SolarDate first{1, month, year};
    const int first_jdn = lunar::jdn_from_date(first);
    const int leading = lunar::weekday_idx(first_jdn);
    const int total_used = leading + dim;
    const int trailing = (7 - (total_used % 7)) % 7;
    const int total_cells = total_used + trailing;
    const int num_rows = total_cells / 7 ;
    const int start_jdn = first_jdn - leading;
    const std::string month_label = get_month_label(month, lang) + "/" + std::to_string(year);

    std::ostringstream oss;
    oss << "{";
    oss << "\"year\":" << year << ",";
    oss << "\"month\":" << month << ",";
    oss << "\"title\":\"" << escape_json(month_label) << "\",";
    oss << "\"num_rows\":" << num_rows << ",";
    oss << "\"rows\":[";
    for(int r = 0; r < num_rows; ++r) {
        if (r > 0) oss << ",";
        const int row_base_jdn = start_jdn + r * 7;
        const lunar::SolarDate thursday = lunar::date_from_jdn(row_base_jdn + 3);
        const int wk = lunar::week_number_of_year(thursday);
        oss << "{\"week\":" << wk << ",\"days\":[";
        for(int c = 0; c < 7; ++c) {
            if (c > 0) oss << ",";
            const lunar::SolarDate s = lunar::date_from_jdn(row_base_jdn + c);
            const bool in_month = (s.year == year && s.month == month);
            int lunar_day = 0;
            int lunar_month = 0;
            bool is_leap = false;
            bool has_lunar = false;
            if (in_month) {
                const auto info = lunar::date_info(s, tz);
                if (info) {
                    has_lunar = true;
                    lunar_day = info->lunar.day;
                    lunar_month = info->lunar.month;
                    is_leap = info->lunar.leap;
                }
            }
            
            oss << "{"
                << "\"year\":" << s.year << ","
                << "\"month\":" << s.month << ","
                << "\"day\":" << s.day << ","
                << "\"in_month\":" << (in_month ? "true" : "false") << ","
                << "\"has_lunar\":" << (has_lunar ? "true": "false") << ","
                << "\"lunar_day\":" << lunar_day << ","
                << "\"lunar_month\":" << lunar_month << ","
                << "\"leap\":" << (is_leap ? "true" : "false")
                << "}";
        }
        oss << "]}";
    }

    oss << "]}";
    return oss.str();
}

}

EMSCRIPTEN_BINDINGS(lunar_wasm) {
    emscripten::function("formatDate", &format_date_from_solar);
    emscripten::function("getMonthLunarJson", &get_month_grid_json);
}
