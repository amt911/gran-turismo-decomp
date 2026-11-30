// Batch 443 (main session): functions an earlier gate run compared wrong, or that two drafts skipped, written again from
// the asm. Structured C: named locals, G[n] only at the call boundary. Not registered as verified: the gate decides.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_443 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u64 = std::uint64_t;
using s64 = std::int64_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The callee-saved registers the functions below use, put back on every exit (the gate compares s0-s7; a function that
// saves them in its prologue and leaves them changed is a mismatch even when its arithmetic is right).
struct SavedCalleeSaved {
    AllegrexContext &ctx;
    u32 saved[4];
    explicit SavedCalleeSaved(AllegrexContext &c) : ctx(c), saved{c.gpr[16], c.gpr[17], c.gpr[18], c.gpr[19]} {}
    ~SavedCalleeSaved() {
        ctx.gpr[16] = saved[0];
        ctx.gpr[17] = saved[1];
        ctx.gpr[18] = saved[2];
        ctx.gpr[19] = saved[3];
    }
    SavedCalleeSaved(const SavedCalleeSaved &) = delete;
    SavedCalleeSaved &operator=(const SavedCalleeSaved &) = delete;
};

// --- 0x08B636A0 / 0x08B72830 / 0x08B75DA0: the same "read one value" body three times (79 instructions, only the
// dispatch table and the two varint helpers differ). a0 = the format code byte, a1 = a base, a2 = the data cursor,
// a3 = the output word. Reads the value the low nibble of the code selects, advances the cursor by its size and stores
// either the value itself or, when bit 7 of the code is set, the word it points to (relative to a1, or to the cursor
// itself when bits 4-6 of the code are 0x10). v0 = the advanced cursor on every path.
struct ValueParser {
    u32 table;          // the 16-entry jump table the code's low nibble indexes
    u32 word_handler;   // its entry 0 (`lwl` reads this address as the register's old value)
    u32 varint_small;   // the varint reader of case 1
    u32 varint_large;   // the varint reader of case 9
};

// Case 13 and up (and 5-8, whose table entries point at the error call): the original calls the same abort and then
// indexes the table with whatever the abort left in v0, which faults; the abort itself never returns.
constexpr u32 kValueCodeError = 0x08B77B04u;

// The 32-bit read cases 0/3/4/11/12 make: `lwl` from cursor+3 keeps the low bits of the register it reads (its address
// is not 4-aligned in general), then `lwr` from the cursor completes them — so the register's old value is part of the
// answer unless the cursor is 4-aligned. `existing` is that old value.
u32 unaligned_word(Runtime &rt, u32 cursor, u32 existing) {
    const u32 left = rt.memory().load_word_left(cursor + 3u, existing);
    return rt.memory().load_word_right(cursor, left);
}

u32 little_half(Runtime &rt, u32 cursor) {
    return (static_cast<u32>(rt.memory().load8(cursor + 1u)) << 8u) | rt.memory().load8(cursor);
}

void read_value(Runtime &rt, AllegrexContext &ctx, const ValueParser &parser) {
    const u32 code = ctx.gpr[4] & 0xFFu;
    const u32 data = ctx.gpr[6];
    u32 base = ctx.gpr[5];
    const u32 out = ctx.gpr[7];
    u32 cursor = data;
    SavedCalleeSaved saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[16] = data;
    ctx.gpr[18] = base;
    ctx.gpr[19] = out;
    if (code == 0x50u) {
        // 'P': the word at the cursor rounded down to a 4-byte boundary (`ins` clears its two low bits).
        const u32 aligned = (data + 3u) & ~3u;
        const u32 value = word(rt, aligned);
        cursor = aligned + 4u;
        put(rt, out, value);
        ctx.gpr[2] = cursor;
        return;
    }
    const u32 index = code & 0xFu;
    u32 value;
    switch (index) {
    case 0u:
    case 3u:
    case 11u:
        value = unaligned_word(rt, data, parser.word_handler);
        cursor = data + 4u;
        break;
    case 4u:
    case 12u:
        // v0 held the table entry's own address when the handler started, and that is what `lwl` reads.
        value = unaligned_word(rt, data, parser.table + index * 4u);
        cursor = data + 8u;
        break;
    case 2u:
        value = little_half(rt, data);
        cursor = data + 2u;
        break;
    case 10u:
        value = static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(little_half(rt, data))));
        cursor = data + 2u;
        break;
    case 1u:
        cursor = call(rt, ctx, parser.varint_small, {data, frame.at(0u)});
        value = word(rt, frame.at(0u));
        break;
    case 9u:
        cursor = call(rt, ctx, parser.varint_large, {data, frame.at(0u)});
        value = word(rt, frame.at(0u));
        break;
    default:
        (void)call(rt, ctx, kValueCodeError);
        return;  // the original's next instruction indexes the table with the abort's answer and faults
    }
    if (value == 0u) {
        put(rt, out, 0u);
        ctx.gpr[2] = cursor;
        return;
    }
    if ((code & 0x70u) == 0x10u) base = data;  // movz s2, s0
    const u32 address = value + base;
    if ((code & 0x80u) == 0u) put(rt, out, address);  // seb + bgez: a negative code byte dereferences
    else put(rt, out, word(rt, address));
    ctx.gpr[2] = cursor;
}


// --- 0x08B2A0EC: HSV to RGB. f12 = hue, f13 = saturation, f14 = value; a0/a1/a2 = the three output floats.
// With a zero saturation all three outputs are the value (written third, second, first — the order the asm uses).
// Otherwise the hue is wrapped into [0, 1), scaled by 6 and split into a sector (hue * 6 mod 6) and its fraction; the six
// sectors store permutations of the value, the low value (1 - saturation) * value and the two interpolated ones.
// v0 on every exit: the table path leaves the sector entry's address there (the jump through the table does), 0 when
// the sector is not 0..5, and untouched (whatever the caller had) when the saturation is zero.
constexpr u32 kHsvSectorTable = 0x08C93A40u;


// --- 0x08ADCF48 (a0 = a record, a2/a3 = a 64-bit accumulator, t0 = flags): keeps the accumulator inside the record's
// range. The range is the word at +0x24 (base) and the word at +0x28 (limit), sign-extended to 64 bits; flags bit 4
// replaces it with 0..+0x20 and bit 5 with -1..-1. When the range is not a forward interval, or the accumulator is
// already below the limit, the accumulator passes through, capped at the record's ceiling word at +0x20 (a signed 64-bit
// comparison): v0 is the low word. Otherwise the record's signed byte +0xA is the step count: zero wraps the accumulator
// modulo the range length, a negative count or an accumulator that a positive count overshoots re-bases it through the
// 64-bit modulo of 0x08B6FBA4, and a positive count that lands inside the range moves it by that many range lengths.
constexpr u32 kModulo64 = 0x08B6FBA4u;


} // namespace
} // namespace new_batch_main_443
} // namespace gt::game

#define NEW443(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_443::name, gt::ReturnKind::kind)
