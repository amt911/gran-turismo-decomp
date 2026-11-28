// Main-session batch 980: functions the earlier seeds drafted and the gate refused (a register or a memory word differed,
// or the run faulted), re-read from tools.disasm and fixed where the old draft diverged. Structured C, hand-written.
// Shapes for the synthetic generator: /home/andres/repos/gt-ops/shapes/shapes_main980.txt.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_980 {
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
GuestResult call_with_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                             std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }
void put8(Runtime &rt, u32 a, u32 v) { rt.memory().store8(a, static_cast<std::uint8_t>(v)); }
void put16(Runtime &rt, u32 a, u32 v) { rt.memory().store16(a, static_cast<std::uint16_t>(v)); }
u32 byte_at(Runtime &rt, u32 a) { return rt.memory().load8(a); }
u32 half_at(Runtime &rt, u32 a) { return rt.memory().load16(a); }
u32 fbits(float f) { return std::bit_cast<u32>(f); }
float ffrom(u32 bits) { return std::bit_cast<float>(bits); }

// 0x088BDA50: the object's period (virtual slot +0x14), the phase wrapped back into [0, period) by repeated subtraction,
// then a 2-word container built over `self` (slot 6) is walked: the first element whose +0x14 float exceeds the wrapped
// phase gives the insertion point, and the larger of the two neighbours' answers is the result (float, $f0 on every path).
void func_088BDA50(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg1 = ctx.gpr[5];
    const u32 arg2 = ctx.gpr[6];
    const u32 arg3 = ctx.gpr[7];
    float phase = ctx.fpr[12];
    GuestFrame frame(ctx, 0x40u);
    const float period = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x14u), {self}, {}).f0;
    float best = 0.0f;
    if (period <= 0.0f) {  // bc1t on c.le.s: the same early answer, best stays 0.0f
        ctx.fpr[0] = best;
        return;
    }
    if (period < phase) {
        do {
            phase -= period;
        } while (period < phase);
    } else if (phase < 0.0f) {
        do {
            phase += period;
        } while (phase < 0.0f);
    }
    call(rt, ctx, 0x088C50B8u, {frame.at(0), self, 6u});
    const s32 count = static_cast<s32>(word(rt, frame.at(0)));
    s32 index = count;
    if (count > 0) {
        for (s32 i = 0; i != count; ++i) {
            const u32 element = call(rt, ctx, 0x088C50C4u, {frame.at(0), static_cast<u32>(i)});
            if (phase < float_at(rt, element + 0x14u)) {
                index = i;
                break;
            }
        }
    }
    s32 wrapped = index + count - 1;
    while (wrapped >= count) wrapped -= count;
    const s32 center = static_cast<s32>(call(rt, ctx, 0x088C52A0u, {frame.at(0), static_cast<u32>(wrapped)}));
    s32 next = center + 1;
    if (next < count) next -= count;
    const u32 other = call(rt, ctx, 0x088C5324u, {frame.at(0), static_cast<u32>(next)});
    const float step = float_at(rt, word(rt, arg3) + 0x1360u);
    const u32 first = call(rt, ctx, 0x088C50C4u, {frame.at(0), static_cast<u32>(center)});
    best = call_with_floats(rt, ctx, 0x088BD8F8u, {first, arg1, arg3, arg2}, {step}).f0;
    const u32 second = call(rt, ctx, 0x088C50C4u, {frame.at(0), other});
    const float other_value = call_with_floats(rt, ctx, 0x088BD8F8u, {second, arg1, arg3, arg2}, {step}).f0;
    if (best < other_value) best = other_value;
    ctx.fpr[0] = best;
}

// 0x0890F664: two counts (the object's slot +8 and a helper over a1), the smaller one bounds a walk over the object's
// slot +0xC children; each child answers through slots +0x24 / +0x10 / +0x14 / +0x18 and the results go into a1 + 0x80.

