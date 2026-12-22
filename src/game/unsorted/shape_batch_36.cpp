// shape_batch_36: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_36 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0 (and v1) as the callee did.
[[maybe_unused]] u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}
// lwl/lwr: a word at any alignment.
u32 unaligned_word(Runtime &rt, u32 address) {
    u32 value = 0u;
    for (u32 i = 0u; i < 4u; ++i) value |= static_cast<u32>(rt.memory().load8(address + i)) << (8u * i);
    return value;
}
} // namespace

// Turns two extents into what is left after a1 steps and goes on to the general routine.
void func_08863600(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 extent_a = word(rt, self + 0x68u);
    const u32 step_a = word(rt, self + 0x6Cu);
    const u32 extent_b = word(rt, self + 0x78u);
    const u32 step_b = word(rt, self + 0x7Cu);
    ctx.gpr[3] = count;
    ctx.gpr[8] = step_b;
    ctx.gpr[9] = step_a;
    gt::tail_call(ctx, 0x08863348u, {self, extent_a - step_a * count, extent_b - count * step_b, extent_a});
}

// Copies four floats from a1 into a0+4, one by one.
void func_0887BEFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    for (u32 i = 0u; i < 4u; ++i) put(rt, target + 0x4u + i * 4u, word(rt, source + i * 4u));
    ctx.gpr[2] = 4u;
    ctx.gpr[3] = 4u;
}

// Copies four words of a1 into the object behind a0.
void func_08894118(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4]);
    const u32 source = ctx.gpr[5];
    const u32 last = word(rt, source + 0xCu);
    const u32 first = word(rt, source);
    const u32 second = word(rt, source + 0x4u);
    const u32 third = word(rt, source + 0x8u);
    put(rt, object + 0x10u, last);
    put(rt, object + 0x4u, first);
    put(rt, object + 0x8u, second);
    put(rt, object + 0xCu, third);
    ctx.gpr[2] = object;
    ctx.gpr[3] = last;
}

// Sets the swapped flag and copies an unaligned pair into the object behind a0.
void func_08897584(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    put(rt, word(rt, self) + 0x9Cu, __builtin_bswap32(1u));
    const u32 first = unaligned_word(rt, source);
    const u32 second = unaligned_word(rt, source + 0x4u);
    const u32 object = word(rt, self);
    put(rt, object + 0xA8u, first);
    put(rt, object + 0xACu, second);
    ctx.gpr[2] = first;
    ctx.gpr[3] = second;
}

// Asks the child for its values, or clears the five outputs without one.
void func_088A3D88(Runtime &rt, AllegrexContext &ctx) {
    const u32 child = word(rt, ctx.gpr[4] + 0x18u);
    ctx.gpr[2] = child;
    ctx.gpr[4] = child;
    if (child != 0u) {
        gt::tail_call(ctx, 0x0893AD80u, {child});
        return;
    }
    ctx.fpr[0] = 0.0f;
    put(rt, ctx.gpr[5], 0u);
    put_float(rt, ctx.gpr[6], 0.0f);
    put_float(rt, ctx.gpr[7], 0.0f);
    put_float(rt, ctx.gpr[8], 0.0f);
    put_float(rt, ctx.gpr[9], 0.0f);
}

// Clears four words of the state block.
void func_088CB37C(Runtime &rt, AllegrexContext &ctx) {
    u32 address = 0x08CDD20Cu;
    do {
        put(rt, address, 0u);
        address += 4u;
    } while (address != 0x08CDD21Cu);
    ctx.gpr[2] = address;
    ctx.gpr[3] = 0x08CDD21Cu;
}

// Whether the attached record exists and has flag 0x2 set.
void func_088CDF90(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, ctx.gpr[4] + 0x4u);
    const u32 result = record != 0u && (word(rt, record + 0x0u) & 0x2u) != 0u ? 1u : 0u;
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}

// Whether the attached record exists and has flag 0x4 set.
void func_088CDFB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, ctx.gpr[4] + 0x4u);
    const u32 result = record != 0u && (word(rt, record + 0x0u) & 0x4u) != 0u ? 1u : 0u;
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}

