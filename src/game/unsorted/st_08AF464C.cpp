// Structured rewrites of functions from 08AF464C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AF464C {

using namespace gt::game::structured;

// Calls 0x08AF6D14(self); if it returns non-zero, tail-calls 0x08AF7504(self) after closing the frame, otherwise
// returns that result (v0 from the first call).
void func_08AF75A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 holds = call(rt, ctx, 0x08AF6D14u, {self});
    give(ctx, holds);
    if (holds != 0u) {
        tail_call(ctx, 0x08AF7504u, {self});
    }
}

// When +0x34 of the object is set, gets a [begin, end) range of 8-byte entries from 0x08AF9DF0(object, a3, a2, a3) and
// calls 0x08AFA208(object, a1, low byte of a2, entry +4, t0) on each.
void func_08AFA2BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    const u32 selector = argument(ctx, 2);
    const u32 key = argument(ctx, 3);
    const u32 extra = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    if (word(rt, object + 0x34u) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u64 range = call_wide(rt, ctx, 0x08AF9DF0u, {object, key, selector, key});
    const u32 end = static_cast<u32>(range >> 32);
    put(rt, frame.at(0x10u), static_cast<u32>(range));
    put(rt, frame.at(0x14u), end);
    put(rt, frame.at(0u), static_cast<u32>(range));
    put(rt, frame.at(4u), end);
    for (u32 entry = static_cast<u32>(range); entry != end; entry += 8u) {
        call(rt, ctx, 0x08AFA208u, {object, target, selector & 0xFFu, word(rt, entry + 4u), extra});
    }
}

