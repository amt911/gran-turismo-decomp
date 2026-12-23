// New batch main 990 (main-session batch). Structured C from tools.disasm for functions earlier drafts skipped or
// mismatched. Hand-written from the asm; registered for the differential gate by the main session.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_990 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A 64-bit result: v0 and v1 (the guest's return pair, e.g. a double in low:high order).
u32 call_pair(Runtime &rt, AllegrexContext &ctx, u32 target, u32 *high, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    *high = result.v1;
    return result.v0;
}
// A call whose callee's $a1 the next call in the original reads (a1 is caller-saved but left live).
u32 call_keep_a1(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[5] = result.a1;
    return result.v0;
}
// Allegrex `ext rd, rs, pos, size`: (rs >> pos) & ((1 << size) - 1).
u32 extract(u32 value, u32 position, u32 size) { return (value >> position) & ((1u << size) - 1u); }
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }

// 0x08C4E448 (a0 = variant object, a1 = out byte): a chain of "is this the tag type?" checks; the first variant that
// matches reads its value at +4 and stores a bool into *a1. v0 = 1 when a variant matched, 0 otherwise. The tag word
// is loaded before each tag getter (it sits in that call's delay slot).
void func_08C4E448(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);

    // A float variant: *a1 = (value != 0.0f).
    u32 tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08B9DDB0u)) {
        const u32 value = word(rt, self + 4u);
        if (value != 0u) {
            const float number = float_at(rt, value);
            ctx.gpr[2] = 1u;
            ctx.gpr[3] = 1u;
            rt.memory().store8(out, static_cast<std::uint8_t>(number != 0.0f ? 1u : 0u));
            return;
        }
    }
    // A 64-bit variant: *a1 = (that value != 0, compared by the guest's own 64-bit compare).
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08C4D18Cu)) {
        const u32 value = word(rt, self + 4u);
        if (value != 0u) {
            ctx.gpr[6] = 0u;
            ctx.gpr[7] = 0u;
            const u32 nonzero = call(rt, ctx, 0x08B71A08u, {word(rt, value), word(rt, value + 4u), 0u, 0u});
            ctx.gpr[2] = 1u;
            ctx.gpr[3] = 1u;
            rt.memory().store8(out, static_cast<std::uint8_t>(nonzero != 0u ? 1u : 0u));
            return;
        }
    }
    // A signed-byte variant.
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08BC473Cu)) {
        const u32 value = word(rt, self + 4u);
        if (value != 0u) {
            const s32 byte = signed_byte(rt, value);
            ctx.gpr[2] = 1u;
            ctx.gpr[3] = 1u;
            rt.memory().store8(out, static_cast<std::uint8_t>(0u < static_cast<u32>(byte) ? 1u : 0u));
            return;
        }
    }
    // An unsigned-byte variant.
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08BC48B4u)) {
        const u32 value = word(rt, self + 4u);
        if (value != 0u) {
            const u32 byte = rt.memory().load8(value);
            ctx.gpr[2] = 1u;
            ctx.gpr[3] = 1u;
            rt.memory().store8(out, static_cast<std::uint8_t>(0u < byte ? 1u : 0u));
            return;
        }
    }
    // A signed-half variant.
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08BC45C4u)) {
        const u32 value = word(rt, self + 4u);
        if (value != 0u) {
            const s32 half = signed_half(rt, value);
            ctx.gpr[2] = 1u;
            ctx.gpr[3] = 1u;
            rt.memory().store8(out, static_cast<std::uint8_t>(0u < static_cast<u32>(half) ? 1u : 0u));
            return;
        }
    }
    // An unsigned-half variant.
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08BC444Cu)) {
        const u32 value = word(rt, self + 4u);
        if (value != 0u) {
            const u32 half = rt.memory().load16(value);
            ctx.gpr[2] = 1u;
            ctx.gpr[3] = 1u;
            rt.memory().store8(out, static_cast<std::uint8_t>(0u < half ? 1u : 0u));
            return;
        }
    }
    // A pointer variant: *a1 = (the pointed word != 0).
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08BC42D4u)) {
        const u32 value = word(rt, self + 4u);
        if (value != 0u) {
            const u32 pointed = word(rt, value);
            ctx.gpr[2] = 1u;
            ctx.gpr[3] = 1u;
            rt.memory().store8(out, static_cast<std::uint8_t>(0u < pointed ? 1u : 0u));
            return;
        }
    }
    // The same shape under a second tag getter.
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08B9E8D4u)) {
        const u32 value = word(rt, self + 4u);
        if (value != 0u) {
            const u32 pointed = word(rt, value);
            ctx.gpr[2] = 1u;
            ctx.gpr[3] = 1u;
            rt.memory().store8(out, static_cast<std::uint8_t>(0u < pointed ? 1u : 0u));
            return;
        }
    }
    // A two-word variant: *a1 = (either word != 0).
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08BC415Cu)) {
        const u32 value = word(rt, self + 4u);
        if (value != 0u) {
            const u32 both = word(rt, value) | word(rt, value + 4u);
            ctx.gpr[2] = 1u;
            ctx.gpr[3] = 1u;
            rt.memory().store8(out, static_cast<std::uint8_t>(both != 0u ? 1u : 0u));
            return;
        }
    }
    // The same shape under its own tag getter.
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08BC3FE4u)) {
        const u32 value = word(rt, self + 4u);
        if (value != 0u) {
            const u32 both = word(rt, value) | word(rt, value + 4u);
            ctx.gpr[2] = 1u;
            ctx.gpr[3] = 1u;
            rt.memory().store8(out, static_cast<std::uint8_t>(both != 0u ? 1u : 0u));
            return;
        }
    }
    // Another unsigned-byte variant (an empty value leaves *a1 and v1 alone and v0 == 0).
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08B9CEBCu)) {
        const u32 value = word(rt, self + 4u);
        if (value != 0u) {
            const u32 byte = rt.memory().load8(value);
            ctx.gpr[2] = 1u;
            ctx.gpr[3] = 1u;
            rt.memory().store8(out, static_cast<std::uint8_t>(byte));
            return;
        }
    }
    // A signed-byte variant under its own getter; an empty value returns 0 (not 1).
    tag = word(rt, self);
    if (tag == call(rt, ctx, 0x08BC4A2Cu)) {
        const u32 value = word(rt, self + 4u);
        if (value != 0u) {
            const s32 byte = signed_byte(rt, value);
            ctx.gpr[2] = 1u;
            ctx.gpr[3] = 1u;
            rt.memory().store8(out, static_cast<std::uint8_t>(0u < static_cast<u32>(byte) ? 1u : 0u));
            return;
        }
        ctx.gpr[2] = 0u;
        ctx.gpr[3] = 0u;
        return;
    }
    ctx.gpr[2] = 0u;
    ctx.gpr[3] = 0u;
}

