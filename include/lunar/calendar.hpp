#ifndef CALENDAR_HPP_
#define CALENDAR_HPP_

#include "types.hpp"

namespace lunar {
bool is_valid(SolarDate d);
std::optional<LunarDate> to_lunar(SolarDate d, double tz);
std::optional<SolarDate> to_solar(LunarDate d, double tz);

void get_full_date_info(const SolarDate& solar_date, double tz);
void get_full_date_info(const LunarDate& lunar_date, double tz);

}

#endif // CALENDAR_HPP_
