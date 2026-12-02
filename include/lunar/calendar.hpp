#ifndef CALENDAR_HPP_
#define CALENDAR_HPP_

#include "types.hpp"

namespace lunar {
bool is_valid(SolarDate d);
bool is_valid(LunarDate d);
std::optional<LunarDate> to_lunar(SolarDate d, double tz);
std::optional<SolarDate> to_solar(LunarDate d, double tz);

std::optional<DateInfo> date_info(const SolarDate& solar_date, double tz);
std::optional<DateInfo> date_info(const LunarDate& lunar_date, double tz);

IsoWeekInfo iso_week_of_year(const SolarDate& solar_date);
int week_number_of_year(const SolarDate& solar_date);
}

#endif // CALENDAR_HPP_
