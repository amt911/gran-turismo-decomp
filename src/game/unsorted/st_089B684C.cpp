// Structured rewrites of functions from 089B684C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x089B6E88u, func_089B6E88, Void, (Game &game, Ptr<Object_0896F9DC> self, u32 value)) {
    Frame frame(game, 0x40u);
    const Ptr<Object_089B6E88_object> present = self->f12C.f8;
    if (present == 0u) return;
    const u32 integer = frame.at(0u);
    const u32 source = frame.at(4u);
    const u32 formatted = frame.at(8u);
    const u32 title = frame.at(0xCu);
    const u32 texts = frame.at(0x10u);
    const u32 number = frame.at(0x14u);
    const u32 end = frame.at(0x18u);
    func_08A76AA0(game, title);
    for (u32 slot = texts; slot != end; slot += 4u) func_08A76AA0(game, slot);

    put(game, source, value);
    func_08A76AAC(game, formatted, source);
    gt_core_holder_reset(game, texts, word(game, formatted));
    gt_core_holder_destroy(game, formatted);

    adhoc_new_integer_object(game, integer, word(game, self + 0x138u));
    gt_core_holder_reset(game, number, word(game, integer));
    gt_core_holder_destroy(game, integer);

    const Ptr<Object_089B6E88_object> object = self->f12C.f8;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_089B6E88_table> table = object->f0;
    const u32 method = table->fCC;
    low_word_before(game, table);
    call_address(game, method, {object, title, 2u, texts});

    for (u32 slot = end; slot != texts;) {
        slot -= 4u;
        gt_core_holder_destroy(game, slot);
    }
    gt_core_holder_destroy(game, title);
}

// Walks `index` links from the list head (+0xC, next at +0x54) and tail-calls 0x089B8C6C(self, value, node); node is 0 when there is none.
GT_FUNCTION(0x089B8EE4u, func_089B8EE4, Void, (Game &game, Ptr<Object_089B8EE4> self, s32 index, Ptr<Object_08808D54> value)) {
    Ptr<Object_08808D54> node = 0u;
    if (index >= 0) {
        node = self->fC;
        if (node != 0u) {
            s32 position = 0;
            while (position != index) {
                node = node->f54;
                ++position;
                if (node == 0u) break;
            }
        }
    }
    func_089B8C6C(game, pointer_cast<Object_089B8804>(self), value, node);
}

// Resizes one of the object's two vectors of float pairs (+0xEC / +0xF8, picked by +0x140) to the count of the holder's object
// (virtual +0x7C) and fills it from the elements (virtual +0x84, numbers through +0x54). A zero count frees the vector.
GT_FUNCTION(0x089DEBD4u, func_089DEBD4, Void, (Game &game, Ptr<Object_089DCE68> self, Ptr<Object_089DCE68_1> holder)) {
    Frame frame(game, 0x70u);
    const u32 holder_slot = frame.at(0x30u);
    put(game, holder_slot, holder);
    const u32 toggled = self->f140 ^ 0x80u;
    Ptr<Object_089DCE68_object> list = holder->f0;
    const u32 side = bit_field(toggled, 7u, 1u);
    if (list == 0u) gt_core_null_object_check(game);
    const u32 count = call_virtual(game, list, 0x7Cu, {list}).v0;
    const Ptr<Object_089E8408_current> vector = address_of(self->fEC[side]);

    if (count == 0u) {
        const u32 moved_begin = frame.at(0x18u);
        const u32 moved_end = frame.at(0x1Cu);
        const u32 moved_capacity = frame.at(0x20u);
        put(game, moved_end, 0u);
        put(game, moved_begin, 0u);
        put(game, moved_capacity, 0u);
        put(game, moved_begin, self->fEC[side].f0[0u]);
        self->fEC[side].f0[0u] = 0u;
        const u32 spare_end = word(game, moved_end);
        put(game, moved_end, self->fEC[side].f0[1u]);
        self->fEC[side].f0[1u] = spare_end;
        const u32 spare_capacity = word(game, moved_capacity);
        const u32 old_capacity = self->fEC[side].f8[0u];
        put(game, moved_capacity, old_capacity);
        self->fEC[side].f8[0u] = spare_capacity;
        func_08BF0BF0(game, word(game, moved_begin), word(game, moved_end));
        const u32 storage = word(game, moved_begin);
        if (storage != 0u) gt_libc_free(game, storage);
        return;
    }

    const Ptr<Object_08BF1070> begin = self->fEC[side].f0[0u];
    const Ptr<Object_08BF0C9C_1> end = vector->f0[1u];
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 3);
    if (count < size) {
        func_08BF1080(game, vector, begin + count * 8u, pointer_cast<Object_08BF1080_2>(end));
    } else {
        func_08BF1768(game, vector, pointer_cast<Object_08BF0DA0>(end), count - size, frame.at(0x10u));
    }

    const u32 number_slot = frame.at(4u);
    const u32 field_slot = frame.at(8u);
    const u32 element_slot = frame.at(0xCu);
    u32 index = 0u;
    do {
        list = word(game, word(game, holder_slot));
        if (list == 0u) gt_core_null_object_check(game);
        Ptr<Object_089DEBD4_table> table = list->f0;
        u32 method = table->f84;
        low_word_before(game, table);
        call_address(game, method, {element_slot, list, index});

        const u32 offset = index * 8u;
        const Ptr<Object_089DCCD0_begin> entries = vector->f0[0u];
        u32 element = word(game, element_slot);
        const Ptr<float> entry = entries + offset;
        if (element == 0u) gt_core_null_object_check(game);
        call_virtual(game, element, 0x84u, {field_slot, element, 0u});

        Ptr<Object_089DEBD4_field> field = word(game, field_slot);
        if (field == 0u) gt_core_null_object_check(game);
        table = field->f0;
        method = table->f54;
        low_word_before(game, table);
        const float low = call_address(game, method, {field}).f0;
        *entry = low;
        gt_core_holder_destroy(game, field_slot);

        const Ptr<Object_089DCCD0_begin> current = vector->f0[0u];
        element = word(game, element_slot);
        const Ptr<Object_089DEBD4_again> again = current + offset;
        if (element == 0u) gt_core_null_object_check(game);
        call_virtual(game, element, 0x84u, {number_slot, element, 1u});

        field = word(game, number_slot);
        if (field == 0u) gt_core_null_object_check(game);
        ++index;
        table = field->f0;
        method = table->f54;
        low_word_before(game, method);
        again->f4 = call_pointer(game, method, {field}).f0;
        gt_core_holder_destroy(game, number_slot);
        gt_core_holder_destroy(game, element_slot);
    } while (count != index);
}

