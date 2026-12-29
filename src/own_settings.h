// The standard values of this game's settings, and the rows of the kit that do nothing here. The menus of the launcher (launcher/src/options.cpp) and user/settings.ini both follow this list
#pragma once
#include <cstring>
#include <string>
namespace tmx::legends {
// "": this game has no such thing, the row is hidden and not written. nullptr: as the kit has it
inline const char* standard(const char* part, const char* name) {
    const std::string row = std::string(part) + "/" + name;
    static const char* const own[][2] = { { "picture/fullscreen", "1" }, { "game/skip_intro", "1" }, { "picture/fps", "60" } };      // borderless over the whole screen, no logos, the console's rate
    for (auto& x : own) if (row == x[0]) return x[1];
    static const char* const gone[] = {
        "picture/aspect", "picture/fov", "picture/detail", "picture/hud", "picture/camera", "picture/draw_distance", "picture/effects", "picture/edges", "picture/motion_blur", "picture/glow", "picture/distance_blur", "picture/dlss_preset",      // nothing in this port reads them
        "picture/even_pace",                                          // the game paces itself by the display's signal (src/framerate.cpp)
        "sound/loops", "sound/reserve", "controls/pictures", "controls/adaptive_triggers", "controls/motion", "controls/stick_response",
        "game/language",                                              // the game was only tried in English
        "game/pause_background" };                                    // the port cannot tell play from a film yet, and a START in a film skips it
    for (const char* x : { "picture/colour_", "picture/upscaling" }) if (row.starts_with(x)) return "";      // need a marked 3D scene
    for (const char* x : gone) if (row == x) return ""; return nullptr;
}
}
