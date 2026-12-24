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

// Registers the record block of `self` (16-byte aligned, accepted by 0x08ADB314): takes the block at 0x08D40648 when its word
// +8 is negative, fills it with the records 0x08ADB33C returns, links it at the head of 0x08D40634. v0 = block[8], or -1.
void func_08ADB508(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    constexpr u32 kFile = 0x08C90D44u;
    constexpr u32 kList = 0x08D40634u;
    // The list at kList is circular through +0 and +4; the same unlink runs before and after the fill.
    const auto unlink = [&](u32 node) {
        const u32 next = word(rt, node);
        if (next == node) return;
        put(rt, next + 4u, word(rt, node + 4u));
        const u32 previous = word(rt, node + 4u);
        put(rt, node + 4u, node);
        put(rt, previous, next);
        put(rt, node, node);
    };
    if ((self & 0xFu) != 0u) {
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u)
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), kFile, 0x12Eu, 0x08C90DB0u, self});
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    if (call(rt, ctx, 0x08ADB314u, {self}) == 0u) {
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u)
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), kFile, 0x136u, 0x08C90D94u, self});
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    call(rt, ctx, 0x08AEB808u);
    const u32 head = word(rt, 0x08D40648u);
    const u32 block = s32_at(rt, head + 8u) < 0 ? head : 0u;
    if (block != 0u) unlink(block);
    call(rt, ctx, 0x08AEB82Cu);
    if (block == 0u) {
        if ((word(rt, 0x08CDFB3Cu) & 2u) != 0u)
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB44u), kFile, 0x147u, 0x08C90D7Cu});
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    put(rt, block + 0xCu, 1u);
    put8(rt, block + 0x10u, 0u);
    put(rt, block + 0x14u, self);
    const u32 base = word(rt, self + 4u);
    put(rt, block + 0x18u, base != 0u ? self + base : 0u);
    const auto lookup = [&](u32 tag, u32 out) { return call(rt, ctx, 0x08ADB33Cu, {self, tag, out}); };
    // The record at record_offset and a copy of its word +4 at value_offset.
    const auto lookup_pair = [&](u32 record_offset, u32 value_offset, u32 tag) {
        const u32 record = lookup(tag, 0u);
        put(rt, block + record_offset, record);
        put(rt, block + value_offset, record != 0u ? word(rt, record + 4u) : 0u);
    };
    lookup_pair(0x1Cu, 0x20u, 0x444E4752u);  // "RNGD"
    put(rt, block + 0x24u, lookup(0x45564157u, 0u));  // "WAVE": its +4 copy is made after the next two lookups
    put(rt, block + 0x2Cu, lookup(0x52555357u, 0u));  // "WSUR"
    const u32 marker = lookup(0x4B524D57u, 0u);       // "WMRK"
    const u32 wave = word(rt, block + 0x24u);
    put(rt, block + 0x28u, marker);
    put(rt, block + 0x30u, wave != 0u ? word(rt, wave + 4u) : 0u);
    lookup_pair(0x34u, 0x38u, 0x44514553u);  // "SEQD"
    const u32 found_name = lookup(0x454D414Eu, frame.at(0u));  // "NAME"
    put(rt, block + 0x3Cu, found_name);
    const u32 field = found_name != 0u ? word(rt, found_name + 4u) : 0u;
    const u32 name = word(rt, block + 0x3Cu);
    put(rt, block + 0x40u, field);
    put(rt, block + 0x44u, name != 0u ? (word(rt, name) & 1u) : 0u);
    put(rt, block + 0x48u, name != 0u && (word(rt, name) & 2u) != 0u ? name + field * 8u + 8u : 0u);
    put(rt, block + 0x4Cu, name + word(rt, frame.at(0u)));
    // The "ADSR" lookup still has the name record in the fourth argument register.
    const u32 adsr = call(rt, ctx, 0x08ADB33Cu, {self, 0x52534441u, 0u, name});
    put(rt, block + 0x50u, adsr);
    put(rt, block + 0x54u, adsr != 0u ? word(rt, adsr + 4u) : 0u);
    lookup_pair(0x58u, 0x5Cu, 0x53535542u);  // "BUSS"
    lookup_pair(0x60u, 0x64u, 0x50535542u);  // "BUSP"
    lookup_pair(0x68u, 0x6Cu, 0x464E4F43u);  // "CONF"
    lookup_pair(0x70u, 0x74u, 0x454E5554u);  // "TUNE"
    for (u32 offset = 0x78u; offset <= 0x88u; offset += 4u) put(rt, block + offset, 0u);
    call(rt, ctx, 0x08B36018u, {block + 0x8Cu, 0u, 0x10Cu});
    put(rt, block + 0x198u, 0u);
    for (u32 i = 0u; i < 4u; ++i) put16(rt, block + 0x19Cu + i * 2u, u16_at(rt, block + 8u));
    put16(rt, block + 0x12u, 0xFFFFu);
    put(rt, block + 0x1A4u, 0u);
    call(rt, ctx, 0x08AEB808u);
    unlink(block);
    const u32 first = word(rt, kList);
    put(rt, block + 4u, kList);
    put(rt, first + 4u, block);
    const u32 link = word(rt, block + 4u);
    put(rt, block, first);
    put(rt, link, block);
    call(rt, ctx, 0x08ADD5E0u, {block, 0x08D40000u, kList});
    call(rt, ctx, 0x08AEB82Cu);
    const u32 found = call(rt, ctx, 0x08ADDB18u, {self});
    if (found != 0u) call(rt, ctx, 0x08ADB938u, {word(rt, block + 8u), found});
    if (word(rt, block + 0x70u) != 0u) call(rt, ctx, 0x08AE2088u, {1u});
    give(ctx, word(rt, block + 8u));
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
GT_DECOMP(0x08ADB508u, gt::game::st_08AD8754::func_08ADB508, gt::ReturnKind::Word);
GT_DECOMP(0x08ADBFE0u, gt::game::st_08AD8754::func_08ADBFE0, gt::ReturnKind::Word);
