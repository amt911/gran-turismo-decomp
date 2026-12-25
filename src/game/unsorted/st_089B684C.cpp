// Structured rewrites of functions from 089B684C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089B684C {

using namespace gt::game::structured;

// With an object at self+0x134: builds three strings (empty, one made from `value`, one from the integer self+0x138)
// and passes them to the object's virtual +0xCC.
void func_089B6E88(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 present = word(rt, self + 0x134u);
    give(ctx, present);
    if (present == 0u) return;
    const u32 integer = frame.at(0u), source = frame.at(4u), formatted = frame.at(8u);
    const u32 title = frame.at(0xCu), texts = frame.at(0x10u), number = frame.at(0x14u), end = frame.at(0x18u);
    call(rt, ctx, 0x08A76AA0u, {title});
    for (u32 slot = texts; slot != end; slot += 4u) call(rt, ctx, 0x08A76AA0u, {slot});

    put(rt, source, value);
    call(rt, ctx, 0x08A76AACu, {formatted, source});
    call(rt, ctx, guest::holder_reset, {texts, word(rt, formatted)});
    call(rt, ctx, guest::holder_destroy, {formatted});

    call(rt, ctx, guest::new_integer_object, {integer, word(rt, self + 0x138u)});
    call(rt, ctx, guest::holder_reset, {number, word(rt, integer)});
    call(rt, ctx, guest::holder_destroy, {integer});

    const u32 object = word(rt, self + 0x134u);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5908u});
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0xCCu);
    give_pair(ctx, table, method);
    call(rt, ctx, method, {object, title, 2u, texts});

    for (u32 slot = end; slot != texts;) {
        slot -= 4u;
        call(rt, ctx, guest::holder_destroy, {slot});
    }
    call(rt, ctx, guest::holder_destroy, {title});
}

// Walks `index` links from the list head (+0xC, next at +0x54) and tail-calls 0x089B8C6C(self, value, node); node is 0 when there is none.
void func_089B8EE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const s32 index = signed_of(argument(ctx, 1));
    const u32 value = argument(ctx, 2);
    u32 node = 0u;
    if (index >= 0) {
        node = word(rt, self + 0xCu);
        if (node != 0u) {
            s32 position = 0;
            while (position != index) {
                node = word(rt, node + 0x54u);
                ++position;
                if (node == 0u) break;
            }
            give(ctx, static_cast<u32>(position));
        }
    }
    tail_call(ctx, 0x089B8C6Cu, {self, value, node});
}

// Resizes one of the object's two vectors of float pairs (+0xEC / +0xF8, picked by +0x140) to the count of the holder's object
// (virtual +0x7C) and fills it from the elements (virtual +0x84, numbers through +0x54). A zero count frees the vector.
void func_089DEBD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x70u);
    const u32 holder_slot = frame.at(0x30u);
    put(rt, holder_slot, holder);
    const u32 toggled = word(rt, self + 0x140u) ^ 0x80u;
    u32 list = word(rt, holder);
    const u32 side = bit_field(toggled, 7u, 1u);
    const u32 null_name = 0x08CA74F8u;
    give(ctx, toggled);
    if (list == 0u) call(rt, ctx, guest::null_object_check, {null_name});
    const u32 count = call_virtual(rt, ctx, list, 0x7Cu, {list});
    const u32 base = self + 0xE0u + side * 12u;
    const u32 vector = base + 0xCu;

    if (count == 0u) {
        const u32 moved_begin = frame.at(0x18u), moved_end = frame.at(0x1Cu), moved_capacity = frame.at(0x20u);
        put(rt, moved_end, 0u);
        put(rt, moved_begin, 0u);
        put(rt, moved_capacity, 0u);
        put(rt, moved_begin, word(rt, base + 0xCu));
        put(rt, base + 0xCu, 0u);
        const u32 spare_end = word(rt, moved_end);
        put(rt, moved_end, word(rt, base + 0x10u));
        put(rt, base + 0x10u, spare_end);
        const u32 spare_capacity = word(rt, moved_capacity);
        const u32 old_capacity = word(rt, base + 0x14u);
        put(rt, moved_capacity, old_capacity);
        put(rt, base + 0x14u, spare_capacity);
        give_pair(ctx, base, old_capacity);
        call(rt, ctx, 0x08BF0BF0u, {word(rt, moved_begin), word(rt, moved_end), frame.at(0u)});
        const u32 storage = word(rt, moved_begin);
        if (storage != 0u) call(rt, ctx, 0x08B35254u, {storage});
        return;
    }

    const u32 begin = word(rt, base + 0xCu);
    const u32 end = word(rt, vector + 4u);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 3);
    if (count < size) {
        give_pair(ctx, size, 1u);
        call(rt, ctx, 0x08BF1080u, {vector, begin + count * 8u, end});
    } else {
        give_pair(ctx, size, 0u);
        call(rt, ctx, 0x08BF1768u, {vector, end, count - size, frame.at(0x10u)});
    }

    const u32 number_slot = frame.at(4u), field_slot = frame.at(8u), element_slot = frame.at(0xCu);
    u32 index = 0u;
    do {
        list = word(rt, word(rt, holder_slot));
        if (list == 0u) call(rt, ctx, guest::null_object_check, {null_name});
        u32 table = word(rt, list);
        u32 method = word(rt, table + 0x84u);
        give_pair(ctx, table, method);
        call(rt, ctx, method, {element_slot, list, index});

        const u32 offset = index * 8u;
        const u32 entries = word(rt, vector);
        u32 element = word(rt, element_slot);
        const u32 entry = entries + offset;
        give(ctx, entries);
        if (element == 0u) call(rt, ctx, guest::null_object_check, {null_name});
        call_virtual(rt, ctx, element, 0x84u, {field_slot, element, 0u});

        u32 field = word(rt, field_slot);
        if (field == 0u) call(rt, ctx, guest::null_object_check, {null_name});
        table = word(rt, field);
        method = word(rt, table + 0x54u);
        give_pair(ctx, table, method);
        const float low = call_float(rt, ctx, method, {field});
        put_float(rt, entry, low);
        call(rt, ctx, guest::holder_destroy, {field_slot});

        const u32 current = word(rt, vector);
        element = word(rt, element_slot);
        const u32 again = current + offset;
        give(ctx, current);
        if (element == 0u) call(rt, ctx, guest::null_object_check, {null_name});
        call_virtual(rt, ctx, element, 0x84u, {number_slot, element, 1u});

        field = word(rt, number_slot);
        if (field == 0u) call(rt, ctx, guest::null_object_check, {null_name});
        ++index;
        table = word(rt, field);
        method = word(rt, table + 0x54u);
        give_pair(ctx, method, table);
        put_float(rt, again + 4u, call_float(rt, ctx, method, {field}));
        call(rt, ctx, guest::holder_destroy, {number_slot});
        call(rt, ctx, guest::holder_destroy, {element_slot});
        give(ctx, word(rt, holder_slot));
    } while (count != index);
}