// Whether the attached record exists and has flag 0x8 set.
void func_088CE0C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, ctx.gpr[4] + 0x4u);
    const u32 result = record != 0u && (word(rt, record + 0x0u) & 0x8u) != 0u ? 1u : 0u;
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}

// Whether the attached record exists and has flag 0x10 set.
void func_088CE0F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, ctx.gpr[4] + 0x4u);
    const u32 result = record != 0u && (word(rt, record + 0x0u) & 0x10u) != 0u ? 1u : 0u;
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}

// Whether the attached record exists and has flag 0x20 set.
void func_088CE118(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, ctx.gpr[4] + 0x4u);
    const u32 result = record != 0u && (word(rt, record + 0x0u) & 0x20u) != 0u ? 1u : 0u;
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}

// Whether the attached record exists and has flag 0x40 set.
void func_088CE140(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, ctx.gpr[4] + 0x4u);
    const u32 result = record != 0u && (word(rt, record + 0x0u) & 0x40u) != 0u ? 1u : 0u;
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}

// Whether the attached record exists and has flag 0x80 set.
void func_088CE168(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, ctx.gpr[4] + 0x4u);
    const u32 result = record != 0u && (word(rt, record + 0x0u) & 0x80u) != 0u ? 1u : 0u;
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}

// Whether the attached record exists and has flag 0x2000 set.
void func_088CE34C(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, ctx.gpr[4] + 0x4u);
    const u32 result = record != 0u && (word(rt, record + 0x34u) & 0x2000u) != 0u ? 1u : 0u;
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}

// Whether the attached record exists and has flag 0x4000 set.
void func_088CE3A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, ctx.gpr[4] + 0x4u);
    const u32 result = record != 0u && (word(rt, record + 0x34u) & 0x4000u) != 0u ? 1u : 0u;
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}

// Whether the attached record exists and has flag 0x8000 set.
void func_088CE448(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, ctx.gpr[4] + 0x4u);
    const u32 result = record != 0u && (word(rt, record + 0x34u) & 0x8000u) != 0u ? 1u : 0u;
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}

// Copies the 8-byte entry a1 of the table into a2.
void func_088D6AA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, ctx.gpr[4] + 0x598u);
    const u32 entry = table + (ctx.gpr[5] << 3);
    const u32 target = ctx.gpr[6];
    const std::uint16_t fourth = rt.memory().load16(entry + 0x6u);
    const std::uint16_t first = rt.memory().load16(entry);
    const std::uint16_t second = rt.memory().load16(entry + 0x2u);
    const std::uint16_t third = rt.memory().load16(entry + 0x4u);
    rt.memory().store16(target + 0x6u, fourth);
    rt.memory().store16(target, first);
    rt.memory().store16(target + 0x2u, second);
    rt.memory().store16(target + 0x4u, third);
    ctx.gpr[2] = first;
    ctx.gpr[3] = fourth;
}

// Stores a 64-bit value (a2 low, a3 high) when it is greater than zero.
void func_088DA260(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 low = ctx.gpr[6];
    const s32 high = static_cast<s32>(ctx.gpr[7]);
    if (high > 0 || (high == 0 && low != 0u)) {
        put(rt, self + 0xA0u, low);
        put(rt, self + 0xA4u, static_cast<u32>(high));
    }
}

// Forwards to the member's method, zero without a member.
void func_088DA820(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = word(rt, ctx.gpr[4] + 0x5C8u);
    ctx.gpr[2] = 0u;
    ctx.gpr[3] = member;
    ctx.gpr[4] = member;
    ctx.gpr[5] = 0u;
    if (member == 0u) return;
    const u32 table = word(rt, member);
    const u32 method = word(rt, table + 0x18u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = table;
    ctx.gpr[25] = method;
    gt::tail_call(ctx, method, {member, 0u});
}
// func_088DA820 with other constants:
void func_088DA850(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = word(rt, ctx.gpr[4] + 0x5C8u);
    ctx.gpr[2] = 0u;
    ctx.gpr[3] = member;
    ctx.gpr[4] = member;
    ctx.gpr[5] = 0u;
    if (member == 0u) return;
    const u32 table = word(rt, member);
    const u32 method = word(rt, table + 0x3Cu);
    ctx.gpr[2] = method;
    ctx.gpr[3] = table;
    ctx.gpr[25] = method;
    gt::tail_call(ctx, method, {member, 0u});
}

// Reads two signed halves into the outputs that are given and returns a byte.
void func_088F1170(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    if (first != 0u) put(rt, first, static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(self + 0x44u)))));
    if (second != 0u) put(rt, second, static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(self + 0x46u)))));
    ctx.gpr[2] = rt.memory().load8(self + 0x4Au);
}

