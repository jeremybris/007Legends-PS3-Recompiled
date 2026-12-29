// The keys and the mouse of this game. launcher/src/options.cpp has the same names and keys for the menus: change both together (python tools/same_keys.py compares them)
// The program reads only a controller, so every key stands for one of its buttons, by what that does in the game's own standard layout (Options, Controls, Control Layouts: Defaults gives Havelock, where R1 fires and L1 aims; in Vesper, Aki and Elektra R2 fires). In a car the standard is Mr. Bullion: R2 accelerates, L2 brakes
#include "controls.h"
#include "game.h"
#include "input.h"
#include "rt.h"
#include <atomic>
namespace tmx::rt {
using namespace input;
static const OwnKey kKeys[INPUTS] = {
    { "Smartwall, scores", { 'T' } }, { "Sprint, steady aim", { VK_LSHIFT } }, { "Melee, scope zoom", { 'V' } }, { "Objectives, pause", { VK_ESCAPE } },
    { "Wristwatch", { VK_UP, '1' } }, { "Smartphone", { VK_RIGHT, '2' } }, { "Dart gun", { VK_DOWN, '3' } }, { "Weapon attachment", { VK_LEFT, '4' } },
    { "Throw second item", { 'F' } }, { "Throw grenade", { 'G' } }, { "Aim, peek", { VK_RBUTTON } }, { "Fire", { VK_LBUTTON } },
    { "Weapon, gadget mode", { 'Q', WHEEL_DOWN, WHEEL_UP } }, { "Crouch", { 'C' } }, { "Jump, climb", { VK_SPACE } }, { "Use, reload", { 'E', 'R' } },
    { "Left", { 'A' } }, { "Right", { 'D' } }, { "Forward", { 'W' } }, { "Back", { 'S' } },
    { "Look left", { VK_NUMPAD4 } }, { "Look right", { VK_NUMPAD6 } }, { "Look up", { VK_NUMPAD8 } }, { "Look down", { VK_NUMPAD2 } } };
static std::atomic<u64> heard;
void menu_hears() { heard = micros(); }
// A page of the game's menu reads its buttons in every picture. A fifth of a second without that: somebody plays, or a film runs
static bool in_menu() { return micros() - heard < 200000; }
void controls_start() {
    own_keys(kKeys); game.where = [](u32) { return (u32)(in_menu() ? IN_MENU : AT_GUN); };      // AT_GUN: the mouse is the right stick, both ways
}
}
