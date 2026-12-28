// What the answers of host/platform/ ask the kernel and the script of the buttons, for tests that have neither.
#pragma once

#include "pad_script.hpp"
#include "platform/console.hpp"

inline std::uint64_t noted_place = 0u;  // where the game last went in a file
inline std::uint64_t now = 0u;          // microseconds since the console's start

void gt::pad_script_note_seek(std::uint64_t offset) { noted_place = offset; }
std::uint64_t gt::pad_script_vblanks() { return 0u; }
std::uint64_t gt::host::microseconds() { return now; }