// An index below the object's count (virtual +0x1C8) inserts a copy of the 96-byte record at that index of the vector at +0xA8;
// otherwise a default record (built on the frame by 0x089D76A8) is appended to the vector and then destroyed.
GT_FUNCTION(0x08A06780u, func_08A06780, Word, (Game &game, Ptr<Object_08A04C14> owner, s32 index)) {
    Frame frame(game, 0x80u);
    const Ptr<Object_08BE6244> vector = address_of(owner->fA8);
    if (index >= 0) {
        const s32 count = signed_of(call_virtual(game, owner, 0x1C8u, {owner, static_cast<u32>(index)}).v0);
        if (index < count) {
            const u32 offset = static_cast<u32>(index) * 96u;
            const Ptr<Object_08BE7730> at = owner->fA8.f0 + offset;
            return func_08C11A30(game, vector, at, at);
        }
    }
    const u32 record = frame.at(0u);
    const u32 table = 0x08CCFF88u;
    func_089D76A8(game, record);
    Ptr<Object_08C10EE8_2> end = pointer_cast<Object_08C10EE8_2>(vector->f4);
    const Ptr<Object_08C10EE8_2> capacity = vector->f8;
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
        func_08C11600(game, vector, pointer_cast<Object_08BE7730>(end), record);
    } else {
        if (end != 0u) {
            const u32 field_C = word(game, frame.at(0xCu));
            const u32 field_4 = word(game, frame.at(4u));
            const u32 field_10 = word(game, frame.at(0x10u));
            end->f0[0u].f4[2u] = field_C;
            const u32 field_14 = word(game, frame.at(0x14u));
            end->f0[0u].f4[0u] = field_4;
            end->f0[0u].f4[3u] = field_10;
            end->f0[0u].f4[4u] = field_14;
            const u32 field_8 = word(game, frame.at(8u));
            const u32 field_18 = word(game, frame.at(0x18u));
            const u32 field_1C = word(game, frame.at(0x1Cu));
            end->f0[0u].f4[1u] = field_8;
            end->f0[0u].f4[5u] = field_18;
            end->f0[0u].f4[6u] = field_1C;
            end->f0[0u].f0 = table;
            func_0896418C(game, end + 0x20u, frame.at(0x20u));
            const u32 handle = word(game, frame.at(0x30u));
            end->f0[0u].f30 = handle;
            func_0896418C(game, end + 0x40u, frame.at(0x40u));
            const u32 last_handle = word(game, frame.at(0x50u));
            end->f0[0u].f50 = last_handle;
            end = pointer_cast<Object_08C10EE8_2>(vector->f4);
        }
        vector->f4 = end + 0x60u;
    }
    put(game, record, table);
    return func_089D6684(game, record);
}

} // namespace gt::game