// Clears bit a1 of the bit set at +0x2C.
void func_088F8A58(Runtime &rt, AllegrexContext &ctx) {
    const s32 bit = static_cast<s32>(ctx.gpr[5]);
    const u32 address = ctx.gpr[4] + 0x2Cu + (static_cast<u32>(bit >> 5) << 2);
    const u32 old = word(rt, address);
    const u32 mask = ~(1u << (static_cast<u32>(bit) & 31u));
    put(rt, address, old & mask);
    ctx.gpr[2] = mask;
    ctx.gpr[3] = old & mask;
}

// Whether the attached record exists and has flag 0x2 set.
void func_088FA374(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, ctx.gpr[4] + 0x4u);
    const u32 result = record != 0u && (word(rt, record + 0x0u) & 0x2u) != 0u ? 1u : 0u;
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}

// Whether the attached record exists and has flag 0x4 set.
void func_088FA39C(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, ctx.gpr[4] + 0x4u);
    const u32 result = record != 0u && (word(rt, record + 0x0u) & 0x4u) != 0u ? 1u : 0u;
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}

// Whether the attached record exists and has flag 0x8 set.
void func_088FA3C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, ctx.gpr[4] + 0x4u);
    const u32 result = record != 0u && (word(rt, record + 0x0u) & 0x8u) != 0u ? 1u : 0u;
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}

// Whether the attached record exists and has flag 0x10 set.
void func_088FA3EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, ctx.gpr[4] + 0x4u);
    const u32 result = record != 0u && (word(rt, record + 0x0u) & 0x10u) != 0u ? 1u : 0u;
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}

// Address of an 8-byte element, or zero past the count.
void func_088FB24C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 index = static_cast<s32>(ctx.gpr[5]);
    u32 element = 0u;
    if (index < static_cast<s32>(rt.memory().load16(self + 0x8u)))
        element = word(rt, self + 0x14u) + (static_cast<u32>(index) << 3);
    ctx.gpr[2] = element;
    ctx.gpr[3] = self;
}
// func_088FB24C with other constants:
void func_089033B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 index = static_cast<s32>(ctx.gpr[5]);
    u32 element = 0u;
    if (index < static_cast<s32>(rt.memory().load16(self + 0x38u)))
        element = word(rt, self + 0x58u) + (static_cast<u32>(index) << 3);
    ctx.gpr[2] = element;
    ctx.gpr[3] = self;
}

// A byte of the block, less 0x80, when its magic matches.
void func_088FD980(Runtime &rt, AllegrexContext &ctx) {
    const u32 block = ctx.gpr[4];
    const u32 magic = __builtin_bswap32(word(rt, block));
    u32 result = 0u;
    if (magic == 0x47636966u) result = rt.memory().load8(block + 0x28u) - 0x80u;
    ctx.gpr[2] = result;
    ctx.gpr[3] = magic;
}

// A byte-swapped word of the block when its magic matches.
void func_088FDB00(Runtime &rt, AllegrexContext &ctx) {
    const u32 block = ctx.gpr[4];
    const u32 magic = __builtin_bswap32(word(rt, block));
    u32 result = 0u;
    if (magic == 0x47636966u) result = __builtin_bswap32(word(rt, block + 0x18u));
    ctx.gpr[2] = result;
    ctx.gpr[3] = magic;
}
// func_088FDB00 with other constants:
void func_088FDB2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 block = ctx.gpr[4];
    const u32 magic = __builtin_bswap32(word(rt, block));
    u32 result = 0u;
    if (magic == 0x47636966u) result = __builtin_bswap32(word(rt, block + 0x20u));
    ctx.gpr[2] = result;
    ctx.gpr[3] = magic;
}

