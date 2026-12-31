// Structured rewrites of functions from 08AD3C38 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CD6.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Forwards (context, x) to 0x08AD3A14 when the global context at 0x08D404CC is set, otherwise answers -1.
GT_FUNCTION(0x08AD3C38u, find_global_entry_by_string, Word, (Game &game, Ptr<u8> text)) {
    const Ptr<Object_08AD393C> context = g_global_record_table;
    if (context == 0u) {
        return 0xFFFFFFFFu;
    }
    return find_entry_by_string(game, context, text);
}

// Forwards x to 0x08AD3A14 with the global context at 0x08D404CC and passes the result to 0x08AD39E4; answers 0 without a context.
GT_FUNCTION(0x08AD3C5Cu, find_global_table_by_name, Word, (Game &game, Ptr<u8> x)) {
    const Ptr<Object_08AD393C> context = g_global_record_table;
    if (context == 0u) {
        return 0u;
    }
    u32 value;
    {
        GT_FRAME(0x10u);
        value = find_entry_by_string(game, context, x);
    }
    return get_table_word_by_index(game, context, value);
}

// The first time the counter at 0x08D404D0 reaches 1: formats the number from 0x08AD354C(1) into a frame buffer, converts it to a
// 0x3C-byte block copied to the frame base, and stores the block's word at +0x20 into 0x08D404CC before calling 0x08AD3D7C.
GT_FUNCTION(0x08AD3E70u, load_table_on_first_use, Void, (Game &game)) {
    GT_FRAME(0x490u);
    const u32 count = g_shared_buffer_ref_count + 1u;
    g_shared_buffer_ref_count = count;
    if (count != 1u) {
          // the lui result still in v0
        return;
    }
    const u32 number = func_08AD354C(game);
    gt_libc_sprintf(game, frame.at(0x40u), text_08CB4A3C, number);
    request_file_with_zero_pair_2(game, frame.at(0x440u), frame.at(0x40u), 1u);
    for (u32 offset = 0u; offset < 0x30u; offset += 4u) put(game, frame.at(offset), word(game, frame.at(0x440u + offset)));
    for (u32 offset = 0x30u; offset < 0x3Cu; offset += 4u) put(game, frame.at(offset), word(game, frame.at(0x440u + offset)));
    const Ptr<Object_08AD3D7C> value = word(game, frame.at(0x20u));
    g_global_record_table = value;
    relocate_table_pointers_2(game, value);
}

// Calls the callback's function pointer at +0xC with its argument at +0x10 and the callback itself, when the pointer is set.
GT_FUNCTION(0x08AD4050u, invoke_callback_with_argument, Void, (Game &game, Ptr<Object_08AD4050> callback)) {
    const u32 function = callback->function;
    if (function != 0u) call_address(game, function, {callback->f10, callback});
}

// Tail call to 0x08AD4FE8 with (1, 0xFFFF).
GT_FUNCTION(0x08AD508Cu, func_08AD508C, Word, (Game &game)) {
    return initialize_module_globals(game, 1u, 0xFFFFu);
}

// If the flag byte at self+0x10C is set, clears it, calls 0x08B1FA64(0x08D40598, self+0x48) and tail calls 0x08AD8294(self).
GT_FUNCTION(0x08AD5940u, Class_08CD6EA0_unregister_and_reset, Void, (Game &game, Ptr<Object_08AD5834> self)) {
    const u32 flag = self->is_registered;
    if (flag == 0u) {
        return;
    }
    {
        GT_FRAME(0x10u);
        self->is_registered = 0u;
        remove_node_locked(game, &g_registered_global, address_of(self->registry_node));
    }
    Class_08CD6FC8_reset_both_records(game, pointer_cast<Object_08AD7CC0>(self));
}

// Tail call to 0x08AD5E4C with (0, 0xFFFF).
GT_FUNCTION(0x08AD5E98u, func_08AD5E98, Word, (Game &game)) {
    return manage_cd6ed8_global(game, 0u, 0xFFFFu);
}

// Tail call to 0x08AD5E4C with (1, 0xFFFF).
GT_FUNCTION(0x08AD5EA4u, func_08AD5EA4, Word, (Game &game)) {
    return manage_cd6ed8_global(game, 1u, 0xFFFFu);
}

// Releases each child pointer at +0x94, +0x84, +0x74, +0x64, +0x54, +0x44 and +0x34 of the object through 0x08B64654 when set,
// then tail calls 0x08AD690C with the object + 8.
GT_FUNCTION(0x08AD6950u, destroy_gui_object_children, Void, (Game &game, Ptr<Object_08AD6950> object)) {
    {
        GT_FRAME(0x10u);
        for (const u32 offset : {0x94u, 0x84u, 0x74u, 0x64u, 0x54u, 0x44u, 0x34u}) {
            const u32 child = word(game, object + offset);
            if (child != 0u) operator_delete(game, child);
        }
    }
    func_08AD690C(game, address_of(object->f8));
}

// Same as 0x08AD6950: releases the seven child pointers of the object through 0x08B64654 and tail calls 0x08AD690C with object + 8.
GT_FUNCTION(0x08AD6A08u, func_08AD6A08, Word, (Game &game, Ptr<Object_08AD6A08> object)) {
    {
        GT_FRAME(0x10u);
        for (const u32 offset : {0x94u, 0x84u, 0x74u, 0x64u, 0x54u, 0x44u, 0x34u}) {
            const u32 child = word(game, object + offset);
            if (child != 0u) operator_delete(game, child);
        }
    }
    return func_08AD690C(game, address_of(object->f8));
}

// Initialises the object: vtable 0x08CD6EE8 at +0, float 1.0 at +0x30, and zero at +4..+0x2C.
GT_FUNCTION(0x08AD6BD4u, Class_08CD6EE8_construct, Word, (Game &game, Ptr<Object_08AD5F18> self)) {
    self->factor = 1.0f;
    self->method_table = methods_08CD6EE8;
    for (u32 offset = 0x4u; offset <= 0x18u; offset += 4u) put(game, self + offset, 0u);
    for (u32 offset = 0x1Cu; offset <= 0x23u; ++offset) put8(game, self + offset, 0u);
    self->sample_number = 0u;
    self->voice = 0u;
    self->key = 0u;
    return methods_08CD6EE8;
}

// Initialises the object: vtable 0x08CD6EE8 at +0, float 1.0 at +0x30, and zero at +4..+0x2C.
GT_FUNCTION(0x08AD6C34u, Class_08CD6EE8_construct_2, Void, (Game &game, Ptr<Object_08AD5F18> self)) {
    self->factor = 1.0f;
    self->method_table = methods_08CD6EE8;
    for (u32 offset = 0x4u; offset <= 0x18u; offset += 4u) put(game, self + offset, 0u);
    for (u32 offset = 0x1Cu; offset <= 0x23u; ++offset) put8(game, self + offset, 0u);
    self->sample_number = 0u;
    self->voice = 0u;
    self->key = 0u;
}

} // namespace gt::game
