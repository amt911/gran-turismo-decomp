// Structured rewrites of functions from 08B32460 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B32460 {

using namespace gt::game::structured;

} // namespace st_08B32460
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B32460;

// Resets the subsystem at self: clears self+4, ends the session at 0x08CE0C84 when it is active, queries
// 0x08C7AEF0(&flag) and ends the stream when the status and the flag are both non-zero, then tears down
// self+0x18 with 0x08B323E4 and calls 0x08C7AE40.
GT_FUNCTION(0x08B32460u, func_08B32460, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, self + 4u, 0u);
    const u32 handle = word(game, 0x08CE0C84u);
    if (static_cast<s32>(handle) >= 0) call_address(game, 0x08C7AEE8u, {handle});
    const s32 status = static_cast<s32>(call_address(game, 0x08C7AEF0u, {frame.at(0u)}).v0);
    const u32 flag = word(game, frame.at(0u));
    if (status >= 0 && flag != 0u) call_address(game, 0x08C7AED8u, {});
    func_08B323E4(game, self + 0x18u);
    call_address(game, 0x08C7AE40u, {});
}

// Constructor for the object at self: installs the vtable 0x08CDA730, clears self+4 and self+8, allocates
// 0x2C00 bytes with 0x08B318E4 into self+0x18, and clears the nine bytes at self+0xC..self+0x14.
GT_FUNCTION(0x08B328E8u, func_08B328E8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CDA730u);
    put(game, self + 4u, 0u);
    put(game, self + 8u, 0u);
    const u32 answer = func_08B318E4(game, 0x2C00u);
    put(game, self + 0x18u, answer);
    for (u32 offset = 0u; offset < 9u; ++offset) put8(game, self + 0xCu + offset, 0u);
    return answer;
}

// Constructs the object at self by calling 0x08B22C74(self, second, 0x08C93B34), then installs the vtable
// 0x08CDA820 at self+0 (v0 = that vtable).
GT_FUNCTION(0x08B32AD0u, func_08B32AD0, Word, (Game &game, u32 self, u32 second)) {
    Frame frame(game, 0x10u);
    func_08B22C74(game, self, second, 0x08C93B34u);
    put(game, self, 0x08CDA820u);
    return 0x08CDA820u;
}

// Calls 0x08B34DA8(self), then clears self+0x14, self+8, the byte at self+0xC and self+0x10.
GT_FUNCTION(0x08B331E4u, func_08B331E4, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B34DA8(game, self);
    put(game, self + 0x14u, 0u);
    put(game, self + 8u, 0u);
    put8(game, self + 0xCu, 0u);
    put(game, self + 0x10u, 0u);
}

// If the counter at 0x08D69274 is positive, writes it into a stack slot, runs 0x08C7A820(0x08CB54FC,
// 0x02415822, &slot, 4, 0, 0), releases the counter through 0x08C7A9C0 and clears it.
GT_FUNCTION(0x08B340D0u, func_08B340D0, Void, (Game &game)) {
    constexpr u32 kCounter = 0x08D69274u;
    Frame frame(game, 0x20u);
    const s32 count = static_cast<s32>(word(game, kCounter));
    if (count <= 0) return;
    put(game, frame.at(0u), static_cast<u32>(count));
    call_address(game, 0x08C7A820u, {0x08CB54FCu, 0x02415822u, frame.at(0u), 4u, 0u, 0u});
    call_address(game, 0x08C7A9C0u, {word(game, kCounter)});
    put(game, kCounter, 0u);
}

// Destructor: installs the vtable 0x08CDA928 at self+0, destroys the members at self+0x1C and self+0x14 with
// 0x08C50CCC, stores 0x08CDA8F8 at self+0xC, releases the shared object at self+0x10 (virtual slot 4 when
// its count reaches zero), then installs the base vtable 0x08CD9428 at self+0 (v0 = that vtable).
GT_FUNCTION(0x08B38D70u, func_08B38D70, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CDA928u);
    func_08C50CCC(game, self + 0x1Cu);
    func_08C50CCC(game, self + 0x14u);
    const u32 counted = word(game, self + 0x10u);
    put(game, self + 0xCu, 0x08CDA8F8u);
    if (counted != 0u) {
        const u32 references = word(game, counted + 4u) - 1u;
        put(game, counted + 4u, references);
        if (references == 0u) call_virtual(game, counted, 4u, {counted});
    }
    put(game, self, 0x08CD9428u);
    return 0x08CD9428u;
}

} // namespace gt::game

