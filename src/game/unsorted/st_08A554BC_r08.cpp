// Structured rewrites of functions from 08A554BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C90.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D00.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/lights.hpp"
#include "gt/render/lists.hpp"
#include "gt/render/pixels.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Appends the item in holder a2 to the byte buffer at a1+0x1C (or the +0xC of a1+0x18): copies the item's data (virtual +0xDC) up to
// its position (virtual +0xD8, limited by the length at a0+0x38), then zero-fills the rest. v0 is the length on an early exit.
GT_FUNCTION(0x08A554BCu, stString_set_value, Word, (Game &game, Ptr<stString> buffer, Ptr<Object_08A554BC_1> holder, Ptr<Object_08A554BC_2> item_holder)) {
    Ptr<Object_0880D054_2> data = 0u;
    u32 position = 0u;
    u32 rest = 0u;
    {
        GT_FRAME(0x20u);
        data = holder->f1C;
        if (data == 0u) {
            const Ptr<Object_08A554BC_node> node = holder->f18;
            if (node == 0u) gt_core_null_object_check(game);
            data = node->fC;
        }
        const u32 length = buffer->value_size;
        if (length == 0u) return length;
        const u32 item = item_holder->item;
        if (item == 0u) return length;
        position = length - 1u;
        const u32 at = call_virtual(game, item, 0xD8u, {item}).v0;
        if (at < buffer->value_size) {
            const u32 again = item_holder->item;
            if (again == 0u) gt_core_null_object_check(game);
            position = call_virtual(game, again, 0xD8u, {again}).v0;
        }
        const u32 source = item_holder->item;
        if (source == 0u) gt_core_null_object_check(game);
        const Ptr<u8> bytes = call_virtual(game, source, 0xDCu, {source, 0u}).v0;
        gt_libc_memcpy(game, data, bytes, position);
        rest = buffer->value_size - position;
    }
    return gt_libc_memset(game, address_of(data->buffer[position]), 0u, rest);
}

// Picks the destination at a1+0x1C (or the +0xC of a1+0x18 when null) and, when *a2 is an object, calls its virtual +0x40 with
// (object, a1, a2) and stores the returned pair at the destination; otherwise v0 stays as the lookup left it.
GT_FUNCTION(0x08A59434u, stLong_set_value, Void, (Game &game, Ptr<stLong>, Ptr<Object_08A59434_1> record, Ptr<Object_08A59434_2> source)) {
    Ptr<Object_08A59434_destination> destination = record->destination;
    GT_FRAME(0x10u);
    if (destination == 0u) {
        const Ptr<Object_08A59434_node> node = record->f18;
        if (node == 0u) gt_core_null_object_check(game);
        destination = node->destination;
    }
    const Ptr<Object_08A59434_object> object = source->f0;
    if (object == 0u) return;
    const Ptr<Object_08A59434_table> table = object->method_table;
    const u32 method = table->method;
    high_word_before(game, table);
    const GuestResult both = call_pointer(game, method, {object, record, source});
    const u32 low = both.v0;
    destination->f0 = low;
    destination->high = both.v1;
}

