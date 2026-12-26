// Structured rewrites of functions from 08B011F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B0.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08B011F0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B011F0;

// First node of the container a1's 84-byte table (index halfword at a0 + 4) whose byte +0x50 equals a2 and bytes +0x4C,
// +0x4D, +0x4E, +0x4F equal a3, t0, t1, t2 (a3 and t1 signed); walks the signed next halfword at node + 0x52. 0 when none.
GT_FUNCTION(0x08B011F0u, func_08B011F0, Word, (Game &game, u32 holder, u32 container, u32 key0, u32 key1, u32 key2, u32 key3, u32 key4)) {
    Frame frame(game, 0x30u);
    const u32 table = container + 0x60u;
    s32 index = s16_at(game, holder + 4u);
    u32 node = 0u;
    while (index >= 0) {
        node = word(game, table) + static_cast<u32>(index) * 84u;
        if (node == 0u) break;
        if (u8_at(game, node + 0x50u) == key0 && u8_at(game, node + 0x4Cu) == key1 && u8_at(game, node + 0x4Du) == key2 &&
            u8_at(game, node + 0x4Eu) == key3 && u8_at(game, node + 0x4Fu) == key4) {
            break;
        }
        index = s16_at(game, node + 0x52u);
        node = 0u;
    }
    return node;
}

// a0 = object, a1 = value: stores the value in a local, asks 0x08C47338 for a replacement of the word pair at a0 + 0x38
// (word +0x38, word +0x3C, &local) and, when the answer differs from word +0x3C, calls 0x08C471AC(a0 + 0x38, answer).
GT_FUNCTION(0x08B015D4u, func_08B015D4, Word, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    const u32 member = self + 0x38u;
    put(game, local, value);
    const u32 answer = func_08C47338(game, word(game, self + 0x38u), word(game, self + 0x3Cu), local);
    if (word(game, self + 0x3Cu) != answer) return func_08C471AC(game, member, answer);
    return answer;
}

// a0 = container (begin +0x60, end +0x64, capacity +0x68, selector halfword +0x6C, table pointer at +0x74), a1..a3 and
// t0, t1 = the element fields: builds the 0x54-byte template at sp + 0x50 and, with selector -1, appends it to the
// vector (growing through 0x08C47924 when end == capacity); otherwise 0x08C46CB0 picks the destination for the table
// at +0x74 and the template is copied there. v0 = the element's address.
GT_FUNCTION(0x08B01B2Cu, func_08B01B2C, Word, (Game &game, u32 self, u32 field_a, u32 field_b, u32 field_c, u32 field_d, u32 field_e)) {
    Frame frame(game, 0xD0u);
    const u32 vector = self + 0x60u;
    const u32 table_member = self + 0x6Cu;
    const u32 element = frame.at(0x50u);
    const s32 selector = s16_at(game, self + 0x6Cu);

    put16(game, frame.at(0xA2u), 0xFFFFFFFFu);
    put8(game, frame.at(0x9Cu), field_b);
    put8(game, frame.at(0x9Du), field_c);
    put8(game, frame.at(0x9Eu), field_d);
    put8(game, frame.at(0x9Fu), field_e);
    put8(game, frame.at(0xA0u), field_a);
    put(game, frame.at(0x98u), 0u);
    put(game, frame.at(0x94u), 0u);
    put(game, frame.at(0x90u), 0u);
    put(game, frame.at(0x8Cu), 0u);
    put(game, frame.at(0x88u), 0u);
    put(game, frame.at(0x84u), 0u);

    u32 result;
    if (selector == -1) {
        u32 end = word(game, vector + 4u);
        if (end == word(game, vector + 8u)) {
            func_08C47924(game, vector, end, element);
            result = word(game, vector + 4u) - 0x54u;
        } else {
            if (end != 0u) copy_words_624(game, end, element);
            end = word(game, vector + 4u) + 0x54u;
            put(game, vector + 4u, end);
            result = end - 0x54u;
        }
    } else {
        const u32 slot = element_at_624(game, word(game, self + 0x74u), selector);
        const u32 table = word(game, table_member + 8u);
        put(game, frame.at(0x4Cu), 0u);
        put(game, frame.at(0x00u), word(game, frame.at(0x40u)));
        put(game, frame.at(0x48u), slot);
        put(game, frame.at(0x44u), table);
        put(game, frame.at(0x04u), table);
        put(game, frame.at(0x08u), slot);
        const u32 entry = element_at_624(game, table, selector);
        put(game, frame.at(0x0Cu), 0u);
        put(game, frame.at(0x10u), word(game, frame.at(0x30u)));
        put(game, frame.at(0x14u), table);
        put(game, frame.at(0x18u), entry);
        put(game, frame.at(0x38u), entry);
        put(game, frame.at(0x34u), table);
        put(game, frame.at(0x3Cu), 0u);
        put(game, frame.at(0x1Cu), 0u);
        func_08C46CB0(game, frame.at(0xB0u), table_member, frame.at(0x10u));
        put(game, frame.at(0x20u), word(game, frame.at(0xB0u)));
        put(game, frame.at(0x24u), word(game, frame.at(0xB4u)));
        put(game, frame.at(0x28u), word(game, frame.at(0xB8u)));
        put(game, frame.at(0x2Cu), word(game, frame.at(0xBCu)));
        copy_words_624(game, slot, element);
        result = slot;
    }
    return result;
}