// 0x088F05BC: refuses until the seven pointers at +4..+0x1C, the flag byte at +0x24 and the word at +0xE8 are all set;
// then walks the index pairs at +0xDC..+0xE4 twice, once to hand each table record (84 bytes) to 0x088F187C and once to
// expand it through 0x088F13A4 (count) / 0x088EFD54 (per entry).
void func_088F05BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    const u32 first = word(rt, self + 4u);
    if (first == 0u) return;
    if (word(rt, self + 8u) == 0u) return;
    if (word(rt, self + 0xCu) == 0u) return;
    if (word(rt, self + 0x10u) == 0u) return;
    if (word(rt, self + 0x14u) == 0u) return;
    if (word(rt, self + 0x18u) == 0u) return;
    if (word(rt, self + 0x1Cu) == 0u) return;
    if (byte_at(rt, self + 0x24u) == 0u) return;
    if (word(rt, self + 0xE8u) == 0u) return;
    if (call(rt, ctx, 0x088D9CCCu, {first}) != 0u) return;
    if (call(rt, ctx, 0x088DAA84u, {first}) == 0u) return;
    for (u32 pair = word(rt, self + 0xDCu); pair != word(rt, self + 0xE4u); pair += 2u) {
        const u32 index = static_cast<u32>(signed_half(rt, pair));
        const u32 record = word(rt, word(rt, self + 0xCCu)) + 84u * index;
        call(rt, ctx, 0x088F187Cu, {record, self + 4u, index});
    }
    u32 pair = word(rt, self + 0xDCu);
    if (pair == word(rt, self + 0xE4u)) return;
    do {
        const u32 index = static_cast<u32>(signed_half(rt, pair));
        const u32 record = word(rt, word(rt, self + 0xCCu)) + 84u * index;
        const u32 flag = static_cast<u32>(signed_byte(rt, word(rt, self + 0xD4u) + index));
        const u32 entries = call(rt, ctx, 0x088F13A4u, {record, self + 4u, index, flag});
        if (entries != 0u) {
            for (u32 i = 0; i != entries; ++i) {
                const u32 at = word(rt, word(rt, self + 0xCCu)) + 84u * index + 4u + 8u * i;
                call(rt, ctx, 0x088EFD54u, {self, word(rt, at + 4u), word(rt, at), index});
            }
        }
        const u32 end = word(rt, self + 0xE4u);
        pair += 2u;
        if (pair == end) break;
    } while (true);
}

// 0x08B05DC4: four sub-objects at +0, +0xC, +0x18, +0x24 get their element at index a1+6 / a2+2 (a2 is also stored at
// +0x30). Each one either shifts in place (index inside the block count, stride 112 / 24 / 4 / 2) or grows through the
// append helpers, and the halves at sp+2 / sp+4 / sp+0 are the empties handed to the append paths.

// 0x0880DE48: takes a 0x3C-byte record (copied out of a caller-provided block through 0x08B10170) and, unless the first
// word is set, converts two ints to float, asks 0x08B67C24 for a sin/cos pair at the angle at +0x74, and writes the 3x3
// basis at this+0x248 (the +0x18 / +0x1C entries are the 0.5-scaled integer centres minus the rotated ones).
void func_0880DE48(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg1 = ctx.gpr[5];
    GuestFrame frame(ctx, 0x130u);
    call(rt, ctx, 0x08B10170u, {frame.at(0xC0), arg1, frame.at(0x50), 0x38u, 1u});
    for (u32 i = 0; i < 0x3Cu; ++i) {
        put8(rt, frame.at(0x10) + i, byte_at(rt, frame.at(0xC0) + i));
    }
    if (word(rt, frame.at(0x10)) != 0u) return;
    const u32 block = word(rt, self + 0x98u);
    call(rt, ctx, 0x0896A35Cu, {block, 0u, 0u, frame.at(8), 0u});
    call(rt, ctx, 0x0896A35Cu, {word(rt, self + 0x98u), 0u, 0u, 0u, frame.at(8)});
    const float f24 = static_cast<float>(word(rt, frame.at(0x60)));
    const float f23 = static_cast<float>(word(rt, frame.at(0x64)));
    const float f21 = float_at(rt, frame.at(0x68));
    const float f22 = float_at(rt, frame.at(0x6Cu));
    const float f20 = float_at(rt, frame.at(0x70));
    call_with_floats(rt, ctx, 0x08B67C24u, {frame.at(0), frame.at(4)},
                     {psp_mul(float_at(rt, frame.at(0x74)), ffrom(0x3C8EFA35u))});
    const float s = float_at(rt, frame.at(0));
    const float c = float_at(rt, frame.at(4));
    const float half = 0.5f;
    const float c2 = psp_mul(f20, c);
    const float s2 = psp_mul(f20, s);
    const float d1 = psp_mul(f22, c2);
    const float d2 = psp_mul(f21, s2);
    const float d3 = psp_mul(f22, s2);
    const float d4 = psp_mul(f21, c2);
    const float row = d2 + d1;
    const float col_x = psp_mul(f24, half) - (d4 - d3);
    const float col_y = psp_mul(f23, half) - row;
    const u32 matrix = self + 0x248u;
    put_float(rt, matrix + 0x00u, c2);
    put_float(rt, matrix + 0x04u, s2);
    put(rt, matrix + 0x08u, 0u);
    put_float(rt, matrix + 0x0Cu, -s2);
    put_float(rt, matrix + 0x10u, c2);
    put(rt, matrix + 0x14u, 0u);
    put_float(rt, matrix + 0x18u, col_x);
    put_float(rt, matrix + 0x1Cu, col_y);
    put(rt, matrix + 0x20u, 0u);
}

