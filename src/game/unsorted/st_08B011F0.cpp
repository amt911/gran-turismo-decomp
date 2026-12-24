// Structured rewrites of functions from 08B011F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B011F0 {

using namespace gt::game::structured;

namespace {

// The element of the 84-byte table at `table` selected by the signed halfword `selector`, or null when it is negative.
static u32 element_at_624(Runtime &rt, u32 table, s32 selector) {
    if (selector < 0) return 0u;
    return word(rt, table) + static_cast<u32>(selector) * 84u;
}

// Copies `count` words from `from` to `to`, a word at a time.
static void copy_words_624(Runtime &rt, u32 to, u32 from, u32 count = 0x15u) {
    for (u32 index = 0u; index < count; ++index) put(rt, to + index * 4u, word(rt, from + index * 4u));
}

} // namespace

// First node of the container a1's 84-byte table (index halfword at a0 + 4) whose byte +0x50 equals a2 and bytes +0x4C,
// +0x4D, +0x4E, +0x4F equal a3, t0, t1, t2 (a3 and t1 signed); walks the signed next halfword at node + 0x52. 0 when none.
void func_08B011F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 container = argument(ctx, 1);
    const u32 key0 = argument(ctx, 2);
    const u32 key1 = argument(ctx, 3);
    const u32 key2 = argument(ctx, 4);
    const u32 key3 = argument(ctx, 5);
    const u32 key4 = argument(ctx, 6);
    GuestFrame frame(ctx, 0x30u);
    const u32 table = container + 0x60u;
    s32 index = s16_at(rt, holder + 4u);
    u32 node = 0u;
    while (index >= 0) {
        node = word(rt, table) + static_cast<u32>(index) * 84u;
        if (node == 0u) break;
        if (u8_at(rt, node + 0x50u) == key0 && u8_at(rt, node + 0x4Cu) == key1 && u8_at(rt, node + 0x4Du) == key2 &&
            u8_at(rt, node + 0x4Eu) == key3 && u8_at(rt, node + 0x4Fu) == key4) {
            break;
        }
        index = s16_at(rt, node + 0x52u);
        node = 0u;
    }
    give(ctx, node);
}

// a0 = object, a1 = value: stores the value in a local, asks 0x08C47338 for a replacement of the word pair at a0 + 0x38
// (word +0x38, word +0x3C, &local) and, when the answer differs from word +0x3C, calls 0x08C471AC(a0 + 0x38, answer).
void func_08B015D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 local = frame.at(0u);
    const u32 member = self + 0x38u;
    put(rt, local, value);
    const u32 answer = call(rt, ctx, 0x08C47338u, {word(rt, self + 0x38u), word(rt, self + 0x3Cu), local});
    if (word(rt, self + 0x3Cu) != answer) call(rt, ctx, 0x08C471ACu, {member, answer, local});
}

// a0 = container (begin +0x60, end +0x64, capacity +0x68, selector halfword +0x6C, table pointer at +0x74), a1..a3 and
// t0, t1 = the element fields: builds the 0x54-byte template at sp + 0x50 and, with selector -1, appends it to the
// vector (growing through 0x08C47924 when end == capacity); otherwise 0x08C46CB0 picks the destination for the table
// at +0x74 and the template is copied there. v0 = the element's address.
void func_08B01B2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 field_a = argument(ctx, 1);
    const u32 field_b = argument(ctx, 2);
    const u32 field_c = argument(ctx, 3);
    const u32 field_d = argument(ctx, 4);
    const u32 field_e = argument(ctx, 5);
    GuestFrame frame(ctx, 0xD0u);
    const u32 vector = self + 0x60u;
    const u32 table_member = self + 0x6Cu;
    const u32 element = frame.at(0x50u);
    const s32 selector = s16_at(rt, self + 0x6Cu);

    put16(rt, frame.at(0xA2u), 0xFFFFFFFFu);
    put8(rt, frame.at(0x9Cu), field_b);
    put8(rt, frame.at(0x9Du), field_c);
    put8(rt, frame.at(0x9Eu), field_d);
    put8(rt, frame.at(0x9Fu), field_e);
    put8(rt, frame.at(0xA0u), field_a);
    put(rt, frame.at(0x98u), 0u);
    put(rt, frame.at(0x94u), 0u);
    put(rt, frame.at(0x90u), 0u);
    put(rt, frame.at(0x8Cu), 0u);
    put(rt, frame.at(0x88u), 0u);
    put(rt, frame.at(0x84u), 0u);

    u32 result;
    if (selector == -1) {
        u32 end = word(rt, vector + 4u);
        if (end == word(rt, vector + 8u)) {
            call(rt, ctx, 0x08C47924u, {vector, end, element});
            result = word(rt, vector + 4u) - 0x54u;
        } else {
            if (end != 0u) copy_words_624(rt, end, element);
            end = word(rt, vector + 4u) + 0x54u;
            put(rt, vector + 4u, end);
            result = end - 0x54u;
        }
    } else {
        const u32 slot = element_at_624(rt, word(rt, self + 0x74u), selector);
        const u32 table = word(rt, table_member + 8u);
        put(rt, frame.at(0x4Cu), 0u);
        put(rt, frame.at(0x00u), word(rt, frame.at(0x40u)));
        put(rt, frame.at(0x48u), slot);
        put(rt, frame.at(0x44u), table);
        put(rt, frame.at(0x04u), table);
        put(rt, frame.at(0x08u), slot);
        const u32 entry = element_at_624(rt, table, selector);
        put(rt, frame.at(0x0Cu), 0u);
        put(rt, frame.at(0x10u), word(rt, frame.at(0x30u)));
        put(rt, frame.at(0x14u), table);
        put(rt, frame.at(0x18u), entry);
        put(rt, frame.at(0x38u), entry);
        put(rt, frame.at(0x34u), table);
        put(rt, frame.at(0x3Cu), 0u);
        put(rt, frame.at(0x1Cu), 0u);
        call(rt, ctx, 0x08C46CB0u, {frame.at(0xB0u), table_member, frame.at(0x10u)});
        put(rt, frame.at(0x20u), word(rt, frame.at(0xB0u)));
        put(rt, frame.at(0x24u), word(rt, frame.at(0xB4u)));
        put(rt, frame.at(0x28u), word(rt, frame.at(0xB8u)));
        put(rt, frame.at(0x2Cu), word(rt, frame.at(0xBCu)));
        copy_words_624(rt, slot, element);
        result = slot;
    }
    give(ctx, result);
}

