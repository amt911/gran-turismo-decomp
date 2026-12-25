// Structured rewrites of functions from 08AD8334 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD8334_r495 {

using namespace gt::game::structured;

// self = a0, table = a1, index = a2 (8-byte entries), argument_value = a3: copies entry words +0xC and +0x10 to self+0x28
// and self+0x24, runs 0x08AD7CA0(self + 4, entry) and 0x08AD7CA0(self + 0x14, entry), then tail-calls 0x08AD8308(self, a3).
void func_08AD8334(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 table = argument(ctx, 1);
    const u32 entry = table + argument(ctx, 2) * 8u;
    const u32 argument_value = argument(ctx, 3);
    {
        GuestFrame frame(ctx, 0x20u);
        put(rt, self + 0x28u, word(rt, entry + 0xCu));
        put(rt, self + 0x24u, word(rt, entry + 0x10u));
        // Only the first call has the table, the entry and a3 set; the second takes what the first one left.
        call(rt, ctx, 0x08AD7CA0u, {self + 4u, table, entry, argument_value});
        call(rt, ctx, 0x08AD7CA0u, {self + 0x14u});
    }
    tail_call(ctx, 0x08AD8308u, {self, argument_value});
}

// Looks up the entry 0x08AD9E74 gives for (a0, 0x08C90D1C, a2, a3, t0). With one, under the lock (0x08AEB808 / 0x08AEB82C),
// stores a1, a2, t0 and a3 clamped to [0, the entry's word +0x2C] at +0x48, +0x50, +0x4C, +0x54, then runs 0x08ADB03C on it.
void func_08ADAFAC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 key = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 fourth = argument(ctx, 4);
    const u32 entry = call(rt, ctx, 0x08AD9E74u, {argument(ctx, 0), 0x08C90D1Cu, second, third, fourth});
    if (entry == 0u) return;
    const s32 limit = s32_at(rt, entry + 0x2Cu);
    const s32 clamped = limit < static_cast<s32>(third) ? limit : static_cast<s32>(third);
    const u32 count = clamped > 0 ? static_cast<u32>(clamped) : 0u;
    call(rt, ctx, 0x08AEB808u);
    put(rt, entry + 0x48u, key);
    put(rt, entry + 0x50u, second);
    put(rt, entry + 0x4Cu, fourth);
    put(rt, entry + 0x54u, count);
    call(rt, ctx, 0x08AEB82Cu);
    call(rt, ctx, 0x08ADB03Cu, {entry});
}

// Registers the record block of `self` (16-byte aligned, accepted by 0x08ADB314): takes the block at 0x08D40648 when its word
// +8 is not negative, fills it with the records 0x08ADB33C returns, links it at the head of 0x08D40634. v0 = block[8], or -1.
void func_08ADB508(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    constexpr u32 kFile = 0x08C90D44u;
    constexpr u32 kList = 0x08D40634u;
    constexpr u32 kLogFile = 0x08C90DB0u;
    constexpr u32 kLogAccept = 0x08C90D94u;
    constexpr u32 kLogBlock = 0x08C90D7Cu;
    // The list at kList is circular through +0 and +4.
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
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), kFile, 0x12Eu, kLogFile, self});
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    if (call(rt, ctx, 0x08ADB314u, {self}) == 0u) {
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u)
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), kFile, 0x136u, kLogAccept, self});
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    call(rt, ctx, 0x08AEB808u);
    const u32 head = word(rt, 0x08D40648u);
    const u32 block = s32_at(rt, head + 8u) >= 0 ? head : 0u;
    if (block != 0u) unlink(block);
    call(rt, ctx, 0x08AEB82Cu);
    if (block == 0u) {
        if ((word(rt, 0x08CDFB3Cu) & 2u) != 0u)
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB44u), kFile, 0x147u, kLogBlock});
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
    const u32 found_name = lookup(0x454D414Eu, frame.at(0u));  // "NAME", size written to the stack
    put(rt, block + 0x3Cu, found_name);
    const u32 field = found_name != 0u ? word(rt, found_name + 4u) : 0u;
    const u32 name = word(rt, block + 0x3Cu);
    put(rt, block + 0x40u, field);
    put(rt, block + 0x44u, name != 0u ? (word(rt, name) & 1u) : 0u);
    put(rt, block + 0x48u, name != 0u && (word(rt, name) & 2u) != 0u ? name + field * 8u + 8u : 0u);
    put(rt, block + 0x4Cu, name + word(rt, frame.at(0u)));
    // The "ADSR" lookup still has the name record in a3.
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

} // namespace st_08AD8334_r495
} // namespace gt::game

GT_DECOMP(0x08AD8334u, gt::game::st_08AD8334_r495::func_08AD8334, gt::ReturnKind::Word);
GT_DECOMP(0x08ADAFACu, gt::game::st_08AD8334_r495::func_08ADAFAC, gt::ReturnKind::Word);
GT_DECOMP(0x08ADB508u, gt::game::st_08AD8334_r495::func_08ADB508, gt::ReturnKind::Word);
