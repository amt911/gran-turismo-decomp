// Structured rewrites of functions from 08B011F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08AF.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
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
static u32 element_at_624(Game &game, u32 table, s32 selector) {
    if (selector < 0) return 0u;
    return word(game, table) + static_cast<u32>(selector) * 84u;
}

// Copies `count` words from `from` to `to`, a word at a time.
static void copy_words_624(Game &game, u32 to, u32 from, u32 count = 0x15u) {
    for (u32 index = 0u; index < count; ++index) put(game, to + index * 4u, word(game, from + index * 4u));
}

} // namespace

} // namespace st_08B011F0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B011F0;

// First node of the container a1's 84-byte table (index halfword at a0 + 4) whose byte +0x50 equals a2 and bytes +0x4C,
// +0x4D, +0x4E, +0x4F equal a3, t0, t1, t2 (a3 and t1 signed); walks the signed next halfword at node + 0x52. 0 when none.
GT_FUNCTION(0x08B011F0u, find_node_by_keys, Word, (Game &game, Ptr<Object_08B011F0> holder, Ptr<Object_08AFD994_1> container, u32 key0, u32 key1, u32 key2, u32 key3, u32 key4)) {
    GT_FRAME(0x30u);
    const Ptr<Object_089AFA10_2> table = address_of(container->node_array);
    s32 index = s16(holder->index);
    Ptr<Object_08B011F0_result> node = 0u;
    while (index >= 0) {
        node = table->begin + static_cast<u32>(index) * 84u;
        if (node == 0u) break;
        if (node->key0 == key0 && u32(node->outer) == key1 && u32(node->part) == key2 &&
            u32(node->key3) == key3 && u32(node->key4) == key4) {
            break;
        }
        index = node->f52;
        node = 0u;
    }
    return node;
}

// a0 = object, a1 = value: stores the value in a local, asks 0x08C47338 for a replacement of the word pair at a0 + 0x38
// (word +0x38, word +0x3C, &local) and, when the answer differs from word +0x3C, calls 0x08C471AC(a0 + 0x38, answer).
GT_FUNCTION(0x08B015D4u, remove_value_from_queue, Word, (Game &game, Ptr<Object_08B015D4> self, u32 value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local, 0u);
    const Ptr<Object_08C471AC> member = address_of(self->f38);
    local = value;
    const Ptr<Object_08C471AC_1> answer = find_word_in_range(game, self->f38.f0, self->f38.end, address_of(local));
    if (self->f38.end != answer) return erase_word_and_return_position(game, member, answer);
    return answer;
}

// a0 = container (begin +0x60, end +0x64, capacity +0x68, selector halfword +0x6C, table pointer at +0x74), a1..a3 and
// t0, t1 = the element fields: builds the 0x54-byte template at sp + 0x50 and, with selector -1, appends it to the
// vector (growing through 0x08C47924 when end == capacity); otherwise 0x08C46CB0 picks the destination for the table
// at +0x74 and the template is copied there. v0 = the element's address.
GT_FUNCTION(0x08B01B2Cu, add_element, Word, (Game &game, Ptr<Object_08AFD994_1> self, u32 field_a, u32 field_b, u32 field_c, u32 field_d, u32 field_e)) {
    GT_FRAME(0xD0u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    const Ptr<Object_089AFA10_2> vector = address_of(self->node_array);
    const Ptr<Object_08C46CB0_1> table_member = self + 0x6Cu;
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
        Ptr<Object_08C46F94_1> end = vector->end;
        if (end == vector->capacity) {
            insert_84_byte_element(game, vector, end, element);
            result = vector->end - 0x54u;
        } else {
            if (end != 0u) copy_words_624(game, end, element);
            end = vector->end + 0x54u;
            vector->end = end;
            result = end - 0x54u;
        }
    } else {
        const u32 slot = element_at_624(game, word(game, self + 0x74u), selector);
        const Ptr<Object_08B01B2C_table> table = table_member->table;
        put(game, frame.at(0x4Cu), 0u);
        local_0 = word(game, frame.at(0x40u));
        put(game, frame.at(0x48u), slot);
        put(game, frame.at(0x44u), table);
        local_4 = table;
        local_8 = slot;
        const u32 entry = element_at_624(game, table, selector);
        local_C = 0u;
        put(game, frame.at(0x10u), word(game, frame.at(0x30u)));
        put(game, frame.at(0x14u), table);
        put(game, frame.at(0x18u), entry);
        put(game, frame.at(0x38u), entry);
        put(game, frame.at(0x34u), table);
        put(game, frame.at(0x3Cu), 0u);
        put(game, frame.at(0x1Cu), 0u);
        erase_large_list_node(game, frame.at(0xB0u), table_member, frame.at(0x10u));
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
GT_FUNCTION(0x08B02018u, add_element_to_record, Word,
            (Game &game, Ptr<Object_08AFD994_1> self, Ptr<Object_08B02018_1> record, u32 field_a, u32 field_b, u32 field_c, u32 field_d, u32 field_e)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B02018_result> element = add_element(game, self, field_a, field_b, field_c, field_d, field_e);
    if (element != 0u) {
        element->f52 = record->f4;
        const s32 delta = signed_of(element - self->node_array.begin) >> 2;
        record->f4 = static_cast<u32>(delta) * 0x3CF3CF3Du;
    }
    return element;
}

// a0 = object (its table at +0x60, its base at +0), a1 = index into a 240-byte stride, a2 = an argument passed on,
// a3 = record whose signed halfword at +4 is an index, t0 = object with a vtable: a negative index returns it as v0;
// otherwise walks the record at object[0x60] + 84 * index: when its byte +0x50 is below 3, runs the virtual slot +8
// of t0's table with (t0, object[0] + 240 * a1, a2, record + 0x18, record + 0xC, record) and f12/f13/f14 = the floats
// at record + 0x34 / +0x24 / +0x2C; then follows the signed halfword at record + 0x52, a negative one returning 12 * it.
GT_FUNCTION(0x08B03CE4u, visit_chain_for_element, Word, (Game &game, Ptr<Object_08B03CE4> object, u32 table_index, Ptr<Object_08B03CE4_2> argument_2, Ptr<Object_08B03CE4_3> record, u32 source)) {
    GT_FRAME(0x60u);
    s32 index = record->index;
    if (index < 0) {
        return static_cast<u32>(index);
    }
    const u32 secondary = object->element_base + table_index * 240u;
    Ptr<Object_08B046C0_result> current = object->results + static_cast<u32>(index) * 84u;
    if (current == 0u) {
        return static_cast<u32>(index) * 84u;
    }
    for (;;) {
        if (current->f50 < 3u) {
            call_virtual(game, source, 8u, {source, secondary, argument_2, current + 0x18u, current + 0xCu, current}, {current->f34, current->f24, current->f2C});
        }
        const s32 next = current->next;
        if (next < 0) {
            return static_cast<u32>(next) * 12u;
        }
        current = object->results + static_cast<u32>(next) * 84u;
        if (current == 0u) {
            return static_cast<u32>(next) * 12u;
        }
    }
}

} // namespace gt::game