// a0 = container, a1 = record, a2..t2 = the element fields: appends the element through 0x08B01B2C and, when one was
// made, copies the record's halfword +4 into it at +0x52 and stores its index (word +0x60 of the container to the
// element over 84, signed shift by 2, times 0x3CF3CF3D) back in the record at +4. v0 = the element.
void func_08B02018(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 field_a = argument(ctx, 2);
    const u32 field_b = argument(ctx, 3);
    const u32 field_c = argument(ctx, 4);
    const u32 field_d = argument(ctx, 5);
    const u32 field_e = argument(ctx, 6);
    GuestFrame frame(ctx, 0x10u);
    const u32 element = call(rt, ctx, 0x08B01B2Cu, {self, field_a, field_b, field_c, field_d, field_e});
    if (element != 0u) {
        put16(rt, element + 0x52u, u16_at(rt, record + 4u));
        const s32 delta = signed_of(element - word(rt, self + 0x60u)) >> 2;
        put16(rt, record + 4u, static_cast<u32>(delta) * 0x3CF3CF3Du);
    }
    give(ctx, element);
}

// a0 = object (its table at +0x60, its base at +0), a1 = index into a 240-byte stride, a2 = an argument passed on,
// a3 = record whose signed halfword at +4 is an index, t0 = object with a vtable: a negative index returns it as v0;
// otherwise walks the record at object[0x60] + 84 * index: when its byte +0x50 is below 3, runs the virtual slot +8
// of t0's table with (t0, object[0] + 240 * a1, a2, record + 0x18, record + 0xC, record) and f12/f13/f14 = the floats
// at record + 0x34 / +0x24 / +0x2C; then follows the signed halfword at record + 0x52, a negative one returning 12 * it.
void func_08B03CE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 table_index = argument(ctx, 1);
    const u32 argument_2 = argument(ctx, 2);
    const u32 record = argument(ctx, 3);
    const u32 source = argument(ctx, 4);
    GuestFrame frame(ctx, 0x60u);
    s32 index = s16_at(rt, record + 4u);
    if (index < 0) {
        give(ctx, static_cast<u32>(index));
        return;
    }
    const u32 secondary = word(rt, object) + table_index * 240u;
    u32 current = word(rt, object + 0x60u) + static_cast<u32>(index) * 84u;
    if (current == 0u) {
        give(ctx, static_cast<u32>(index) * 84u);
        return;
    }
    for (;;) {
        if (u8_at(rt, current + 0x50u) < 3u) {
            call_virtual(rt, ctx, source, 8u,
                         {source, secondary, argument_2, current + 0x18u, current + 0xCu, current},
                         {float_at(rt, current + 0x34u), float_at(rt, current + 0x24u), float_at(rt, current + 0x2Cu)});
        }
        const s32 next = s16_at(rt, current + 0x52u);
        if (next < 0) {
            give(ctx, static_cast<u32>(next) * 12u);
            return;
        }
        current = word(rt, object + 0x60u) + static_cast<u32>(next) * 84u;
        if (current == 0u) {
            give(ctx, static_cast<u32>(next) * 12u);
            return;
        }
    }
}

} // namespace st_08B011F0
} // namespace gt::game

GT_DECOMP(0x08B011F0u, gt::game::st_08B011F0::func_08B011F0, gt::ReturnKind::Word);
GT_DECOMP(0x08B015D4u, gt::game::st_08B011F0::func_08B015D4, gt::ReturnKind::Word);
GT_DECOMP(0x08B01B2Cu, gt::game::st_08B011F0::func_08B01B2C, gt::ReturnKind::Word);
GT_DECOMP(0x08B02018u, gt::game::st_08B011F0::func_08B02018, gt::ReturnKind::Word);
GT_DECOMP(0x08B03CE4u, gt::game::st_08B011F0::func_08B03CE4, gt::ReturnKind::Word);
