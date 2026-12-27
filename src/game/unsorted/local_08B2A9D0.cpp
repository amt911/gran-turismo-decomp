// Functions that share the helpers of this file.
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

bool decrement_reaches_zero(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    return old == 1u;
}

// Copy-construct a vector of words (0x08B2A9D0 / 0x08B2AEC4, a0 = out, a1 = source {allocator, begin, end}):
// length check, 0x08B62344(bytes), 0x08C503D4(block, count, &0, &byte), then the words copied while dest <= end - 4.
// v0 = 1: the loop's final `sltu`, whose `beql` delay does not run once the branch is not taken.
u32 copy_vector(Game &game, u32 out, u32 source) {
    Frame frame(game, 0x30u);
    put(game, out, word(game, source));
    put(game, out + 4u, 0u);
    put(game, out + 8u, 0u);
    put(game, out + 0xCu, 0u);
    const u32 begin = word(game, source + 4u);
    const u32 end = word(game, source + 8u);
    const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    if (0x3FFFFFFFu < count) {
        func_08B5A9C8(game);
    }
    const u32 bytes = count << 2;
    const u32 block = static_cast<u32>(func_08B62344(game, bytes));
    put(game, out + 0xCu, block + bytes);
    put(game, out + 4u, block);
    put(game, out + 8u, block);
    put(game, frame.at(4u), 0u);
    func_08C503D4(game, block, count, frame.at(4u));
    put(game, out + 8u, block + bytes);
    u32 dest = word(game, out + 4u);
    u32 src = word(game, source + 4u);
    const u32 last = dest + bytes - 4u;
    for (;;) {
        if (last < dest) break;
        const u32 next = word(game, src);
        src += 4u;
        put(game, dest, next);
        dest += 4u;
    }
    return 1u;
}

} // namespace

// (the end of the copy comes from the begin that the vector holds after the fill, read before the end is stored; written without copy_vector)
GT_FUNCTION(0x08B2A9D0u, func_08B2A9D0, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x30u);
    put(game, out, word(game, source));
    const u32 begin = word(game, source + 4u);
    const u32 end = word(game, source + 8u);
    put(game, out + 4u, 0u);
    put(game, out + 8u, 0u);
    put(game, out + 0xCu, 0u);
    const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    if (0x3FFFFFFFu < count) {
        func_08B5A9C8(game);
    }
    const u32 bytes = count << 2;
    const u32 block = static_cast<u32>(func_08B62344(game, bytes));
    put(game, out + 0xCu, block + bytes);
    put(game, out + 4u, block);
    put(game, out + 8u, block);
    put(game, frame.at(4u), 0u);
    func_08C503D4(game, block, count, frame.at(4u));
    u32 dest = word(game, out + 4u);
    u32 src = word(game, source + 4u);
    put(game, out + 8u, dest + bytes);
    const u32 last = dest + bytes - 4u;
    for (;;) {
        if (last < dest) break;
        const u32 next = word(game, src);
        src += 4u;
        put(game, dest, next);
        dest += 4u;
    }
    return 1u;
}

GT_FUNCTION(0x08B2AEC4u, func_08B2AEC4, Word, (Game &game, u32 out, u32 source)) {
    return copy_vector(game, out, source);
}

// 0x08BE0DD8 (a0 = self): vtable 0x08CC6888; the holder at +0x2C released when its ll/sc counters at +4 / +8 hit 1
// (its slots 8 / 0xC), the other object at +0x24 likewise (slot 0xC); vtable 0x08CC3000 stored at +0 and returned.
GT_FUNCTION(0x08BE0DD8u, func_08BE0DD8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CC6888u);
    const u32 holder = word(game, self + 0x2Cu);
    if (holder != 0u) {
        if (decrement_reaches_zero(game, holder + 4u)) {
            call_pointer(game, word(game, word(game, holder) + 8u), {holder});
            if (decrement_reaches_zero(game, holder + 8u)) {
                call_pointer(game, word(game, word(game, holder) + 0xCu), {holder});
            }
        }
    }
    const u32 other = word(game, self + 0x24u);
    if (other != 0u && decrement_reaches_zero(game, other + 8u)) {
        call_pointer(game, word(game, word(game, other) + 0xCu), {other});
    }
    put(game, self, 0x08CC3000u);
    return 0x08CC3000u;
}

} // namespace gt::game
