// "Recomp" in the game's own Options menu, in the main menu as in the pause menu: resolution, frame rate and the other settings of this PC version. The game draws and works the rows like its own; each change
// works at once and is written into user/settings.ini.
//
// A page is drawn from a list of rows. A row is a record of 36 bytes: id, type (u16), text id (+8), setting (+16), text id of the explanation (+24), the rest FFFFFFFF. The page has eight places for them; the one of
// the pause menu leaves out the second, which is never drawn there, so only places that the game has filled are used: seven, so each page of ours has seven rows: the game walks onto an empty place too and stops there.
// Paper White and Peak Brightness are rows of the game's type 5, its own slider: the bar asks for a part of 1 (ED324), left and right go through EE060. The number stands in the row's name, which gets another text id whenever it changes.
// "Quit Game" is the sixth row of the main menu (sixth_row below), and with the square button it stands beside "Back" at the bottom of the main menu and of the pause menu, whose list has no free place. It asks first, in the dialog of the console's system.
// TMX_TRACE_MENU=1: pages, their rows and the texts go into the log.
#include "own.h"
#include "controls.h"
#include "places.h"
#include "rate.h"
#include "hdr.h"
#include "dialogs.h"
#include "../../launcher/src/pc_settings.h"                              // the kit's, found from its runtime/src
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstring>
#include <set>
#include <string>
#include <thread>
#include <vector>
namespace tmx::rt {
static Own comes, buttons, change, value, draw, text_of, slide, part_of;
static constexpr u32 OPTIONS = 0x64B00014, SAFE_FRAME_PAGE = 0x64B00165, SAFE_FRAME = 0x71700269, HEADING = 0x49202332, SLOTS = 8;      // the game's
static constexpr u32 SELECTED = 120, PAGE = 128, FROM = 132, ACTIVE = 100, LEAVING = 101, PRESSED = 1136, ACCEPT = 0x50700760, BACK = 0x50700757;
static constexpr u32 ROWS = 0x7170F000, SETTINGS = 0x7140F000, TEXTS = 0x492FF000, OUR_HEADING = TEXTS + 0xFFF, ITEM = 36;     // ours; the game has none in these ranges
static u32 row_at(u32 page, u32 slot) { return page + 416 + slot * 12; }      // the record's address, and at +8 its flags
static constexpr u32 MAIN_MENU = 0x64B00008, PAUSE_MENU = 0x64B0012A, BACK_TEXT = 0x492001A0;
enum Kind { CHOICE, OPEN, SAFE, SLIDER }; enum Page { GAMES, RECOMP, RECOMP_DISPLAY, RECOMP_MORE, MAIN };
struct Choice { const char *value, *label; };
struct Row { Page page; const char *label, *help; Kind kind; const char* key; std::vector<Choice> choices; Page opens = GAMES; };
static const std::vector<Row>& table() {
    static const std::vector<Choice> off_on = { { "0", "Off" }, { "1", "On" } };
    static const std::vector<Row> t = {
        { GAMES, "Recomp", "Resolution, frame rate, HDR and the other settings of the PC version.", OPEN, "", {}, RECOMP },
        { RECOMP, "Resolution", "How finely the game is drawn. Higher is sharper and needs a faster graphics card.", CHOICE, "resolution", { { "1280x720", "1280 x 720" }, { "1920x1080", "1920 x 1080" }, { "2560x1440", "2560 x 1440" }, { "3840x2160", "3840 x 2160" }, { "display", "Display" } } },
        { RECOMP, "Frame Rate", "Frames per second. The original runs at 60. Lower it if the game slows down.", CHOICE, "frame_rate", { { "30", "30 fps" }, { "60", "60 fps" }, { "90", "90 fps" }, { "120", "120 fps" }, { "144", "144 fps" }, { "display", "Display" } } },
        { RECOMP, "VSync", "Waits for the display before showing a frame. OFF can tear.", CHOICE, "vsync", off_on },
        { RECOMP, "Fullscreen", "OFF runs the game in a window. Alt+Enter or F11 switches at any time.", CHOICE, "screen_mode", off_on },
        { RECOMP, "Show Frame Rate", "Shows the frames per second in a corner. Advanced adds processor, graphics card and memory. F2 switches at any time.", CHOICE, "overlay", { { "off", "Off" }, { "basic", "On" }, { "advanced", "Advanced" }, { "counter", "Counter" } } },
        { RECOMP, "HDR and Display", "HDR, paper white, peak brightness, internal resolution and window size.", OPEN, "", {}, RECOMP_DISPLAY },
        { RECOMP, "More Settings", "Sound, controller, safe frame and start-up.", OPEN, "", {}, RECOMP_MORE },
        { RECOMP_DISPLAY, "HDR", "Fire, lamps and sparks shine brighter than white. Needs an HDR display and HDR switched on in Windows.", CHOICE, "hdr", off_on },
        { RECOMP_DISPLAY, "Paper White", "HDR: how bright normal white is, in the game as in its menus. 200 nits is the standard.", SLIDER, "hdr_scene", {} },
        { RECOMP_DISPLAY, "Peak Brightness", "HDR: the brightest light your display can show. Defaults asks the display itself.", SLIDER, "hdr_peak", {} },
        { RECOMP_DISPLAY, "HDR Highlights", "HDR: how far fire, lamps and sparks go beyond white.", CHOICE, "hdr_look", { { "faithful", "Low" }, { "middle", "Medium" }, { "strong", "High" } } },
        { RECOMP_DISPLAY, "HDR Dark Detail", "HDR: lifts the darkest parts. Raise it if your display swallows them.", CHOICE, "hdr_black", { { "0", "Off" }, { "0.2", "20%" }, { "0.4", "40%" }, { "0.6", "60%" }, { "0.8", "80%" }, { "1", "100%" } } },
        { RECOMP_DISPLAY, "Internal Resolution", "Above 100% the picture is drawn larger and scaled down: smoother edges, more work for the graphics card.", CHOICE, "supersampling", { { "0.5", "50%" }, { "0.75", "75%" }, { "1", "100%" }, { "1.25", "125%" }, { "1.5", "150%" }, { "1.75", "175%" }, { "2", "200%" } } },
        { RECOMP_DISPLAY, "Window Size", "The size of the window when Fullscreen is OFF.", CHOICE, "window_size", { { "1280x720", "1280 x 720" }, { "1600x900", "1600 x 900" }, { "1920x1080", "1920 x 1080" }, { "2560x1440", "2560 x 1440" } } },
        { RECOMP_MORE, "Safe Frame", "", SAFE, "", {} },
        { RECOMP_MORE, "Skip Intro Videos", "Leaves out the company logos when the game starts.", CHOICE, "skip_intro", off_on },
        { RECOMP_MORE, "Sound", "OFF silences the whole game.", CHOICE, "sound", off_on },
        { RECOMP_MORE, "Night Mode", "Brings quiet and loud closer together, for playing at a low volume.", CHOICE, "night_mode", off_on },
        { RECOMP_MORE, "Vibration", "How strongly the controller shakes.", CHOICE, "vibration", { { "0", "Off" }, { "25", "25%" }, { "50", "50%" }, { "75", "75%" }, { "100", "100%" } } },
        { RECOMP_MORE, "Stick Deadzone", "Ignores small movements of the sticks. Raise it if a worn stick drifts.", CHOICE, "deadzone", { { "0", "Off" }, { "5", "5%" }, { "10", "10%" }, { "15", "15%" }, { "20", "20%" } } },
        { MAIN, "Quit Game", "Leave the game and go back to Windows.", OPEN, "", {}, MAIN },
    }; return t;
}
static const u32 COUNT = 22, QUIT_ROW = 21;
// What the sliders can be, in nits
static const std::vector<int>& steps_of(const Row& r) {
    static const std::vector<int> paper = [] { std::vector<int> v; for (int x = 80; x <= 500; x += 10) v.push_back(x); return v; }(), peak = [] { std::vector<int> v; for (int x = 250; x <= 4000; x += x < 1000 ? 50 : x < 2000 ? 100 : 250) v.push_back(x); return v; }(); return !strcmp(r.key, "hdr_peak") ? peak : paper;
}
static size_t nearest(const Row& r) { const std::vector<int>& v = steps_of(r); const float now = !strcmp(r.key, "hdr_peak") ? hdr::peak() : hdr::paper_white(); size_t at = 0; for (size_t i = 0; i < v.size(); i++) if (std::fabs(v[i] - now) < std::fabs(v[at] - now)) at = i; return at; }
static bool keep_nits(const Row& r, const std::string& v) { const bool ok = pc::keep(r.key, v); return !strcmp(r.key, "hdr_scene") ? pc::keep("hdr_menus", v) || ok : ok; }      // one white for the scene and for what is written on it
static bool traced() { static const bool on = getenv("TMX_TRACE_MENU") != nullptr; return on; }
// All of this belongs to the game's main thread, which runs its menus
static u32 node, items, texts[2 * COUNT], scratch; static Page page; static u32 names[COUNT][2], flip[COUNT]; static std::string named[COUNT]; static u32 theirs[SLOTS + 1], flags[SLOTS + 1];
static constexpr u32 NAME = 64, NAMES = TEXTS + 0x800;                // a slider's name with its number: two places in turn
static u32 item(u32 row) { return items + row * ITEM; }
static const char* words(u32 i) { const Row& r = table()[i / 2]; return i % 2 ? r.help : r.label; }
static u32 utf16(u32 at, const std::string& s) { for (char x : s) { st16(g + at, (u8)x); at += 2; } st16(g + at, 0); return at + 2; }
static bool prepare() {
    if (items) return true; if (table().size() != COUNT) stop("menu: %u rows, not %u", (u32)table().size(), COUNT); u32 letters = 0; for (u32 i = 0; i < 2 * COUNT; i++) letters += (u32)strlen(words(i)) + 1; for (auto& r : table()) if (r.kind == SLIDER) letters += 2 * NAME;
    u32 at = library_memory.take((COUNT * ITEM + 64 + letters * 2 + 0xFFF) & ~0xFFFu, 0x1000); if (!at) { log("menu: no memory for the port's rows"); return false; }
    for (u32 i = 0; i < COUNT; i++) { u8* p = g + at + i * ITEM; for (u32 k = 8; k < ITEM; k += 4) st32(p + k, ~0u); st32(p, ROWS + i); st16(p + 4, table()[i].kind == OPEN ? 1 : table()[i].kind == SLIDER ? 5 : 3); st16(p + 6, 0); st32(p + 8, TEXTS + 2 * i); st32(p + 16, SETTINGS + i); st32(p + 24, TEXTS + 2 * i + 1); }
    scratch = at + COUNT * ITEM; u32 to = scratch + 64; for (u32 i = 0; i < 2 * COUNT; i++) { texts[i] = to; to = utf16(to, words(i)); } for (u32 i = 0; i < COUNT; i++) if (table()[i].kind == SLIDER) for (u32& n : names[i]) { n = to; to += 2 * NAME; } items = at; return true;
}
static u32 id_in(u8* m, u32 n, u32 slot) { u32 r = ld32(m + row_at(n, slot)); return r ? ld32(m + r) : 0; }
static std::vector<u32> places() { std::vector<u32> r; for (u32 i = 1; i <= SLOTS; i++) if (theirs[i]) r.push_back(i); return r; }
static std::vector<u32> rows_of(Page p) { std::vector<u32> r; for (u32 i = 1; i < COUNT; i++) if (table()[i].page == p) r.push_back(i); return r; }
static u32 place_of(u32 row) { const auto r = rows_of(table()[row].page); const auto p = places(); const size_t k = (size_t)(std::find(r.begin(), r.end(), row) - r.begin()); return p[std::min(k, p.size() - 1)]; }
static u32 opener(Page p) { for (u32 i = 0; i < COUNT; i++) if (table()[i].kind == OPEN && table()[i].opens == p) return i; return 0; }
static void name_sliders(u8* m) {                                     // the game looks a text up again only when its id changes
    for (u32 i : rows_of(page)) if (const Row& r = table()[i]; r.kind == SLIDER) {
        const bool peak = !strcmp(r.key, "hdr_peak"); std::string s = std::string(r.label) + ": " + std::to_string((int)std::lround(peak ? hdr::peak() : hdr::paper_white())); s += peak && hdr::wish.peak <= 0 ? " (Auto)" : " nits"; s.resize(std::min<size_t>(s.size(), NAME - 1));
        if (s != named[i]) { named[i] = s; flip[i] ^= 1; utf16(names[i][flip[i]], s); st32(m + item(i) + 8, NAMES + 2 * i + flip[i]); }
    }
}
static void show(u8* m, Page p) {                                     // Safe Frame moves to our second page, the game's rows behind it move up, and Recomp is the last
    page = p; name_sliders(m); std::vector<std::pair<u32, u32>> r; u32 safe = 0; for (u32 s : places()) if (ld32(m + theirs[s]) == SAFE_FRAME) safe = s; else r.push_back({ theirs[s], flags[s] });
    if (p == GAMES) r.push_back({ item(0), 0 }); else { r.clear(); for (u32 i : rows_of(p)) r.push_back({ table()[i].kind == SAFE ? theirs[safe] : item(i), 0 }); }
    if (p != GAMES) while (r.size() < places().size()) r.push_back(r.back());
    r.resize(SLOTS); u32 k = 0; for (u32 s : places()) { st32(m + row_at(node, s), r[k].first); st32(m + row_at(node, s) + 8, r[k].second); k++; }
}
static bool adopt(u8* m, u32 n) {                                     // an Options page, seen for the first time or built anew by the game. False: its rows are not the known ones
    bool ours = false, safe = false; for (u32 s = 1; s <= SLOTS; s++) { u32 i = id_in(m, n, s); ours |= i >= ROWS && i < ROWS + COUNT; safe |= i == SAFE_FRAME; }
    if (ours && node == n) return true; if (ours || !safe || !prepare()) return false;
    node = n; page = GAMES; for (u32 s = 1; s <= SLOTS; s++) theirs[s] = ld32(m + row_at(n, s)), flags[s] = ld32(m + row_at(n, s) + 8); log("menu: Recomp is in the Options"); return true;
}
static void sound(Ppu& c, u8* m, u32 id) { u64 r[14], lr = c.lr; memcpy(r, c.r, sizeof r); c.r[4] = id; g_code[(at_.sound - g_code_begin) / 4](c, m); memcpy(c.r, r, sizeof r); c.lr = lr; }
static const Row* row_of(u32 setting) { u32 i = setting - SETTINGS; return i < COUNT ? &table()[i] : nullptr; }
static std::string shown(const Row& r) {
    std::string v = pc::value(r.key); if (r.kind != CHOICE) return ""; if (v == "display" && !strcmp(r.key, "frame_rate")) return "Display (" + std::to_string(rate_now()) + ")";
    if (!strcmp(r.key, "hdr") && v == "1" && !hdr::why_not().empty()) return hdr::display().able ? "On (HDR is off in Windows)" : "On (not possible here)";
    for (auto& x : r.choices) if (v == x.value) return x.label; return v;
}
static void step(const Row& r, int way) {
    if (r.kind != CHOICE) return; const int n = (int)r.choices.size(); int at = -1; const std::string v = pc::value(r.key); for (int i = 0; i < n; i++) if (v == r.choices[i].value) at = i;
    if (at < 0) at = way > 0 ? -1 : n;                                // a value of the file that is none of the choices
    for (int i = 0; i < n; i++) { at = (at + way + n) % n; if (pc::keep(r.key, r.choices[at].value)) { log("menu: %s = %s", r.key, r.choices[at].value); return; } log("menu: %s cannot be %s", r.key, r.choices[at].value); }      // not possible on this PC: the next one
}
static std::atomic<bool> asking;
static void ask_to_quit(bool playing) {                               // not on the game's thread: the game goes on drawing behind the question
    if (asking.exchange(true)) return; log("menu: Quit Game"); std::thread([playing] {
        Dialog d; d.text = playing ? "Quit the game and go back to Windows?\nProgress since the last checkpoint will be lost." : "Quit the game and go back to Windows?"; d.buttons = Buttons::YES_NO; d.cursor_on_no = d.can_cancel = d.repeats_ok = true;
        const bool yes = dialog_ask(d) == Answer::YES; log("menu: the player %s", yes ? "quits" : "stays"); asking = false; if (yes) pc::quit(); }).detach();
}
static bool can_quit(u32 p) { return p == MAIN_MENU || p == PAUSE_MENU; }
static std::atomic<u32> page_shown;                                    // the page that came last, or that hears the buttons
static u32 with_quit(u8* m, u32 from) {                               // the game's "Back" with its button, in the player's language, and our words before it
    static u32 made, made_from; if (made && made_from == from) return made; static const u32 at = library_memory.take(0x1000, 0x1000); if (!at) return from;
    std::u16string t = u"Quit Game ##BUT_MENUDEFAULTS      "; for (u32 a = from; t.size() < 0x700; a += 2) { u16 x = ld16(m + a); if (!x) break; t += (char16_t)x; }
    for (size_t i = 0; i <= t.size(); i++) st16(m + at + 2 * i, i < t.size() ? t[i] : 0); made_from = from; return made = at;
}
// The sixth row of the main menu. The game's layout has places for five; its menus with six are the same but for the frame, whose mesh has a shape for every size, and for the bottom piece and the explanation, which lie one row
// lower. What is drawn is a tree: a list with its rows as groups (button, label, two bars: plain and chosen). Whenever the label of row five has been drawn, the sixth is drawn by the game's own functions: copies of the button of
// row five and of the bars of row four (the stripes take turns), and as its label the text at the bottom left, which the main menu shows for an invitation only, and there are none here: a text owns its letters, so a copy of a label cannot say something else.
static constexpr u32 LAST_LABEL = 0x49200DD4, QUIT_SLOT = 6, SCENE = 24, SPARE_TEXT = 200, PARENT = 0x2C, CHILD = 0x30, NEXT = 0x34, LOCAL_Y = 0xB4, WORLD = 0xC0, WORLD_Y = 0xF4, SHAPES = 0x104, RECORD = 0x108, SHOWN = 0x160, OWN = 0x1B0, LIGHT = 0x1F4, SHAPE = 0x25C, TEXT_ID = 832, OBJECT = 0x3A0;
static constexpr float ROW = 0.55f, FIVE_ROWS = 3, SIX_ROWS = 5; static constexpr u32 QUIT_TEXT = TEXTS + 2 * QUIT_ROW;
static std::atomic<u32> main_node;                                    // the main menu's page; the game's drawing thread reads it
static u32 copies; static u64 drawn_at;                               // of the sixth row; the drawing thread's alone. Not 0: the copies hold things of the game
static float real(u8* m, u32 a) { u32 x = ld32(m + a); float f; memcpy(&f, &x, 4); return f; }
static void real(u8* m, u32 a, float f) { u32 x; memcpy(&x, &f, 4); st32(m + a, x); }
static bool has_sixth(u8* m, u32 n) { return n && ld32(m + n + PAGE) == MAIN_MENU && items && ld32(m + row_at(n, QUIT_SLOT)) == item(QUIT_ROW); }      // only compared: the page may be gone
static void add_sixth(u8* m, u32 n) {
    u8 *first = m + row_at(n, 1) + 4, *last = m + row_at(n, QUIT_SLOT - 1) + 4, *own = m + row_at(n, QUIT_SLOT) + 4;      // the rows that up and down lead to
    if (!id_in(m, n, QUIT_SLOT) && id_in(m, n, QUIT_SLOT - 1) && ld32(m + n + SPARE_TEXT) && first[0] == QUIT_SLOT - 1 && last[1] == 1 && prepare()) { st32(m + row_at(n, QUIT_SLOT) + 8, 0); st32(m + row_at(n, QUIT_SLOT), item(QUIT_ROW)); log("menu: Quit Game is in the main menu"); }
    if (has_sixth(m, n)) { own[0] = QUIT_SLOT - 1; own[1] = 1; own[2] = own[3] = 0; first[0] = last[1] = QUIT_SLOT; }
    main_node = n;
}
static bool in_main_menu(u8* m, u32 o) { const u32 n = main_node; if (!has_sixth(m, n)) return false; const u32 scene = ld32(m + n + SCENE); for (u32 i = 0; i < 16 && o; i++, o = ld32(m + o + PARENT)) if (o == scene) return true; return false; }
static void walk(Ppu& c, u8* m, u32 o, u32 context, u32 mask) { const u64 lr = c.lr; c.r[3] = o; c.r[4] = context; c.r[5] = mask; c.r[6] = 0; g_code[(at_.walk - g_code_begin) / 4](c, m); c.lr = lr; }
static void lower(u8* m, u32 o, float y) { for (u32 k : { WORLD_Y, 0x124u, 0x134u, 0x144u, 0x154u, 0x194u, 0x1A4u }) real(m, o + k, real(m, o + k) - y); }      // the place and the boxes that say whether it is in the picture
static void give_back(Ppu& c, u8* m, u32 field) {                     // a counted object of the game, as its own code lets go of one
    const u32 o = ld32(m + field); st32(m + field, 0); if (!o) return; volatile long* n = (volatile long*)(m + o + 4); long was, now; do { was = *n; now = (long)_byteswap_ulong((u32)_byteswap_ulong((u32)was) - 1); } while (_InterlockedCompareExchange(n, now, was) != was);
    const s32 left = (s32)_byteswap_ulong((u32)now); if (left > 0) return; const u32 f = ld32(m + ld32(m + o) + 16); const u64 r2 = c.r[2], r3 = c.r[3], r4 = c.r[4], lr = c.lr; c.r[3] = o; c.r[4] = (u64)(s64)left; c.r[2] = ld32(m + f + 4); g_code[(ld32(m + f) - g_code_begin) / 4](c, m); c.r[2] = r2; c.r[3] = r3; c.r[4] = r4; c.lr = lr;
}
static void forget_copies(Ppu& c, u8* m) { if (drawn_at && GetTickCount64() - drawn_at > 200) { drawn_at = 0; for (u32 i = 0; i < 3; i++) { const u32 o = copies + i * 0x400, lights = ld32(m + o + LIGHT + 12); give_back(c, m, o + SHAPES); give_back(c, m, o + RECORD); memset(m + o + LIGHT, 0, 0x14);
        if (lights) { const u64 r3 = c.r[3], lr = c.lr; c.r[3] = lights; g_code[(at_.lights_end - g_code_begin) / 4](c, m); c.r[3] = r3; c.lr = lr; } } if (traced()) log("menu: the sixth row's parts are given back"); } }      // another menu is drawn: nothing of the main menu's is held while the game puts it away
static void sixth_row(Ppu& c, u8* m, u32 label) {
    const u32 context = (u32)c.r[27], mask = (u32)c.r[26];            // of the tree's drawing, which has called the label's: it keeps them in these registers
    const u32 row = ld32(m + label + PARENT), list = ld32(m + row + PARENT), n = main_node, spare = ld32(m + n + SPARE_TEXT), button = ld32(m + row + CHILD); u32 above = 0; if (!list || !button || button == label) return;
    for (u32 o = ld32(m + list + CHILD), i = 0; o && i < 32; o = ld32(m + o + NEXT), i++) if (ld32(m + o + NEXT) == row) above = o; if (!above) return;
    std::vector<u32> bars; for (u32 o = ld32(m + above + CHILD), i = 0; o && i < 8; o = ld32(m + o + NEXT), i++) if (ld32(m + o) != ld32(m + label)) bars.push_back(o); if (bars.size() != 2) return;
    for (u32 o = ld32(m + row + NEXT), i = 0; o && i < 8; o = ld32(m + o + NEXT), i++) {      // what is drawn after the rows
        if (real(m, o + SHAPE) == FIVE_ROWS) real(m, o + SHAPE, SIX_ROWS);                    // the frame
        if (const u32 k = ld32(m + o + CHILD); k && real(m, o + LOCAL_Y) < -3.5f * ROW) { const float y = real(m, o + WORLD_Y) - (real(m, list + WORLD_Y) + real(m, o + LOCAL_Y) - ROW); lower(m, o, y); lower(m, k, y); }      // its bottom
    }
    if (!copies && !(copies = library_memory.take(0x1000, 0x1000))) return; drawn_at = GetTickCount64(); const bool chosen = ld32(m + n + SELECTED) == QUIT_SLOT; const u32 from[] = { bars[0], bars[1], button }; const bool seen[] = { !chosen, chosen, chosen };
    for (u32 i = 0; i < 3; i++) if (seen[i]) {                        // each with a record of its own, which the game makes: that of the original is good for one drawing a picture
        const u32 o = copies + i * 0x400, shapes = ld32(m + o + SHAPES), record = ld32(m + o + RECORD); u8 light[0x14]; memcpy(light, m + o + LIGHT, sizeof light); memcpy(m + o, m + from[i], OBJECT); st32(m + o + SHAPES, shapes); st32(m + o + RECORD, record); memcpy(m + o + LIGHT, light, sizeof light);
        st32(m + o + CHILD, 0); st32(m + o + NEXT, 0); lower(m, o, (i < 2 ? 2 : 1) * ROW); real(m, o + SHOWN + 12, real(m, label + SHOWN + 12)); real(m, o + OWN + 12, 1); u8 before[OBJECT]; memcpy(before, m + o, OBJECT); walk(c, m, o, context, mask);
        if (traced()) { static int said[3]; if (said[i] < 6) { std::string d; for (u32 k = 0; k < OBJECT; k += 4) if (ld32(before + k) != ld32(m + o + k)) { char b[40]; snprintf(b, sizeof b, " %X:%X>%X", k, ld32(before + k), ld32(m + o + k)); d += b; } if (!d.empty()) { said[i]++; log("menu: part %u changed%s", i, d.c_str()); } } }
    }
    if (ld32(m + spare + 0x14) & 0x80) return;                        // the game shows it itself
    for (u32 k : { 0x2ACu, 0x2B0u, 0x2C0u, 0x2C4u, 0x2D8u, 0x2E0u, 0x2F0u, 0x2F4u, 0x2F8u, 0x2FCu, 0x328u, 0x32Cu, 0x330u, 0x334u, 0x35Cu, 0x384u, 0x38Cu, 0x170u }) st32(m + spare + k, ld32(m + label + k));      // how the letters stand
    for (u32 k = WORLD; k < 0x1C0; k += 4) if (k < 0x100 || (k >= 0x120 && k < 0x170) || k >= 0x190) st32(m + spare + k, ld32(m + label + k)); lower(m, spare, ROW);
    st32(m + spare + TEXT_ID, QUIT_TEXT); c.r[3] = spare; draw(c, m);
}
static bool explains(u8* m, u32 id) { if (id == ~0u || id == QUIT_TEXT + 1) return true; for (u32 i = 1; i < QUIT_SLOT; i++) if (const u32 r = ld32(m + row_at(main_node, i)); r && ld32(m + r + 24) == id) return true; return false; }      // ~0: written by the game itself
static void explanation(u8* m, u32 o) {                               // of the chosen row, which the game writes into its text when another row of its own is chosen
    const u32 n = main_node, slot = ld32(m + n + SELECTED); float y = -ROW; for (u32 k = o, i = 0; k && i < 16; k = ld32(m + k + PARENT), i++) y += real(m, k + LOCAL_Y); lower(m, o, real(m, o + WORLD_Y) - y);
    if (slot == QUIT_SLOT) st32(m + o + TEXT_ID, QUIT_TEXT + 1); else if (ld32(m + o + TEXT_ID) == QUIT_TEXT + 1) if (const u32 r = slot >= 1 && slot < QUIT_SLOT ? ld32(m + row_at(n, slot)) : 0) st32(m + o + TEXT_ID, ld32(m + r + 24));
}
static TM_FUNC(own_comes) {
    const u32 n = (u32)c.r[3]; comes(c, m); const u32 p = ld32(m + n + PAGE); page_shown = p; if (p == MAIN_MENU) add_sixth(m, n); else if (p == PAUSE_MENU) main_node = 0;
    if (traced()) { std::string s; for (u32 i = 0; i <= SLOTS + 2; i++) { char b[40]; snprintf(b, sizeof b, " %X/%X", id_in(m, n, i), ld32(m + row_at(n, i) + 8)); s += b; } log("menu: page %X from %X, node %X, selected %u, rows%s", p, ld32(m + n + FROM), n, ld32(m + n + SELECTED), s.c_str()); }
    if (p == OPTIONS && adopt(m, n)) show(m, ld32(m + n + FROM) == SAFE_FRAME_PAGE ? page : GAMES);
}
static void ours(Ppu& c, u8* m) {                                     // the buttons of our rows, before the game reads them
    const u32 slot = ld32(m + node + SELECTED), pressed = ld32(m + node + PRESSED), row = slot >= 1 && slot <= SLOTS ? id_in(m, node, slot) - ROWS : ~0u;
    auto open = [&](Page p, u32 select, u32 s) { show(m, p); st32(m + node + SELECTED, select); for (u32 i = 0; i < 5; i++) st32(m + node + PRESSED + i * 4, 0); sound(c, m, s); };
    if (pressed & 0x40) { if (row < COUNT && table()[row].kind == OPEN) return open(table()[row].opens, places().front(), ACCEPT); }
    if (page == GAMES) return; if (pressed & 0x100) { const u32 from = opener(page); return from ? open(table()[from].page, place_of(from), BACK) : open(GAMES, places().back(), BACK); }      // to the row that led here
    if (pressed & 0x80) {                                             // back to the defaults, for the rows on show; the game would reset its own
        st32(m + node + PRESSED, pressed & ~0x80u); static const std::pair<const char*, const char*> start[] = { { "resolution", "1280x720" }, { "supersampling", "1" }, { "frame_rate", "60" }, { "vsync", "1" }, { "screen_mode", "1" }, { "window_size", "1280x720" }, { "overlay", "off" }, { "skip_intro", "1" }, { "sound", "1" }, { "night_mode", "0" }, { "vibration", "100" }, { "deadzone", "0" }, { "hdr", "0" }, { "hdr_scene", "200" }, { "hdr_peak", "auto" }, { "hdr_look", "middle" }, { "hdr_black", "0" } };
        for (u32 i : rows_of(page)) for (auto& [k, fixed] : start) if (!strcmp(table()[i].key, k)) { std::string v = fixed; if (pc::Row r; table()[i].kind == CHOICE && pc::row(k, r) && r.original >= 0 && r.original < (int)r.choices.size()) v = r.choices[r.original].value;      /* what suits this PC, as at the first start */ if (pc::value(k) == v) continue; if (table()[i].kind == SLIDER) keep_nits(table()[i], v); else pc::keep(k, v); } log("menu: the defaults of this page"); sound(c, m, ACCEPT);
    }
}
static bool quit_chosen(u8* m, u32 n) {                               // cross on the sixth row; the game moves first when a direction comes with it
    if (!(ld32(m + n + PRESSED) & 0x40) || !has_sixth(m, n)) return false; u32 slot = ld32(m + n + SELECTED); const u32 way = ld32(m + n + PRESSED + 4); if (slot >= 1 && slot <= QUIT_SLOT && way & 6) slot = ld8(m + row_at(n, slot) + (way & 2 ? 4 : 5)); if (slot == QUIT_SLOT) st32(m + n + SELECTED, slot); return slot == QUIT_SLOT;
}
static TM_FUNC(own_buttons) {
    const u32 n = (u32)c.r[3]; if (ld8(m + n + ACTIVE)) menu_hears(); if (traced()) if (u32 p = ld32(m + n + PRESSED), q = ld32(m + n + PRESSED + 4); p || q) { static u32 last; if (p != last) log("menu: page %X, pressed %X %X, selected %u, active %u, leaving %u", ld32(m + n + PAGE), p, q, ld32(m + n + SELECTED), ld8(m + n + ACTIVE), ld8(m + n + LEAVING)); last = p; }
    if (node && node == n && ld32(m + n + PAGE) == OPTIONS && ld8(m + n + ACTIVE) && !ld8(m + n + LEAVING)) { const u64 r3 = c.r[3], lr = c.lr; ours(c, m); if (page != GAMES) name_sliders(m); c.r[3] = r3; c.lr = lr; }
    if (ld8(m + n + ACTIVE) && !ld8(m + n + LEAVING)) if (const u32 p = ld32(m + n + PAGE); page_shown = p, can_quit(p) && (ld32(m + n + PRESSED) & 0x80 || quit_chosen(m, n))) {
        const u64 r3 = c.r[3], lr = c.lr; for (u32 i = 0; i < 5; i++) st32(m + n + PRESSED + i * 4, 0); sound(c, m, ACCEPT); ask_to_quit(p == PAUSE_MENU); c.r[3] = r3; c.lr = lr; }
    buttons(c, m);
}
static TM_FUNC(own_change) { if (const Row* r = row_of((u32)c.r[4])) return step(*r, (s32)c.r[5] < 0 ? -1 : 1); change(c, m); }
static TM_FUNC(own_slide) {                                           // r5: -1 or 1; answers whether something changed, then the game makes its sound
    const Row* r = row_of((u32)c.r[4]); if (!r) return slide(c, m); const std::vector<int>& v = steps_of(*r); const size_t at = nearest(*r); const size_t to = (s8)c.r[5] < 0 ? at - (at > 0) : std::min(at + 1, v.size() - 1); c.r[3] = 0;
    if (to != at || (!strcmp(r->key, "hdr_peak") && hdr::wish.peak <= 0)) { const std::string n = std::to_string(v[to]); if (keep_nits(*r, n)) { log("menu: %s = %s", r->key, n.c_str()); c.r[3] = 1; } else log("menu: %s cannot be %s", r->key, n.c_str()); }
}
static TM_FUNC(own_part) { const Row* r = row_of((u32)c.r[4]); if (!r) return part_of(c, m); c.f[1] = (double)nearest(*r) / (double)(steps_of(*r).size() - 1); }
static TM_FUNC(own_value) {
    const Row* r = row_of((u32)c.r[4]); if (!r) return value(c, m); std::string v = shown(*r); v.resize(std::min<size_t>(v.size(), 63)); memcpy(m + scratch, v.c_str(), v.size() + 1);
    c.r[3] = (u32)c.r[6]; c.r[4] = scratch; const u64 r2 = c.r[2]; g_code[(at_.string_of - g_code_begin) / 4](c, m); c.r[2] = r2;      // the game's string takes a text of one byte a letter. The way there leads through a function that changes r2 and leaves it to the caller to put it back
}
static TM_FUNC(own_draw) {                                            // it looks its text up again when the id at +832 changes
    u8* t = m + (u32)c.r[3] + 832; if (u32 id = ld32(t); id == HEADING || id == OUR_HEADING) if (u32 want = page == GAMES ? HEADING : OUR_HEADING; id != want) st32(t, want);
    const u32 o = (u32)c.r[3], id = ld32(t); if (!in_main_menu(m, o)) { forget_copies(c, m); return draw(c, m); } const u64 lr = c.lr;
    if (getenv("TMX_TRACE_MENU")) { static std::set<u32> seen; if (seen.size() < 200 && seen.insert(o).second) log("menu: text object %X, id %X, at %.2f %.2f, parent %X", o, id, real(m, o + 0xF0), real(m, o + WORLD_Y), ld32(m + o + PARENT)); }
    if (explains(m, id)) explanation(m, o);
    draw(c, m); if (id == LAST_LABEL) { const u64 r3 = c.r[3]; sixth_row(c, m, o); c.r[3] = r3; } c.lr = lr;
}
static u32 heading(u8* m, u32 from) {                                 // the game's heading with our word in it; what follows it are signs for the layout
    static u32 made_from, made; if (made_from == from) return made; std::u16string s; for (u32 at = from; s.size() < 200; at += 2) { u16 x = ld16(m + at); if (!x) break; s += (char16_t)x; }
    size_t rest = s.find(u" ##"); s = u"RECOMP" + (rest == s.npos ? std::u16string() : s.substr(rest)); u32 at = library_memory.take(0x1000, 0x1000); if (!at) return from; for (size_t i = 0; i <= s.size(); i++) st16(g + at + 2 * i, i < s.size() ? s[i] : 0); made_from = from; return made = at;
}
static TM_FUNC(own_text) {
    const u32 id = (u32)c.r[4]; if (u32 i = id - TEXTS; items && i < 2 * COUNT) { c.r[3] = texts[i]; return; }
    if (u32 i = id - NAMES; items && i < 2 * COUNT) { c.r[3] = names[i / 2][i % 2] ? names[i / 2][i % 2] : texts[i & ~1u]; return; }
    if (id == OUR_HEADING) { c.r[4] = HEADING; text_of(c, m); if (c.r[3]) c.r[3] = heading(m, (u32)c.r[3]); return; }
    text_of(c, m); if (id == BACK_TEXT && c.r[3] && can_quit(page_shown)) { static bool told; if (!told) told = true, log("menu: Quit Game stands beside Back"); c.r[3] = with_quit(m, (u32)c.r[3]); return; }
    if (traced() && c.r[3]) { static SRWLOCK l = SRWLOCK_INIT; static std::set<u32> seen; AcquireSRWLockExclusive(&l); bool fresh = seen.size() < 3000 && seen.insert(id).second; ReleaseSRWLockExclusive(&l); if (fresh) { std::string s; for (u32 at = (u32)c.r[3]; s.size() < 70; at += 2) { u16 x = ld16(m + at); if (!x) break; s += x < 128 ? (char)x : '?'; } log("menu: text %X at %X: %s", id, (u32)c.r[3], s.c_str()); } }
}
void menu_ready() { if (const char* e = getenv("TMX_RECOMP_MENU"); e && *e == '0') return; comes.take(at_.comes, own_comes); buttons.take(at_.buttons, own_buttons); change.take(at_.change, own_change); value.take(at_.value, own_value); draw.take(at_.draw, own_draw); text_of.take(at_.text_of, own_text); slide.take(at_.slide, own_slide); part_of.take(at_.part_of, own_part);
    for (const Row& r : table()) if (r.kind == SLIDER) { std::vector<pc::Choice> more; for (int x : steps_of(r)) more.push_back({ std::to_string(x) + (x == 200 ? " (standard)" : ""), std::to_string(x), "", "" }); const bool peak = !strcmp(r.key, "hdr_peak"); pc::set_choices(r.key, peak ? 1 : 0, more, { "Own value", "", "", "" }); if (!peak) pc::set_choices("hdr_menus", 0, more, { "Own value", "", "", "" }); }      // finer than the kit's list
}
}
