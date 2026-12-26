// Structured rewrites of functions from 08AFDCD8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AFDCD8_r2148 {

using namespace gt::game::structured;

// For an enabled self (half +0xE2 bit 0, word +0xD0 not negative) whose plane (+0x20.., 1.0) lies at or below the float +0x20
// of self->+0xD8, builds a record (0x08BAC230, 0x08C45F58) whose negated plane goes into a frame vector and whose distance
// 0x08BBBEC4 adds to the fourth float. For each 16-byte item of each 0x200-byte group at owner +0x80 (owner +0x7E groups;
// count = word +0x1FC bits 8-11) whose 0x08C46364 distance from the plane vector is negative, 0x08B01D1C(a, &out, 0, b,
// group, item, record, -1) makes an object (+0x30 = -distance, +0x24/+0x28 = half sums of owner +0x68/+0x64 with self
// +0xC4/+0xC0, +0x2C = owner +0x6C x self +0xC8). A null object returns (out != 0); at the end out gets bit 0 on its half and
// 0x08B012D8(out, a) runs. Returns (out != 0).
void func_08AFE0C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first_argument = argument(ctx, 1);
    const u32 second_argument = argument(ctx, 2);
    GuestFrame frame(ctx, 0xD0u);
    put(rt, frame.at(0x80u), first_argument);
    put(rt, frame.at(0x84u), second_argument);
    if ((u16_at(rt, self + 0xE2u) & 1u) == 0u || s32_at(rt, self + 0xD0u) < 0) {
        give(ctx, 0u);
        return;
    }
    const u32 bounds = self + 0x20u;
    const u32 origin = self + 0xB0u;
    put_float(rt, frame.at(0x40u), float_at(rt, bounds));
    put_float(rt, frame.at(0x44u), float_at(rt, bounds + 4u));
    put_float(rt, frame.at(0x48u), float_at(rt, bounds + 8u));
    put_float(rt, frame.at(0x4Cu), 1.0f);
    const float plane_distance = call_float(rt, ctx, 0x08C46364u, {origin, frame.at(0x40u)});
    if (float_at(rt, word(rt, self + 0xD8u) + 0x20u) < plane_distance) {
        give(ctx, 0u);
        return;
    }
    const u32 source = call(rt, ctx, 0x08BAC230u, {self});
    put(rt, frame.at(0x18u), source);
    call_full(rt, ctx, 0x08C45F58u, {frame.at(0x18u), origin});
    const u32 record = given(ctx);
    const u32 record_extra = given_high(ctx);
    const u32 plane_vector = frame.at(0x50u);
    const u32 plane = frame.at(0x60u);
    put(rt, frame.at(0x74u), record_extra);
    put(rt, frame.at(0x30u), record_extra);
    put(rt, frame.at(0x70u), record);
    put(rt, frame.at(0x2Cu), record);
    const u32 normal = word(rt, record);
    put_float(rt, plane, -float_at(rt, normal));
    put_float(rt, plane + 4u, -float_at(rt, normal + 4u));
    put_float(rt, plane + 8u, -float_at(rt, normal + 8u));
    put_float(rt, plane + 0xCu, float_at(rt, normal + 0xCu));
    call(rt, ctx, 0x08C4624Cu, {plane_vector, plane, record_extra});
    put_float(rt, plane, float_at(rt, origin));
    put_float(rt, plane + 4u, float_at(rt, origin + 4u));
    put_float(rt, plane + 8u, float_at(rt, origin + 8u));
    put(rt, frame.at(0x14u), origin);
    const float base_offset = float_at(rt, frame.at(0x5Cu));
    const float box_distance = call_float(rt, ctx, 0x08BBBEC4u, {plane, bounds});
    const float offset = base_offset + box_distance;
    u32 owner = word(rt, self + 0xD8u);
    put(rt, frame.at(0x1Cu), 0u);
    put_float(rt, frame.at(0x5Cu), offset);
    const u32 cursor = frame.at(0x20u);
    if (u16_at(rt, owner + 0x7Eu) != 0u) {
        u32 group_index = 0u;
        u32 group_offset = 0x80u;
        do {
            const u32 group = owner + group_offset;
            const u32 end = group + bit_field(word(rt, group + 0x1FCu), 8u, 4u) * 16u;
            put(rt, cursor, group);
            if (end != group) {
                u32 item_index = 0u;
                do {
                    const u32 item = call(rt, ctx, 0x08C45D84u, {cursor});
                    const float distance = call_float(rt, ctx, 0x08C46364u, {item, plane_vector});
                    if (distance < 0.0f) {
                        const u32 entry = call(rt, ctx, 0x08C45D7Cu, {cursor});
                        call_full(rt, ctx, 0x08BAE278u, {self, entry});
                        const u32 pair = given(ctx);
                        const u32 pair_extra = given_high(ctx);
                        put(rt, frame.at(0x74u), pair_extra);
                        put(rt, frame.at(0x28u), pair_extra);
                        put(rt, frame.at(0x70u), pair);
                        put(rt, frame.at(0x24u), pair);
                        call(rt, ctx, 0x08BAC284u, {plane, pair, pair_extra});
                        put_float(rt, frame.at(0x34u), float_at(rt, origin));
                        put_float(rt, frame.at(0x38u), float_at(rt, origin + 4u));
                        put_float(rt, frame.at(0x3Cu), float_at(rt, origin + 8u));
                        put(rt, frame.at(0xCu), frame.at(0x34u));
                        put(rt, frame.at(0x10u), origin);
                        put(rt, frame.at(0u), 0u);
                        put(rt, frame.at(4u), 0u);
                        put(rt, frame.at(8u), plane);
                        const u32 object = call(rt, ctx, 0x08B01D1Cu,
                                                {word(rt, frame.at(0x80u)), frame.at(0x1Cu), 0u, word(rt, frame.at(0x84u)), group_index, item_index,
                                                 plane, 0xFFFFFFFFu});
                        if (object == 0u) {
                            give(ctx, word(rt, frame.at(0x1Cu)) != 0u ? 1u : 0u);
                            return;
                        }
                        put_float(rt, object + 0x30u, -distance);
                        const u32 body = word(rt, self + 0xD8u);
                        put_float(rt, object + 0x24u, psp_mul(float_at(rt, body + 0x68u) + float_at(rt, self + 0xC4u), 0.5f));
                        put_float(rt, object + 0x28u, psp_mul(float_at(rt, body + 0x64u) + float_at(rt, self + 0xC0u), 0.5f));
                        const u32 body_again = word(rt, self + 0xD8u);
                        put_float(rt, object + 0x2Cu, psp_mul(float_at(rt, body_again + 0x6Cu), float_at(rt, self + 0xC8u)));
                    }
                    ++item_index;
                    put(rt, cursor, word(rt, cursor) + 0x10u);
                } while (word(rt, cursor) != end);
            }
            owner = word(rt, self + 0xD8u);
            ++group_index;
            group_offset += 0x200u;
        } while (static_cast<s32>(group_index) < static_cast<s32>(u16_at(rt, owner + 0x7Eu)));
    }
    const u32 out = word(rt, frame.at(0x1Cu));
    if (out != 0u) {
        put16(rt, out, u16_at(rt, out) | 1u);
        call(rt, ctx, 0x08B012D8u, {word(rt, frame.at(0x1Cu)), word(rt, frame.at(0x80u))});
    }
    give(ctx, word(rt, frame.at(0x1Cu)) != 0u ? 1u : 0u);
}

} // namespace st_08AFDCD8_r2148
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AFDCD8_r2148;

