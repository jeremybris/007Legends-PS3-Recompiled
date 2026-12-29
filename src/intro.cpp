// Leaves out the logos at the start. The first three videos that the game opens are always those of Activision, Eurocom and MGM, 27 s together. 8D5C24 opens a video; told that the file cannot be
// opened, it cleans up and says so, and the game goes on to its next step. Every later video is a scene of the story and stays. The setting is skip_intro (settings.ini; TMX_SKIP_INTRO=0 or 1).
#include "game.h"
#include "rt.h"
#include <atomic>
#include <cstdlib>
namespace tmx::rt {
static constexpr u32 OPENED = 0x8D5CD0; static constexpr int LOGOS = 3;
bool intro_video(Ppu& c, u32 at) {
    if (at != OPENED) return false;
    static std::atomic<int> opened; static const bool skip = [] { const char* e = getenv("TMX_SKIP_INTRO"); return e && *e == '1'; }();
    if (const int n = ++opened; n <= LOGOS && skip) { c.r[3] = 0; log("skip: logo %d of %d", n, LOGOS); } else log("video %d is opened", n);
    return true;
}
}
