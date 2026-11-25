// New batch main 1012 (drafted from tools.disasm, structured C). Draft only: nothing here has been through the
// differential gate yet. Written by hand from the asm; the shapes for the synthetic generator are in
// /home/andres/repos/gt-ops/shapes/shapes_main1012.txt.
// 0x088AA774 is the rework of a draft that mismatched (the render block base is the object's +0xDC, not the
// cleared +0x5C block: every field it wrote landed 0x80 low).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1012 {
namespace {

using namespace gt::game::hot;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what
// the callee does not take stays as the caller had it; v0 / v1 / f0 afterwards are the callee's.
u32 call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
s32 signed_byte(psprecomp::Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }

// The Allegrex `ins` (bit field insert): the low `width` bits of `source` go to bit `at` of `value`.
u32 insert_bits(u32 value, u32 source, unsigned at, unsigned width) {
    const u32 mask = ((1u << width) - 1u) << at;
    return (value & ~mask) | ((source << at) & mask);
}

// 0x088AA774 (a0 = object, a1 = a position vec3, f12-f15 = four scale values): clears the object's 0x280-byte
// render block at +0x5C, then rebuilds the block proper at +0xDC from the record at word[word[a0+0x4C]+0x14]:
// the (at most 127) 4-word points of the record relative to the position (w = 1), the record's three signed row
// counts packed into the bit field word at +0x2D8 (4 bits each at 0, 4, 8 and 12, 16; 5 bits at 20 and 25), the
// second group of rows at +0x1BC (stride 0x10, the fourth float plus 0x08BAE7C8's answer), the byte pairs at
// +0x29C, the two 4-float vectors at +0x27C / +0x28C (relative to the position, w = 1) for 0x08BAE824 at the
// block and at +0x6C, and the object's own defaults (0x80..0x88 from the position, 0x8C/0xA0/0xB4/0xBC = 1/scale,
// 0xC0/0xC4 = 0.5, 0xC8 = 0.05, halfword 0xDA = 1, byte 0x2DC = 1). v0 = 1, or 0 when the object has no record.
void func_088AA774(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x70u);
    const u32 object = ctx.gpr[4];
    const float scale_x = ctx.fpr[12];
    const float scale_y = ctx.fpr[13];
    const float scale_z = ctx.fpr[14];
    const float scale_w = ctx.fpr[15];
    put(rt, frame.at(0x10u), ctx.gpr[5]);
    const u32 holder = word(rt, object + 0x4Cu);
    const u32 data = holder != 0u ? word(rt, holder + 0x14u) : 0u;
    if (data == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    call_set(rt, ctx, 0x08B36018u, {object + 0x5Cu, 0u, 0x280u});

    const u32 position = word(rt, frame.at(0x10u));
    const u32 base = object + 0xDCu;
    const s32 point_count = signed_byte(rt, data);
    for (s32 i = 0; i < point_count; ++i) {
        const u32 source = data + 0x18u * static_cast<u32>(i);
        const u32 into = base + 0x10u * static_cast<u32>(i);
        put_float(rt, into, float_at(rt, source + 4u) - float_at(rt, position));
        put_float(rt, into + 4u, float_at(rt, source + 8u) - float_at(rt, position + 4u));
        put_float(rt, into + 0xCu, 1.0f);
        put_float(rt, into + 8u, float_at(rt, source + 0xCu) - float_at(rt, position + 8u));
    }

    u32 flags = word(rt, base + 0x1FCu);
    flags = insert_bits(flags, static_cast<u32>(point_count), 0u, 4u);
    put(rt, base + 0x1FCu, flags);
    flags = insert_bits(flags, static_cast<u32>(point_count), 4u, 4u);
    put(rt, base + 0x1FCu, flags);
    flags = insert_bits(flags, static_cast<u32>(point_count), 8u, 4u);
    put(rt, base + 0x1FCu, flags);

    const s32 row_count = signed_byte(rt, data + 1u);
    flags = insert_bits(flags, static_cast<u32>(row_count), 12u, 4u);
    if (row_count > 0) {
        for (s32 i = 0;; ++i) {
            const u32 source = data + 0x10u * static_cast<u32>(i);
            const u32 into = base + 0xE0u + 0x10u * static_cast<u32>(i);
            put_float(rt, into, float_at(rt, source + 0x184u));
            put_float(rt, into + 4u, float_at(rt, source + 0x188u));
            put_float(rt, into + 8u, float_at(rt, source + 0x18Cu));
            const float extra = float_at(rt, source + 0x190u);
            const GuestResult result = call_guest(rt, ctx, 0x08BAE7C8u, {into, frame.at(0x10u)}, {});
            put_float(rt, into + 0xCu, extra + result.f0);
            if (!(i + 1 < signed_byte(rt, data + 1u))) break;
        }
        flags = word(rt, base + 0x1FCu);
    } else {
        put(rt, base + 0x1FCu, flags);
    }
    flags = insert_bits(flags, static_cast<u32>(row_count), 16u, 4u);
    put(rt, base + 0x1FCu, flags);

    const s32 pair_count = signed_byte(rt, data + 2u);
    if (pair_count > 0) {
        for (s32 i = 0; i < pair_count; ++i) {
            const u32 offset = 2u * static_cast<u32>(i);
            rt.memory().store8(base + 0x1C0u + offset, rt.memory().load8(data + 0x244u + offset));
            rt.memory().store8(base + 0x1C1u + offset, rt.memory().load8(data + 0x245u + offset));
        }
        flags = word(rt, base + 0x1FCu);
    }
    flags = insert_bits(flags, static_cast<u32>(pair_count), 20u, 5u);
    put(rt, base + 0x1FCu, flags);
    flags = insert_bits(flags, static_cast<u32>(pair_count), 25u, 5u);
    put(rt, base + 0x1FCu, flags);

    put_float(rt, base + 0x1F8u, float_at(rt, data + 0x294u));
    put_float(rt, base + 0x1A0u, float_at(rt, data + 0x27Cu) - float_at(rt, position));
    put_float(rt, base + 0x1A4u, float_at(rt, data + 0x280u) - float_at(rt, position + 4u));
    put_float(rt, base + 0x1ACu, 1.0f);
    put_float(rt, base + 0x1A8u, float_at(rt, data + 0x284u) - float_at(rt, position + 8u));
    put_float(rt, base + 0x1B0u, float_at(rt, data + 0x288u) - float_at(rt, position));
    put_float(rt, base + 0x1B4u, float_at(rt, data + 0x28Cu) - float_at(rt, position + 4u));
    put_float(rt, base + 0x1BCu, 1.0f);
    put_float(rt, base + 0x1B8u, float_at(rt, data + 0x290u) - float_at(rt, position + 8u));
    call_set(rt, ctx, 0x08BAE824u, {object + 0x5Cu, base + 0x1A0u});
    call_set(rt, ctx, 0x08BAE824u, {object + 0x6Cu, base + 0x1B0u});
    put_float(rt, object + 0x7Cu, float_at(rt, base + 0x1F8u));
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(0u), 0u);
    call_set(rt, ctx, 0x08BAE7A0u, {object + 0x80u, frame.at(8u), frame.at(4u), frame.at(0u)});

