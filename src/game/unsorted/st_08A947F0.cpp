// Structured rewrites of functions from 08A947F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD5.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Sets +0x18 to a1. With a1 non-zero, +0x14 is re-made by 0x08B35840 and its old value is copied into the new buffer
// and freed; with a1 zero +0x14 is freed and both fields are cleared. Finally +0x1C takes the new +0x18 when smaller.
GT_FUNCTION(0x08A947F0u, resize_buffer, Word, (Game &game, Ptr<hByteData> self, u32 value)) {
    GT_FRAME(0x10u);
    u32 end;
    if (value == 0u) {
        const Ptr<Object_0880D054_2> old = self->buffer;
        if (old != 0u) gt_libc_free(game, old);
        self->buffer = 0u;
        self->capacity = 0u;
        end = 0u;
    } else {
        end = self->capacity;
        if (value != end) {
            const u32 limit = self->align;
            const Ptr<Object_0880D054_2> old = self->buffer;
            self->capacity = value;
            const Ptr<Object_0880D054_2> buffer = static_cast<u32>(gt_libc_memalign(game, limit, value));
            self->buffer = buffer;
            if (old != 0u) {
                const u32 cap = self->size;
                const u32 count = self->capacity;
                gt_libc_memcpy(game, buffer, address_of(old->buffer[0u]), count < cap ? count : cap);
                gt_libc_free(game, old);
            }
            end = self->capacity;
        }
    }
    const u32 smaller = end < self->size ? 1u : 0u;
    if (smaller != 0u) self->size = end;
    return smaller;
}

// Converts the signed byte at self+0x14 to a double (0x08B71CE0); a negative byte has 256.0 (a3 = 0x40700000) applied
// to it by 0x08B71328. Returns the resulting double in v0/v1.
GT_FUNCTION(0x08A97534u, hBool_to_double, DoubleWord, (Game &game, Ptr<hBool> self)) {
    GT_FRAME(0x10u);
    const s32 byte = s8(self->f14);
    const u64 value = convert_int_to_double(game, static_cast<u32>(byte));
    if (byte < 0) {
        return double_add(game, static_cast<u32>(value), static_cast<u32>(value >> 32), 0u, 0x40700000u);
    }
    return value;
}

// When mode (a2) is 1: builds a handle with 0x08A97894(&frame), checks the handle and the object at *a3, calls the object's
// virtual +0x30, stores (result != 0) at handle+0x14 and destroys the handle. v0 is that flag, or 1 for any other mode.
GT_FUNCTION(0x08A978D4u, set_bool_from_virtual_query, Word, (Game &game, u32, u32 source, u32 mode, Ptr<Object_08A978D4_3> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (mode == 1u) {
        make_bool_value(game, &local_0, source);
        const Ptr<Object_08A978D4_handle> handle = local_0;
        if (handle == 0u) gt_core_null_object_check(game);
        const u32 object = holder->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 result = call_virtual(game, object, 0x30u, {object}).v0;
        const u32 flag = result != 0u ? 1u : 0u;
        handle->f14 = flag;
        return gt_core_holder_destroy(game, &local_0);
    }
    return 1u;
}

// Tails into 0x08C2E514(begin = *(a0+0x14), begin + a1*4, end = *(a0+0x18)).
GT_FUNCTION(0x08A99680u, func_08A99680, Void, (Game &game, Ptr<Object_08A99680> base, u32 index)) {
    const Ptr<u32> begin = base->begin;
    const u32 end = base->end;
    rotate_holder_range(game, begin, address_of(begin[index]), end);
}

// self = an object: 0x08AA97D4(self) initialises it; registers eleven (global string, vtable) entries in the map at
// self+8 through 0x08C338D4, each with a freshly allocated 8-byte node, and releases each temporary string.
GT_FUNCTION(0x08AA9D84u, register_named_entries, Void, (Game &game, Ptr<Object_08AA8F38> self)) {
    const Ptr<Object_0896BF44> map_object = address_of(self->map);
    GT_FRAME(0x60u);
    clear_all_containers(game, self);
    struct Registration {
        u32 string_global;
        u32 vtable;
        u32 slot;
        u32 byte;
    };
    const Registration registrations[] = {
        {&g_named_entry_kind_15, methods_08CD53A8, 0x40u, 0x15u},
        {&g_named_entry_kind_14, methods_08CD53E8, 0x3Cu, 0x14u},
        {&g_named_entry_kind_13, methods_08CD5408, 0x38u, 0x13u},
        {&g_named_entry_kind_12, methods_08CD5428, 0x34u, 0x12u},
        {&g_named_entry_kind_11, methods_08CD5448, 0x30u, 0x11u},
        {&g_named_entry_kind_10, methods_08CD54E8, 0x2Cu, 0x10u},
        {&g_named_entry_kind_0f, methods_08CD5528, 0x28u, 0x0Fu},
        {&g_named_entry_kind_0e, methods_08CD5548, 0x24u, 0x0Eu},
        {&g_named_entry_kind_0d, methods_08CD5568, 0x20u, 0x0Du},
        {&g_named_entry_kind_0c, methods_08CD55C8, 0x1Cu, 0x0Cu},
        {&g_named_entry_kind_0b, methods_08CD55A8, 0x18u, 0x0Bu},
    };
    for (const Registration &entry : registrations) {
        const u32 slot = frame.at(entry.slot);
        String_from_text(game, slot, word(game, entry.string_global), frame.at(entry.byte));
        const Ptr<Object_08AA9D84_value_slot> value_slot = find_or_insert_string_key(game, map_object, slot);
        const Ptr<Object_08AA9D84_node> node = static_cast<u32>(operator_new(game, 8u));
        node->method_table = entry.vtable;
        node->f4 = 0u;
        value_slot->node = node;
        const u32 text = word(game, slot);
        const u32 representation = text - 0xCu;
        if (representation != &g_empty_string_sentinel) {
            const s32 remaining = static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
            // the release gets its own stack byte, 0xB below the constructor's
            if (remaining <= 0) String_free_block(game, representation);
        }
    }
}

// a1 = a bag object, a2 = a holder whose word +0 is an object: writes the low byte of object->vtable[0xC]()
// into the bag's target (bag+0x1C, else the word at *(bag+0x18)+0xC).
GT_FUNCTION(0x08AAC738u, stBool_set_value, Void, (Game &game, Ptr<stBool>, Ptr<Object_08AAC738_1> bag, Ptr<Object_08AAC738_2> holder)) {
    GT_FRAME(0x10u);
    Ptr<Object_08AAC738_target> target = bag->f1C;
    if (target == 0u) {
        target = bag->f18;
        if (target == 0u) gt_core_null_object_check(game);
        target = target->fC;
    }
    const u32 object = holder->f0;
    if (object != 0u) {
        const u32 value = call_virtual(game, object, 0x30u, {object}).v0;
        target->f0 = value;
    }
}

} // namespace gt::game