// Address of an 8-byte element, or zero past the count.
void func_08900E48(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 index = static_cast<s32>(ctx.gpr[5]);
    u32 element = 0u;
    if (index < static_cast<s32>(word(rt, self + 0x44u)))
        element = word(rt, self + 0x48u) + (static_cast<u32>(index) << 3);
    ctx.gpr[2] = element;
    ctx.gpr[3] = self;
}
// func_08900E48 with other constants:
void func_08900F54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 index = static_cast<s32>(ctx.gpr[5]);
    u32 element = 0u;
    if (index < static_cast<s32>(word(rt, self + 0x10u)))
        element = word(rt, self + 0x14u) + (static_cast<u32>(index) << 3);
    ctx.gpr[2] = element;
    ctx.gpr[3] = self;
}

// An element of the word array, -1 when out of range or absent.
void func_08907D30(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 index = static_cast<s32>(ctx.gpr[5]);
    u32 value = 0xFFFFFFFFu;
    if (index < static_cast<s32>(word(rt, self + 0x3Cu))) {
        const u32 items = word(rt, self + 0x40u);
        if (items != 0u) value = word(rt, items + (static_cast<u32>(index) << 2));
    }
    ctx.gpr[2] = value;
}

// A byte of the object, or whether its flag byte equals "a1 is zero".
void func_089097F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 wanted = ctx.gpr[5] == 0u ? 1u : 0u;
    if (static_cast<s32>(word(rt, self + 0x4u)) < 2) {
        ctx.gpr[2] = rt.memory().load8(self + 0x1u);
        return;
    }
    ctx.gpr[2] = (wanted ^ rt.memory().load8(self + 0x14u)) == 0u ? 1u : 0u;
}

// Passes one of two members on, by the selector (0 or 5).
void func_0890B5C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 selector = ctx.gpr[5];
    ctx.gpr[2] = 5u;
    if (selector == 0u) {
        gt::tail_call(ctx, 0x08AF1490u, {word(rt, self + 0x20u)});
    } else if (selector == 5u) {
        gt::tail_call(ctx, 0x08AF1490u, {word(rt, self + 0x28u)});
    }
}

// Advances a counter, held at 3; false when it was held.
void func_0892607C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 next = word(rt, self + 0x1C0u) + 1u;
    u32 advanced = 1u;
    const bool below = static_cast<s32>(next) < 4;
    put(rt, self + 0x1C0u, next);
    if (!below) {
        put(rt, self + 0x1C0u, 3u);
        advanced = 0u;
    }
    ctx.gpr[2] = advanced;
    ctx.gpr[3] = below ? 1u : 0u;
}

// Whether a byte of a 32-entry table indexed from one is set.
void func_0892FAF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = ctx.gpr[4] - 1u;
    u32 value = 0u;
    if (index < 0x20u) value = rt.memory().load8(0x08C8B1BCu + index) != 0u ? 1u : 0u;
    ctx.gpr[2] = value;
}

// A byte of a 32-entry table indexed from one.
void func_0892FB20(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = ctx.gpr[4] - 1u;
    u32 value = 0u;
    if (index < 0x20u) value = rt.memory().load8(0x08C8B19Cu + index);
    ctx.gpr[2] = value;
}

// Whether both bytes of the record are clear.
void func_08956508(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, ctx.gpr[4] + 0x8u);
    u32 result = 0u;
    if (rt.memory().load8(record + 0x3u) == 0u && rt.memory().load8(record + 0xEu) == 0u) result = 1u;
    ctx.gpr[2] = result;
    ctx.gpr[3] = record;
}

// Pops the last word of the stack, zero when empty.
void func_089612E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 count = word(rt, self + 0xCu);
    u32 value = 0u;
    if (count != 0u) {
        const u32 items = word(rt, self);
        put(rt, self + 0xCu, count - 1u);
        value = word(rt, items + ((count - 1u) << 2));
    }
    ctx.gpr[2] = value;
    ctx.gpr[3] = count - 1u;
}

// Stores f12 at index a1 of the float vector when it is inside.
void func_08984178(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 begin = word(rt, self + 0xCCu);
    const u32 end = word(rt, self + 0xD0u);
    const bool inside = index < static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    if (inside) put_float(rt, begin + (index << 2), ctx.fpr[12]);
    ctx.gpr[2] = inside ? 1u : 0u;
}
// func_08984178 with other constants:
void func_089841A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 begin = word(rt, self + 0xE4u);
    const u32 end = word(rt, self + 0xE8u);
    const bool inside = index < static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    if (inside) put_float(rt, begin + (index << 2), ctx.fpr[12]);
    ctx.gpr[2] = inside ? 1u : 0u;
}

