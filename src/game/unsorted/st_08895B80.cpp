// Structured rewrites of functions from 08895B80 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/matrices.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08895B80 {

using namespace gt::game::structured;

} // namespace st_08895B80
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08895B80;

// Initialises `self` from `source` (a0, a1) and a second value (a2): clears the two parts of the record at self+0x1C and the
// fields of the block at self+0x28, whose two pointers go to source+0x20. Returns self+0x28.
GT_FUNCTION(0x08895B80u, attach_source_buffer, Void, (Game &game, Ptr<Object_08894B70> self, Ptr<Object_08894B60> source, u32 value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08894E24_sub> record = self->f1C;
    self->capacity = value;
    self->header = source;
    self->record_count = 0u;
    self->buffer_offset = 0u;
    clear_input_state(game, pointer_cast<Object_0892B440>(record));
    clear_input_state(game, address_of(record->input_state));
    record->f40 = 0u;
    self->repeat_count = 0u;
    self->is_done = 0u;
    self->bit_stream.f0 = source + 0x20u;
    self->bit_stream.cursor = address_of(source->buffer);
    self->bit_stream.bit_count = 0u;
    self->bit_stream.current_byte = 0u;
}

// Gives the object (a0) a new 0x44-byte record at +0x1C, builds the static pair at 0x08D75EE0 on the first use and links it at
// +0x20, then resets the other fields. Returns the word at +0x28.
GT_FUNCTION(0x08895D88u, Class_08CC1F30_construct_2, Void, (Game &game, Ptr<Object_08894B70> object)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08894E24_sub> record = static_cast<u32>(operator_new(game, 0x44u));
    clear_input_state(game, pointer_cast<Object_0892B440>(record));
    clear_input_state(game, address_of(record->input_state));
    record->f40 = 0u;
    object->f1C = record;
    const Ptr<s8> guard = &g_08D75ED8;
    const Ptr<u32> pair = &g_08D75EE0;
    if (*guard == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
            *pair = methods_08CC1F30;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
        }
    }
    const Ptr<Object_08B1C920> list = address_of(object->bit_stream);
    object->f20 = pair;
    func_08B1C920(game, list);
    const Ptr<u8> head = object->bit_stream.f0;
    object->mode = 0u;
    object->capacity = 0u;
    object->header = 0u;
    object->record_count = 0u;
    object->buffer_offset = 0u;
    object->repeat_count = 0u;
    object->is_done = 0u;
    list->cursor = head;
    list->bit_count = 0u;
    list->current_byte = 0u;
}

// Passes `value` (a1) on for the object (a0). With the byte at +0xF0 clear, to 0x0892B440 when virtual +0x24 returns zero. With
// it set, counts at +0xF4 and, by the state at +0xEC, waits for the part at +0xB4 before going on.
GT_FUNCTION(0x0889608Cu, advance_part_input_state, Void, (Game &game, Ptr<Object_08895E74> object, u32 value)) {
    bool finish = false;
    {
        GT_FRAME(0x10u);
        if (object->fF0 == 0u) {
            if (call_virtual(game, object, 0x24u, {object, value}).v0 != 0u) return;
        } else {
            const u32 count = object->counter + 1u;
            const u32 state = object->state;
            object->counter = count;
            if (state == 0u) {
                if (dispatch_by_mode(game, address_of(object->dispatch_stream), value) != 0u) return;
                finish = true;
            } else {
                if (state != 1u) return;
                if (dispatch_part_state_by_mode(game, address_of(object->dispatch_stream), value) != 0u) return;
                object->fF1 = state;
                object->fF0 = 0u;
            }
        }
    }
    if (finish) {
        const u32 count = object->counter;
        object->fF0 = 0u;
        set_seventh_word(game, address_of(object->dispatch_stream), count);
        return;
    }
    clear_input_state(game, value);
}

