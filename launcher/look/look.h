// The look of this port's own windows (Configuration program, setup, progress screen, performance display, photo panel): an instrument panel at night. Charcoal plates with thin brass lines and small brass corners,
// wide slanted bands of light behind, what is chosen on a plain brass bar. Everything is made from polygons in this file; nothing of the game is in it and nothing imitates it.
// Taken by launcher/overlay/style.h of the kit when it lies in launcher/look. Colours: 0xRRGGBBAA
#pragma once
#include <rex/ui/overlay/pause_menu_style.h>
#include <rex/ui/overlay/perf_overlay.h>
#include <overlay/setup_look.h>
#include <array>
#include <cstdint>
#include <initializer_list>
#include <vector>
#define TMX_LOOK_SETUP                                               // make_setup_look: src/skin.cpp
#define LOOK_PANEL                                                   // panel_ink: overlay/panel.cpp
namespace tmx::ui {
// ---- building stones
// A plate with four small equal cuts at its corners; `out`: larger than the part by this much
inline std::vector<rex::ui::pause_menu::Point> plate(float out, float cut) {
    using namespace rex::ui::pause_menu;
    return { { Near(cut - out), Near(-out) }, { Far(out - cut), Near(-out) }, { Far(out), Near(cut - out) }, { Far(out), Far(out - cut) }, { Far(out - cut), Far(out) }, { Near(cut - out), Far(out) }, { Near(-out), Far(out - cut) }, { Near(-out), Near(cut - out) } };
}
// Corners in parts of the window, for what lies behind everything
inline std::vector<rex::ui::pause_menu::Point> band(std::initializer_list<std::array<float, 2>> v) { std::vector<rex::ui::pause_menu::Point> p; for (auto& a : v) p.push_back({ { a[0], 0, true }, { a[1], 0, true } }); return p; }
inline rex::ui::pause_menu::Shapes join(std::vector<rex::ui::pause_menu::Shapes> v) { rex::ui::pause_menu::Shapes s; for (auto& x : v) s.insert(s.end(), x.begin(), x.end()); return s; }
// Three slanted bands, as light through a blind, and one of brass
inline rex::ui::pause_menu::Shapes bands() {
    using namespace rex::ui::pause_menu;
    return { Polygon(band({ { 0.50f, 0.0f }, { 0.66f, 0.0f }, { 0.46f, 1.0f }, { 0.30f, 1.0f } }), Down(0x3A3D4290, 0x1C1E2140)), Polygon(band({ { 0.70f, 0.0f }, { 0.92f, 0.0f }, { 0.72f, 1.0f }, { 0.50f, 1.0f } }), Down(0x2C2F3490, 0x17181B40)),
        Polygon(band({ { 0.955f, 0.0f }, { 0.97f, 0.0f }, { 0.77f, 1.0f }, { 0.755f, 1.0f } }), Down(0xC79A4B70, 0x7A5A2620)), Polygon(band({ { 0.99f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 0.95f }, { 0.99f, 1.0f }, { 0.79f, 1.0f } }), Down(0x25272B90, 0x14151840)) };
}
// ---- plates
// The large plate things stand on: a soft shadow, a brass hairline, charcoal with a lighter upper edge
inline rex::ui::pause_menu::Shapes panel(float out) {
    using namespace rex::ui::pause_menu;
    return Shapes{ Polygon(plate(out + 7, 16), Flat(0x00000070)), Polygon(plate(out, 12), Down(0xB08A48FF, 0x4A3D26FF)), Polygon(plate(out - 1.5f, 11), Down(0x212327F8, 0x131416FA)), Fill({ Near(12 - out), Near(3 - out), Far(out - 12), Near(4.5f - out) }, Across(0xF0D9A840, 0xF0D9A800)) };
}
// What is chosen: a bar of plain brass. Dark letters stand on it
inline rex::ui::pause_menu::Shapes brass(float out) {
    using namespace rex::ui::pause_menu;
    return Shapes{ Polygon(plate(out + 4, 8), Flat(0x00000070)), Polygon(plate(out, 6), Down(0xF2D79CFF, 0xC79A4BFF)), Fill({ Near(-out), Near(6 - out), Near(5 - out), Far(out - 6) }, Flat(0xFFFFFFFF)) };
}
// The same quieter, for rows with values: lit charcoal with a brass edge. Light letters stand on it
inline rex::ui::pause_menu::Shapes marked(float out) {
    using namespace rex::ui::pause_menu;
    return Shapes{ Fill(Inset(-out), Across(0x4B463BFF, 0x2B2A28FF)), Fill({ Near(-out), Near(-out), Near(5 - out), Far(out) }, Flat(0xE0B050FF)) };
}
inline constexpr uint32_t kGround = 0xFF1B1916, kNote = 0xFFE1ECF1;       // behind the window of the Configuration program; its line about unsaved changes (0xAABBGGRR)
// ---- the menu
inline rex::ui::PauseMenuStyle make_pause_style() {
    using namespace rex::ui::pause_menu; PauseMenuStyle s; s.uppercase = true; auto& l = s.layout; l.row_height = 60; l.row_gap = 7; l.row_padding = 32; l.title_top = 78; l.title_height = 86; l.rows_top = 226; l.panel_top = 196; l.panel_gap = 66; l.panel_padding = 40; l.setting_gap = 5; l.footer_bottom = 34; l.focused_shift = 8;
    constexpr Color dust = 0xF1ECE1FF, dim = 0xBDB5A5FF, black = 0x000000D0, dark = 0x16140FFF, white = 0xFFFFFFFF;
    s.title = { 58, dust, black, 3, 4 };
    s.row = { 26, dust, black, 2, 2 };
    s.row_focused = { 28, dark };
    s.row_open = { 26, 0xFFFFFFFF, black, 2, 2 };
    s.panel_title = { 31, dust, black, 2, 2 };
    s.help = { 19, 0xE2DBCCFF, black, 1, 1 };
    s.tab = { 18, dim, black, 1, 1 };
    s.tab_open = { 19, 0xFFFFFFFF, black, 1, 2 };
    s.setting = { 19, 0xE2DBCCFF, black, 1, 1 };
    s.setting_focused = { 19, white, black, 1, 2 };
    s.value = { 18, 0xE2DBCCFF, black, 1, 1 };
    s.value_focused = { 18, white, black, 1, 2 };
    s.restart = { 15, 0xF2C46AFF };
    s.restart_focused = { 15, 0xFFE3A8FF, black, 1, 1 };
    s.box_title = { 32, dust, black, 2, 2 };
    s.box_text = { 19, 0xE2DBCCFF, black, 1, 1 };
    s.button = { 22, dust, black, 1, 1 };
    s.button_focused = { 23, dark };
    s.footer = { 17, 0xE2DBCCFF, black, 1, 1 };
    s.scrim = join({ { Fill({}, Down(0x0B0B0CB0, 0x070708D0)) }, bands(), { Fill({ WindowNear(), WindowNear(), WindowFar(), { 0.30f, 0, true } }, Down(0x00000090, 0x00000000)) } });
    s.title_part = { Fill({ Near(0), Far(5), Near(640), Far(6.5f) }, Across(0xE6CF9EFF, 0xE6CF9E00)), Fill({ Near(0), Far(3), Near(72), Far(9) }, Flat(0xC79A4BFF)) };
    s.column = panel(30);
    s.help_panel = panel(0);
    s.settings_panel = panel(0);
    s.box = panel(0);
    s.box_scrim = { Fill({}, Flat(0x000000B4)) };
    s.row_part = { Fill({ Near(26), Far(1), Far(-26), Far(2) }, Across(0xE6CF9E30, 0xE6CF9E06)) };
    s.row_focused_part = brass(2);
    s.row_open_part = marked(0);
    s.tabs_part = { Fill({ Near(0), Far(-1), Far(0), Far(0.5f) }, Across(0xB08A48B0, 0x4A3D2660)) };
    s.tab_open_part = { Fill({}, Down(0x3A352900, 0x544C3CC0)), Fill({ Near(0), Far(-3), Far(0), Far(0) }, Flat(0xE0B050FF)) };
    s.setting_part = { Fill({}, Across(0x0000004C, 0x00000030)) };
    s.setting_focused_part = marked(1);
    s.settings_help = { Fill({}, Flat(0x00000068)) };
    s.button_part = { Polygon(plate(0, 6), Down(0xB08A48FF, 0x5E5138FF)), Polygon(plate(-1.5f, 6), Down(0x33312CFF, 0x1E1D1BFF)) };
    s.button_focused_part = brass(0);
    s.footer_part = { Fill({ WindowNear(), Near(-22), WindowFar(), WindowFar() }, Down(0x00000000, 0x000000C8)) };
    s.arrow = 0xBDB5A5A0;
    s.arrow_focused = 0xFFFFFFFF;
    s.track = 0xE2DBCC2C;
    s.track_focused = 0x00000080;
    s.mark = 0xC9A864FF;
    s.mark_focused = 0xFFFFFFFF;
    s.scroll_track = 0x00000080;
    s.scroll_thumb = 0xC9A864FF;
    s.key_fill = 0xE2DBCCFF;
    s.key_edge = 0x7A6A4AFF;
    s.key_text = 0x16140FFF;
    s.pad_fill = 0x16140FFF;
    s.pad_edge = 0xB08A4890;
    return s;
}
// ---- the panel over the game (photo mode); its rows are setting_part and setting_focused_part, it stands on `box`
struct PanelInk { uint32_t title, line, tab, tab_open, tab_line, text, focused, grey, arrow, track, bar, bar_focused, knob, thumb, hint, note; };
inline PanelInk panel_ink() { return { 0xF1ECE1FF, 0xE0B050FF, 0xBDB5A5FF, 0xFFFFFFFF, 0xC9A86490, 0xE2DBCCFF, 0xFFFFFFFF, 0xB3AB9BFF, 0xBDB5A5B0, 0xE2DBCC30, 0xC9A864FF, 0xFFFFFFFF, 0xFFFFFFFF, 0xC9A864FF, 0xE2DBCCFF, 0xE0B050FF }; }
// ---- the numbers over the game
inline rex::ui::perf_overlay::Theme make_perf_theme() {
    rex::ui::perf_overlay::Theme t; t.box = 0x16140FD4; t.border = 0xC9A864FF; t.text = 0xF1ECE1FF; t.label = 0xBDB5A5FF; t.graph_line = 0xF1ECE1FF; t.graph_fill = 0xC9A86460; t.graph_target = 0xF1ECE150; t.graph_spike = 0xFF6A4AFF; t.text_size = 24; t.small_text_size = 18; t.border_width = 1.5f; t.uppercase = true; t.corner = 0; return t;
}
// ---- the setup window and the picture while something is prepared. w, h: the size of the part that is drawn, in units. The first argument is for looks with pictures from the player's copy; this one has none
inline SetupLook make_setup_look(bool, float, float) {
    using namespace rex::ui::pause_menu; SetupLook s;
    s.width = 700; s.margin = 56; s.above = 40; s.below = 34; s.reach = 6; s.font_size = 0.92f; s.capitals = true;
    s.ground = join({ { Fill({}, Down(0x1D1F22FF, 0x0B0B0CFF)) }, bands() });
    s.screen = join({ panel(18), { Fill({ Near(0), Near(-18), Near(90), Near(-12) }, Flat(0xC79A4BFF)) } });
    s.button = { Polygon(plate(0, 6), Down(0xB08A48FF, 0x5E5138FF)), Polygon(plate(-1.5f, 6), Down(0x33312CFF, 0x1E1D1BFF)) };
    s.button_lit = { Polygon(plate(0, 6), Down(0xFFFFFFFF, 0xB08A48FF)), Polygon(plate(-1.5f, 6), Down(0xF2D79CFF, 0xC79A4BFF)) };
    s.shine = { Polygon(plate(-1.5f, 6), Down(0xFFFFFF38, 0xFFFFFF10)) };
    s.pressed = { Polygon(plate(0, 6), Flat(0x00000028)) };
    s.track = { Fill({}, Flat(0x5E5138FF)), Fill(Inset(1.5f), Down(0x0A0A0BFF, 0x1A1A1BFF)) };
    s.bar = { Fill(Inset(1.5f), Down(0xF2D79CFF, 0xC79A4BFF)), Fill({ Far(-7), Near(1.5f), Far(-1.5f), Far(-1.5f) }, Flat(0xC79A4BFF)) };
    s.text = 0xF1ECE1; s.text2 = 0xCFC7B7; s.off = 0xB3AB9B; s.head = 0xFFFFFF; s.head2 = 0xCFC7B7; s.link = 0xE8C67A; s.line = 0x5E5138; s.on_button = 0xF1ECE1; s.on_main = 0x16140F; s.success = 0x7FD6A0; s.caution = 0xF2CC6A; s.error = 0xFF8D9C;
    return s;
}
}
