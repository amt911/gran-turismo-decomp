// Structured rewrites of functions from 08A46DCC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CAE.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Sets the object's +0x34 to the pending float at +0x30 (when it is above zero: +0x30 is cleared, else +0x28 is cleared
// and 0x08A4CFCC is called with a flag 1 and the float is re-read), computes +0x28 from the kind in +0x58 & 3; when t0's
// low byte is clear calls 0x08A4CFCC again with flag 0, then tail-calls 0x08A4CF24(object) with f12 = the incoming float.
GT_FUNCTION(0x08A4CFECu, print_aligned_line, Void, (Game &game, Ptr<Object_08A4CDD8> self, Ptr<u8> first, u32 second, u32 third, u32 choose, float advance)) {
    GT_FRAME(0x30u);
    float held = self->f30;
    self->f28 = 0.0f;
    if (held <= 0.0f) {
        print_text_with_optional_value(game, self, first, second, third & 0xFFu, 1u);
        held = self->f28;
    } else {
        self->f30 = 0.0f;
    }
    const u32 kind = u8_at(game, self + 0x58u) & 3u;
    const float span = self->high_y - self->base_y;
    self->max_width = held;
    if (kind == 1u) self->f28 = (span - held) * 0.5f;
    else if (kind == 2u) self->f28 = span - held;
    if ((choose & 0xFFu) == 0u) print_text_with_optional_value(game, self, first, second, third & 0xFFu, 0u);
    frame.close();
    advance_y_position(game, self, advance);
}

} // namespace gt::game

