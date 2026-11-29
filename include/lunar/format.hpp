#ifndef LUNAR_FORMAT_HPP_
#define LUNAR_FORMAT_HPP_

#include <iosfwd>
#include <string>
#include "types.hpp"
#include "solar_terms.hpp"
#include "astro.hpp"

namespace lunar {
std::ostream& operator<<(std::ostream& out, const SolarDate& solar_date);
std::ostream& operator<<(std::ostream& out, const LunarDate& lunar_date);
std::ostream& operator<<(std::ostream& out, const SolarTerm& solar_term);

std::string to_string(const SolarDate& solar_date);
std::string to_string(const LunarDate& lunar_date);
std::string to_string(const SolarTerm& solar_term);
std::string to_string(const CanChi& canchi);


std::optional<SolarDate> parse_solar(std::string_view str);
std::optional<LunarDate> parse_lunar(std::string_view str);

void print_fulldate(const SolarDate& solar_date, const LunarDate& lunar_date, int jdn, const std::vector<CanChi>& canchi_arr);
//void print_fulldate(const LunarDate& lunar_date);
std::string print_canchi(const std::vector<CanChi>& canchi_arr);
std::string weekday_str(int idx);

}

#endif // LUNAR_FORMAT_HPP_
