// Structured rewrites of functions from 08AD8334 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// self = a0, table = a1, index = a2 (8-byte entries), argument_value = a3: copies entry words +0xC and +0x10 to self+0x28
// and self+0x24, runs 0x08AD7CA0(self + 4, entry) and 0x08AD7CA0(self + 0x14, entry), then tail-calls 0x08AD8308(self, a3).
GT_FUNCTION(0x08AD8334u, func_08AD8334, Word, (Game &game, u32 self, u32 table, u32 a2, u32 argument_value)) {
    const u32 entry = table + a2 * 8u;
    {
        Frame frame(game, 0x20u);
        put(game, self + 0x28u, word(game, entry + 0xCu));
        put(game, self + 0x24u, word(game, entry + 0x10u));
        // Only the first call has the table, the entry and a3 set; the second takes what the first one left.
        func_08AD7CA0(game, self + 4u);
        func_08AD7CA0(game, self + 0x14u);
    }
    return func_08AD8308(game, self, argument_value);
}

// Looks up the entry 0x08AD9E74 gives for (a0, 0x08C90D1C, a2, a3, t0). With one, under the lock (0x08AEB808 / 0x08AEB82C),
// stores a1, a2, t0 and a3 clamped to [0, the entry's word +0x2C] at +0x48, +0x50, +0x4C, +0x54, then runs 0x08ADB03C on it.
GT_FUNCTION(0x08ADAFACu, func_08ADAFAC, Word, (Game &game, u32 a0, u32 key, u32 second, u32 third, u32 fourth)) {
    Frame frame(game, 0x20u);
    const u32 entry = func_08AD9E74(game, a0, 0x08C90D1Cu);
    if (entry == 0u) return entry;
    const s32 limit = s32_at(game, entry + 0x2Cu);
    const s32 clamped = limit < static_cast<s32>(third) ? limit : static_cast<s32>(third);
    const u32 count = clamped > 0 ? static_cast<u32>(clamped) : 0u;
    func_08AEB808(game);
    put(game, entry + 0x48u, key);
    put(game, entry + 0x50u, second);
    put(game, entry + 0x4Cu, fourth);
    put(game, entry + 0x54u, count);
    func_08AEB82C(game);
    return func_08ADB03C(game, entry);
}

