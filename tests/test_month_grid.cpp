#include "lunar/grid.hpp"
#include "lunar/astro.hpp"
#include "lunar/calendar.hpp"
#include "lunar/format.hpp"
#include <iostream>

using namespace lunar;

int fails = 0;

int main() {
    for(int year = 2025; year <= 2026; ++year) {
        for(int month = 1; month <= 12; ++month) {
            auto month_grid = lunar::build_month_grid(month, year, 7.0);
            if (month_grid.empty() || month_grid.size() == 0) {
                fails++;
                continue;
            }
            for(const auto& row: month_grid) {
                if (row.week_number <= 0 || row.week_number >= 55) {
                    fails++;
                    std::cout << "week_number is not in range: " << row.week_number << std::endl;
                    break;
                }
                for(const auto& d: row.days) {
                    auto l = to_lunar(d.solar_date, 7.0);
                    if (!l || l->day != d.lunar_date->day || l->month != d.lunar_date->month || l->year != d.lunar_date->year) {
                        std::cout << "date is not round-check pass: " << to_string(d.solar_date) 
                                << " expected: " << to_string(*d.lunar_date)
                                << " got: " << to_string(*l)
                                << std::endl;
                        fails++;
                    }
                }
            }
            
        }
    }
    return fails ? 1 : 0;
}
