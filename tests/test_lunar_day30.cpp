// Ngày 30 âm lịch chỉ tồn tại ở tháng đủ (30 ngày).
// Tháng thiếu (29 ngày) thì to_solar(30/m) phải trả nullopt,
// không được trả về mùng 1 tháng sau.
#include "lunar/calendar.hpp"
#include "lunar/astro.hpp"
#include <cstdio>

using namespace lunar;

int main() {
    int fails = 0;

    // Tháng Giêng 2020 thiếu: 30/1/2020 không tồn tại (24/01 → 22/02/2020 là 29 ngày)
    if (to_solar(LunarDate{30, 1, 2020, false}, 7.0)) {
        std::printf("FAIL: 30/1/2020 không tồn tại nhưng to_solar vẫn trả ngày\n");
        ++fails;
    }

    // Tính chất: nếu to_solar(30/m/y) trả ngày thì ngày đó đổi ngược phải đúng là 30/m/y
    int bad = 0;
    for (int y = 1900; y <= 2100; ++y) {
        for (int m = 1; m <= 12; ++m) {
            for (bool leap : {false, true}) {
                auto s = to_solar(LunarDate{30, m, y, leap}, 7.0);
                if (!s) continue;
                LunarDate l = *to_lunar(*s, 7.0);
                if (l.day != 30 || l.month != m || l.year != y || l.leap != leap) {
                    if (bad < 5)
                        std::printf("FAIL: 30/%d%s/%d -> %02d/%02d/%d = âm %d/%d%s/%d\n",
                                    m, leap ? "L" : "", y, s->day, s->month, s->year,
                                    l.day, l.month, l.leap ? "L" : "", l.year);
                    ++bad;
                }
            }
        }
    }
    if (bad) std::printf("tổng %d ngày 30 không tồn tại mà vẫn trả về ngày\n", bad);
    fails += bad;

    if (fails == 0) std::printf("test_lunar_day30: OK\n");
    return fails ? 1 : 0;
}
