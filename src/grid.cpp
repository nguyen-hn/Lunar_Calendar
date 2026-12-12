#include "lunar/grid.hpp"
#include "lunar/astro.hpp"
#include "lunar/calendar.hpp"
#include "lunar/format.hpp"
#include <iostream>

namespace lunar {

namespace {

int week_anchor_offset(WeekStart week_start) {
    return (week_start == WeekStart::Monday) ? 3 : 3;
}

}

std::vector<WeekRow> build_month_grid(int month, int year, double tz, 
                                      WeekStart week_start) {
    const int dim = days_in_month(month, year);
    if (dim == 0) {
        return std::vector<WeekRow>{};
    }
    
    const SolarDate first{1, month, year};
    int first_jdn = jdn_from_date(first);
    const int leading = (weekday_idx(first_jdn) + 6) % 7;
    const int total_used = leading + dim;
    const int trailing = (7 - (total_used % 7)) % 7;
    const int total_cells = total_used + trailing;
    const int num_rows = total_cells / 7;
    const int start_jdn = first_jdn - leading;
    const int anchor_offset = week_anchor_offset(week_start);
    
    std::vector<WeekRow> month_grid;
    month_grid.reserve(static_cast<int>(num_rows));

    for(int r = 0; r < num_rows; ++r) {
        const int row_base_jdn = start_jdn + r * 7;
        WeekRow row{};
        const SolarDate thursday = date_from_jdn(row_base_jdn + 3);
        row.week_number = week_number_of_year(thursday);
        
        for(int c = 0; c < 7; c++) {
            const SolarDate s = date_from_jdn(row_base_jdn + c);
            const bool in_month = (s.year == year && s.month == month);
            GridCell cell{};
            cell.solar_date = s;
            cell.in_month = in_month;
            if (const auto info = date_info(s, tz)) {
                cell.lunar_date = info->lunar;
            }
            row.days[static_cast<size_t>(c)] = cell;
        }
        month_grid.push_back(std::move(row));
    }

    return month_grid;
}

} // namespace lunar
