// Everything that the game adds to the kit: which function of ours is asked where. Each entry is explained in the kit's runtime/src/game.h and docs/INTERFACE.md; one that is not filled is left out.
#include "game.h"
#include "rt.h"
#include "own_settings.h"
#include "controls.h"
#include "places.h"
namespace tmx::rt::gpu { void program_opened(const u8* head); extern u32 scene_curve[2]; }          // pipes.cpp
namespace tmx::rt {
bool job_waits(Ppu& c, u8* m, u32 at);                               // waits.cpp
void rate_ready(); void menu_ready(); void notices_ready(); bool input_pause(Ppu& c, u8* m, u32 at);                                  // framerate.cpp, gamemenu.cpp, intro.cpp
bool script_error(Ppu& c, u8* m, u32 at);                       // scripts.cpp
bool intro_video(Ppu& c, u32 at);                                    // intro.cpp
[[maybe_unused]] static const bool on = [] {
    _putenv_s("TMX_PAUSE_BACKGROUND", "0");                        // own_settings.h says why
    game.standard = legends::standard; game.before_settings = controls_start; long_waits_sleep = WAITS_OF_READER | WAITS_OF_THREADS;      // own_settings.h; waits that really sleep spare processors (docs/STATE.md, "Processors")
    own_rate = 60; rate_by_signal = true;                          // the console's rate; the game asks for its next picture when the display's signal comes
    game.code_ready = [] { at_ = plays_update() ? kOfUpdate : kOfDisc; rate_ready(); menu_ready(); notices_ready(); };
    gpu::scene_curve[0] = 1024; gpu::scene_curve[1] = 608;         // the scene is one picture of this size in 8 bits: with HDR its light above white is kept
    no_pointer_in_fullscreen = true;
    locked_dlc_left_out = true;                                    // else the game says "Additional content is corrupt" at every start
    exact_counts = true;                                           // the strength of a lamp's glow is its counted pixels, and the places go round among the lamps: with an old count the picture went white at the burning aircraft
    game.code_hook = [](Ppu& c, u8* m, u32 at) {
        if (at == at_.shader_opened) { gpu::program_opened(m + (u32)c.r[3]); return true; }      // the library's function that opens a shader, r3: its head. The game's archives are packed, so this is where they can be seen before a picture needs them
        return script_error(c, m, at) || input_pause(c, m, at) || intro_video(c, at) || job_waits(c, m, at);
    };
    return true;
}();
}
