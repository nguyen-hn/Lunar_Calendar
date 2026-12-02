#include <iostream>
#include <chrono>
#include <ctime>
#include <type_traits>
#include <charconv>
#include <fstream>
#include <sstream>
#include <unistd.h>
#include <argparse/argparse.hpp>
#include "lunar/calendar.hpp"
#include "lunar/solar_terms.hpp"
#include "lunar/format.hpp"
#include "lunar/festivals.hpp"

namespace {
lunar::SolarDate today() {
    const auto now = std::chrono::system_clock::now();
    const std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::tm tm_local{};
    localtime_r(&t, &tm_local);
    return lunar::SolarDate{tm_local.tm_mday, tm_local.tm_mon + 1, tm_local.tm_year + 1900};
}

enum class ColorMode { Auto, Always, Never, Invalid };

ColorMode parse_color_mode(const std::string& s) {
    if (s == "auto") return ColorMode::Auto;
    if (s == "always") return ColorMode::Always;
    if (s == "never") return ColorMode::Never;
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

}

int main(int argc, char* argv[]) {
    auto current_day = today();
    const int default_year = current_day.year;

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

    program.add_argument("-y", "--year").metavar("YEAR")
        .help("target year (used with --holidays)")
        .scan<'i', int>()
        .default_value(default_year);

    program.add_argument("--tz")
        .metavar("OFFSET")
        .help("timezone offset in hours (default: 7.0 for UTC+7)")
        .scan<'g', double>()
        .default_value(7.0);

    program.add_argument("--color").metavar("WHEN")
        .help("colorize the output: WHEN can be 'auto', 'always', or 'never'")
        .default_value(std::string("auto"));

    try {
        program.parse_args(argc, argv);
        const double tz = program.get<double>("--tz");
        const ColorMode color_mode = parse_color_mode(program.get<std::string>("--color"));
        const bool use_color = resolve_use_color(color_mode);

        if (program.is_used("--solar")) {
            const std::string solar_str = program.get<std::string>("--solar");
            auto solar_date = lunar::parse_solar(solar_str);
            if ( solar_date.has_value() ) {
                auto date_info = lunar::date_info(*solar_date, tz);
                if (date_info.has_value()) {
                    std::cout << lunar::to_string(*date_info, use_color) << std::endl;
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
                    std::cout << lunar::to_string(*date_info, use_color) << std::endl;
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
            std::vector<lunar::Festival> festivals = lunar::default_festival();
            std::ifstream file("festivals.txt");
            if (!file.is_open()) {
                std::cerr << "cannot open file\n";
                return 1;
            }
            std::ostringstream buffer;
            buffer << file.rdbuf();
            std::string content = buffer.str();
            std::vector<lunar::Festival> extra_festivals = lunar::parse_festivals(content);
            festivals.insert(festivals.end(), extra_festivals.begin(), extra_festivals.end());
            for(auto o: lunar::all_festivals(festivals, year, tz)) {
                //std::cout << o.festival->name << " " << lunar::to_string(o.date) << std::endl;
                std::cout << lunar::to_string(o, use_color) << std::endl;
            }
        } else if (program.is_used("--solarterm")) {
            const int year = program.get<int>("--solarterm");
            auto t = lunar::solar_term(year, tz);
            for(auto d: t) {
                std::cout << d << std::endl;
            }
        } else {
            std::cout << "Hôm nay: ";
            auto date_info = lunar::date_info(current_day, tz);
            if (date_info.has_value()) {
                std::cout << lunar::to_string(*date_info, use_color) << std::endl;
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