// For each enabled pair of the slot block at other+0xD8, builds the geometry record via 0x08B01F0C and fills its
// mid-point/scale fields. a0 = object, a1..a3 = arguments, t0 = table, t1 = argument, t2 = other, t3 = argument;
// stack: +0x160 = slot index, +0x164 = result word, +0x168 = mask. Returns the stack word at 0x164.
GT_FUNCTION(0x08AFDCD8u, func_08AFDCD8, Word,
            (Game &game, u32 object, u32 first_value, u32 second_value, u32 slot_number, u32 table, u32 fifth_value, u32 other, u32 last_value)) {
    Frame frame(game, 0x160u);
    const u32 slot_index = word(game, frame.at(0x160u));
    const u32 result_word = frame.at(0x164u);
    const u32 mask = word(game, frame.at(0x168u));
    const u32 slot = word(game, other + 0xD8u) + slot_index * 0x200u + 0x80u;
    const u32 object_slot = word(game, object + 0xD8u) + slot_number * 0x200u + 0x80u;
    const u32 count = bit_field(word(game, slot + 0x1FCu), 25, 5);
    put(game, frame.at(0x110u), slot_number);
    put(game, frame.at(0x108u), first_value);
    put(game, frame.at(0x104u), object_slot);
    put(game, frame.at(0x10Cu), second_value);
    put(game, frame.at(0x114u), fifth_value);
    put(game, frame.at(0x118u), last_value);
    if (count != 0u) {
        u32 entries = slot + 0x1C0u;
        // The count is read again after every pair: the calls may change it.
        for (u32 pair = 0u; pair < bit_field(word(game, slot + 0x1FCu), 25, 5); ++pair, entries += 2u) {
            const u32 first_index = u8_at(game, entries);
            const u32 second_index = u8_at(game, entries + 1u);
            if (((1u << (first_index & 31u)) & mask) != 0u) continue;
            if ((mask & (1u << (second_index & 31u))) != 0u) continue;
            const u32 first_vector = table + (first_index << 4);
            const u32 second_vector = table + (second_index << 4);
            const u64 segment = func_08C45F44(game, second_vector, first_vector);
            put(game, frame.at(0x1Cu), frame.at(0x60u));
            put(game, frame.at(0x60u), static_cast<u32>(segment));
            put(game, frame.at(0x64u), static_cast<u32>(segment >> 32));
            put(game, frame.at(0xF0u), static_cast<u32>(segment));
            put(game, frame.at(0xF4u), static_cast<u32>(segment >> 32));
            func_08C46658(game, frame.at(0xD4u), static_cast<u32>(segment), static_cast<u32>(segment >> 32));
            put_float(game, frame.at(0x80u), float_at(game, frame.at(0xD4u)));
            put_float(game, frame.at(0x84u), float_at(game, frame.at(0xD8u)));
            put_float(game, frame.at(0x88u), float_at(game, frame.at(0xDCu)));
            if (func_08B032A8(game, word(game, frame.at(0x104u)), first_vector, frame.at(0x80u), frame.at(0x20u), frame.at(0x24u)) == 0u)
                continue;
            put_float(game, frame.at(0x74u), float_at(game, first_vector));
            put_float(game, frame.at(0x78u), float_at(game, first_vector + 4u));
            put_float(game, frame.at(0x7Cu), float_at(game, first_vector + 8u));
            put(game, frame.at(0x18u), first_vector);
            const u32 hit = func_08B036F8(game, word(game, frame.at(0x104u)), word(game, frame.at(0x114u)), frame.at(0x74u), frame.at(0x80u), frame.at(0x28u), frame.at(0x8Cu), frame.at(0x2Cu));
            put(game, frame.at(0x100u), hit);
            if (static_cast<s32>(hit) < 0) continue;
            if (float_at(game, frame.at(0x2Cu)) < float_at(game, frame.at(0x20u)))
                put(game, frame.at(0x2Cu), word(game, frame.at(0x20u)));
            if (float_at(game, frame.at(0x24u)) < float_at(game, frame.at(0x2Cu)))
                put(game, frame.at(0x2Cu), word(game, frame.at(0x24u)));
            put(game, frame.at(0x14u), first_vector);
            const float parameter = float_at(game, frame.at(0x2Cu));
            const u64 point = func_08C45EA8(game, frame.at(0x80u), parameter);
            put(game, frame.at(0x48u), static_cast<u32>(point));
            put(game, frame.at(0x4Cu), static_cast<u32>(point >> 32));
            put(game, frame.at(0xF0u), static_cast<u32>(point));
            put(game, frame.at(0xF4u), static_cast<u32>(point >> 32));
            const u64 shifted = func_08C46048(game, frame.at(0x14u), frame.at(0x48u));
            put(game, frame.at(0x50u), static_cast<u32>(shifted));
            put(game, frame.at(0x54u), static_cast<u32>(shifted >> 32));
            put(game, frame.at(0xF0u), static_cast<u32>(shifted));
            put(game, frame.at(0xF4u), static_cast<u32>(shifted >> 32));
            const u64 node = func_08C45F30(game, object, frame.at(0x50u));
            put(game, frame.at(0x58u), static_cast<u32>(node));
            put(game, frame.at(0x5Cu), static_cast<u32>(node >> 32));
            put(game, frame.at(0xF0u), static_cast<u32>(node));
            put(game, frame.at(0xF4u), static_cast<u32>(node >> 32));
            const u32 position = word(game, word(game, static_cast<u32>(node >> 32)));
            put_float(game, frame.at(0xC8u), float_at(game, position));
            put_float(game, frame.at(0xCCu), float_at(game, position + 4u));
            put_float(game, frame.at(0xD0u), float_at(game, position + 8u));
            const u32 extent = word(game, static_cast<u32>(node >> 32) + 4u);
            func_08BBBECC(game, frame.at(0xD4u), word(game, extent), extent + 4u);
            func_08BAE2FC(game, frame.at(0xBCu), frame.at(0xC8u), frame.at(0xD4u));
            func_08BAC284(game, frame.at(0x98u), word(game, frame.at(0x58u)), frame.at(0xBCu));
            const u64 basis = func_08BDCCB8(game, frame.at(0x98u), object + 0x20u);
            put(game, frame.at(0x40u), static_cast<u32>(basis));
            put(game, frame.at(0x44u), static_cast<u32>(basis >> 32));
            put(game, frame.at(0xF0u), static_cast<u32>(basis));
            put(game, frame.at(0xF4u), static_cast<u32>(basis >> 32));
            func_08BAE2FC(game, frame.at(0xA4u), static_cast<u32>(basis), static_cast<u32>(basis >> 32));
            const u64 world = func_08BAE278(game, object, frame.at(0x8Cu));
            put(game, frame.at(0x3Cu), static_cast<u32>(world >> 32));
            put(game, frame.at(0x38u), static_cast<u32>(world));
            put(game, frame.at(0xF4u), static_cast<u32>(world >> 32));
            put(game, frame.at(0xF0u), static_cast<u32>(world));
            const u32 placed = func_08BAE28C(game, frame.at(0x38u));
            put(game, frame.at(0x10u), placed);
            func_08BAC284(game, frame.at(0xD4u), word(game, placed), word(game, placed + 4u));
            func_08BAE364(game, frame.at(0xB0u), frame.at(0xD4u));
            const u64 other_basis = func_08BAC270(game, frame.at(0xA4u), other + 0x20u);
            put(game, frame.at(0x30u), static_cast<u32>(other_basis));
            put(game, frame.at(0x34u), static_cast<u32>(other_basis >> 32));
            put(game, frame.at(0xF0u), static_cast<u32>(other_basis));
            put(game, frame.at(0xF4u), static_cast<u32>(other_basis >> 32));
            func_08BAC428(game, frame.at(0x68u), static_cast<u32>(other_basis), static_cast<u32>(other_basis >> 32));
            put(game, frame.at(0u), word(game, frame.at(0x160u)));
            put(game, frame.at(8u), frame.at(0x68u));
            put(game, frame.at(4u), pair);
            put(game, frame.at(0xCu), frame.at(0xB0u));
            const u32 record = func_08B01F0C(game, word(game, frame.at(0x108u)), result_word, 2u, word(game, frame.at(0x10Cu)), word(game, frame.at(0x110u)), word(game, frame.at(0x100u)), frame.at(0x98u), word(game, frame.at(0x118u)));
            if (record == 0u) break;
            put_float(game, record + 0x30u, float_at(game, frame.at(0x28u)));
            const float half = 0.5f;
            const u32 mine = word(game, object + 0xD8u);
            const u32 theirs = word(game, other + 0xD8u);
            const float sum_a = float_at(game, mine + 0x68u) + float_at(game, theirs + 0x68u);
            const float sum_b = float_at(game, mine + 0x64u) + float_at(game, theirs + 0x64u);
            put_float(game, record + 0x24u, sum_a * half);
            put_float(game, record + 0x28u, sum_b * half);
            const u32 mine2 = word(game, object + 0xD8u);
            const u32 theirs2 = word(game, other + 0xD8u);
            put_float(game, record + 0x2Cu, psp_mul(float_at(game, mine2 + 0x6Cu), float_at(game, theirs2 + 0x6Cu)));
        }
    }
    return word(game, result_word);
}

// a1 and a2 are records (halfword at +2): passes the first as the fifth argument and, when a1's halfword shifted left 18 is below a2's,
// swaps a1 and a2, then jumps to 0x08B02D8C. Equal pointers return a1 at once.
GT_FUNCTION(0x08B02F64u, func_08B02F64, Word, (Game &game, u32 a0, u32 first, u32 second, u32 a3, u32, u32 a5, u32 a6, u32 a7)) {
    if (first == second) {
        return first;
    }
    const s32 first_value = static_cast<s32>(u16_at(game, first + 2u) << 18);
    const s32 second_value = static_cast<s32>(u16_at(game, second + 2u) << 18);
    if (first_value < second_value) {
        return func_08B02D8C(game, a0, second, first, a3, first, a5, a6, a7);
    } else {
        return func_08B02D8C(game, a0, first, second, a3, first, a5, a6, a7);
    }
}

} // namespace gt::game

GT_DECOMP(0x08AFE0C4u, gt::game::st_08AFDCD8_r2148::func_08AFE0C4, gt::ReturnKind::Word);
