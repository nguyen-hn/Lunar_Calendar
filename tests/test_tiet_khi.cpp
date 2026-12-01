#include "lunar/astro.hpp"
#include "lunar/solar_terms.hpp"
#include "lunar/format.hpp"
#include <iostream>
#include <cstdio>
#include <initializer_list>

using namespace lunar;
int fails = 0;
int main(int argc, char* argv[]) {
    int year = 2026;
    const std::vector<std::string> SOLAR_TERMS = {
        "Tiểu hàn (285°)",  "Đại hàn (300°)",    "Lập xuân (315°)",   "Vũ thủy (330°)",
        "Kinh trập (345°)", "Xuân phân (0°)",   "Thanh minh (15°)",  "Cốc vũ (30°)",
        "Lập hạ (45°)",     "Tiểu mãn (60°)",    "Mang chủng (75°)",  "Hạ chí (90°)",
        "Tiểu thử (105°)",  "Đại thử (120°)",    "Lập thu (135°)",    "Xử thử (150°)",
        "Bạch lộ (165°)",   "Thu phân (180°)",   "Hàn lộ (195°)",     "Sương giáng (210°)",
        "Lập đông (225°)",  "Tiểu tuyết (240°)", "Đại tuyết (255°)",  "Đông chí (270°)"
    };
    const std::vector<lunar::SolarDate> SOLAR_DATES = {
        SolarDate{5,1,year},SolarDate{20,1,year},SolarDate{4,2,year},SolarDate{18,2,year},
        SolarDate{5,3,year},SolarDate{20,3,year},SolarDate{5,4,year},SolarDate{20,4,year},
        SolarDate{5,5,year},SolarDate{21,5,year},SolarDate{5,6,year},SolarDate{21,6,year},
        SolarDate{7,7,year},SolarDate{23,7,year},SolarDate{7,8,year},SolarDate{23,8,year},
        SolarDate{7,9,year},SolarDate{23,9,year},SolarDate{8,10,year},SolarDate{23,10,year},
        SolarDate{7,11,year},SolarDate{22,11,year},SolarDate{7,12,year},SolarDate{22,12,year}
    };
    auto t = solar_term(year, 7.0);
    for (int i = 0; i < 24; i++) {
        lunar::SolarDate solar_date = t[i].date;
        std::cout << to_string(solar_date) << std::endl;
        if (solar_date.day != SOLAR_DATES[i].day || solar_date.month != SOLAR_DATES[i].month || solar_date.year != SOLAR_DATES[i].year || t[i].index != (19+i)%24) {
            fails++;
            printf("Wrong for %s date expected %2d-%2d-%4d but got %2d-%2d-%4d\n",
                SOLAR_TERMS[i].c_str(), SOLAR_DATES[i].day, SOLAR_DATES[i].month, SOLAR_DATES[i].year,
                   solar_date.day, solar_date.month, solar_date.year
                );
        }
    }
    return fails ? 1 : 0;
}
