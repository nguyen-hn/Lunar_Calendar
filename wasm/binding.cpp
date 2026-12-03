#include <emscripten/bind.h>
#include <string>

#include "lunar/calendar.hpp"
#include "lunar/format.hpp"

namespace {
std::string format_today_from_solar(int year, int month, int day, const std::string& lang_str) {
    lunar::SolarDate solar{day, month, year};
    const lunar::DateInfo info = lunar::get_date_info(solar);
    lunar::Format fmt{lang_str == "en" ? lunar::Language::En : lunar::Language::Vi, false};
    return lunar::to_string(info, fmt);
}
}

EMSCRIPTEN_BINDING(lunar_wasm) {
    emscripten::function("formatToday", &format_today_from_solar);
}