// 0x08B6E290 (a0 = low word, a1 = high word of a double): rounds it away from zero. A value whose fraction bits are
// all zero returns unchanged, an exponent of 0x7FF (inf/NaN) returns x + x, and |x| < 0.5 gives 0, -0.0 or -1.0.
// v0:v1 = the result.
void func_08B6E290(Runtime &rt, AllegrexContext &ctx) {
    const u32 low = ctx.gpr[4];
    const u32 high = ctx.gpr[5];
    const u32 exponent = extract(high, 20u, 11u);
    const s32 unbiased = static_cast<s32>(exponent) - 0x3FF;
    GuestFrame frame(ctx, 0x30u);

    u32 result_low = low;
    u32 result_high = high;

    if (unbiased < 20) {
        if (unbiased < 0) {
            // |x| < 0.5: only the sign of x + 0.5 decides.
            u32 sum_high;
            const u32 sum_low = call_pair(rt, ctx, 0x08B71328u, &sum_high,
                                          {low, high, word(rt, 0x08CB68D8u), word(rt, 0x08CB68DCu)});
            if (static_cast<s32>(call(rt, ctx, 0x08B71A90u, {sum_low, sum_high, 0u, 0u})) > 0) {
                if (static_cast<s32>(high) >= 0) {
                    result_low = 0u;
                    result_high = 0u;
                } else if ((low | (high & ~(1u << 31))) != 0u) {
                    result_low = 0u;
                    result_high = 0xBFF00000u;
                } else {
                    result_low = low;
                    result_high = high;
                }
            }
        } else {
            // 0 <= unbiased < 20: the mask covers the fraction bits of the high word; a zero low word and no masked
            // high bits mean the value is already an integer.
            const u32 mask = 0x000FFFFFu >> static_cast<u32>(unbiased);
            if (((mask & high) | low) != 0u) {
                u32 sum_high;
                const u32 sum_low = call_pair(rt, ctx, 0x08B71328u, &sum_high,
                                              {low, high, word(rt, 0x08CB68D8u), word(rt, 0x08CB68DCu)});
                if (static_cast<s32>(call(rt, ctx, 0x08B71A90u, {sum_low, sum_high, 0u, 0u})) > 0) {
                    if (static_cast<s32>(high) < 0) {
                        result_high = (high + (0x00100000u >> static_cast<u32>(unbiased))) & ~mask;
                    } else {
                        result_high = high & ~mask;
                    }
                    result_low = 0u;
                }
            }
        }
    } else if (unbiased < 0x34) {
        // 20 <= unbiased < 52: the fraction spills into the low word.
        const u32 mask = 0xFFFFFFFFu >> (exponent - 0x413u);
        if ((mask & low) != 0u) {
            u32 sum_high;
            const u32 sum_low = call_pair(rt, ctx, 0x08B71328u, &sum_high,
                                          {low, high, word(rt, 0x08CB68D8u), word(rt, 0x08CB68DCu)});
            if (static_cast<s32>(call(rt, ctx, 0x08B71A90u, {sum_low, sum_high, 0u, 0u})) > 0) {
                if (static_cast<s32>(high) < 0) {
                    if (unbiased == 0x14) {
                        result_high = high + 1u;
                        result_low = low & ~mask;
                    } else {
                        const u32 half = 1u << static_cast<u32>(0x34 - unbiased);
                        const u32 moved = low + half;
                        result_high = high + (moved < low ? 1u : 0u);
                        result_low = moved & ~mask;
                    }
                } else {
                    result_high = high;
                    result_low = low & ~mask;
                }
            }
        }
    } else if (unbiased == 0x400) {
        // Inf / NaN: x + x, through the guest's own add.
        u32 sum_high;
        result_low = call_pair(rt, ctx, 0x08B71328u, &sum_high, {low, high, low, high});
        result_high = sum_high;
    }

    ctx.gpr[2] = result_low;
    ctx.gpr[3] = result_high;
}

