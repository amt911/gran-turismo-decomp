// Structured rewrites of functions from 089B684C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// With an object at self+0x134: builds three strings (empty, one made from `value`, one from the integer self+0x138)
// and passes them to the object's virtual +0xCC.
GT_FUNCTION(0x089B6E88u, func_089B6E88, Void, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x40u);
    const u32 present = word(game, self + 0x134u);
    if (present == 0u) return;
    const u32 integer = frame.at(0u), source = frame.at(4u), formatted = frame.at(8u);
    const u32 title = frame.at(0xCu), texts = frame.at(0x10u), number = frame.at(0x14u), end = frame.at(0x18u);
    func_08A76AA0(game, title);
    for (u32 slot = texts; slot != end; slot += 4u) func_08A76AA0(game, slot);

    put(game, source, value);
    func_08A76AAC(game, formatted, source);
    gt_core_holder_reset(game, texts, word(game, formatted));
    gt_core_holder_destroy(game, formatted);

    adhoc_new_integer_object(game, integer, word(game, self + 0x138u));
    gt_core_holder_reset(game, number, word(game, integer));
    gt_core_holder_destroy(game, integer);

    const u32 object = word(game, self + 0x134u);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 table = word(game, object);
    const u32 method = word(game, table + 0xCCu);
    low_word_before(game, table);
    call_address(game, method, {object, title, 2u, texts});

    for (u32 slot = end; slot != texts;) {
        slot -= 4u;
        gt_core_holder_destroy(game, slot);
    }
    gt_core_holder_destroy(game, title);
}

// Walks `index` links from the list head (+0xC, next at +0x54) and tail-calls 0x089B8C6C(self, value, node); node is 0 when there is none.
GT_FUNCTION(0x089B8EE4u, func_089B8EE4, Void, (Game &game, u32 self, s32 index, u32 value)) {
    u32 node = 0u;
    if (index >= 0) {
        node = word(game, self + 0xCu);
        if (node != 0u) {
            s32 position = 0;
            while (position != index) {
                node = word(game, node + 0x54u);
                ++position;
                if (node == 0u) break;
            }
        }
    }
    func_089B8C6C(game, self, value, node);
}

// Resizes one of the object's two vectors of float pairs (+0xEC / +0xF8, picked by +0x140) to the count of the holder's object
// (virtual +0x7C) and fills it from the elements (virtual +0x84, numbers through +0x54). A zero count frees the vector.
GT_FUNCTION(0x089DEBD4u, func_089DEBD4, Void, (Game &game, u32 self, u32 holder)) {
    Frame frame(game, 0x70u);
    const u32 holder_slot = frame.at(0x30u);
    put(game, holder_slot, holder);
    const u32 toggled = word(game, self + 0x140u) ^ 0x80u;
    u32 list = word(game, holder);
    const u32 side = bit_field(toggled, 7u, 1u);
    if (list == 0u) gt_core_null_object_check(game);
    const u32 count = call_virtual(game, list, 0x7Cu, {list}).v0;
    const u32 base = self + 0xE0u + side * 12u;
    const u32 vector = base + 0xCu;

    if (count == 0u) {
        const u32 moved_begin = frame.at(0x18u), moved_end = frame.at(0x1Cu), moved_capacity = frame.at(0x20u);
        put(game, moved_end, 0u);
        put(game, moved_begin, 0u);
        put(game, moved_capacity, 0u);
        put(game, moved_begin, word(game, base + 0xCu));
        put(game, base + 0xCu, 0u);
        const u32 spare_end = word(game, moved_end);
        put(game, moved_end, word(game, base + 0x10u));
        put(game, base + 0x10u, spare_end);
        const u32 spare_capacity = word(game, moved_capacity);
        const u32 old_capacity = word(game, base + 0x14u);
        put(game, moved_capacity, old_capacity);
        put(game, base + 0x14u, spare_capacity);
        func_08BF0BF0(game, word(game, moved_begin), word(game, moved_end));
        const u32 storage = word(game, moved_begin);
        if (storage != 0u) gt_libc_free(game, storage);
        return;
    }

    const u32 begin = word(game, base + 0xCu);
    const u32 end = word(game, vector + 4u);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 3);
    if (count < size) {
        func_08BF1080(game, vector, begin + count * 8u, end);
    } else {
        func_08BF1768(game, vector, end, count - size, frame.at(0x10u));
    }

    const u32 number_slot = frame.at(4u), field_slot = frame.at(8u), element_slot = frame.at(0xCu);
    u32 index = 0u;
    do {
        list = word(game, word(game, holder_slot));
        if (list == 0u) gt_core_null_object_check(game);
        u32 table = word(game, list);
        u32 method = word(game, table + 0x84u);
        low_word_before(game, table);
        call_address(game, method, {element_slot, list, index});

        const u32 offset = index * 8u;
        const u32 entries = word(game, vector);
        u32 element = word(game, element_slot);
        const u32 entry = entries + offset;
        if (element == 0u) gt_core_null_object_check(game);
        call_virtual(game, element, 0x84u, {field_slot, element, 0u});

        u32 field = word(game, field_slot);
        if (field == 0u) gt_core_null_object_check(game);
        table = word(game, field);
        method = word(game, table + 0x54u);
        low_word_before(game, table);
        const float low = call_address(game, method, {field}).f0;
        put_float(game, entry, low);
        gt_core_holder_destroy(game, field_slot);

        const u32 current = word(game, vector);
        element = word(game, element_slot);
        const u32 again = current + offset;
        if (element == 0u) gt_core_null_object_check(game);
        call_virtual(game, element, 0x84u, {number_slot, element, 1u});

        field = word(game, number_slot);
        if (field == 0u) gt_core_null_object_check(game);
        ++index;
        table = word(game, field);
        method = word(game, table + 0x54u);
        low_word_before(game, method);
        put_float(game, again + 4u, call_address(game, method, {field}).f0);
        gt_core_holder_destroy(game, number_slot);
        gt_core_holder_destroy(game, element_slot);
    } while (count != index);
}

