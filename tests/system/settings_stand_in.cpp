// The kit's system tests link the game's sources but not the launcher's settings, which src/gamemenu.cpp asks (pc_settings.h). No test opens that menu: these only fill the gap and change nothing.
#include "../../launcher/src/pc_settings.h"
namespace tmx::pc {
std::string value(std::string_view) { return {}; }
bool row(std::string_view, Row&) { return false; }
bool keep(std::string_view, const std::string&) { return false; }
void set_choices(std::string_view, size_t, std::vector<Choice>, const Choice&) {}
void quit() {}
}
