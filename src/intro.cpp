// Leaves out the logos at the start. The first three videos that the game opens are always those of Activision, Eurocom and MGM, 27 s together. 8D5C24 opens a video; told that the file cannot be
// opened, it cleans up and says so, and the game goes on to its next step. Every later video is a scene of the story and stays. The setting is skip_intro (settings.ini; TMX_SKIP_INTRO=0 or 1).
#include "game.h"
#include "rt.h"
#include "own.h"
#include "places.h"
#include <atomic>
#include <cstdlib>
namespace tmx::rt {
static constexpr int LOGOS = 3;
bool intro_video(Ppu& c, u32 at) {
    if (at != at_.logos) return false;
    static std::atomic<int> opened; static const bool skip = [] { const char* e = getenv("TMX_SKIP_INTRO"); return e && *e == '1'; }();
    if (const int n = ++opened; n <= LOGOS && skip) { c.r[3] = 0; log("skip: logo %d of %d", n, LOGOS); } else log("video %d is opened", n);
    return true;
}
// The prompt "Additional content found.", which waits for Continue at every start with DLC, stays away. 47C3C4 says whether any was found, and is asked for this prompt only: told no, the game goes on as after a check
// that found nothing. The DLC is there all the same. What the game says about missing or damaged content does not ask it and stays. TMX_CONTENT_PROMPT=1: as on the console.
static Own content_any;
static TM_FUNC(own_content_any) {
    content_any(c, m); if (!(u32)c.r[3]) return; if (const char* e = getenv("TMX_CONTENT_PROMPT"); e && *e == '1') { log("additional content: the prompt is shown"); return; } c.r[3] = 0; log("additional content: found, without the prompt");
}
void notices_ready() { content_any.take(at_.content_any, own_content_any); }
}