// a0 = self, a1 = output holder, a3 = holder. Takes the word at self+0x14 modulo the virtual +0x4C value of the object *a3,
// wraps it with 0x08A5FA8C into a frame holder, moves it to a1 and releases it.
GT_FUNCTION(0x08A5FF2Cu, modulo_value, Word, (Game &game, Ptr<Object_08A5FF2C> self, u32 output, u32, Ptr<Object_08A5FF2C_3> holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A5FF2C_first> first = holder->first_operand;
    if (first == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A5FF2C_first_table> first_table = first->method_table;
    const u32 first_method = first_table->method_offset;
    call_pointer(game, first_method, {first});
    const Ptr<Object_08A5FF2C_first> second = holder->first_operand;
    const u32 dividend = self->f14;
    if (second == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A5FF2C_first_table> second_table = second->method_table;
    const u32 second_method = second_table->method_offset;
    const u32 divisor = call_pointer(game, second_method, {second}).v0;
    // `divu` with no zero check: the Allegrex leaves the dividend as the remainder.
    const u32 index = divisor == 0u ? dividend : dividend % divisor;
    hUInt_new_object_for_2(game, &local_0, index);
    if (output != address_of(local_0)) gt_core_holder_reset(game, output, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Takes the 64-bit value of virtual +0x58 of the object in holder a1, makes an object from it (0x08A8B098) and stores it
// in the holder a0.
GT_FUNCTION(0x08A79214u, Object_toDouble, Word, (Game &game, u32 out, Ptr<Object_08A79214_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A79214_object> object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A79214_table> table = object->method_table;
    const u32 method = table->to_double_method;
    // The table is in v0, the target in a1, and v1 is left as it was: a callee may hand any of them back.
    low_word_before(game, table);
    const GuestResult both = call_address(game, method, {object, method});
    const u32 low = both.v0;
    const u32 high = both.v1;
    construct_double_holder_in_place(game, &local_0, 0u, low, high);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Flips the index of the table 0x08D00440, runs the 0x08B5908C / 0x08B58F84 pair, hands 0x08AFA9F8 the 0xD4-byte entry of
// self+0xFC picked by the word at +0xF8, calls the +0x18 method of the object from 0x08AFAA04, registers a name and ends in 0x08B58874.
GT_FUNCTION(0x08ACF010u, begin_next_frame, Void, (Game &game, Ptr<Object_08ACEFD4> self)) {
    const Ptr<Object_08AF4E9C> base = self + 0xFCu;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08ACF010_table> table = &g_buffer_descriptor_table;
        const u32 previous = table->previous_value;
        const u32 second = table->f8;
        const u32 step = 1u - previous;
        const u32 first = table->step_values[step];
        table->previous_value = step;
        render::set_list_memory(game, first, second);
        render::begin_list(game);
        u32 entry = base + self->lock.channel.owner_thread * 0xD4u;
        if (base->f426 != 0u) entry += 0x1A8u;
        func_08AFA9F8(game, entry);
        func_08AFAA10(game, address_of(base->pictures[4u]));
        const u32 object = func_08AFAA04(game);
        call_virtual(game, object, 0x18u, {object});
        u32 index = 0u;
        if (signed_of(self->vblank_count) < 2) {
            const float scale = float_of(0x358637BDu);
            const float limit = float_of(0x3C8CA11Cu);
            const float scaled = psp_mul(static_cast<float>(s32_at(game, self + 0xF0u)), scale);
            if (!(limit <= scaled)) index = self->lock.channel.owner_thread;
        }
        render::set_dither(game, data_dither_table + (index << 6));
    }
    render::enable(game, 0x6Du);
}

// Module initialiser for (initialize (initialize) 1, priority (priority) 0xFFFF): registers the 2-byte table 0x08C90808 at
// 0x08D40580 and clears 0x08D4056C and the two 0x44-byte entries from 0x08D404E4.
GT_FUNCTION(0x08AD4FE8u, initialize_module_globals, Word, (Game &game, u32 initialize, u32 priority)) {
    if (initialize != 1u) {
        return 1u;
    }
    if (priority != 0xFFFFu) {
        return 0xFFFFu;
    }
    GT_FRAME(0x10u);
    func_08B2095C(game, &g_named_slot_table, data_named_slot_names, 2u);
    const Ptr<Object_08AD4FE8_result> block = pointer_cast<Object_08AD4FE8_result>(&g_record_kind);
    block->f10 = 0u;
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, block + offset, 0u);
    for (u32 entry = &g_audio_output_entries; entry != block; entry += 0x44u) {
        for (u32 offset = 0u; offset < 0x44u; offset += 4u) put(game, entry + offset, 0u);
    }
    return block;
}

} // namespace gt::game
