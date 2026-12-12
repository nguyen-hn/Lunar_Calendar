#include <iostream>
//#include <chrono>
#include <ctime>
#include <type_traits>
#include <charconv>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <unistd.h>
#include <argparse/argparse.hpp>
#include "lunar/calendar.hpp"
#include "lunar/solar_terms.hpp"
#include "lunar/format.hpp"
#include "lunar/festivals.hpp"
#include "lunar/types.hpp"

namespace fs = std::filesystem;

namespace {
// lunar::SolarDate today() {
//     const auto now = std::chrono::system_clock::now();
//     const std::time_t t = std::chrono::system_clock::to_time_t(now);
//     std::tm tm_local{};
//     localtime_r(&t, &tm_local);
//     return lunar::SolarDate{tm_local.tm_mday, tm_local.tm_mon + 1, tm_local.tm_year + 1900};
// }

enum class ColorMode { Auto, Always, Never, Invalid };

ColorMode parse_color_mode(const std::string& s) {
    if (s == "auto") return ColorMode::Auto;
    if (s == "always") return ColorMode::Always;
    if (s == "never") return ColorMode::Never;
    throw std::invalid_argument(
        "Unsupported color mode: '" + s + "' (expected: auto|always|never)"
    );
    return ColorMode::Invalid;
}

bool resolve_use_color(ColorMode mode) {
    switch(mode) {
        case ColorMode::Always:
            return true;
        case ColorMode::Never:
            return false;
        case ColorMode::Auto:
        {
            const char* no_color = std::getenv("NO_COLOR");
            if (no_color != nullptr && *no_color != '\0') return false;
            return ::isatty(STDOUT_FILENO) == 1;
        }
    }
    return false;
}

lunar::Language parse_language(std::string_view sv) {
    std::string lower;
    lower.reserve(sv.size());
    for(unsigned char ch: sv) {
        lower.push_back(static_cast<char>(std::tolower(ch)));
    }
    if (lower == "vi") {
        return lunar::Language::Vi;
    } else if (lower == "en") {
        return lunar::Language::En;
    }
    throw std::invalid_argument(
        "Unsupported language: '" + std::string(sv) + "' (expected: vi, en)"
    );
}

std::optional<fs::path> default_festivals_path() {
    if (const char* xdg = std::getenv("XDG_CONFIG_HOME"); xdg && *xdg) {
        return fs::path(xdg) / "lunar" / "festivals.txt";
    }
    if (const char* home = std::getenv("HOME"); home && *home) {
        return fs::path(home) / ".config" / "lunar" / "festivals.txt";
    }
    return std::nullopt;
}

std::optional<std::string> read_file(const fs::path& p) {
    std::ifstream in(p, std::ios::binary);
    if (!in) return std::nullopt;
    return std::string(std::istreambuf_iterator<char>(in), {});
}

}