    const u32 vector = word(rt, frame.at(0x10u));
    put_float(rt, object + 0xC4u, 0.5f);
    put_float(rt, object + 0xC8u, std::bit_cast<float>(0x3D4CCCCDu));  // 0.05
    put_float(rt, object + 0xC0u, 0.5f);
    rt.memory().store16(object + 0xDAu, 1u);
    put_float(rt, object + 0xB4u, 1.0f / scale_w);
    put_float(rt, object + 0xBCu, 1.0f / scale_x);
    put_float(rt, object + 0x8Cu, 1.0f / scale_y);
    put_float(rt, object + 0xA0u, 1.0f / scale_z);
    put_float(rt, object + 0x80u, float_at(rt, vector));
    put_float(rt, object + 0x84u, float_at(rt, vector + 4u));
    rt.memory().store8(object + 0x2DCu, 1u);
    put_float(rt, object + 0x88u, float_at(rt, vector + 8u));
    ctx.gpr[2] = 1u;
}

// 0x08B43014 (a0 = object, a1/a2 = two values, a3 = fp, t0-t3 = a flag, two masks, a value and a third mask):
// adds this object to the keyed table at +0x454 of itself: it walks the object's three virtual entry points (+0x90
// twice, always re-read from the vtable), reads the 16-bit pair at +0 / +0x28 of the 0x60-byte node 0x08B2CB18 hands
// it, calls 0x08B3E45C with the 0xC-byte node and 0x08B42E74 with the halves (stack argument -1), then inserts the
// 0xC-byte node under key s7: the occupancy byte at +0x400, the node word at +0 and the key at +0x200 of the table,
// with the node's +4 / +8 doubly linked to the nearest occupied slots below and above, and finally frees the
// 0x08B42204 lock. v0 = s7 (the 0x08B42204 answer), or -1 when either the first virtual or 0x08B42204 answers
// negative.

} // namespace

} // namespace new_batch_main_1012
} // namespace gt::game

#define NEW1012(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1012::name, gt::ReturnKind::kind)
NEW1012(0x088AA774u, func_088AA774, Word);
