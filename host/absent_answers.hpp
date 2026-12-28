// What this host does not have: a network, a USB cable, an MP3 player, Sony's module for installing the game. A program that
// calls a system function without an answer stops ("Missing HLE import"), so each of those functions gives here the error, or
// the "nothing to do", that Sony's library gives when the thing is not there. The game then shows its own notice.
#pragma once

#include "psprecomp/runtime.hpp"

#include <cstdint>
#include <span>

namespace gt::absent {

struct Answer {
    const char *library;
    std::uint32_t number;
    const char *name;
    std::uint32_t value;
    const char *evidence;  // a file of PPSSPP v1.20.4's Core/HLE and its line, or what we decided and why
};

std::span<const Answer> answers();

// Each function of the list says its name once when the game calls it.
void install(psprecomp::Runtime &runtime);

} // namespace gt::absent
