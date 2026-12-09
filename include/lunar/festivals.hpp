#ifndef FESTIVALS_HPP_
#define FESTIVALS_HPP_

#include "types.hpp"
#include <vector>
#include <string>

namespace lunar {
enum class Rule {
    Lunar, Solar, Term, Special
};

struct Festival {
    std::string name;
    std::vector<std::string> aliases;
    Rule rule = Rule::Lunar;
    int day = 0, month = 0;
    bool official = false;
};

struct Occurrence {
    const Festival* festival;
    SolarDate date;
};

const std::vector<Festival>& default_festival();
const Festival* find_festival(std::string_view name_or_alias);
std::vector<SolarDate> resolve(const Festival& f, int solar_year, double tz);
std::vector<Occurrence> all_festivals(const std::vector<Festival>& festivals, int solar_year, double tz);
std::vector<Festival> parse_festivals(std::string_view str);
std::vector<Festival> merge_festivals(std::vector<Festival> base, const std::vector<Festival>& extra);

} // namespace lunar

#endif // FESTIVALS_HPP_
