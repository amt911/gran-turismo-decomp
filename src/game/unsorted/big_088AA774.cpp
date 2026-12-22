// Big function 0x088AA774 (a0 = object, a1 = a position vector, f12..f15 = four scale values). Draft from the equivalence
// fuzzer, re-read against the asm.
//
// Rebuilds the object's render block from the data record at word[word[a0 + 0x4C] + 0x14] (v0 = 0 when either is null).
// The 0x280-byte block at object + 0x5C is cleared; then, with base = object + 0xDC (the original addresses the rest of the
// block from it), the points of the record (count = signed byte at +0, 0x18 bytes each from +4) are written at base + 0x10 * i
// relative to the position (w = 1), the point count and the row counts are packed into the bit field at base + 0x1FC (count at
// bits 0, 4 and 8; the (+1) row count at 12 and 16; the (+2) pair count at 20 and 25), the rows (record + 0x184 + 0x10 * i;
// the fourth float plus 0x08BAE7C8's answer) go to base + 0xE0 + 0x10 * i, the byte pairs (+0x244) to base + 0x1C0, the two
// 4-float vectors to base + 0x1A0 / 0x1B0 for 0x08BAE824, and the object's defaults follow (0x80..0x88 from the position,
// 0xB4, 0xBC, 0x8C, 0xA0 = 1 / f15, 1 / f12, 1 / f13, 1 / f14; 0xC0 / 0xC4 = 0.5, 0xC8 = 0.05, halfword 0xDA = 1, byte
// 0x2DC = 1). v0 = 1. 0x08BAE7C8 is handed the address of the stack slot that holds the position pointer.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088AA774 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

s32 signed_byte_at(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// ins: replaces `size` bits of `target` at `position` with the low bits of `value`.
u32 insert_bits(u32 target, u32 value, unsigned position, unsigned size) {
    const u32 mask = ((1u << size) - 1u) << position;
    return (target & ~mask) | ((value << position) & mask);
}

} // namespace

