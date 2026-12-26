// Structured rewrites of functions from 08AD8754 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Repeatedly calls 0x08AD85F0(current, needle, 0x08C9089C, 0x08C908A0) while the byte at the result is non-zero and the byte
// at `needle` is zero; answers the last result, with the last byte tested in v1.
GT_FUNCTION(0x08AD8754u, func_08AD8754, Word, (Game &game, u32 current, u32 needle)) {
    Frame frame(game, 0x10u);
    u32 byte = 0u;
    for (;;) {
        current = func_08AD85F0(game, current, needle, 0x08C9089Cu, 0x08C908A0u);
        byte = static_cast<u32>(s8_at(game, current));
        if (byte == 0u) break;
        byte = static_cast<u32>(s8_at(game, needle));
        if (byte != 0u) break;
    }
    return current;
}

// `record` is a pointer at +0 and a counter at +4: when the pointer and `out` are set, stores pointer + counter through `out`
// and clears `amount` bytes there (0x08B36018); then adds `amount` to the counter (v0 = counter).
GT_FUNCTION(0x08AD8F88u, func_08AD8F88, Word, (Game &game, u32 record, u32 out, u32 amount)) {
    Frame frame(game, 0x10u);
    const u32 base = word(game, record);
    if (base != 0u && out != 0u) {
        const u32 value = base + word(game, record + 4u);
        put(game, out, value);
        gt_libc_memset(game, value, 0u, amount);
    }
    const u32 counter = word(game, record + 4u) + amount;
    put(game, record + 4u, counter);
    return counter;
}

// Looks up the holder for 0x08C90C74 with 0x08AD9E74; clamps `amount` (argument 1) to 0..0x08ADAA90(object) and, when
// positive, advances the holder's +0x38 cursor (wrapped by +0x2C) and +0x40 total between 0x08AEB808 and 0x08AEB82C.
GT_FUNCTION(0x08ADA778u, func_08ADA778, Void, (Game &game, u32 object, s32 amount)) {
    Frame frame(game, 0x10u);
    const u32 holder = func_08AD9E74(game, object, 0x08C90C74u);
    if (holder == 0u) return;
    const s32 limit = signed_of(func_08ADAA90(game, object));
    bool not_negative;
    if (amount < limit) {
        not_negative = amount >= 0;
    } else {
        not_negative = signed_of(func_08ADAA90(game, object)) >= 0;
    }
    if (!not_negative) {
        amount = 0;
    } else if (amount >= signed_of(func_08ADAA90(game, object))) {
        amount = signed_of(func_08ADAA90(game, object));
    }
    if (amount <= 0) return;
    func_08AEB808(game);
    u32 cursor = word(game, holder + 0x38u);
    const u32 period = word(game, holder + 0x2Cu);
    cursor += static_cast<u32>(amount);
    if (signed_of(cursor) >= signed_of(period)) {
        do {
            cursor -= period;
        } while (signed_of(cursor) >= signed_of(period));
    }
    const u32 total = word(game, holder + 0x40u) + static_cast<u32>(amount);
    put(game, holder + 0x38u, cursor);
    put(game, holder + 0x40u, total);
    func_08AEB82C(game);
}

// Rebuilds the list header at 0x08D40628 for `object`: clears 0x4C bytes, runs 0x08AD8960(object, 0x08C90D6C, header + 8,
// 0x40), allocates count * 0x1A8 with 0x08AD84B4 and, when non-null, links both cells and calls 0x08AD8C18; v0 = 1 on link.
GT_FUNCTION(0x08ADB3E8u, func_08ADB3E8, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 header = 0x08D40628u;
    gt_libc_memset(game, header, 0u, 0x4Cu);
    func_08AD8960(game, object, 0x08C90D6Cu, header + 8u, 0x40u);
    const u32 block = func_08AD84B4(game, word(game, header + 8u) * 0x1A8u, 1u);
    put(game, header + 4u, block);
    u32 linked = 0u;
    if (block != 0u) {
        const u32 first = header + 0x1Cu;
        const u32 second = header + 0xCu;
        const u32 count = word(game, header + 8u);
        put(game, second + 8u, 0xFFFFFFFFu);
        put(game, second + 0xCu, 0u);
        put(game, first + 4u, first);
        put(game, first + 8u, 0xFFFFFFFFu);
        put(game, first + 0xCu, 0u);
        put(game, second + 4u, second);
        put(game, header + 0x1Cu, first);
        put(game, header + 0xCu, second);
        func_08AD8C18(game, first, block, count, 0x1A8u);
        put(game, header, 1u);
        linked = 1u;
    }
    return linked;
}

} // namespace gt::game
