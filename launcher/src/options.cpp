// The table of settings of this game: the kit's own, with what is different here. build.py takes this file instead of the kit's launcher/src/options.cpp, for the game, the setup and the Configuration program
#include "src/options.cpp"                                             // the kit's: found by -I kit/launcher, not beside this file
#include "../../src/own_settings.h"
#if !TMX_INPUT_LAYER
#error "this port has the input layer: build with --input-layer"
#endif
namespace tmx::ui {
static void of_this_game() {
    auto& all = options();
    // The kit's key rows are another game's. These are the names, keys and words of kKeys in src/controls.cpp: change both together (tools/same_keys.py compares them)
    static const struct { const char *name, *label, *keys; } keys[] = {
        { "ly-", "Forward", "W" }, { "ly+", "Back", "S" }, { "lx-", "Left", "A" }, { "lx+", "Right", "D" },
        { "r1", "Fire", "Left mouse button" }, { "l1", "Aim, peek", "Right mouse button" }, { "r2", "Throw grenade", "G" }, { "l2", "Throw second item", "F" },
        { "cross", "Jump, climb", "Space" }, { "circle", "Crouch", "C" }, { "square", "Use, reload", "E, R" }, { "triangle", "Weapon, gadget mode", "Q, Wheel down, Wheel up" },
        { "l3", "Sprint, steady aim", "Left Shift" }, { "r3", "Melee, scope zoom", "V" }, { "up", "Wristwatch", "Up arrow, 1" }, { "right", "Smartphone", "Right arrow, 2" },
        { "down", "Dart gun", "Down arrow, 3" }, { "left", "Weapon attachment", "Left arrow, 4" }, { "select", "Smartwall, scores", "T" }, { "start", "Objectives, pause", "Esc" },
        { "rx-", "Look left", "Numpad 4" }, { "rx+", "Look right", "Numpad 6" }, { "ry-", "Look up", "Numpad 8" }, { "ry+", "Look down", "Numpad 2" } };
    std::erase_if(all, [](const Option& o) { return o.page == "Keys"; });
    for (auto& k : keys) {
        std::string v = k.keys;                                       // a single letter is a place on an American keyboard, as in the input layer
        for (size_t i = 0; i < v.size(); i++) if (v[i] >= 'A' && v[i] <= 'Z' && (i + 1 == v.size() || v[i + 1] == ',') && (!i || v[i - 1] == ' ')) v[i] = here(v[i]);
        all.push_back({ std::string("key_") + k.name, "Keys", k.label, "", "keys", k.name, v, yes, live, {}, true });
    }
    auto drop = [](Option& o, auto which) { std::erase_if(o.values, [&](const Value& v) { return which(v.value); }); };
    for (auto& o : all) {
        if (!o.is_key) if (const char* s = legends::standard(o.part.c_str(), o.name.c_str())) { if (*s) o.otherwise = s; else o.ready = false; }      // here too, because the Configuration program does not ask game.standard
        if (o.page == "Buttons") o.help.clear();                      // the kit's words are another game's
        if (o.key == "resolution") o.help = "The size everything is drawn at.";
        if (o.key == "supersampling") o.help = "Above 100%: finer, smoother edges, costs graphics card time.";
        if (o.key == "frame_rate") { o.help = "The game keeps its normal speed."; drop(o, [](const std::string& v) { return v == "unlimited"; }); for (auto& v : o.values) { if (v.value == "30") v.label = "30 FPS"; if (v.value == "60") v.label = "60 FPS (as on the console)"; } }
        if (o.key == "skip_intro") o.help = "Leaves out the company logos when the game starts.";
        if (o.key == "haptics") drop(o, [](const std::string& v) { return v == "full"; });      // the same as "vibration" without game.happens
        if (o.key == "mouse") o.ready = false;                        // the mouse always looks around and aims
        if (o.key == "mouse_pace" || o.key == "invert_y") o.help = "For looking around and aiming with the mouse.";
    }
}
[[maybe_unused]] static const bool changed = [] { of_this_game(); return true; }();      // before main, so before anybody shows, reads or writes a setting
}
