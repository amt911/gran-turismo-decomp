// Functions that share the helpers of this file.
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

} // namespace

// Constructor of `self`: builds the sub-objects at +0x28, +0x74, +0x80, +0x90 and +0x1B0, sets the vtable word at +0x1A0,
// reserves 8 words in the emptied vector at +0x1A4 and sets the byte at +0x1C4. Returns 1.
GT_FUNCTION(0x08869900u, func_08869900, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    VisibleRegisters visible(game);
    visible.set(0u, self);
    func_08B28DCC(game, self);
    func_088B07B8(game, self + 0x28u);
    func_0887AF08(game, self + 0x74u);
    func_08B04D98(game, self + 0x80u, 0u, 0u, 0u);
    func_0890BD30(game, self + 0x90u);
    put(game, self + 0x1A0u, 0x08CD70F8u);
    const u32 words = self + 0x1A4u;
    put(game, words, 0u);
    put(game, words + 4u, 0u);
    put(game, words + 8u, 0u);
    func_08B8EA8C(game, words, 8u);
    func_0886A658(game, self + 0x1B0u);
    put8(game, self + 0x1C4u, 1u);
    return 1u;
}

// Translates the open `flags` into the system's ones and opens `path` with permissions 0644.
GT_FUNCTION(0x08B7748Cu, func_08B7748C, Word, (Game &game, u32 path, u32 flags)) {
    Frame frame(game, 0x30u);
    // The variadic tail is spilled into the frame.
    for (u32 n = 2u; n < 8u; ++n) put(game, frame.at(0x10u + 4u * n), later_argument(game, n));
    u32 mode = 0u;
    switch (flags & 3u) {
    case 0u: mode = 1u; break;
    case 1u: mode = 2u; break;
    case 2u: mode = 3u; break;
    default: break;
    }
    if ((flags & 8u) != 0u) mode |= 0x100u;
    const u32 with_bit_9 = mode | (flags & 0x200u);
    mode |= flags & 0xE00u;
    const u32 with_bit_2 = mode | 4u;
    if ((flags & 0x4000u) != 0u) mode = with_bit_2;
    return call_address(game, 0x08C7A870u,
                        {path, mode, 0x1A4u, with_bit_2, with_bit_9, flags & 0x800u, flags & 0x4000u, flags & 0x400u}).v0;
}

// Heap build over the 8-byte records [start, end): sifts each record from index (count - 2) / 2 down to 0. Under 16 bytes does nothing.
GT_FUNCTION(0x08BDB740u, func_08BDB740, Void, (Game &game, u32 start, u32 end)) {
    u32 spare = later_argument(game, 3u);
    const s32 length = signed_of(end - start);
    Frame frame(game, 0x20u);
    if (length < 0x10) return;
    const s32 count = length >> 3;
    const s32 top = (count - 2) / 2;
    u32 record = start + static_cast<u32>(top) * 8u;
    for (s32 index = top; index >= 0; --index) {
        const u32 low = word(game, record), high = word(game, record + 4u);
        func_08BDB668(game, start, static_cast<u32>(index), count, spare, low, high);
        spare = 0u;
        record -= 8u;
    }
}

// Heap sort of the 8-byte records [start, end): the top goes to the end and func_08BDB668 sifts the displaced record into the smaller heap.
GT_FUNCTION(0x08BDB9ECu, func_08BDB9EC, Void, (Game &game, u32 start, u32 end)) {
    u32 spare = later_argument(game, 3u);
    const u32 length = end - start;
    Frame frame(game, 0x20u);
    if (signed_of(length) < 0x10) return;
    u32 record = end;
    s32 left = signed_of(length);
    do {
        record -= 8u;
        left -= 8;
        const u32 first = word(game, start), second = word(game, start + 4u);
        const u32 low = word(game, record), high = word(game, record + 4u);
        put(game, record, first);
        put(game, record + 4u, second);
        func_08BDB668(game, start, 0u, left >> 3, spare, low, high);
        spare = 0u;
    } while (left >= 0x10);
}

// Heap sort of the 8-byte pairs in [first, last): the top goes to the end and func_08C3E380 sifts the displaced pair into the smaller heap.
GT_FUNCTION(0x08C3E450u, func_08C3E450, Void, (Game &game, u32 first, u32 last)) {
    Frame frame(game, 0x20u);
    s32 bytes = signed_of(last - first);
    while (bytes >= 16) {
        last -= 8u;
        const u32 top_low = word(game, first), top_high = word(game, first + 4u);
        const u32 low = word(game, last), high = word(game, last + 4u);
        put(game, last, top_low);
        bytes -= 8;
        put(game, last + 4u, top_high);
        // The fourth argument is never set here: it goes on as the previous call left it.
        func_08C3E380(game, first, 0u, static_cast<u32>(bytes >> 3), later_argument(game, 3u), low, high);
    }
}

} // namespace gt::game