int main(int argc, char* argv[]) {
    auto current_day = lunar::today();
    const int default_year = current_day.year;
    const int default_month = current_day.month;

    argparse::ArgumentParser program("lunar-cli", "0.1");
    program.add_description("Vietnamese Lunar Calendar CLI");

    auto& mode_group = program.add_mutually_exclusive_group();

    mode_group.add_argument("-t", "--today")
        .help("print today's Vietnamese lunar date")
        .default_value(false).implicit_value(true);

    mode_group.add_argument("-s", "--solar")
        .metavar("dd-mm-yyyy")
        .help("convert Gregorian (solar) date to Vietnamese's lunar date");

    mode_group.add_argument("-l", "--lunar").metavar("dd-mm[L]-yyyy")
        .help("convert Vietnamese lunar date to Gregorian date");

    mode_group.add_argument("-H", "--holidays")
        .help("list holidays/festivals for a given year")
        .default_value(false).implicit_value(true);

    mode_group.add_argument("-S" ,"--solarterm").metavar("YEAR")
        .help("print solar terms for a given year (defaults to current year)")
        .scan<'i', int>()
        .default_value(default_year)
        .nargs(argparse::nargs_pattern::optional);
    mode_group.add_argument("-M", "--month").metavar("MONTH")
        .help("target month")
        .scan<'i', int>()
        .default_value(default_month);

    program.add_argument("-y", "--year").metavar("YEAR")
        .help("target year (used with --holidays)")
        .scan<'i', int>()
        .default_value(default_year);

    program.add_argument("--tz")
        .metavar("OFFSET")
        .help("timezone offset in hours (default: 7.0 for UTC+7)")
        .scan<'g', double>()
        .default_value(7.0);

    program.add_argument("--festivals").metavar("PATH")
        .help("extra festivals file (default: ~/.config/lunar/festivals.txt)");

    // format printing
    program.add_argument("--color").metavar("WHEN")
        .help("colorize the output: WHEN can be 'auto', 'always', or 'never'")
        .default_value(std::string("auto"));
    program.add_argument("--lang").metavar("LANG")
        .help("output language: 'vi' or 'en'")
        .default_value(std::string("vi"));

    try {
        program.parse_args(argc, argv);
        const double tz = program.get<double>("--tz");
        const ColorMode color_mode = parse_color_mode(program.get<std::string>("--color"));
        lunar::Format fmt;
        fmt.color = resolve_use_color(color_mode);
        fmt.lang = parse_language(program.get<std::string>("--lang"));

        if (program.is_used("--solar")) {
            const std::string solar_str = program.get<std::string>("--solar");
            auto solar_date = lunar::parse_solar(solar_str);
            if ( solar_date.has_value() ) {
                auto date_info = lunar::date_info(*solar_date, tz);
                if (date_info.has_value()) {
                    std::cout << lunar::to_string(*date_info, fmt) << std::endl;
                } else {
                    std::cerr << "Cannot convert to lunar date\n";
                    return 1;
                }
            } else {
                std::cerr << "Cannot convert to lunar date\n";
                return 1;
            }
        } else if (program.is_used("--lunar")) {
            const std::string lunar_str = program.get<std::string>("--lunar");
            auto lunar_date = lunar::parse_lunar(lunar_str);
            if (lunar_date.has_value()) {
                auto date_info = lunar::date_info(*lunar_date, tz);
                if (date_info.has_value()) {
                    std::cout << lunar::to_string(*date_info, fmt) << std::endl;
                } else {
                    std::cerr << "lunar date is no exists\n";
                    return 1;
                }
            } else {
                std::cerr << "wrong format date\n";
                return 1;
            }
        } else if (program.is_used("--holidays")) {
            const int year = program.get<int>("--year");
            std::vector<lunar::Festival> user;
            if (program.is_used("--festivals")) {
                const fs::path p = program.get<std::string>("--festivals");
                auto content = read_file(p);
                if (!content) {
                    std::cerr << "cannot open festivals file: " << p << "\n";
                    return 1;
                }
                user = lunar::parse_festivals(*content);
            } else if (auto p = default_festivals_path()) {
                if (auto content = read_file(*p)) {
                    user = lunar::parse_festivals(*content);
                }
            }
            //std::vector<lunar::Festival> festivals = lunar::default_festival();
            //std::ifstream file("festivals.txt");
            //if (!file.is_open()) {
            //    std::cerr << "cannot open file\n";
            //    return 1;
            //}
            //std::ostringstream buffer;
            //buffer << file.rdbuf();
            //std::string content = buffer.str();
            //std::vector<lunar::Festival> extra_festivals = lunar::parse_festivals(content);
            //festivals.insert(festivals.end(), extra_festivals.begin(), extra_festivals.end());
            const auto festivals = lunar::merge_festivals(lunar::default_festival(), user);
            for(auto o: lunar::all_festivals(festivals, year, tz)) {
                std::cout << lunar::to_string(o, fmt) << std::endl;
            }
        } else if (program.is_used("--solarterm")) {
            const int year = program.get<int>("--solarterm");
            auto t = lunar::solar_term(year, tz);
            for(auto d: t) {
                std::cout << d << std::endl;
            }
        } else if (program.is_used("--month")) {
            const int month = program.get<int>("--month");
            const int year = program.get<int>("--year");
            if (month < 1 || month > 12) {
                std::cerr << "Invalid month " << month << " (1-12).\n";
                return 1;
            }
            std::cout << print_month_grid(month, year, tz, fmt) << std::endl;
        } else {
            std::cout << (fmt.lang == lunar::Language::En ? "Today: " : "Hôm nay: ");
            auto date_info = lunar::date_info(current_day, tz);
            if (date_info.has_value()) {
                std::cout << lunar::to_string(*date_info, fmt) << std::endl;
            } else {
                std::cerr << "Cannot convert to lunar date\n";
                return 1;
            }
        }

    } catch (const std::exception& err) {
        std::cerr << err.what() << std::endl;
        std::cerr << program;
        return 1;
    }
    return 0;
}
