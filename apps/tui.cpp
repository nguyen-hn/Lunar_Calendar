#include <ftxui/component/component.hpp>
#include <ftxui/component/event.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>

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
struct CellData {
    std::string title;
    std::string detail;
    Color accent_color;
};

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

} // namespace

int main() {
    const double tz = 7.0;
    const lunar::SolarDate today_date = lunar::today();
    lunar::SolarDate selected = today_date;

    std::vector<RenderedCell> hit_boxes;
    std::vector<std::shared_ptr<Box>> cell_boxes;

    bool show_goto_popup = false;
    std::string goto_input;
    std::string goto_error;
    InputOption input_opt;
    input_opt.multiline = false;
    auto goto_input_comp = Input(&goto_input, "DD-MM-YYYY", input_opt);

    auto grid_renderer = Renderer(goto_input_comp, [&] {
        hit_boxes.clear();
        auto rows = lunar::build_month_grid(selected.month, selected.year, tz);
        std::cout << "rows size: " << rows.size() << std::endl;
        
        Elements table_rows;
        table_rows.push_back(hbox({
            text("W") | bold | center | size(WIDTH, EQUAL, 4),
            separator(),
            text("Mo") | bold | center | flex,
            text("Tu") | bold | center | flex,
            text("We") | bold | center | flex,
            text("Th") | bold | center | flex,
            text("Fr") | bold | center | flex,
            text("Sa") | bold | center | color(Color::Yellow) | flex,
            text("Su") | bold | center | color(Color::Red) | flex,
        }));
        table_rows.push_back(separator());
        for(const auto& row: rows) {
            Elements cols;
            cols.push_back(text("W" + std::to_string(row.week_number)) | center | dim | size(WIDTH, EQUAL, 4));
            cols.push_back(separator());

            for(int c = 0; c < 7; ++c) {
                const auto& cell = row.days[static_cast<size_t>(c)];
                const int idx = static_cast<int>(hit_boxes.size());
                auto box_ptr = std::make_shared<Box>();
                cell_boxes.push_back(box_ptr);
                hit_boxes.push_back(RenderedCell{box_ptr, cell.solar_date});

                std::string lunar_str = "";
                bool is_leap = false;
                if (cell.lunar_date.has_value()) {
                    lunar_str = std::to_string(cell.lunar_date->day) + "/" + std::to_string(cell.lunar_date->month);
                    is_leap = cell.lunar_date->leap;
                    if (is_leap) {
                        lunar_str += "*";
                    }
                }
                Element solar_el = text(std::to_string(cell.solar_date.day)) | bold | center;
                if (c == 5) {
                    solar_el = solar_el | color(Color::Yellow);
                } else if (c == 6) {
                    solar_el = solar_el | color(Color::Red);
                }
                Element lunar_el = text(lunar_str) | center;
                if (is_leap) {
                    lunar_el = lunar_el | color(Color::Magenta);
                } else {
                    lunar_el = lunar_el | dim;
                }
                Element content = vbox({solar_el, lunar_el}) | center | flex;
                
                if (!cell.in_month) {
                    content = content | dim;
                }
                if (cell.solar_date == today_date) {
                    content = content | color(Color::Green);
                }
                if (cell.solar_date == selected) {
                    content = content | inverted | bold | color(Color::Cyan);
                }
                Element cell_el = (content | border | flex) | reflect(*box_ptr);
                cols.push_back(cell_el);
            }
            table_rows.push_back(hbox(std::move(cols)) | flex);
        }
        Element left_pane = vbox({
            text("Tháng " + std::to_string(selected.month) + "/" + std::to_string(selected.year)) | bold | center,
            separator(),
            vbox(std::move(table_rows)) | flex,
            separator(),
            text("hjkl/arrow: move | PgUp/PgDn: month | t: today | q: quit ") | dim,
        }) | border | flex;
        
        std::string detail_text = "Dương lich:" + lunar::to_string(selected);
        if (const auto info = lunar::date_info(selected, tz)) {
            detail_text += "\n" + lunar::to_string(info->lunar);
        }

        Element right_pane = vbox({
            text("Detail") | bold | center,
            separator(),
            paragraph(detail_text) | flex
        }) | border | size(WIDTH, EQUAL, 40);
        Element base_ui = hbox({left_pane, right_pane});

        if (!show_goto_popup) {
            return base_ui;
        }
        Elements modal_lines = {
            text("Goto date (DD-MM-YYYY)") | bold | center | color(Color::Cyan),
            separator(),
            goto_input_comp->Render() | border,
            text("Enter: confirm | Esc: cancel") | dim | center,
        };

        if (!goto_error.empty()) {
            modal_lines.push_back(text(goto_error) | color(Color::Red) | center);
        }
        Element popup_box = vbox(std::move(modal_lines)) |
            border | clear_under | size(WIDTH, EQUAL, 36) | center;
        return dbox({base_ui, popup_box});
    });

    auto screen = ScreenInteractive::Fullscreen();
    auto app = CatchEvent(grid_renderer, [&](Event ev) {
        if (show_goto_popup) {
            if (ev == Event::Escape) {
                show_goto_popup = false;
                goto_error.clear();
                return true;
            }
            if (ev == Event::Return) {
                if (const auto parsed = lunar::parse_solar(goto_input)) {
                    selected = *parsed;
                    show_goto_popup = false;
                    goto_error.clear();
                } else {
                    goto_error = "Invalid date (dd-mm-yyyy)";
                }
                return true;
            }
            return goto_input_comp->OnEvent(ev);
        }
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
    screen.Loop(app);
    return 0;
}
