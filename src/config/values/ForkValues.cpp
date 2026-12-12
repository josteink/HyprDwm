#include "ForkValues.hpp"

using namespace Config;
using namespace Config::Values;

void Config::Values::appendForkValues(std::vector<SP<IValue>>& values) {
    values.emplace_back(makeConfigValue<Bool>(
        "decoration:border_bevel",
        "SGI/Motif bevel on window borders and title bars: 1px black edges, a shaded frame ramp derived from the border color, and decorative corner resize grips.", false,
        {.refresh = Supplementary::REFRESH_WINDOW_STATES}));

    values.emplace_back(makeConfigValue<Bool>("decoration:titlebar:enabled", "enable CDE-like window title bars", false, {.refresh = Supplementary::REFRESH_WINDOW_STATES}));
    values.emplace_back(
        makeConfigValue<Int>("decoration:titlebar:height", "height of the title bar in layout px", 20, {.min = 8, .max = 100, .refresh = Supplementary::REFRESH_WINDOW_STATES}));
    values.emplace_back(makeConfigValue<Int>("decoration:titlebar:shine", "percentage to blend the top of the title bar toward white for a subtle vertical shine. 0 disables it.",
                                             15, {.min = 0, .max = 100, .refresh = Supplementary::REFRESH_WINDOW_STATES}));
    values.emplace_back(makeConfigValue<String>("decoration:titlebar:font_family", "font used to display title bar titles. Empty uses misc:font_family.", "[[EMPTY]]",
                                                {.refresh = Supplementary::REFRESH_WINDOW_STATES}));
    values.emplace_back(
        makeConfigValue<Int>("decoration:titlebar:font_size", "font size of title bar titles", 10, {.min = 2, .max = 64, .refresh = Supplementary::REFRESH_WINDOW_STATES}));
    values.emplace_back(makeConfigValue<Color>("decoration:titlebar:col.active", "title bar background color for the active window. -1 follows the active border color.", -1,
                                               {.refresh = Supplementary::REFRESH_WINDOW_STATES}));
    values.emplace_back(makeConfigValue<Color>("decoration:titlebar:col.inactive", "title bar background color for inactive windows. -1 follows the inactive border color.", -1,
                                               {.refresh = Supplementary::REFRESH_WINDOW_STATES}));
    values.emplace_back(makeConfigValue<Color>("decoration:titlebar:text_color", "color for title bar text", 0xffffffff, {.refresh = Supplementary::REFRESH_WINDOW_STATES}));
    values.emplace_back(makeConfigValue<Color>("decoration:titlebar:text_color_inactive", "color for inactive title bar text. -1 follows the active text color.", -1,
                                               {.refresh = Supplementary::REFRESH_WINDOW_STATES}));
    values.emplace_back(makeConfigValue<Bool>("decoration:titlebar:text_shadow", "render a one-pixel shadow behind title bar text and button glyphs", true,
                                              {.refresh = Supplementary::REFRESH_WINDOW_STATES}));
    values.emplace_back(makeConfigValue<Color>("decoration:titlebar:text_shadow_color", "color for the title bar text shadow. -1 derives it from the title bar background.", -1,
                                               {.refresh = Supplementary::REFRESH_WINDOW_STATES}));
    values.emplace_back(makeConfigValue<Bool>("decoration:titlebar:close_button", "show a close button on the right side of the title bar", true,
                                              {.refresh = Supplementary::REFRESH_WINDOW_STATES}));
}