// 0x0882F7A0: builds a counted thing from a1 (0x088297A8/0x088294D0) and the record at a3; the flags for the first
// three block members (a3 + 4 / + 8 / + 0xC, asked through vtable slot +0x3C, only when a2 reaches 2 / 3 / 4) become
// a2-a4 of 0x08861CB0, and the handle from a3's first member becomes its a1. Then the result is handed back through the
// caller's a0 (via 0x08A97A6C/0x08A5BAD8) and the temporaries are released.
void func_0882F7A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 arg1 = ctx.gpr[5];
    const s32 count = static_cast<s32>(ctx.gpr[6]);
    const u32 record = ctx.gpr[7];
    GuestFrame frame(ctx, 0x40u);
    u32 flag1 = 0;
    u32 flag2 = 0;
    u32 flag3 = 0;
    if (count <= 0) return;
    if (count >= 2) {
        const u32 member = word(rt, record + 4u);
        if (member == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9A2B4u});
        flag1 = call_indirect(rt, ctx, word(rt, word(rt, member) + 0x3Cu), {member}) != 0u ? 1u : 0u;
    }
    if (count >= 3) {
        const u32 member = word(rt, record + 8u);
        if (member == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9A2B4u});
        flag2 = call_indirect(rt, ctx, word(rt, word(rt, member) + 0x3Cu), {member}) != 0u ? 1u : 0u;
    }
    if (count >= 4) {
        const u32 member = word(rt, record + 0xCu);
        if (member == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9A2B4u});
        flag3 = call_indirect(rt, ctx, word(rt, word(rt, member) + 0x3Cu), {member}) != 0u ? 1u : 0u;
    }
    const u32 temporary = frame.at(8);
    call(rt, ctx, 0x088297A8u, {temporary, arg1});
    const u32 element = word(rt, temporary);
    if (element == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9A2F8u});
    const u32 value = call(rt, ctx, 0x088294D0u, {element});
    call(rt, ctx, 0x08A5B9ECu, {temporary});
    u32 handle = 0;
    u32 made = 0;
    if (word(rt, record) != 0u) {
        call(rt, ctx, 0x08847008u, {frame.at(0), record});
        const u32 scratch = word(rt, frame.at(0));
        if (scratch == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9A30Cu});
        handle = call(rt, ctx, 0x08846E50u, {scratch});
        made = 1;
    }
    const u32 result = call(rt, ctx, 0x08861CB0u, {value, handle, flag1, flag2, flag3, 0u});
    const u32 holder = frame.at(4);
    call(rt, ctx, 0x08A97A6Cu, {holder, result});
    if (out != holder) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, holder)});
    call(rt, ctx, 0x08A5B9ECu, {holder});
    if (made != 0u) call(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
}