// Adds 1/60 to the timer unless it is stopped.
void func_089916A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 stopped = rt.memory().load8(self + 0x18u);
    if (stopped == 0u) put_float(rt, self + 0x14u, float_at(rt, self + 0x14u) + std::bit_cast<float>(0x3C888889u));
    ctx.gpr[2] = stopped;
}

// Packs four bytes (a1, a2, a3, t0) into the colour word.
void func_08A4CE88(Runtime &rt, AllegrexContext &ctx) {
    const u32 colour = (ctx.gpr[5] & 0xFFu) | ((ctx.gpr[6] & 0xFFu) << 8) | ((ctx.gpr[7] & 0xFFu) << 16) | (ctx.gpr[8] << 24);
    put(rt, ctx.gpr[4] + 0x44u, colour);
}
// func_08A4CE88 with other constants:
void func_08A4D6C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 colour = (ctx.gpr[5] & 0xFFu) | ((ctx.gpr[6] & 0xFFu) << 8) | ((ctx.gpr[7] & 0xFFu) << 16) | (ctx.gpr[8] << 24);
    put(rt, ctx.gpr[4] + 0x3Cu, colour);
}
void func_08A4D6F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 colour = (ctx.gpr[5] & 0xFFu) | ((ctx.gpr[6] & 0xFFu) << 8) | ((ctx.gpr[7] & 0xFFu) << 16) | (ctx.gpr[8] << 24);
    put(rt, ctx.gpr[4] + 0x40u, colour);
}

// Appends a node to the list (head at +0, tail at +4).
void func_08AA2FE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = ctx.gpr[4];
    const u32 node = ctx.gpr[5];
    if (word(rt, list) == 0u) put(rt, list, node);
    const u32 last = word(rt, list + 0x4u);
    if (last != 0u) put(rt, last + 0x4u, node);
    put(rt, list + 0x4u, node);
    ctx.gpr[2] = last;
}

// Passes the float argument as bits to the setter and returns the object.
void func_08AA6124(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 bits = std::bit_cast<u32>(ctx.fpr[12]);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08AA5DE4u, {self, bits});
    ctx.gpr[2] = self;
}

// The first word of what the lookup of a2 finds, zero when it finds nothing.
void func_08ABA75C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, 0x08AD3C14u, {ctx.gpr[6]});
    u32 value = 0u;
    if (found != 0u) value = word(rt, found);
    ctx.gpr[2] = value;
    ctx.gpr[3] = value;
}

// Sets a two-valued setting and returns the old one, or -1 when out of range.
void func_08AD97A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = ctx.gpr[4];
    const u32 old = word(rt, 0x08D405DCu);
    u32 result = 0xFFFFFFFFu;
    if (value < 2u) {
        put(rt, 0x08D405DCu, value);
        result = old;
    }
    ctx.gpr[2] = result;
}

// A word of a 32-entry table, -1 outside it.
void func_08AE2298(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = ctx.gpr[4];
    u32 value = 0xFFFFFFFFu;
    if (index < 0x20u) value = word(rt, 0x08D40674u + (index << 3) + 0x134u);
    ctx.gpr[2] = value;
}
// func_08AE2298 with other constants:
void func_08AE22C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = ctx.gpr[4];
    u32 value = 0xFFFFFFFFu;
    if (index < 0x20u) value = word(rt, 0x08D40674u + (index << 3) + 0x138u);
    ctx.gpr[2] = value;
}
void func_08B49660(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = ctx.gpr[4];
    u32 value = 0xFFFFFFFFu;
    if (index < 0xEu) value = word(rt, 0x08D69528u + (index << 3) + 0x4u);
    ctx.gpr[2] = value;
}

