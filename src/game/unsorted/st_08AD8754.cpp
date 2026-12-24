// Structured rewrites of functions from 08AD8754 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD8754 {

using namespace gt::game::structured;

// Repeatedly calls 0x08AD85F0(current, needle, 0x08C9089C, 0x08C908A0) while the byte at the result is non-zero and the byte
// at `needle` is zero; answers the last result, with the last byte tested in v1.
void func_08AD8754(Runtime &rt, AllegrexContext &ctx) {
    u32 current = argument(ctx, 0);
    const u32 needle = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    u32 byte = 0u;
    for (;;) {
        current = call(rt, ctx, 0x08AD85F0u, {current, needle, 0x08C9089Cu, 0x08C908A0u});
        byte = static_cast<u32>(s8_at(rt, current));
        if (byte == 0u) break;
        byte = static_cast<u32>(s8_at(rt, needle));
        if (byte != 0u) break;
    }
    give_pair(ctx, current, byte);
}

// `record` is a pointer at +0 and a counter at +4: when the pointer and `out` are set, stores pointer + counter through `out`
// and clears `amount` bytes there (0x08B36018); then adds `amount` to the counter (v0 = counter).
void func_08AD8F88(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 amount = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 base = word(rt, record);
    if (base != 0u && out != 0u) {
        const u32 value = base + word(rt, record + 4u);
        put(rt, out, value);
        call(rt, ctx, 0x08B36018u, {value, 0u, amount, out});
    }
    const u32 counter = word(rt, record + 4u) + amount;
    put(rt, record + 4u, counter);
    give(ctx, counter);
}

// Looks up the holder for 0x08C90C74 with 0x08AD9E74; clamps `amount` (argument 1) to 0..0x08ADAA90(object) and, when
// positive, advances the holder's +0x38 cursor (wrapped by +0x2C) and +0x40 total between 0x08AEB808 and 0x08AEB82C.
void func_08ADA778(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    s32 amount = signed_of(argument(ctx, 1));
    GuestFrame frame(ctx, 0x10u);
    const u32 holder = call(rt, ctx, 0x08AD9E74u, {object, 0x08C90C74u});
    give(ctx, 0u);
    if (holder == 0u) return;
    const s32 limit = signed_of(call(rt, ctx, 0x08ADAA90u, {object}));
    bool not_negative;
    if (amount < limit) {
        not_negative = amount >= 0;
    } else {
        not_negative = signed_of(call(rt, ctx, 0x08ADAA90u, {object})) >= 0;
    }
    if (!not_negative) {
        amount = 0;
    } else if (amount >= signed_of(call(rt, ctx, 0x08ADAA90u, {object}))) {
        amount = signed_of(call(rt, ctx, 0x08ADAA90u, {object}));
    }
    give(ctx, static_cast<u32>(amount));
    if (amount <= 0) return;
    call(rt, ctx, 0x08AEB808u);
    u32 cursor = word(rt, holder + 0x38u);
    const u32 period = word(rt, holder + 0x2Cu);
    cursor += static_cast<u32>(amount);
    if (signed_of(cursor) >= signed_of(period)) {
        do {
            cursor -= period;
        } while (signed_of(cursor) >= signed_of(period));
    }
    const u32 total = word(rt, holder + 0x40u) + static_cast<u32>(amount);
    put(rt, holder + 0x38u, cursor);
    put(rt, holder + 0x40u, total);
    call(rt, ctx, 0x08AEB82Cu);
    give(ctx, static_cast<u32>(amount));
}

// Rebuilds the list header at 0x08D40628 for `object`: clears 0x4C bytes, runs 0x08AD8960(object, 0x08C90D6C, header + 8,
// 0x40), allocates count * 0x1A8 with 0x08AD84B4 and, when non-null, links both cells and calls 0x08AD8C18; v0 = 1 on link.
void func_08ADB3E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 header = 0x08D40628u;
    call(rt, ctx, guest::memset, {header, 0u, 0x4Cu});
    call(rt, ctx, 0x08AD8960u, {object, 0x08C90D6Cu, header + 8u, 0x40u});
    const u32 block = call(rt, ctx, 0x08AD84B4u, {word(rt, header + 8u) * 0x1A8u, 1u});
    put(rt, header + 4u, block);
    u32 linked = 0u;
    if (block != 0u) {
        const u32 first = header + 0x1Cu;
        const u32 second = header + 0xCu;
        const u32 count = word(rt, header + 8u);
        put(rt, second + 8u, 0xFFFFFFFFu);
        put(rt, second + 0xCu, 0u);
        put(rt, first + 4u, first);
        put(rt, first + 8u, 0xFFFFFFFFu);
        put(rt, first + 0xCu, 0u);
        put(rt, second + 4u, second);
        put(rt, header + 0x1Cu, first);
        put(rt, header + 0xCu, second);
        call(rt, ctx, 0x08AD8C18u, {first, block, count, 0x1A8u, first, second, 0xFFFFFFFFu});
        put(rt, header, 1u);
        linked = 1u;
    }
    give(ctx, linked);
}

// Two-level table lookup in the object 0x08ADB278(a0, 0x08C90E78) gives back: `row` indexes the table at object+0x34 (count
// at +0x38), whose offset leads into the data at object[0x14]; `column` indexes that one (count at +4). v0 = the entry or 0.
void func_08ADBFE0(Runtime &rt, AllegrexContext &ctx) {
    const s32 row = signed_of(argument(ctx, 1));
    const s32 column = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08ADB278u, {argument(ctx, 0), 0x08C90E78u});
    if (object == 0u) return;
    give(ctx, 0u);
    const u32 table = word(rt, object + 0x34u);
    if (table == 0u || row < 0) return;
    if (signed_of(word(rt, object + 0x38u) - 1u) < row) return;
    const u32 slot = table + static_cast<u32>(row) * 4u;
    const u32 offset = word(rt, slot + 8u);
    if (offset == 0u) return;
    const u32 base = word(rt, object + 0x14u);
    const u32 second = base + offset;
    if (column < 0) {
        give(ctx, slot);  // the asm leaves the row slot's address in v0 here
        return;
    }
    if (signed_of(word(rt, second + 4u) - 1u) < column) return;
    const u32 inner = word(rt, second + 8u + static_cast<u32>(column) * 4u);
    if (inner != 0u) give(ctx, base + inner);
}

} // namespace st_08AD8754
} // namespace gt::game

GT_DECOMP(0x08AD8754u, gt::game::st_08AD8754::func_08AD8754, gt::ReturnKind::Word);
GT_DECOMP(0x08AD8F88u, gt::game::st_08AD8754::func_08AD8F88, gt::ReturnKind::Word);
GT_DECOMP(0x08ADA778u, gt::game::st_08AD8754::func_08ADA778, gt::ReturnKind::Word);
GT_DECOMP(0x08ADB3E8u, gt::game::st_08AD8754::func_08ADB3E8, gt::ReturnKind::Word);
GT_DECOMP(0x08ADBFE0u, gt::game::st_08AD8754::func_08ADBFE0, gt::ReturnKind::Word);