// 0x0888AD94: records slot a1 of the 168-byte table at a0+0x12B8 from the object a2. When a2's flag byte at +0x12 is
// clear the slot count is its byte at +0x13 (and fewer than 2 skips everything); each entry compares the table's +0x28
// value against the object's, and a mismatch of the ordering flag at a0+0x1C35 copies the object's links. Then 16 words
// at +0x28 are summed into the 64-bit total at +0x20 (+0x24) and the record's 16-byte head is copied with the count,
// mark and index bytes rewritten. v0 ends as the object's byte at +0x10 (1 on the early skip).
void func_0888AD94(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 object = ctx.gpr[6];
    GuestFrame frame(ctx, 0x40u);
    const u32 flagged = byte_at(rt, object + 0x12u);
    if (flagged == 0u && signed_half(rt, object + 0x14u) < 2) {
        ctx.gpr[2] = 1u;
        return;
    }
    const u32 record = self + 168u * index + 0x12B8u;
    const u32 slot = byte_at(rt, object + 0x13u);
    put8(rt, frame.at(0), slot);
    const s32 entries = flagged != 0u ? 0x10 : static_cast<s32>(slot);
    if (entries > 0) {
        for (s32 i = 0; i != entries; ++i) {
            const u32 mine = word(rt, record + 0x28u + 4u * i);
            const u32 other = word(rt, object + 0x28u + 4u * i);
            const bool take = call(rt, ctx, 0x0888A998u, {self, mine}) == 0u ||
                              (other != mine && byte_at(rt, self + 0x1C35u) != (other < mine ? 1u : 0u));
            if (take) {
                const u32 link = word(rt, object + 0x18u);
                const u32 link2 = word(rt, object + 0x1Cu);
                put(rt, record + 0x28u + 4u * i, other);
                put(rt, record + 0x68u + 4u * i, word(rt, object + 0x68u + 4u * i));
                put(rt, record + 0x18u, link);
                put(rt, record + 0x1Cu, link2);
            }
        }
    }
    u32 low = 0;
    u32 high = 0;
    put(rt, record + 0x20u, 0u);
    put(rt, record + 0x24u, 0u);
    for (u32 i = 0; i < 16u; ++i) {
        const u32 value = word(rt, record + 0x28u + 4u * i);
        if (call(rt, ctx, 0x0888A998u, {self, value}) == 0u) break;
        const u32 next = low + value;
        high = high + (next < low ? 1u : 0u);
        low = next;
        put(rt, record + 0x20u, low);
        put(rt, record + 0x24u, high);
    }
    for (u32 i = 0; i < 16u; ++i) put8(rt, record + i, byte_at(rt, object + i));
    put8(rt, record + 0x11u, 1u);
    put8(rt, record + 0x12u, 1u);
    put8(rt, record + 0x13u, slot);
    put8(rt, record + 0x10u, byte_at(rt, object + 0x10u));
    put16(rt, record + 0x14u, 0u);
    ctx.gpr[2] = byte_at(rt, object + 0x10u);
}

// 0x089A9E58: a ribbon edge. With a positive radius the perpendicular of the segment a1[0..3] (half the radius scaled by
// the length) offsets both control points into a 4-point left strip while the 4 right points are the cap pairs at a2;
// a non-positive radius makes the 2-point variant from a1 only. Either way the strips go to the object's slot +0x10C.

