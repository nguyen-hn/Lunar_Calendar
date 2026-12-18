#include <ftxui/component/component.hpp>
#include <ftxui/component/event.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/terminal.hpp>

#include <iostream>
#include <string>
#include <algorithm>
#include <utility>
#include <vector>
#include <memory>
#include "lunar/types.hpp"
#include "lunar/astro.hpp"
#include "lunar/grid.hpp"
#include "lunar/format.hpp"
#include "lunar/calendar.hpp"

using namespace ftxui;

namespace {

constexpr int kFullW    = 112;
constexpr int kFullH    = 32;
constexpr int kCompactW = 57;
constexpr int kCompactH = 20;
constexpr int kTinyW    = 28;
constexpr int kTinyH    = 12;

enum class Layout { Full, Compact, Tiny, Invalid };

struct RenderedCell {
    std::shared_ptr<Box> box = std::make_shared<Box>();
    lunar::SolarDate solar{};
};

lunar::SolarDate add_days(const lunar::SolarDate& d, int delta_days) {
    return lunar::date_from_jdn(lunar::jdn_from_date(d) + delta_days);
}

lunar::SolarDate shift_month_clamped(const lunar::SolarDate& d, int delta_months) {
    int total_months = d.year * 12 + (d.month - 1) + delta_months;
    int target_year = total_months / 12;
    int target_month = (total_months % 12) + 1;
    if (target_month <= 0) {
        target_month += 12;
        target_year -= 1;
    }
    const int max_day = lunar::days_in_month(target_month, target_year);
    const int clamped_day = std::clamp(d.day, 1, max_day > 0 ? max_day : 28);
    return lunar::SolarDate{clamped_day, target_month, target_year};
}

Layout pick_layout(const ftxui::Dimensions& d) {
    if (d.dimx >= kFullW && d.dimy >= kFullH) return Layout::Full;
    if (d.dimx >= kCompactW && d.dimy >= kCompactH) return Layout::Compact;
    if (d.dimx >= kTinyW && d.dimy >= kTinyH) return Layout::Tiny;
    return Layout::Invalid;
}

Element lunar_text(const lunar::GridCell& cell) {
    std::string lunar_str = "";
    bool is_leap = false;
    if (cell.lunar_date.has_value()) {
        lunar_str = std::to_string(cell.lunar_date->day) + "/" + std::to_string(cell.lunar_date->month);
        is_leap = cell.lunar_date->leap;
        if (is_leap) {
            lunar_str += "*";
        }
    }
    Element lunar_el = text(lunar_str) | center;
    if (is_leap) {
        lunar_el = lunar_el | color(Color::Magenta);
    } else {
        lunar_el = lunar_el | dim;
    }
    return lunar_el;
}

std::string one_line_summary(lunar::SolarDate selected, double tz) {
    std::string detail_text = lunar::to_string(selected);
    if (const auto info = lunar::date_info(selected, tz)) {
        detail_text += " . " + lunar::to_string(info->lunar);
    }
    return detail_text;
}

Element render_cell(const lunar::GridCell &cell, int col, Layout layout) {
    Element solar_el = text(std::to_string(cell.solar_date.day)) | bold | center;
    if (col == 5) {
        solar_el = solar_el | color(Color::Yellow);
    } else if (col == 6) {
        solar_el = solar_el | color(Color::Red);
    }
    if (layout == Layout::Tiny) {
        return solar_el | size(WIDTH, EQUAL, 3);
    }
    Element content = vbox({solar_el, lunar_text(cell) | center});
    return layout == Layout::Full ? content | border | flex
                                  : content | flex;
}

Element render_week_line(Layout layout) {
    if (layout == Layout::Tiny) {
        return hbox({
            text("W") | bold | center | size(WIDTH, EQUAL, 4),
            separator(),
            text("Mo") | bold | center | size(WIDTH, EQUAL,3),
            text("Tu") | bold | center | size(WIDTH, EQUAL, 3),
            text("We") | bold | center | size(WIDTH, EQUAL, 3),
            text("Th") | bold | center | size(WIDTH, EQUAL, 3),
            text("Fr") | bold | center | size(WIDTH, EQUAL, 3),
            text("Sa") | bold | center | color(Color::Yellow) | size(WIDTH, EQUAL, 3),
            text("Su") | bold | center | color(Color::Red) | size(WIDTH, EQUAL, 3),
        });
    }
    return hbox({
            text("W") | bold | center | size(WIDTH, EQUAL, 4),
            separator(),
            text("M") | bold | center | flex,
            text("T") | bold | center | flex,
            text("W") | bold | center | flex,
            text("T") | bold | center | flex,
            text("F") | bold | center | flex,
            text("S") | bold | center | color(Color::Yellow) | flex,
            text("S") | bold | center | color(Color::Red) | flex,
        });
}

std::string footer_str(Layout layout) {
    if (layout == Layout::Full) {
        return std::string("hjkl/arrow: move | PgUp/PgDn: month | t: today | q: quit ");
    }
    return std::string("hjkl [] t g q");
}

} // namespace

