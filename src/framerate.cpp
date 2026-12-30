// Other frame rates than the console's 60. The game moves on by the time that has passed, in whole steps of 1/60 s, and asks for its next picture when the display's signal comes. So a higher rate takes a
// faster signal (rate_by_signal, kit), a smaller step in the frame timer, and physics that split a picture's time. A lower one takes a longer step only. The same as in the Xbox 360 version's port.
#include "game.h"
#include "own.h"
#include "places.h"
#include "rate.h"
#include <algorithm>
#include <atomic>
#include <bit>
#include <cmath>
#include <cstring>
namespace tmx::rt {
static Own timer, physics;
static double number(const u8* p) { return std::bit_cast<double>(ld64(p)); } static float single_at(const u8* p) { return std::bit_cast<float>(ld32(p)); }
static void put(u8* p, double x) { st64(p, std::bit_cast<u64>(x)); } static void put_single(u8* p, float x) { st32(p, std::bit_cast<u32>(x)); }
// The frame timer r3: its rate at +136, the step at +144, the most steps in one picture at +192, which is 1/15 s
static TM_FUNC(own_timer) {
    static std::atomic<bool> ours[RATE_MOST + 1]; static std::atomic<u32> shown;      // the game has several timers, on two threads: each may still stand at any rate that was set before
    u8* t = m + (u32)c.r[3]; const u32 rate = rate_now(); const double step = number(t + 144), want = 1. / rate;
    if (rate && rate <= RATE_MOST && step > 0 && std::abs(step - want) > 1e-7) {
        const u32 now = (u32)std::lround(std::min(1 / step, 1e6)); if (std::abs(step - 1 / 60.) < 1e-4 || (now <= RATE_MOST && ours[now] && std::abs(step - 1. / now) < 1e-7)) {
            ours[rate] = true; if (shown.exchange(rate) != rate) log("frame rate: the game's timers go from steps of %.3f ms to %.3f ms (at most %g steps)", step * 1000, want * 1000, number(t + 192));
            put(t + 136, rate); put(t + 144, want); put(t + 192, std::max(1., rate / 15.));
        }
    }
    if (static const bool told = getenv("TMX_STATS") != nullptr; told) {      // for the test: where each timer stands
        thread_local u64 since = micros(); thread_local u32 seen[4]; const u32 at = (u32)(t - m); for (u32& x : seen) if (!x || x == at) { x = at; break; }
        if (u64 n = micros(); n - since > 5000000) { since = n; for (u32 x : seen) if (x) log("timer %X: steps of %.4f ms", x, number(m + x + 144) * 1000); }
    }
    timer(c, m);
}
// The physics world r3 works out how many steps the time f1 takes: half a step at +744, the step at +748, which is 1/60 s. At least one is made, so above 60 pictures a second everything would move too fast.
// There the time is split into equal steps no longer than the game's. While the world saves up time (+764) the game's own way is right at any rate
static TM_FUNC(own_physics) {
    static const bool plain = [] { const char* e = getenv("TMX_PLAIN_PHYSICS"); return e && *e == '1'; }();      // for the test: as the game has it
    u8* w = m + (u32)c.r[3]; const float own = 2 * single_at(w + 744); const double time = c.f[1]; float step = own;
    if (!plain && rate_now() > 60 && !ld8(w + 764) && own > 0 && time > 0) step = std::min(own, (float)(time / std::max(1., std::ceil(time / own - .01))));
    put_single(w + 748, step); put_single(w + 744, .5f * step);
    physics(c, m);
    static const bool told = getenv("TMX_STATS") != nullptr; if (told) {      // there are several worlds: each by itself
        struct Seen { u32 world; double passed, moved; }; static Seen seen[4]; static u64 since = micros(); for (auto& x : seen) if (!x.world || x.world == (u32)(w - m)) { x.world = (u32)(w - m); x.passed += time; x.moved += step * ld32(w + 760); break; }
        if (u64 now = micros(); now - since > 5000000) { for (auto& x : seen) if (x.world) log("physics: in %.3f s of the clock %.3f s passed, %.3f s moved, world %X", (double)(now - since) / 1e6, x.passed, x.moved, x.world); memset(seen, 0, sizeof seen); since = now; }
    }
    put_single(w + 744, .5f * own);
}
// The thread that reads the controller (r30: +324 its pause in ms) looks about once a picture on the console. With fewer looks than pictures a new press gets lost: at 120 most shots did not come, and at 60, where its pause of 16 ms and a picture are nearly as long, now and then one. More looks do no harm, so above 30 there are two a picture
bool input_pause(Ppu& c, u8* m, u32 at) {
    static const bool plain = [] { const char* e = getenv("TMX_PLAIN_INPUT"); return e && *e == '1'; }();      // for the test: as the game has it
    if (at != at_.input_pause) return false;
    if (static const bool told = getenv("TMX_STATS") != nullptr; told) { static u32 looks; static u64 since = micros(); looks++; if (const u64 now = micros(); now - since > 5000000) { log("controller: %.1f looks a second", looks / ((double)(now - since) / 1e6)); looks = 0; since = now; } }      // for the test
    const u32 rate = rate_now(); if (!plain) st32(m + (u32)c.r[30] + 324, rate > 30 ? std::clamp(500 / rate, 2u, 16u) : 16); return true;
}
void rate_ready() { timer.take(at_.timer, own_timer); physics.take(at_.physics, own_physics); }
}
