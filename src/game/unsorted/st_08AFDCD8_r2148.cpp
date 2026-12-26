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