// For each enabled pair of the slot block at other+0xD8, builds the geometry record via 0x08B01F0C and fills its
// mid-point/scale fields. a0 = object, a1..a3 = arguments, t0 = table, t1 = argument, t2 = other, t3 = argument;
// stack: +0x160 = slot index, +0x164 = result word, +0x168 = mask. Returns the stack word at 0x164.
void func_08AFDCD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    const u32 arg2 = argument(ctx, 2);
    const u32 arg3 = argument(ctx, 3);
    const u32 table = argument(ctx, 4);
    const u32 arg5 = argument(ctx, 5);
    const u32 other = argument(ctx, 6);
    const u32 arg7 = argument(ctx, 7);
    GuestFrame frame(ctx, 0x160u);
    const u32 slot_index = word(rt, frame.at(0x160u));
    const u32 result_word = frame.at(0x164u);
    const u32 mask = word(rt, frame.at(0x168u));
    const u32 slot = word(rt, other + 0xD8u) + slot_index * 0x200u + 0x80u;
    const u32 object_slot = word(rt, object + 0xD8u) + arg3 * 0x200u + 0x80u;
    const u32 count = bit_field(word(rt, slot + 0x1FCu), 25, 5);
    put(rt, frame.at(0x110u), arg3);
    put(rt, frame.at(0x108u), arg1);
    put(rt, frame.at(0x104u), object_slot);
    put(rt, frame.at(0x10Cu), arg2);
    put(rt, frame.at(0x114u), arg5);
    put(rt, frame.at(0x118u), arg7);
    if (static_cast<s32>(count) > 0) {
        u32 entries = slot + 0x1C0u;
        for (u32 pair = 0u; pair < count; ++pair, entries += 2u) {
            const u32 first_index = u8_at(rt, entries);
            const u32 second_index = u8_at(rt, entries + 1u);
            if (((1u << (first_index & 31u)) & mask) != 0u) continue;
            if ((mask & (1u << (second_index & 31u))) != 0u) continue;
            const u32 first_vector = table + (first_index << 4);
            const u32 second_vector = table + (second_index << 4);
            const GuestResult segment = call_full(rt, ctx, 0x08C45F44u, {second_vector, first_vector});
            put(rt, frame.at(0x1Cu), frame.at(0x60u));
            put(rt, frame.at(0x60u), segment.v0);
            put(rt, frame.at(0x64u), segment.v1);
            put(rt, frame.at(0xF0u), segment.v0);
            put(rt, frame.at(0xF4u), segment.v1);
            call(rt, ctx, 0x08C46658u, {frame.at(0xD4u), segment.v0, segment.v1, frame.at(0x60u)});
            put_float(rt, frame.at(0x80u), float_at(rt, frame.at(0xD4u)));
            put_float(rt, frame.at(0x84u), float_at(rt, frame.at(0xD8u)));
            put_float(rt, frame.at(0x88u), float_at(rt, frame.at(0xDCu)));
            if (call(rt, ctx, 0x08B032A8u,
                     {object_slot, first_vector, frame.at(0x80u), frame.at(0x20u), frame.at(0x24u)}) == 0u)
                continue;
            put_float(rt, frame.at(0x74u), float_at(rt, first_vector));
            put_float(rt, frame.at(0x78u), float_at(rt, first_vector + 4u));
            put_float(rt, frame.at(0x7Cu), float_at(rt, first_vector + 8u));
            put(rt, frame.at(0x18u), first_vector);
            const u32 hit = call(rt, ctx, 0x08B036F8u,
                                 {object_slot, arg5, frame.at(0x74u), frame.at(0x80u),
                                  frame.at(0x28u), frame.at(0x8Cu), frame.at(0x2Cu)});
            put(rt, frame.at(0x100u), hit);
            if (static_cast<s32>(hit) < 0) continue;
            if (float_at(rt, frame.at(0x2Cu)) < float_at(rt, frame.at(0x20u)))
                put(rt, frame.at(0x2Cu), word(rt, frame.at(0x20u)));
            if (float_at(rt, frame.at(0x24u)) < float_at(rt, frame.at(0x2Cu)))
                put(rt, frame.at(0x2Cu), word(rt, frame.at(0x24u)));
            put(rt, frame.at(0x14u), first_vector);
            const float parameter = float_at(rt, frame.at(0x2Cu));
            const GuestResult point = call_full(rt, ctx, 0x08C45EA8u, {frame.at(0x80u)}, {parameter});
            put(rt, frame.at(0x48u), point.v0);
            put(rt, frame.at(0x4Cu), point.v1);
            put(rt, frame.at(0xF0u), point.v0);
            put(rt, frame.at(0xF4u), point.v1);
            const GuestResult shifted = call_full(rt, ctx, 0x08C46048u, {frame.at(0x14u), frame.at(0x48u)});
            put(rt, frame.at(0x50u), shifted.v0);
            put(rt, frame.at(0x54u), shifted.v1);
            put(rt, frame.at(0xF0u), shifted.v0);
            put(rt, frame.at(0xF4u), shifted.v1);
            const GuestResult node = call_full(rt, ctx, 0x08C45F30u, {object, frame.at(0x50u)});
            put(rt, frame.at(0x58u), node.v0);
            put(rt, frame.at(0x5Cu), node.v1);
            put(rt, frame.at(0xF0u), node.v0);
            put(rt, frame.at(0xF4u), node.v1);
            const u32 position = word(rt, word(rt, node.v1));
            put_float(rt, frame.at(0xC8u), float_at(rt, position));
            put_float(rt, frame.at(0xCCu), float_at(rt, position + 4u));
            put_float(rt, frame.at(0xD0u), float_at(rt, position + 8u));
            const u32 extent = word(rt, node.v1 + 4u);
            call(rt, ctx, 0x08BBBECCu, {frame.at(0xD4u), word(rt, extent), extent + 4u});
            call(rt, ctx, 0x08BAE2FCu, {frame.at(0xBCu), frame.at(0xC8u), frame.at(0xD4u)});
            call(rt, ctx, 0x08BAC284u, {frame.at(0x98u), word(rt, frame.at(0x58u)), frame.at(0xBCu)});
            const GuestResult basis = call_full(rt, ctx, 0x08BDCCB8u, {frame.at(0x98u), object + 0x20u});
            put(rt, frame.at(0x40u), basis.v0);
            put(rt, frame.at(0x44u), basis.v1);
            put(rt, frame.at(0xF0u), basis.v0);
            put(rt, frame.at(0xF4u), basis.v1);
            call(rt, ctx, 0x08BAE2FCu, {frame.at(0xA4u), basis.v0, basis.v1});
            const GuestResult world = call_full(rt, ctx, 0x08BAE278u, {object, frame.at(0x8Cu)});
            put(rt, frame.at(0x3Cu), world.v1);
            put(rt, frame.at(0x38u), world.v0);
            put(rt, frame.at(0xF4u), world.v1);
            put(rt, frame.at(0xF0u), world.v0);
            const u32 placed = call(rt, ctx, 0x08BAE28Cu, {frame.at(0x38u)});
            put(rt, frame.at(0x10u), placed);
            call(rt, ctx, 0x08BAC284u, {frame.at(0xD4u), word(rt, placed), word(rt, placed + 4u)});
            call(rt, ctx, 0x08BAE364u, {frame.at(0xB0u), frame.at(0xD4u)});
            const GuestResult other_basis = call_full(rt, ctx, 0x08BAC270u, {frame.at(0xA4u), other + 0x20u});
            put(rt, frame.at(0x30u), other_basis.v0);
            put(rt, frame.at(0x34u), other_basis.v1);
            put(rt, frame.at(0xF0u), other_basis.v0);
            put(rt, frame.at(0xF4u), other_basis.v1);
            call(rt, ctx, 0x08BAC428u, {frame.at(0x68u), other_basis.v0, other_basis.v1});
            put(rt, frame.at(0u), slot_index);
            put(rt, frame.at(8u), frame.at(0x68u));
            put(rt, frame.at(4u), pair);
            put(rt, frame.at(0xCu), frame.at(0xB0u));
            const u32 record = call(rt, ctx, 0x08B01F0Cu,
                                    {arg1, result_word, 2u, arg2, arg3, hit, frame.at(0x98u), arg7});
            if (record == 0u) break;
            put_float(rt, record + 0x30u, float_at(rt, frame.at(0x28u)));
            const float half = 0.5f;
            const u32 mine = word(rt, object + 0xD8u);
            const u32 theirs = word(rt, other + 0xD8u);
            const float sum_a = float_at(rt, mine + 0x68u) + float_at(rt, theirs + 0x68u);
            const float sum_b = float_at(rt, mine + 0x64u) + float_at(rt, theirs + 0x64u);
            put_float(rt, record + 0x24u, sum_a * half);
            put_float(rt, record + 0x28u, sum_b * half);
            const u32 mine2 = word(rt, object + 0xD8u);
            const u32 theirs2 = word(rt, other + 0xD8u);
            put_float(rt, record + 0x2Cu, float_at(rt, mine2 + 0x6Cu) * float_at(rt, theirs2 + 0x6Cu));
        }
    }
    give(ctx, word(rt, result_word));
}

} // namespace st_08AF464C
} // namespace gt::game

GT_DECOMP(0x08AF75A0u, gt::game::st_08AF464C::func_08AF75A0, gt::ReturnKind::Word);
GT_DECOMP(0x08AFA2BCu, gt::game::st_08AF464C::func_08AFA2BC, gt::ReturnKind::Word);
GT_DECOMP(0x08AFDCD8u, gt::game::st_08AF464C::func_08AFDCD8, gt::ReturnKind::Word);