int main() {

    const double tz = 7.0;
    const lunar::SolarDate today_date = lunar::today(tz);
    lunar::SolarDate selected = today_date;

    std::vector<RenderedCell> hit_boxes;

    bool show_goto_popup = false;
    std::string goto_input;
    std::string goto_error;
    InputOption input_opt;
    input_opt.multiline = false;
    auto goto_input_comp = Input(&goto_input, "DD-MM-YYYY", input_opt);

    auto grid_renderer = Renderer([&](bool /*focused*/) {
        const Layout layout = pick_layout(Terminal::Size());
        if (layout == Layout::Invalid) {
            return text("terminal is too small");
        }
        hit_boxes.clear();
        auto rows = lunar::build_month_grid(selected.month, selected.year, tz);

        Elements table_rows;
        //table_rows.push_back(hbox({
        //    text("W") | bold | center | size(WIDTH, EQUAL, 4),
        //    separator(),
        //    text("Mo") | bold | center | flex,
        //    text("Tu") | bold | center | flex,
        //    text("We") | bold | center | flex,
        //    text("Th") | bold | center | flex,
        //    text("Fr") | bold | center | flex,
        //    text("Sa") | bold | center | color(Color::Yellow) | flex,
        //    text("Su") | bold | center | color(Color::Red) | flex,
        //}));
        table_rows.push_back(render_week_line(layout));
        table_rows.push_back(separator());
        for(const auto& row: rows) {
            Elements cols;
            cols.push_back(text("W" + std::to_string(row.week_number)) | center | dim | size(WIDTH, EQUAL, 4));
            cols.push_back(separator());

            for(int c = 0; c < 7; ++c) {
                const auto& cell = row.days[static_cast<size_t>(c)];
                auto box_ptr = std::make_shared<Box>();
                hit_boxes.push_back(RenderedCell{box_ptr, cell.solar_date});

                Element content = render_cell(cell, c, layout); //vbox({solar_el, lunar_el}) | center | flex;
                
                if (!cell.in_month) {
                    content = content | dim;
                }
                if (cell.solar_date == today_date) {
                    content = content | color(Color::Green);
                }
                if (cell.solar_date == selected) {
                    content = content | inverted | bold | color(Color::Cyan);
                }
                Element cell_el = content | reflect(*box_ptr);
                cols.push_back(cell_el);
            }
            table_rows.push_back(hbox(std::move(cols)) | flex);
        }
        Element left_pane = vbox({
            text("Tháng " + std::to_string(selected.month) + "/" + std::to_string(selected.year)) | bold | center,
            separator(),
            vbox(std::move(table_rows)) | flex,
            separator(),
            text(footer_str(layout)) | dim,
        }) | border | flex;
        
        std::string detail_text = "Dương lịch:" + lunar::to_string(selected);
        if (const auto info = lunar::date_info(selected, tz)) {
            detail_text += "\n" + lunar::to_string(info->lunar);
        }

        Element right_pane = vbox({
            text("Detail") | bold | center,
            separator(),
            paragraph(detail_text) | flex
        }) | border | size(WIDTH, EQUAL, 40);
        if (layout == Layout::Full) {
            return hbox({left_pane, right_pane});
        }
        return vbox({left_pane, text(one_line_summary(selected, tz)) | dim });
    });


    auto screen = ScreenInteractive::Fullscreen();
    auto grid_keys = CatchEvent(grid_renderer, [&](Event ev) {
        if (ev == Event::Character('g')) {
            show_goto_popup = true;
            goto_error.clear();
            goto_input = "";
            goto_input_comp->TakeFocus();
            return true;
        }
        if (ev == Event::Escape || ev == Event::Character('q')) {
            screen.Exit();
            return true;
        }
        if (ev == Event::ArrowLeft || ev == Event::Character('h')) {
            selected = add_days(selected, -1);
            return true;
        }
        if (ev == Event::ArrowRight || ev == Event::Character('l')) {
            selected = add_days(selected, 1);
            return true;
        }
        if (ev == Event::ArrowUp || ev == Event::Character('k')) {
            selected = add_days(selected, -7);
            return true;
        }
        if (ev == Event::ArrowDown || ev == Event::Character('j')) {
            selected = add_days(selected, 7);
            return true;
        }
        if (ev == Event::PageUp || ev == Event::Character('[')) {
            selected = shift_month_clamped(selected, -1);
            return true;
        }
        if (ev == Event::PageDown || ev == Event::Character(']')) {
            selected = shift_month_clamped(selected, 1);
            return true;
        }
        if (ev == Event::Character('t')) {
            selected = today_date;
            return true;
        }
        if (ev.is_mouse() && ev.mouse().button == Mouse::Left && ev.mouse().motion == Mouse::Pressed) {
            const int mx = ev.mouse().x;
            const int my = ev.mouse().y;
            for(const auto& item: hit_boxes) {
                if (item.box && item.box->Contain(mx, my)) {
                    selected = item.solar;
                    return true;
                }
            }
        }
        return false;
    });
    auto popup = Renderer(goto_input_comp, [&] {
        Elements lines = {
            text("Goto date (DD-MM-YYY)") | bold | center | color(Color::Cyan),
            separator(),
            goto_input_comp->Render() | border,
            text("Enter: confirm | Esc: cancel") | dim | center,
        };
        if (!goto_error.empty()) lines.push_back(text(goto_error) | color(Color::Red) | center);
        return vbox(std::move(lines)) | border | size(WIDTH, EQUAL, 36);
    });

    auto popup_keys = CatchEvent(popup, [&](Event ev) {
        if (ev == Event::Escape) { show_goto_popup = false; return true; }
        if (ev == Event::Return) {
            if (auto parsed = lunar::parse_solar(goto_input)) {
                selected = *parsed;
                show_goto_popup = false;
            } else {
                goto_error = "Invalid date (dd-mm-yyyy)";
            }
            return true;
        }
        return false;
    });
    auto app = Modal(grid_keys, popup_keys, &show_goto_popup);
    screen.Loop(app);
    return 0;
}