// 0x089AFA10 (a0 = manager, a1 = peer list, a2 = list): takes a guard, inserts a new 12-byte record into the node the
// guard names, builds a temporary list from a2 and copies the unflagged entries of the manager's list into it, then
// releases the temporaries. v0 = the last release's result. Everything lives in the 0x70-byte frame.

// One release step of an intrusive reference pair: the count at +4, then (once the first owner is gone) the count at +8
// with a virtual destructor at vtable+8 / +0xC between them.
void release_pair(Runtime &rt, AllegrexContext &ctx, u32 acquired) {
    const u32 old_first = word(rt, acquired + 4u);
    put(rt, acquired + 4u, old_first - 1u);
    if (old_first != 1u) return;
    call_indirect(rt, ctx, word(rt, word(rt, acquired) + 8u), {acquired});
    const u32 old_second = word(rt, acquired + 8u);
    put(rt, acquired + 8u, old_second - 1u);
    if (old_second != 1u) return;
    call_indirect(rt, ctx, word(rt, word(rt, acquired) + 0xCu), {acquired});
}

// 0x08875F1C (a0 = manager): drops the manager's last table entry — clears one flag on its object, releases the owning
// reference of one of the object's two slots — then tail-calls the table's own erase step for the last entry.
void func_08875F1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 entries = self + 0x82Cu;   // s3
    const u32 count = word(rt, entries); // a1, live across the whole body
    ctx.gpr[5] = count;

    u32 result = 0u;        // v0 when a guard sends the original straight to the erase step
    u32 remaining = count;  // a1 there
    bool bridged = false;   // the original ran the 0x0886BAF8 step and reloaded a1 at 0x60D0

    if (count == 5u) {
        result = 5u;
    } else {
        const u32 slot = entries + (count << 3) + 4u;   // s1: &entry[count].second
        const u32 object = word(rt, slot);
        if ((rt.memory().load16(object + 0x26u) & 1u) != 0u) {
            const u32 index = rt.memory().load8(object + 0x25u);
            const u32 other = word(rt, object + 0x14u + ((1u - index) << 3));
            if (other != 0u && (word(rt, other + 0x18u) & 1u) != 0u) {
                put(rt, object + 0x24u, word(rt, object + 0x24u) & ~(1u << 16));
                const u32 current = rt.memory().load8(object + 0x25u);
                const u32 link = word(rt, object + 0x14u + ((1u - current) << 3));
                if (link != 0u && ((word(rt, link + 0x18u) >> 1) & 1u) != 0u) {
                    // The other slot owns the reference: release it and rebuild the table, without touching the count.
                    const u32 base = object + 0x10u + ((1u - current) << 3);
                    const u32 acquired = word(rt, base + 8u);
                    put(rt, base + 4u, 0u);
                    put(rt, base + 8u, 0u);
                    if (acquired != 0u) release_pair(rt, ctx, acquired);
                    call_keep_a1(rt, ctx, 0x0886BB1Cu, {word(rt, self)});
                } else {
                    // This slot owns the reference: release it, drop the object's own flag, then re-add the entry.
                    const u32 base = object + 0x10u + (current << 3);
                    const u32 acquired = word(rt, base + 8u);
                    put(rt, base + 4u, 0u);
                    put(rt, base + 8u, 0u);
                    if (acquired != 0u) release_pair(rt, ctx, acquired);
                    // Switch the object to its other slot (byte +0x25 is the current slot index).
                    const u32 switched = word(rt, slot);
                    rt.memory().store8(switched + 0x25u, static_cast<std::uint8_t>(1u - rt.memory().load8(switched + 0x25u)));
                    call(rt, ctx, 0x088758C0u, {word(rt, slot)});
                    const u32 live = word(rt, entries);
                    ctx.gpr[5] = live + 1u;
                    if (static_cast<s32>(live) < 5) put(rt, entries, live + 1u);
                }
                bridged = true;
            }
        }
    }

    if (bridged) {
        result = call(rt, ctx, 0x0886BAF8u, {word(rt, self)});
        remaining = word(rt, entries);
    }
    if (remaining == 0u) {
        ctx.gpr[2] = result;
        return;
    }
    tail_call(ctx, 0x08875DB0u, {self, entries + ((remaining - 1u) << 3) + 4u});
}

} // namespace
} // namespace new_batch_main_990
} // namespace gt::game

#define NEW990(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_990::name, gt::ReturnKind::kind)
NEW990(0x08875F1Cu, func_08875F1C, Word);
NEW990(0x08B6E290u, func_08B6E290, DoubleWord);
NEW990(0x08C4E448u, func_08C4E448, Word);