// An index below the object's count (virtual +0x1C8) inserts a copy of the 96-byte record at that index of the vector at +0xA8;
// otherwise a default record (built on the frame by 0x089D76A8) is appended to the vector and then destroyed.
void func_08A06780(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const s32 index = signed_of(argument(ctx, 1));
    GuestFrame frame(ctx, 0x80u);
    const u32 vector = owner + 0xA8u;
    if (index >= 0) {
        const s32 count = signed_of(call_virtual(rt, ctx, owner, 0x1C8u, {owner, static_cast<u32>(index)}));
        give(ctx, index < count ? 1u : 0u);
        if (index < count) {
            const u32 offset = static_cast<u32>(index) * 96u;
            const u32 at = word(rt, owner + 0xA8u) + offset;
            give_pair(ctx, offset, static_cast<u32>(index) * 32u);
            call(rt, ctx, 0x08C11A30u, {vector, at, at});
            return;
        }
    }
    const u32 record = frame.at(0u);
    const u32 table = 0x08CCFF88u;
    call(rt, ctx, 0x089D76A8u, {record});
    u32 end = word(rt, vector + 4u);
    const u32 capacity = word(rt, vector + 8u);
    put_float(rt, frame.at(0x40u), 1.0f);
    put(rt, frame.at(0x50u), 0xFFFFFFFFu);
    put(rt, record, table);
    put_float(rt, frame.at(0x2Cu), 1.0f);
    put_float(rt, frame.at(0x28u), 1.0f);
    put_float(rt, frame.at(0x24u), 1.0f);
    put_float(rt, frame.at(0x20u), 1.0f);
    put(rt, frame.at(0x30u), 0xFFFFFFFFu);
    put_float(rt, frame.at(0x4Cu), 1.0f);
    put_float(rt, frame.at(0x48u), 1.0f);
    put_float(rt, frame.at(0x44u), 1.0f);
    give_float(ctx, 1.0f);
    if (end == capacity) {
        give_pair(ctx, capacity, 0xFFFFFFFFu);
        call(rt, ctx, 0x08C11600u, {vector, end, record, table});
    } else {
        give_pair(ctx, capacity, 0xFFFFFFFFu);
        if (end != 0u) {
            const u32 field_C = word(rt, frame.at(0xCu));
            const u32 field_4 = word(rt, frame.at(4u));
            const u32 field_10 = word(rt, frame.at(0x10u));
            put(rt, end + 0xCu, field_C);
            const u32 field_14 = word(rt, frame.at(0x14u));
            put(rt, end + 4u, field_4);
            put(rt, end + 0x10u, field_10);
            put(rt, end + 0x14u, field_14);
            const u32 field_8 = word(rt, frame.at(8u));
            const u32 field_18 = word(rt, frame.at(0x18u));
            const u32 field_1C = word(rt, frame.at(0x1Cu));
            put(rt, end + 8u, field_8);
            put(rt, end + 0x18u, field_18);
            put(rt, end + 0x1Cu, field_1C);
            put(rt, end, table);
            give(ctx, field_8);
            give_float(ctx, float_of(field_1C));
            call(rt, ctx, 0x0896418Cu, {end + 0x20u, frame.at(0x20u), end, table});
            const u32 handle = word(rt, frame.at(0x30u));
            put(rt, end + 0x30u, handle);
            give(ctx, handle);
            call(rt, ctx, 0x0896418Cu, {end + 0x40u, frame.at(0x40u)});
            const u32 last_handle = word(rt, frame.at(0x50u));
            put(rt, end + 0x50u, last_handle);
            end = word(rt, vector + 4u);
        }
        put(rt, vector + 4u, end + 0x60u);
    }
    put(rt, record, table);
    give(ctx, table);
    call(rt, ctx, 0x089D6684u, {record});
}

} // namespace st_089B684C
} // namespace gt::game

GT_DECOMP(0x089B6E88u, gt::game::st_089B684C::func_089B6E88, gt::ReturnKind::Word);
GT_DECOMP(0x089B8EE4u, gt::game::st_089B684C::func_089B8EE4, gt::ReturnKind::Word);
GT_DECOMP(0x089DEBD4u, gt::game::st_089B684C::func_089DEBD4, gt::ReturnKind::Word);
GT_DECOMP(0x08A06780u, gt::game::st_089B684C::func_08A06780, gt::ReturnKind::Word);
