// The films: Sony's libraries for a PSMF file (what it has inside) and for its pictures and its sound (sceMpeg).
#pragma once

#include "gt/memory.hpp"

namespace gt::host {

// Before the game starts: no film is open.
void start_films();

// Where the next packets of a film go. The game reads a film from the disc, makes it legible and leaves it, in packets of 2,048 bytes, in a ring of its
// memory; it does so in a function that the console calls (gt_kernel.cpp). `packets` is 0 when there is nothing to ask for.
struct RoomInRing {
    s32 answer{};  // of who asked for the packets, when there is nothing to call
    s32 packets{};
    u32 data{};
    u32 function{};
    u32 argument{};
};
RoomInRing room_in_ring(u32 ring, s32 packets, s32 available);

// The game's function has brought them.
void packets_brought(u32 ring, s32 packets);

}  // namespace gt::host
