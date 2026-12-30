// Errors of the game's scripts (Lua 5.1). The game calls a script so that an error in it comes back to the caller, who drops the message and plays on. Here the message is written into the log, because it says what
// went wrong in a mission. TMX_SCRIPT_ERROR=SECONDS is for tests/script_error_test.py: from then on three calls out of the missions find no function, which is a true error of a script ("attempt to call a nil value").
#include "game.h"
#include "rt.h"
#include <atomic>
#include <chrono>
#include <cstdlib>
namespace tmx::rt {
static constexpr u32 THROWN = 0x5768A4, CALLED = 0x5765B4, TEXT_OF = 0x574020, MISSION = 0x6BA47C;      // Lua gives an error to who called; a protected call begins; Lua's text of a value; where the missions call from
static constexpr u32 TOP = 8, STRING = 4;                              // of a Lua state: the end of its stack, 16 bytes a value with the kind at +8; the kind of a text
static void thrown(Ppu& c, u8* m) {
    static std::atomic<u32> count; const u32 n = ++count; if (n > 40) return; const u32 state = (u32)c.r[3], top = ld32(m + state + TOP); if (ld32(m + top - 8) != STRING) { log("script error %u: kind %u, no text", n, (u32)c.r[4]); return; }
    u64 r[14], lr = c.lr; memcpy(r, c.r, sizeof r); const u64 count_register = c.ctr; c.r[4] = (u64)-1; c.r[5] = 0; g_code[(TEXT_OF - g_code_begin) / 4](c, m); const u32 text = (u32)c.r[3]; memcpy(c.r, r, sizeof r); c.lr = lr; c.ctr = count_register;
    if (text) log("script error %u: %.300s%s", n, (const char*)m + text, n == 40 ? " (the last one that is written)" : "");
}
static void called(Ppu& c, u8* m) {
    static const double when = [] { const char* e = getenv("TMX_SCRIPT_ERROR"); return e ? atof(e) : 0; }(); if (when <= 0) return;
    static const auto start = std::chrono::steady_clock::now(); static std::atomic<int> left = 3; if (std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count() < when) return;
    u32 at = (u32)c.r[1]; for (int i = 0; i < 3; i++) at = (u32)ld64(m + at); if ((u32)ld64(m + at + 16) != MISSION || left-- <= 0) return;
    const u32 function = ld32(m + (u32)c.r[4]); st32(m + function + 8, 0); log("test: a mission's script call finds no function");
}
bool script_error(Ppu& c, u8* m, u32 at) { if (at == CALLED) called(c, m); else if (at == THROWN) thrown(c, m); else return false; return true; }
}