// Registers the record block of `self` (16-byte aligned, accepted by 0x08ADB314): takes the block at 0x08D40648 when its word
// +8 is not negative, fills it with the records 0x08ADB33C returns, links it at the head of 0x08D40634. v0 = block[8], or -1.
GT_FUNCTION(0x08ADB508u, func_08ADB508, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    constexpr u32 kFile = 0x08C90D44u;
    constexpr u32 kList = 0x08D40634u;
    constexpr u32 kLogFile = 0x08C90DB0u;
    constexpr u32 kLogAccept = 0x08C90D94u;
    constexpr u32 kLogBlock = 0x08C90D7Cu;
    // The list at kList is circular through +0 and +4.
    const auto unlink = [&](u32 node) {
        const u32 next = word(game, node);
        if (next == node) return;
        put(game, next + 4u, word(game, node + 4u));
        const u32 previous = word(game, node + 4u);
        put(game, node + 4u, node);
        put(game, previous, next);
        put(game, node, node);
    };
    if ((self & 0xFu) != 0u) {
        if ((word(game, 0x08CDFB3Cu) & 1u) != 0u)
            func_08AD83B8(game, word(game, 0x08CDFB40u), kFile, 0x12Eu, kLogFile, self);
        return 0xFFFFFFFFu;
    }
    if (func_08ADB314(game, self) == 0u) {
        if ((word(game, 0x08CDFB3Cu) & 1u) != 0u)
            func_08AD83B8(game, word(game, 0x08CDFB40u), kFile, 0x136u, kLogAccept, self);
        return 0xFFFFFFFFu;
    }
    func_08AEB808(game);
    const u32 head = word(game, 0x08D40648u);
    const u32 block = s32_at(game, head + 8u) >= 0 ? head : 0u;
    if (block != 0u) unlink(block);
    func_08AEB82C(game);
    if (block == 0u) {
        if ((word(game, 0x08CDFB3Cu) & 2u) != 0u)
            func_08AD83B8(game, word(game, 0x08CDFB44u), kFile, 0x147u, kLogBlock);
        return 0xFFFFFFFFu;
    }
    put(game, block + 0xCu, 1u);
    put8(game, block + 0x10u, 0u);
    put(game, block + 0x14u, self);
    const u32 base = word(game, self + 4u);
    put(game, block + 0x18u, base != 0u ? self + base : 0u);
    const auto lookup = [&](u32 tag, u32 out) { return func_08ADB33C(game, self, tag, out); };
    // The record at record_offset and a copy of its word +4 at value_offset.
    const auto lookup_pair = [&](u32 record_offset, u32 value_offset, u32 tag) {
        const u32 record = lookup(tag, 0u);
        put(game, block + record_offset, record);
        put(game, block + value_offset, record != 0u ? word(game, record + 4u) : 0u);
    };
    lookup_pair(0x1Cu, 0x20u, 0x444E4752u);  // "RNGD"
    put(game, block + 0x24u, lookup(0x45564157u, 0u));  // "WAVE": its +4 copy is made after the next two lookups
    put(game, block + 0x2Cu, lookup(0x52555357u, 0u));  // "WSUR"
    const u32 marker = lookup(0x4B524D57u, 0u);       // "WMRK"
    const u32 wave = word(game, block + 0x24u);
    put(game, block + 0x28u, marker);
    put(game, block + 0x30u, wave != 0u ? word(game, wave + 4u) : 0u);
    lookup_pair(0x34u, 0x38u, 0x44514553u);  // "SEQD"
    const u32 found_name = lookup(0x454D414Eu, frame.at(0u));  // "NAME", size written to the stack
    put(game, block + 0x3Cu, found_name);
    const u32 field = found_name != 0u ? word(game, found_name + 4u) : 0u;
    const u32 name = word(game, block + 0x3Cu);
    put(game, block + 0x40u, field);
    put(game, block + 0x44u, name != 0u ? (word(game, name) & 1u) : 0u);
    put(game, block + 0x48u, name != 0u && (word(game, name) & 2u) != 0u ? name + field * 8u + 8u : 0u);
    put(game, block + 0x4Cu, name + word(game, frame.at(0u)));
    // The "ADSR" lookup still has the name record in a3.
    const u32 adsr = func_08ADB33C(game, self, 0x52534441u, 0u);
    put(game, block + 0x50u, adsr);
    put(game, block + 0x54u, adsr != 0u ? word(game, adsr + 4u) : 0u);
    lookup_pair(0x58u, 0x5Cu, 0x53535542u);  // "BUSS"
    lookup_pair(0x60u, 0x64u, 0x50535542u);  // "BUSP"
    lookup_pair(0x68u, 0x6Cu, 0x464E4F43u);  // "CONF"
    lookup_pair(0x70u, 0x74u, 0x454E5554u);  // "TUNE"
    for (u32 offset = 0x78u; offset <= 0x88u; offset += 4u) put(game, block + offset, 0u);
    gt_libc_memset(game, block + 0x8Cu, 0u, 0x10Cu);
    put(game, block + 0x198u, 0u);
    for (u32 i = 0u; i < 4u; ++i) put16(game, block + 0x19Cu + i * 2u, u16_at(game, block + 8u));
    put16(game, block + 0x12u, 0xFFFFu);
    put(game, block + 0x1A4u, 0u);
    func_08AEB808(game);
    unlink(block);
    const u32 first = word(game, kList);
    put(game, block + 4u, kList);
    put(game, first + 4u, block);
    const u32 link = word(game, block + 4u);
    put(game, block, first);
    put(game, link, block);
    func_08ADD5E0(game, block);
    func_08AEB82C(game);
    const u32 found = func_08ADDB18(game, self);
    if (found != 0u) func_08ADB938(game, word(game, block + 8u), found);
    if (word(game, block + 0x70u) != 0u) func_08AE2088(game, 1u);
    return word(game, block + 8u);
}

} // namespace gt::game