// 0x088CBC70: a two-way entry point on (a0, a1). (1, 0xFFFF) initialises the four 0xB60-byte blocks at 0x08CE6E10; they
// hold a table at +0x38 (0x24 records of 9 zeroed words) and one at +0x640 (0x24 records of six zeroed words, a 1.0 and a
// zero); (0, 0xFFFF) tears the same four blocks down. Every other combination only answers 0xFFFF (the init path 0x08CE9B90).
void func_088CBC70(Runtime &rt, AllegrexContext &ctx) {
    const u32 selector = ctx.gpr[4];
    const u32 code = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    if (selector == 1u) {
        if (code != 0xFFFFu) {
            ctx.gpr[2] = 0xFFFFu;
            return;
        }
        for (u32 block = 0; block < 4u; ++block) {
            const u32 base = 0x08CE6E10u + 0xB60u * block;
            const u32 words = 0x08CE6E38u + 0xB60u * block;
            call(rt, ctx, 0x08B28DCCu, {base});
            put8(rt, words, 0u);
            put(rt, words + 4u, 0xFFFFFFFFu);
            put(rt, words + 8u, 0xFFFFFFFFu);
            put(rt, words + 0x5D8u, 2u);
            put_float(rt, words + 0x5DCu, ffrom(0x3ECCCCCDu));
            put(rt, words + 0x5CCu, 0u);
            put(rt, words + 0x5D4u, 0u);
            put(rt, words + 0x5C8u, 0u);
            put(rt, words + 0x5D0u, 0u);
            put_float(rt, words + 0x5E0u, 4.0f);
            put(rt, words + 0x5E4u, 0u);
            put(rt, words + 0x5E8u, 0u);
            put8(rt, words + 0x60Cu, 0u);
            put8(rt, words + 0x60Du, 0u);
            put(rt, words + 0x610u, 0u);
            put(rt, words + 0x614u, 0u);
            for (u32 i = 0; i < 0x24u; ++i) {
                const u32 at = base + 0x28u * i;
                put(rt, at + 0x38u, 0u);
                put(rt, at + 0x3Cu, 0u);
                put(rt, at + 0x40u, 0u);
                put(rt, at + 0x44u, 0u);
                put(rt, at + 0x48u, 0u);
                put(rt, at + 0x4Cu, 0u);
                put(rt, at + 0x50u, 0u);
                put(rt, at + 0x54u, 0u);
                put(rt, at + 0x58u, 0u);
            }
            for (u32 i = 0; i < 0x24u; ++i) {
                const u32 at = base + 0x24u * i;
                put(rt, at + 0x640u, 0u);
                put(rt, at + 0x644u, 0u);
                put(rt, at + 0x648u, 0u);
                put(rt, at + 0x64Cu, 0u);
                put(rt, at + 0x650u, 0u);
                put(rt, at + 0x654u, 0u);
                put_float(rt, at + 0x65Cu, 1.0f);
                put(rt, at + 0x660u, 0u);
                put(rt, at + 0x658u, 0u);
            }
        }
        ctx.gpr[2] = 0x08CE9B90u;
        return;
    }
    if (selector != 0u) {
        ctx.gpr[2] = 0xFFFFu;
        return;
    }
    if (code != 0xFFFFu) {
        ctx.gpr[2] = 0xFFFFu;
        return;
    }
    for (u32 block = 0; block < 4u; ++block) {
        const u32 base = 0x08CE9030u - 0xB60u * block;
        call(rt, ctx, 0x088CBBC8u, {base});
        call(rt, ctx, 0x08B28DC4u, {base});
    }
    ctx.gpr[2] = 0xFFFFu;
}

// 0x088EFA1C: fills this+0x24 with the 0x92-byte block from a2 (or the fixed table at 0x08CDD650 when a2 is null), sets
// the kind bytes at +0xC8..+0xCB, refreshes the pair at +0xB6 (from +0x20) and copies the byte at +0xB7 to +0xC9. Then two
// 24-byte records are built on the stack around the result of 0x08BB8784 (a double word) and 0x08BB8838 is handed the
// iterators of the table at +0xCC.

// 0x08A12C54: constructor. Base at 0x089C1614, vtable 0x08CD0418, sub-objects at +0x10 / +0x5C / +0xA0 / +0x140 /
// +0x178 / +0x200 / +0x240, the zeroed tables at +0x78 / +0x8C / +0x1CC / +0x1E0 and the 1.0 pair at +0x1B0.

// 0x089C8818: merges the two counted blocks held by a1 / a2 into the caller's a0 and returns it. Either block's record
// header (at -0xC) is consulted; the result goes through 0x08B8D96C / 0x08B36170 into the 0x0C..0x2F pair of stack
// records, then 0x08AA43CC / 0x08AA58D4 / 0x08B855E0 manage the temporaries, which are released last.

} // namespace
} // namespace new_batch_main_980
} // namespace gt::game

#define NEW980(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_980::name, gt::ReturnKind::kind)

NEW980(0x088BDA50u, func_088BDA50, Float);
NEW980(0x088F05BCu, func_088F05BC, Void);
NEW980(0x0880DE48u, func_0880DE48, Void);
NEW980(0x0882F7A0u, func_0882F7A0, Void);
NEW980(0x0888AD94u, func_0888AD94, Word);
NEW980(0x088CBC70u, func_088CBC70, Word);