// An index below the object's count (virtual +0x1C8) inserts a copy of the 96-byte record at that index of the vector at +0xA8;
// otherwise a default record (built on the frame by 0x089D76A8) is appended to the vector and then destroyed.
GT_FUNCTION(0x08A06780u, func_08A06780, Word, (Game &game, u32 owner, s32 index)) {
    Frame frame(game, 0x80u);
    const u32 vector = owner + 0xA8u;
    if (index >= 0) {
        const s32 count = signed_of(call_virtual(game, owner, 0x1C8u, {owner, static_cast<u32>(index)}).v0);
        if (index < count) {
            const u32 offset = static_cast<u32>(index) * 96u;
            const u32 at = word(game, owner + 0xA8u) + offset;
            return func_08C11A30(game, vector, at, at);
        }
    }
    const u32 record = frame.at(0u);
    const u32 table = 0x08CCFF88u;
    func_089D76A8(game, record);
    u32 end = word(game, vector + 4u);
    const u32 capacity = word(game, vector + 8u);
    put_float(game, frame.at(0x40u), 1.0f);
    put(game, frame.at(0x50u), 0xFFFFFFFFu);
    put(game, record, table);
    put_float(game, frame.at(0x2Cu), 1.0f);
    put_float(game, frame.at(0x28u), 1.0f);
    put_float(game, frame.at(0x24u), 1.0f);
    put_float(game, frame.at(0x20u), 1.0f);
    put(game, frame.at(0x30u), 0xFFFFFFFFu);
    put_float(game, frame.at(0x4Cu), 1.0f);
    put_float(game, frame.at(0x48u), 1.0f);
    put_float(game, frame.at(0x44u), 1.0f);
    if (end == capacity) {
        func_08C11600(game, vector, end, record);
    } else {
        if (end != 0u) {
            const u32 field_C = word(game, frame.at(0xCu));
            const u32 field_4 = word(game, frame.at(4u));
            const u32 field_10 = word(game, frame.at(0x10u));
            put(game, end + 0xCu, field_C);
            const u32 field_14 = word(game, frame.at(0x14u));
            put(game, end + 4u, field_4);
            put(game, end + 0x10u, field_10);
            put(game, end + 0x14u, field_14);
            const u32 field_8 = word(game, frame.at(8u));
            const u32 field_18 = word(game, frame.at(0x18u));
            const u32 field_1C = word(game, frame.at(0x1Cu));
            put(game, end + 8u, field_8);
            put(game, end + 0x18u, field_18);
            put(game, end + 0x1Cu, field_1C);
            put(game, end, table);
            func_0896418C(game, end + 0x20u, frame.at(0x20u));
            const u32 handle = word(game, frame.at(0x30u));
            put(game, end + 0x30u, handle);
            func_0896418C(game, end + 0x40u, frame.at(0x40u));
            const u32 last_handle = word(game, frame.at(0x50u));
            put(game, end + 0x50u, last_handle);
            end = word(game, vector + 4u);
        }
        put(game, vector + 4u, end + 0x60u);
    }
    put(game, record, table);
    return func_089D6684(game, record);
}

} // namespace gt::game