// Converts `source` (a2) with 0x0894D934 for `owner` (a0), hands the result and a local buffer to virtual +0xC of `object` (a1),
// then gives the buffer to 0x0894D9A0. Returns what the virtual call returned.
GT_FUNCTION(0x08898744u, pass_entry_record_to_object, Word, (Game &game, Ptr<World> owner, Ptr<Object_088984E4> object, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u8, local_0, 0u);
    const u32 converted = classify_entry_type(game, owner, source);
    const u32 result = call_virtual(game, object, 0xCu, {object, converted, address_of(local_0)}).v0;
    unpack_entry_byte_record(game, owner, source, &local_0);
    return result;
}

// Sends requests built on the stack for `self` (a0): one through the object at +0x3C (value a1 is stored in the object at +0x38),
// then, if there is a listener at +0x40, a larger one with a3 and the four words of the item *a2 points to.
GT_FUNCTION(0x08898918u, Class_08CC20A8_send_member_reference_requests, Word, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_08898918_1> value, Ptr<Object_08898918_2> reference, u32 extra)) {
    GT_FRAME(0x40u);
    const u32 record = frame.at(0u);
    if (word(game, self + 0x3Cu) != 0u) {
        const Ptr<Object_088C4D5C> target = word(game, self + 0x38u);
        if (target != 0u) {
            target->track = value;
            const Ptr<Object_088CB414> first = get_driving_line_disp_flags(game);
            func_088CB44C(game, first, word(game, self + 0x38u));
            const u32 second = get_forwarded_static_instance(game);
            func_088C97C4(game, second, word(game, self + 0x38u));
            const Ptr<Object_088C4D5C> subject = word(game, self + 0x38u);
            for (u32 offset = 0u; offset < 0x14u; offset += 4u) put(game, record + offset, 0u);
            fill_member_reference_record(game, subject, record);
            if (reference != 0u) {
                const Ptr<Object_08898918_item> item = reference->item;
                if (item != 0u) put(game, record + 4u, item->f4);
            }
            const Ptr<Object_0889867C_1> holder = word(game, self + 0x3Cu);
            call_virtual(game, holder, 0xCu, {holder, record});
        }
    }
    const Ptr<Object_088984E4> listener = word(game, self + 0x40u);
    if (listener == 0u) return listener;
    const u32 enabled = func_088B1330(game);
    if (enabled != 0u) {
        const Ptr<Object_08898918_object> object = func_088B1330(game);
        const Ptr<Object_08898918_table> table = object->table;
        const Ptr<Object_088C4D5C> target = word(game, self + 0x38u);
        const u32 method = table->method;
        call_pointer(game, method, {object, target != 0u ? target + 8u : 0u});
    }
    put(game, record + 0x10u, 1u);
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, record + offset, 0u);
    for (u32 offset = 0x14u; offset < 0x24u; offset += 4u) put(game, record + offset, 0u);
    const Ptr<Object_088C4D5C> target = word(game, self + 0x38u);
    const Ptr<Object_0889867C_1> holder = word(game, self + 0x3Cu);
    put(game, record + 0xCu, extra);
    put(game, record, holder);
    put(game, record + 4u, target != 0u ? target + 8u : 0u);
    put(game, record + 8u, target != 0u ? target + 0xCu : 0u);
    if (reference != 0u) {
        const Ptr<Object_08898918_item> item = reference->item;
        if (item != 0u) {
            for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, record + 0x14u + offset, word(game, item + 8u + offset));
        }
    }
    const Ptr<Object_088984E4> receiver = word(game, self + 0x40u);
    return call_virtual(game, receiver, 8u, {receiver, record}).v0;
}

