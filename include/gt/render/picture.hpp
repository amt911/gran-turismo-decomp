// Drawing without lists: the commands of a picture are kept in an object of the host instead of in the PSP's memory. `write` (output.hpp) adds to the picture
// that is open; with lists there is none, and it writes in the list as the game did.
#pragma once

#include "gt/memory.hpp"

#include <vector>

namespace gt::render {

// What the library wrote between `begin_list` and `end_list`, in order. A call goes to commands that somebody keeps in memory (a model, a material, a copy of
// palettes); the vertices are in memory too.
struct Picture {
    std::vector<u32> words;
};

// The host's (host/draw/direct.cpp). They are here so that a function of the library needs nothing else to be built and compared alone.
inline Picture *open_picture = nullptr;
inline void (*on_begin)(u32 start) = nullptr, (*on_end)() = nullptr;

inline Picture *picture() { return open_picture; }  // the one that is open; null with lists
inline void begin_picture(u32 start) {              // `start`: where its list would begin, which is how the game names it when it sends it
    if (on_begin != nullptr) on_begin(start);
}
inline void end_picture() {  // the one that was open before, if any, goes on
    if (on_end != nullptr) on_end();
}

}  // namespace gt::render
