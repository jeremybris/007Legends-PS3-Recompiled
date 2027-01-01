// Where the game's functions lie that this port looks at: in the program of the disc, and in that of update 1.01. The code is the same, only moved (compared function by function). The program holds both rows and goes by the one
// of the version that was made on this PC (game.txt, game_update.txt). tests/places_test.py holds this table against the lists of both versions
#pragma once
#include "rt.h"
namespace tmx::rt {
#define LEGENDS_PLACES(X)      /* name, disc, update 1.01 */ \
    X(shader_opened, 0xA47A78, 0xA52B30)      /* the library's function that opens a shader (game.cpp) */ \
    X(input_pause, 0x645CAC, 0x64EA58)        /* the pause of the thread that reads the controllers (framerate.cpp) */ \
    X(timer, 0x6500F8, 0x658EA4)              /* the frame timer */ \
    X(physics, 0x82B51C, 0x834EE4)            /* the physics work out their steps for a picture */ \
    X(comes, 0x100254, 0x1013F8)              /* a menu page comes on (gamemenu.cpp, as those below) */ \
    X(buttons, 0x10748C, 0x108684)            /* the buttons of a menu page */ \
    X(change, 0xEF924, 0xF0938)               /* left or right on a row */ \
    X(value, 0xEF848, 0xF085C)                /* the value that a row shows */ \
    X(draw, 0x75ECB8, 0x767B24)               /* draws a text */ \
    X(text_of, 0x6EA0D8, 0x6F2F24)            /* the text of an id */ \
    X(slide, 0xEE060, 0xEF05C)                /* left or right on a slider */ \
    X(part_of, 0xED324, 0xEE1F0)              /* how far a slider is */ \
    X(sound, 0x100614, 0x1017B8)              /* plays a sound of the menu; only called */ \
    X(walk, 0x69D2E4, 0x6A5F68)               /* draws a part of a picture with all below it; only called */ \
    X(lights_end, 0x6F809C, 0x700EF4)         /* frees what a part keeps of its lights; only called */ \
    X(string_of, 0xA5EA88, 0xA69B50)          /* makes a string of the game; only called */ \
    X(logos, 0x8D5CD0, 0x8DF6A8)              /* a film is opened (intro.cpp) */ \
    X(content_any, 0x47C3C4, 0x482780)        /* whether additional content was found, for the prompt (intro.cpp) */ \
    X(thrown, 0x5768A4, 0x57F40C)             /* Lua gives an error to who called (scripts.cpp, as those below) */ \
    X(called, 0x5765B4, 0x57F11C)             /* a protected call begins */ \
    X(lua_text, 0x574020, 0x57CB88)           /* Lua's text of a value; only called */ \
    X(mission, 0x6BA47C, 0x6C32BC)            /* where the missions call a script from; only compared */ \
    X(raised, 0x8C60C8, 0x8CFAA0)             /* behind the first store of the count of jobs (waits.cpp, as those below) */ \
    X(queued, 0x8C6294, 0x8CFC6C)             /* behind the second one */ \
    X(full, 0x89C2F4, 0x8A5CCC)               /* how long to sleep for a full queue goes into r3 */
struct Places {
#define X(name, disc, update) u32 name;
    LEGENDS_PLACES(X)
#undef X
};
#define X(name, disc, update) disc,
inline constexpr Places kOfDisc{ LEGENDS_PLACES(X) };
#undef X
#define X(name, disc, update) update,
inline constexpr Places kOfUpdate{ LEGENDS_PLACES(X) };
#undef X
inline Places at_ = kOfDisc;                                           // set once in game.code_ready, before the game's first thread runs
}