// A word of an 8-entry table, zero outside it.
void func_08AE95E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = ctx.gpr[4];
    u32 value = 0u;
    if (index < 0x8u) value = word(rt, 0x08D40A38u + (index << 4) + 0xCu);
    ctx.gpr[2] = value;
}
// func_08AE95E0 with other constants:
void func_08AE9608(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = ctx.gpr[4];
    u32 value = 0u;
    if (index < 0x8u) value = word(rt, 0x08D40A38u + (index << 4) + 0x10u);
    ctx.gpr[2] = value;
}

// Copies three floats of the object behind a0 into three outputs.
void func_08AF2A48(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out_x = ctx.gpr[5];
    const u32 out_y = ctx.gpr[6];
    const u32 out_z = ctx.gpr[7];
    put(rt, out_x, word(rt, word(rt, self) + 0x28u));
    put(rt, out_y, word(rt, word(rt, self) + 0x2Cu));
    const u32 object = word(rt, self);
    const float z = float_at(rt, object + 0x30u);
    put_float(rt, out_z, z);
    ctx.fpr[0] = z;
    ctx.gpr[2] = object;
}

// Initialises a record from a pair of words.
void func_08B0B08C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 second = word(rt, source + 0x4u);
    const u32 first = word(rt, source);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x4u, second);
    put(rt, self, first);
    rt.memory().store8(self + 0x8u, 0u);
    put(rt, self + 0xCu, 0u);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0x14u, 0u);
    ctx.gpr[2] = second;
    ctx.gpr[3] = first;
}
// func_08B0B08C with other constants:
void func_08B0B0B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 second = word(rt, source + 0x4u);
    const u32 first = word(rt, source);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x4u, second);
    put(rt, self, first);
    rt.memory().store8(self + 0x8u, 0u);
    put(rt, self + 0xCu, 0u);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0x14u, 0u);
    ctx.gpr[2] = second;
    ctx.gpr[3] = first;
}

// Sets a pair in the 512-entry table.
void func_08B15894(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = ctx.gpr[4];
    if (index < 0x200u) {
        put(rt, 0x08D4F8A8u + (index << 3), ctx.gpr[5]);
        put(rt, 0x08D4F8A8u + (index << 3) + 0x4u, ctx.gpr[6]);
    }
    ctx.gpr[2] = 0x08D4F8A8u;
}

// Clears a pair in the 512-entry table.
void func_08B15BB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = ctx.gpr[4];
    if (index < 0x200u) {
        put(rt, 0x08D4F8A8u + (index << 3), 0u);
        put(rt, 0x08D4F8A8u + (index << 3) + 0x4u, 0u);
    }
    ctx.gpr[2] = 0x08D4F8A8u;
}

// Whether the first flag is set and the second is not.
void func_08B1A864(Runtime &rt, AllegrexContext &ctx) {
    u32 result = 0u;
    if (rt.memory().load8(0x08D68A2Cu) != 0u && rt.memory().load8(0x08D68A24u) == 0u) result = 1u;
    ctx.gpr[2] = result;
}

// Fills the words between the two pointers with -1.
void func_08B2A9A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 end = word(rt, self + 0x8u);
    u32 cursor = word(rt, self + 0x4u);
    const u32 last = end - 0x4u;
    while (!(last < cursor)) {
        put(rt, cursor, 0xFFFFFFFFu);
        cursor += 0x4u;
    }
    ctx.gpr[2] = self;
    ctx.gpr[3] = cursor;
}

// Passes on the difference between a callee result and a0.
void func_08B35DB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4];
    u32 distance = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        distance = call(rt, ctx, 0x08B35418u, {base}) - base;
    }
    gt::tail_call(ctx, 0x08B35DA0u, {distance});
}

// Adds f12 to the three components.
void func_08B4A598(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = ctx.gpr[4];
    const float x = float_at(rt, vector);
    const float y = float_at(rt, vector + 0x4u);
    const float z = float_at(rt, vector + 0x8u);
    const float new_x = x + ctx.fpr[12];
    const float new_y = ctx.fpr[12] + y;
    const float new_z = ctx.fpr[12] + z;
    put_float(rt, vector, new_x);
    put_float(rt, vector + 0x8u, new_z);
    put_float(rt, vector + 0x4u, new_y);
}