void func_088AA774(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x70u);
    const u32 object = ctx.gpr[4];
    const float scale_x = ctx.fpr[12];
    const float scale_y = ctx.fpr[13];
    const float scale_z = ctx.fpr[14];
    const float scale_w = ctx.fpr[15];
    const u32 position_slot = frame.at(0x10u);
    put(rt, position_slot, ctx.gpr[5]);
    const u32 record = word(rt, object + 0x4Cu);
    const u32 data = record != 0u ? word(rt, record + 0x14u) : 0u;
    if (record == 0u || data == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 block = object + 0x5Cu;
    call_guest(rt, ctx, 0x08B36018u, {block, 0u, 0x280u});
    const u32 base = object + 0xDCu;
    const u32 position = word(rt, position_slot);
    s32 count = signed_byte_at(rt, data);
    for (s32 index = 0; index < count; ++index) {
        const u32 source = data + 0x18u * static_cast<u32>(index);
        const u32 into = base + 0x10u * static_cast<u32>(index);
        put_float(rt, into, float_at(rt, source + 4u) - float_at(rt, position));
        put_float(rt, into + 4u, float_at(rt, source + 8u) - float_at(rt, position + 4u));
        put_float(rt, into + 0xCu, 1.0f);
        put_float(rt, into + 8u, float_at(rt, source + 0xCu) - float_at(rt, position + 8u));
        count = signed_byte_at(rt, data);
    }
    u32 flags = word(rt, base + 0x1FCu);
    flags = insert_bits(flags, static_cast<u32>(count), 0u, 4u);
    put(rt, base + 0x1FCu, flags);
    flags = insert_bits(flags, static_cast<u32>(signed_byte_at(rt, data)), 4u, 4u);
    put(rt, base + 0x1FCu, flags);
    flags = insert_bits(flags, static_cast<u32>(signed_byte_at(rt, data)), 8u, 4u);
    put(rt, base + 0x1FCu, flags);
    s32 rows = signed_byte_at(rt, data + 1u);
    flags = insert_bits(flags, static_cast<u32>(rows), 12u, 4u);
    if (rows > 0) {
        for (s32 index = 0; index < rows; ++index) {
            const u32 source = data + 0x10u * static_cast<u32>(index);
            const u32 into = base + 0x10u * static_cast<u32>(index);
            put(rt, into + 0xE0u, word(rt, source + 0x184u));
            put(rt, into + 0xE4u, word(rt, source + 0x188u));
            put(rt, into + 0xE8u, word(rt, source + 0x18Cu));
            const float extra = float_at(rt, source + 0x190u);
            const GuestResult answer = call_guest(rt, ctx, 0x08BAE7C8u, {into + 0xE0u, position_slot}, {});
            put_float(rt, into + 0xECu, extra + answer.f0);
            rows = signed_byte_at(rt, data + 1u);
        }
        flags = insert_bits(word(rt, base + 0x1FCu), static_cast<u32>(rows), 12u, 4u);
    }
    put(rt, base + 0x1FCu, flags);
    flags = insert_bits(flags, static_cast<u32>(signed_byte_at(rt, data + 1u)), 16u, 4u);
    put(rt, base + 0x1FCu, flags);
    s32 pairs = signed_byte_at(rt, data + 2u);
    if (pairs > 0) {
        for (s32 index = 0; index < pairs; ++index) {
            const u32 offset = 2u * static_cast<u32>(index);
            rt.memory().store8(base + 0x1C0u + offset, rt.memory().load8(data + 0x244u + offset));
            rt.memory().store8(base + 0x1C1u + offset, rt.memory().load8(data + 0x245u + offset));
            pairs = signed_byte_at(rt, data + 2u);
        }
        flags = word(rt, base + 0x1FCu);
    }
    flags = insert_bits(flags, static_cast<u32>(pairs), 20u, 5u);
    put(rt, base + 0x1FCu, flags);
    flags = insert_bits(flags, static_cast<u32>(signed_byte_at(rt, data + 2u)), 25u, 5u);
    put(rt, base + 0x1FCu, flags);
    put(rt, base + 0x1F8u, word(rt, data + 0x294u));
    put_float(rt, base + 0x1A0u, float_at(rt, data + 0x27Cu) - float_at(rt, position));
    put_float(rt, base + 0x1A4u, float_at(rt, data + 0x280u) - float_at(rt, position + 4u));
    put_float(rt, base + 0x1ACu, 1.0f);
    put_float(rt, base + 0x1A8u, float_at(rt, data + 0x284u) - float_at(rt, position + 8u));
    put_float(rt, base + 0x1B0u, float_at(rt, data + 0x288u) - float_at(rt, position));
    put_float(rt, base + 0x1B4u, float_at(rt, data + 0x28Cu) - float_at(rt, position + 4u));
    put_float(rt, base + 0x1BCu, 1.0f);
    put_float(rt, base + 0x1B8u, float_at(rt, data + 0x290u) - float_at(rt, position + 8u));
    call_guest(rt, ctx, 0x08BAE824u, {block, base + 0x1A0u});
    call_guest(rt, ctx, 0x08BAE824u, {object + 0x6Cu, base + 0x1B0u});
    put(rt, object + 0x7Cu, word(rt, base + 0x1F8u));
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(0u), 0u);
    call_guest(rt, ctx, 0x08BAE7A0u, {object + 0x80u, frame.at(8u), frame.at(4u), frame.at(0u)});
    const u32 vectors = word(rt, position_slot);
    put_float(rt, object + 0xC4u, 0.5f);
    put_float(rt, object + 0xC8u, std::bit_cast<float>(0x3D4CCCCDu));  // 0.05
    put_float(rt, object + 0xC0u, 0.5f);
    rt.memory().store16(object + 0xDAu, 1u);
    put_float(rt, object + 0xB4u, 1.0f / scale_w);
    put_float(rt, object + 0xBCu, 1.0f / scale_x);
    put_float(rt, object + 0x8Cu, 1.0f / scale_y);
    put_float(rt, object + 0xA0u, 1.0f / scale_z);
    put(rt, object + 0x80u, word(rt, vectors));
    put(rt, object + 0x84u, word(rt, vectors + 4u));
    rt.memory().store8(object + 0x2DCu, 1u);
    put(rt, object + 0x88u, word(rt, vectors + 8u));
    ctx.gpr[2] = 1u;
}

} // namespace big_088AA774
} // namespace gt::game

GT_DECOMP(0x088AA774u, gt::game::big_088AA774::func_088AA774, gt::ReturnKind::Word);