// a0 = container, a1 = record, a2..t2 = the element fields: appends the element through 0x08B01B2C and, when one was
// made, copies the record's halfword +4 into it at +0x52 and stores its index (word +0x60 of the container to the
// element over 84, signed shift by 2, times 0x3CF3CF3D) back in the record at +4. v0 = the element.
GT_FUNCTION(0x08B02018u, func_08B02018, Word,
            (Game &game, u32 self, u32 record, u32 field_a, u32 field_b, u32 field_c, u32 field_d, u32 field_e)) {
    Frame frame(game, 0x10u);
    const u32 element = func_08B01B2C(game, self, field_a, field_b, field_c, field_d, field_e);
    if (element != 0u) {
        put16(game, element + 0x52u, u16_at(game, record + 4u));
        const s32 delta = signed_of(element - word(game, self + 0x60u)) >> 2;
        put16(game, record + 4u, static_cast<u32>(delta) * 0x3CF3CF3Du);
    }
    return element;
}

// a0 = object (its table at +0x60, its base at +0), a1 = index into a 240-byte stride, a2 = an argument passed on,
// a3 = record whose signed halfword at +4 is an index, t0 = object with a vtable: a negative index returns it as v0;
// otherwise walks the record at object[0x60] + 84 * index: when its byte +0x50 is below 3, runs the virtual slot +8
// of t0's table with (t0, object[0] + 240 * a1, a2, record + 0x18, record + 0xC, record) and f12/f13/f14 = the floats
// at record + 0x34 / +0x24 / +0x2C; then follows the signed halfword at record + 0x52, a negative one returning 12 * it.
GT_FUNCTION(0x08B03CE4u, func_08B03CE4, Word, (Game &game, u32 object, u32 table_index, u32 argument_2, u32 record, u32 source)) {
    Frame frame(game, 0x60u);
    s32 index = s16_at(game, record + 4u);
    if (index < 0) {
        return static_cast<u32>(index);
    }
    const u32 secondary = word(game, object) + table_index * 240u;
    u32 current = word(game, object + 0x60u) + static_cast<u32>(index) * 84u;
    if (current == 0u) {
        return static_cast<u32>(index) * 84u;
    }
    for (;;) {
        if (u8_at(game, current + 0x50u) < 3u) {
            call_virtual(game, source, 8u, {source, secondary, argument_2, current + 0x18u, current + 0xCu, current}, {float_at(game, current + 0x34u), float_at(game, current + 0x24u), float_at(game, current + 0x2Cu)});
        }
        const s32 next = s16_at(game, current + 0x52u);
        if (next < 0) {
            return static_cast<u32>(next) * 12u;
        }
        current = word(game, object + 0x60u) + static_cast<u32>(next) * 84u;
        if (current == 0u) {
            return static_cast<u32>(next) * 12u;
        }
    }
}

} // namespace gt::game
