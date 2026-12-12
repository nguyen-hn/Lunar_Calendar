#ifndef LUNAR_GRID_HPP_
#define LUNAR_GRID_HPP_  

#include "lunar/types.hpp"
#include <vector>

namespace lunar {
enum class WeekStart {
    Monday,
    Sunday
};

struct GridCell {
    SolarDate solar_date{};
    bool in_month = false;
    std::optional<LunarDate> lunar_date;
};

struct WeekRow {
    int week_number = 0;
    std::array<GridCell, 7> days{};
};

std::vector<WeekRow> build_month_grid(int month, int year, double tz, 
                                      WeekStart week_start = WeekStart::Monday);

} // namespace lunar

#endif // !LUNAR_GRID_HPP_