namespace gt::game {

using namespace structured;

// Registers five script callbacks on the holder stored in *this: builds a 0x38-byte object, a holder at frame+8 and
// adds (name, callback) entries through 0x08B86FB0; finally calls 0x08A7CE50(this->object, holder) and destroys the holder.
GT_FUNCTION(0x08A46DCCu, register_hmodule_methods, Void, (Game &game, Ptr<Object_08858E20> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    Symbol_from_text(game, &local_0, text_08CAEAA4);
    const Ptr<hModule> object = allocate_memory(game, 0x38u, 4u);
    hModule_construct(game, object, &local_0.symbol);
    local_4 = object;
    Holder_copy(game, &local_8, address_of(local_4));
    Symbol_release(game, &local_0.symbol);
    struct Binding {
        u32 name;
        u32 callback;
    };
    static constexpr Binding bindings[] = {
        {text_08CAEABC, 0x08A47294u}, {text_08CAEAC4, 0x08A471A0u}, {text_08CAEAD0, 0x08A470A8u},
        {text_08CAEADC, 0x08A46F64u}, {text_08CAEAEC, 0x08A46F64u},
    };
    for (const Binding &binding : bindings) {
        const Ptr<Object_08808D54> holder = local_8;
        if (holder == 0u) gt_core_null_object_check(game);
        register_named_method(game, holder, binding.name, binding.callback);
    }
    const Ptr<Object_08808D54> target = self->f0;
    if (target == 0u) gt_core_null_object_check(game);
    define_holder_by_name(game, target, pointer_cast<Object_08A7CE50_1>(&local_8));
    gt_core_holder_destroy(game, &local_8);
}

// Callback (list, count, holder pointer): for a positive count it fills a temporary through the holder's virtual +0xC,
// converts the record 0x08B1E528 returns via 0x08B7DF7C (or makes an empty entry 0x08A76AA0), puts it into the list
// with 0x08A5BAD8 when it is not the temporary, destroys the temporary and handles the list node through 0x08B60804/0x08B8542C.
GT_FUNCTION(0x08A470A8u, adhoc_init_242DCC_GetInteger, Void, (Game &game, u32 list, s32 count, Ptr<Object_08A470A8_2> object)) {
    GT_FRAME(0x20u);
    if (count <= 0) return;
    const u32 holder = object->f0;
    if (holder == 0u) gt_core_null_object_check(game);
    call_virtual(game, holder, 0xCu, {frame.at(0xCu), holder});
    const Ptr<s8> record = get_value_by_name(game, word(game, frame.at(0xCu)));
    u32 slot;
    if (record != 0u) {
        const u32 value = parse_signed_current_thread(game, record, 0u, 0xAu);
        slot = frame.at(8u);
        adhoc_new_integer_object(game, slot, value);
    } else {
        slot = frame.at(4u);
        Holder_make_empty(game, slot);
    }
    if (list != slot) gt_core_holder_reset(game, list, word(game, slot));
    gt_core_holder_destroy(game, slot);
    const u32 cell = word(game, frame.at(0xCu));
    const u32 head = cell - 0xCu;
    if (head == &g_empty_string_sentinel) {
        return;
    }
    if (signed_of(exchange_and_add(game, cell - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, head);
}

// Same callback as 0x08A470A8 but for floats: the record goes through 0x08B7DC58 (giving f0) and 0x08A87EEC creates the
// float object in the holder; otherwise 0x08A76AA0 makes an empty one.
GT_FUNCTION(0x08A471A0u, adhoc_init_242DCC_GetFloat, Void, (Game &game, u32 list, s32 count, Ptr<Object_08A471A0_2> object)) {
    GT_FRAME(0x20u);
    if (count <= 0) return;
    const u32 holder = object->f0;
    if (holder == 0u) gt_core_null_object_check(game);
    call_virtual(game, holder, 0xCu, {frame.at(0xCu), holder});
    const Ptr<u8> record = get_value_by_name(game, word(game, frame.at(0xCu)));
    u32 slot;
    if (record != 0u) {
        const float value = parse_float(game, record, 0u);
        slot = frame.at(8u);
        adhoc_new_float_object(game, slot, value);
    } else {
        slot = frame.at(4u);
        Holder_make_empty(game, slot);
    }
    if (list != slot) gt_core_holder_reset(game, list, word(game, slot));
    gt_core_holder_destroy(game, slot);
    const u32 cell = word(game, frame.at(0xCu));
    const u32 head = cell - 0xCu;
    if (head == &g_empty_string_sentinel) {
        return;
    }
    if (signed_of(exchange_and_add(game, cell - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, head);
}

// Same callback as 0x08A470A8 but for booleans: the record goes through 0x08B1E390 and 0x08A97A6C creates the boolean
// object in the holder; otherwise 0x08A76AA0 makes an empty one.
GT_FUNCTION(0x08A47294u, adhoc_init_242DCC_GetBool, Void, (Game &game, u32 list, s32 count, Ptr<Object_08A47294_2> object)) {
    GT_FRAME(0x20u);
    if (count <= 0) return;
    const u32 holder = object->f0;
    if (holder == 0u) gt_core_null_object_check(game);
    call_virtual(game, holder, 0xCu, {frame.at(0xCu), holder});
    const Ptr<u8> record = get_value_by_name(game, word(game, frame.at(0xCu)));
    u32 slot;
    if (record != 0u) {
        const u32 value = parse_boolean_or_default(game, record, 0u);
        slot = frame.at(8u);
        adhoc_new_bool_object(game, slot, value);
    } else {
        slot = frame.at(4u);
        Holder_make_empty(game, slot);
    }
    if (list != slot) gt_core_holder_reset(game, list, word(game, slot));
    gt_core_holder_destroy(game, slot);
    const u32 cell = word(game, frame.at(0xCu));
    const u32 head = cell - 0xCu;
    if (head == &g_empty_string_sentinel) {
        return;
    }
    if (signed_of(exchange_and_add(game, cell - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, head);
}

// Stores the opposite of the top bit of 0x08B3412C() into the boolean holder at frame+0, hands the value to the list
// (a0) when the holder is not the list itself and destroys the holder.
GT_FUNCTION(0x08A4C88Cu, pdistd_IsMemoryStickInserted, Word, (Game &game, u32 list)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 value = func_08B3412C(game);
    adhoc_new_integer_object(game, address_of(local_0), (~value) >> 31);
    if (list != address_of(local_0)) gt_core_holder_reset(game, list, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Variadic wrapper: spills the six extra arguments to a block on the stack and calls 0x08A4D79C with that block.
GT_FUNCTION(0x08A4DB60u, draw_formatted_text, Void, (Game &game, Ptr<Object_08A4CDD8> printer, u32 text, u32 first, u32 second, u32 third, u32 fourth, u32 fifth, u32 sixth)) {
    GT_SHARED_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32[6], block, 0x28u);
    block[0] = first;
    block[1] = second;
    block[2] = third;
    block[3] = fourth;
    block[4] = fifth;
    block[5] = sixth;
    local_0 = address_of(block[0]);
    lay_out_text(game, printer, text, address_of(block[0]), 1u, 0u);
}

// Calls 0x08A4F6EC(self), then the node is *(self) - 0xC: the sentinel 0x08D75298 ends with v0 = sentinel; else
// 0x08B60804(head - 4, -1) and when its answer is not positive 0x08B93554(node, sp).
GT_FUNCTION(0x08A4FD54u, destroy_string_and_arrays, Void, (Game &game, Ptr<Object_08A4FD54> self)) {
    GT_FRAME(0x20u);
    free_owned_arrays(game, pointer_cast<Object_08A4F6EC>(self));
    const u32 head = self->head;
    const u32 node = head - 0xCu;
    if (node == data_shared_empty_cell) {
        return;
    }
    if (signed_of(exchange_and_add(game, head - 4u, 0xFFFFFFFFu)) > 0) return;
    free_memory_3(game, node);
}

// Allocates a 0x118-byte object with 0x08B62344, initialises it with 0x08B0CC04 and 0x08B0C99C(object, owner, 0, 0). On a
// non-negative result stores 0 to *out and returns the object; otherwise *out = 0x80460005, calls the object's virtual
// +4 if non-null and returns 0.
GT_FUNCTION(0x08A50104u, create_initialized_object, Word, (Game &game, u32, u32 owner, Ptr<u32> out)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AC0290_1> object = static_cast<u32>(operator_new(game, 0x118u));
    Class_08CD7B80_construct(game, object);
    if (signed_of(func_08B0C99C(game, object, owner, 0u, 0u)) >= 0) {
        *out = 0u;
        return object;
    }
    *out = 0x80460005u;
    if (object != 0u) call_virtual(game, object, 4u, {object});
    return 0u;
}

} // namespace gt::game