// Sends the entry `key` (a1) of `self` (a0) to the object at +0x40 as a four-word record, then, when 0x088F8AA4 counts
// something for the key, hands it the type 1 attribute.
GT_FUNCTION(0x08898C10u, Class_08CC20A8_send_entry_to_object, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 key)) {
    u32 result = 0u;
    GT_FRAME(0x20u);
    const Ptr<Object_088984E4> object = word(game, self + 0x40u);
    if (object != 0u) {
        const u32 converted = pass_entry_record_to_object(game, word(game, self + 0x34u), object, key);
        put(game, frame.at(8u), 0xFFFFFFFFu);
        put(game, frame.at(0u), 0u);
        put(game, frame.at(4u), 0u);
        put(game, frame.at(0xCu), 0u);
        const u32 first = get_entry_member_0c(game, word(game, self + 0x34u), key);
        put(game, frame.at(0u), first);
        const u32 second = get_entry_member_14e0_2(game, word(game, self + 0x34u), key);
        const Ptr<Object_088984E4> receiver = word(game, self + 0x40u);
        put(game, frame.at(4u), second);
        put(game, frame.at(0xCu), converted);
        put(game, frame.at(8u), key);
        call_virtual(game, receiver, 0x10u, {receiver, key, frame.at(0u), receiver});
    }
    const s32 count = signed_of(count_slot_objects(game, self, key));
    const Ptr<Object_088984E4> listener = word(game, self + 0x40u);
    if (listener == 0u || count <= 0) return listener;
    const Ptr<Object_08898C10_entry> entry = get_selected_slot_object(game, self, key);
    if (entry == 0u) return entry;
    const Ptr<Object_0885C1D0_3> handler = address_of(entry->handler);
    if ((result = CarDriverParameter_type(game, handler)) != 1u) return result;
    const Ptr<Object_088984E4_2> attribute = func_088970E0(game, handler);
    const u32 found = is_key_result_one(game, self, key);
    return apply_expanded_byte_groups(game, word(game, self + 0x40u), key, attribute, found);
}

// Looks up an object from the word at +0xC of a0 and asks its virtual +0x78 for a word and a byte; when it answers non-zero,
// stores them in `output` (a2). Returns that answer, or 0.
GT_FUNCTION(0x0889947Cu, Class_08CC2220_get_entry_word_and_byte, Word, (Game &game, Ptr<Object_08898FF8> self, u32 second, Ptr<u16> output)) {
    GT_FRAME(0x20u);
    const u32 object = get_selected_slot_object(game, self->slot_list, second);
    u32 result = 0u;
    if (object != 0u) {
        result = call_virtual(game, object, 0x78u, {object, frame.at(4u), frame.at(0u)}).v0;
        if (result != 0u) {
            func_089518F4(game, output, word(game, frame.at(4u)));
            func_08951904(game, pointer_cast<Object_08951904>(output), u8_at(game, frame.at(0u)));
        }
    }
    return result;
}

// Resets the four 0xD4-byte slots of the object (a0) from +0x78, loads them with 0x0889B1FC, then sets up and draws each of them
// for the owner (a1).
GT_FUNCTION(0x0889B394u, prepare_four_slots, Void, (Game &game, Ptr<Object_0889B1FC> object, Ptr<Object_08899D84> owner)) {
    GT_FRAME(0x20u);
    for (u32 i = 0u; i < 4u; ++i) {
        const Ptr<Object_0889B394_slot> slot = object + 0x78u + i * 0xD4u;
        slot->fCC = 0xFFFFFFFFu;
        slot->fD0 = 0u;
        slot->fD1 = 0u;
    }
    emit_record_groups_2(game, object, owner);
    const Ptr<Object_0889B394_source> source = object->source;
    const Ptr<Object_0889B394_handle> handle = source != 0u ? Ptr<Object_0889B394_handle>(source->handle) : nullptr;
    u32 slot = object + 0x70u;
    for (u32 index = 0u; index < 4u; ++index, slot += 0xD4u) {
        render::push_matrix(game);
        aim_through_virtuals_2(game, owner, index, handle);
        rotate_x_by_child_angle(game, owner, index);
        if ((index & 1u) != 0u) render::rotate_y(game, 180.0f);
        render::store_matrix(game, slot + 0x14u);
        const u32 tilted = u8_at(game, slot + 0xDAu);
        if (tilted != 0u) render::scale(game, 1.0f, 1.0f, -1.0f);
        render::store_matrix(game, slot + 0x54u);
        render::pop_matrix(game);
    }
}

} // namespace gt::game

