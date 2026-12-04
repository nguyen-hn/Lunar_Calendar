#include <emscripten/bind.h>
#include <string>

#include "lunar/calendar.hpp"
#include "lunar/format.hpp"

namespace {
std::string format_date_from_solar(int day, int month, int year, const std::string& lang_str) {
    const auto info = lunar::date_info(lunar::SolarDate{day, month, year}, 7.0);
    lunar::Format fmt;
    fmt.lang  = (lang_str == "en") ? lunar::Language::En : lunar::Language::Vi;
    fmt.color = false;
    return lunar::to_string(*info, fmt);
}
}

EMSCRIPTEN_BINDINGS(lunar_wasm) {
    emscripten::function("formatDate", &format_date_from_solar);
}
