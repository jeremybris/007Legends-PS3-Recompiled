// The raw SPUs (sound, and work for the picture) get their jobs from the PPU, which writes them into local store and then raises a count there. The SPU looks at that count without a pause.
// On the PC that kept four processors at full load all the time, which slowed the whole machine down. Here the SPU rests until the PPU has raised the count.
// Two stores raise it: a job handed over directly, and one put into a queue. Both have to be told. With the second one left out the SPU saw a queued job up to a millisecond late, the queue's 20 places filled up in a fight,
// and for a full queue the game sleeps 30 ms at a time (89C290): 7 pictures/s. The queue fills now and then all the same, so that sleep is short here; the game looks again after it anyway.
#include "game.h"
#include "rt.h"
#include "tmx/spu.h"
#include <cstdlib>
namespace tmx::rt {
static constexpr u32 COUNT = 0xBA8;                                   // where the count stands in the SPU's table of jobs (register 18; the PPU has the table's address in r11)
static constexpr u32 RAISED = 0x8C60C8, QUEUED = 0x8C6294;            // the instructions behind the two stores
static constexpr u32 FULL = 0x89C2F4, FULL_US = 500;                  // how long to sleep for a full queue goes into r3
static char way() { static const char w = [] { const char* e = getenv("TMX_JOB_REST"); return e ? *e : '\0'; }(); return w; }     // to compare. 0: the SPU does not rest. 1: the queue is not told, and long sleeps. 2: only long sleeps
[[maybe_unused]] static const bool on = [] {
    if (way() == '0') return false;
    spu_wait_for_jobs = [](u8*, u32, V& table) { spu_wait_word(spu::w0(table) + COUNT, 0); };
    return true;
}();
bool job_waits(Ppu& c, u8*, u32 at) {
    if (at == FULL) { c.r[3] = way() ? 30000 : FULL_US; return true; }
    if (at != RAISED && at != QUEUED) return false;
    if (at == RAISED || way() != '1') spu_word_written((u32)c.r[11] + COUNT);
    return true;
}
}