// Subtracts f12 from the three components.
void func_08B4A5C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = ctx.gpr[4];
    const float x = float_at(rt, vector);
    const float y = float_at(rt, vector + 0x4u);
    const float z = float_at(rt, vector + 0x8u);
    const float new_x = x - ctx.fpr[12];
    const float new_y = y - ctx.fpr[12];
    const float new_z = z - ctx.fpr[12];
    put_float(rt, vector, new_x);
    put_float(rt, vector + 0x8u, new_z);
    put_float(rt, vector + 0x4u, new_y);
}

// Calls the two-float routine with a global constant first and f12 second.
void func_08B84B0C(Runtime &rt, AllegrexContext &ctx) {
    const float input = ctx.fpr[12];
    const float constant = float_at(rt, 0x08CB6254u);
    GuestFrame frame(ctx, 0x10u);
    const GuestResult result = call_guest(rt, ctx, 0x08B84A2Cu, {}, {constant, input});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// func_08B84B0C with other constants:
void func_08B84B34(Runtime &rt, AllegrexContext &ctx) {
    const float input = ctx.fpr[12];
    const float constant = float_at(rt, 0x08CB6258u);
    GuestFrame frame(ctx, 0x10u);
    const GuestResult result = call_guest(rt, ctx, 0x08B84A2Cu, {}, {constant, input});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

// Installs the object's three vtables.
void func_08B8EC84(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08CBF518u);
    put(rt, self + 0xCu, 0x08CBF560u);
    put(rt, self + 0x8u, 0x08CBF548u);
    ctx.gpr[2] = 0x08CBF548u;
    ctx.gpr[3] = 0x08CBF560u;
}

// Bytes left in the buffer; the refill method runs when none are.
void func_08C73010(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 end = word(rt, self + 0xCu);
    const u32 left = end - word(rt, self + 0x8u);
    if (left != 0u) {
        ctx.gpr[2] = left;
        ctx.gpr[3] = end;
        return;
    }
    const u32 table = word(rt, self);
    const u32 method = word(rt, table + 0x1Cu);
    ctx.gpr[2] = method;
    ctx.gpr[3] = table;
    ctx.gpr[25] = method;
    gt::tail_call(ctx, method, {self});
}

// The next byte of the buffer; the underflow method runs when it is empty.
void func_08C73070(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 cursor = word(rt, self + 0x8u);
    ctx.gpr[5] = cursor;
    if (cursor < word(rt, self + 0xCu)) {
        ctx.gpr[2] = rt.memory().load8(cursor);
        return;
    }
    const u32 table = word(rt, self);
    const u32 method = word(rt, table + 0x24u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = table;
    ctx.gpr[25] = method;
    gt::tail_call(ctx, method, {self, cursor});
}

// Stores the signed byte when the kind is 1, otherwise hands it to the general routine.
void func_08C73790(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = ctx.gpr[4];
    const u32 kind = ctx.gpr[5];
    const u32 value = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(ctx.gpr[6])));
    ctx.gpr[2] = 1u;
    ctx.gpr[3] = kind;
    ctx.gpr[8] = value;
    if (kind == 1u) {
        ctx.gpr[5] = value;
        ctx.gpr[6] = kind;
        rt.memory().store8(target, static_cast<std::uint8_t>(value));
        return;
    }
    gt::tail_call(ctx, 0x08B36018u, {target, value, kind});
}

} // namespace shape_batch_36
} // namespace gt::game

#define SHAPE36(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_36::name, gt::ReturnKind::kind)

SHAPE36(0x08863600u, func_08863600, Word);
SHAPE36(0x0887BEFCu, func_0887BEFC, Void);
SHAPE36(0x08894118u, func_08894118, Word);
SHAPE36(0x08897584u, func_08897584, Void);
SHAPE36(0x088A3D88u, func_088A3D88, Void);
SHAPE36(0x088CB37Cu, func_088CB37C, Void);
SHAPE36(0x088CDF90u, func_088CDF90, Word);
SHAPE36(0x088CDFB8u, func_088CDFB8, Word);
SHAPE36(0x088CE0C8u, func_088CE0C8, Word);
SHAPE36(0x088CE0F0u, func_088CE0F0, Word);
SHAPE36(0x088CE118u, func_088CE118, Word);
SHAPE36(0x088CE140u, func_088CE140, Word);
SHAPE36(0x088CE168u, func_088CE168, Word);
SHAPE36(0x088CE34Cu, func_088CE34C, Word);
SHAPE36(0x088CE3A4u, func_088CE3A4, Word);
SHAPE36(0x088CE448u, func_088CE448, Word);
SHAPE36(0x088D6AA0u, func_088D6AA0, Void);
SHAPE36(0x088DA260u, func_088DA260, Void);
SHAPE36(0x088DA820u, func_088DA820, Word);
SHAPE36(0x088DA850u, func_088DA850, Word);
SHAPE36(0x088F1170u, func_088F1170, Word);
SHAPE36(0x088F8A58u, func_088F8A58, Void);
SHAPE36(0x088FA374u, func_088FA374, Word);
SHAPE36(0x088FA39Cu, func_088FA39C, Word);
SHAPE36(0x088FA3C4u, func_088FA3C4, Word);
SHAPE36(0x088FA3ECu, func_088FA3EC, Word);
SHAPE36(0x088FB24Cu, func_088FB24C, Word);
SHAPE36(0x089033B0u, func_089033B0, Word);
SHAPE36(0x088FD980u, func_088FD980, Word);
SHAPE36(0x088FDB00u, func_088FDB00, Word);
SHAPE36(0x088FDB2Cu, func_088FDB2C, Word);
SHAPE36(0x08900E48u, func_08900E48, Word);
SHAPE36(0x08900F54u, func_08900F54, Word);
SHAPE36(0x08907D30u, func_08907D30, Word);
SHAPE36(0x089097F0u, func_089097F0, Word);
SHAPE36(0x0890B5C8u, func_0890B5C8, Void);
SHAPE36(0x0892607Cu, func_0892607C, Word);
SHAPE36(0x0892FAF4u, func_0892FAF4, Word);
SHAPE36(0x0892FB20u, func_0892FB20, Word);
SHAPE36(0x08956508u, func_08956508, Word);
SHAPE36(0x089612E4u, func_089612E4, Word);
SHAPE36(0x08984178u, func_08984178, Void);
SHAPE36(0x089841A4u, func_089841A4, Void);
SHAPE36(0x089916A4u, func_089916A4, Void);
SHAPE36(0x08A4CE88u, func_08A4CE88, Void);
SHAPE36(0x08A4D6C8u, func_08A4D6C8, Void);
SHAPE36(0x08A4D6F4u, func_08A4D6F4, Void);
SHAPE36(0x08AA2FE4u, func_08AA2FE4, Void);
SHAPE36(0x08AA6124u, func_08AA6124, Word);
SHAPE36(0x08ABA75Cu, func_08ABA75C, Word);
SHAPE36(0x08AD97A4u, func_08AD97A4, Word);
SHAPE36(0x08AE2298u, func_08AE2298, Word);
SHAPE36(0x08AE22C0u, func_08AE22C0, Word);
SHAPE36(0x08B49660u, func_08B49660, Word);
SHAPE36(0x08AE95E0u, func_08AE95E0, Word);
SHAPE36(0x08AE9608u, func_08AE9608, Word);
SHAPE36(0x08AF2A48u, func_08AF2A48, Void);
SHAPE36(0x08B0B08Cu, func_08B0B08C, Void);
SHAPE36(0x08B0B0B4u, func_08B0B0B4, Void);
SHAPE36(0x08B15894u, func_08B15894, Void);
SHAPE36(0x08B15BB4u, func_08B15BB4, Void);
SHAPE36(0x08B1A864u, func_08B1A864, Word);
SHAPE36(0x08B2A9A4u, func_08B2A9A4, Word);
SHAPE36(0x08B35DB4u, func_08B35DB4, Word);
SHAPE36(0x08B4A598u, func_08B4A598, Void);
SHAPE36(0x08B4A5C0u, func_08B4A5C0, Void);
SHAPE36(0x08B84B0Cu, func_08B84B0C, Float);
SHAPE36(0x08B84B34u, func_08B84B34, Float);
SHAPE36(0x08B8EC84u, func_08B8EC84, Void);
SHAPE36(0x08C73010u, func_08C73010, Word);
SHAPE36(0x08C73070u, func_08C73070, Word);
SHAPE36(0x08C73790u, func_08C73790, Void);
