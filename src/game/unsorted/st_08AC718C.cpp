// Structured rewrites of functions from 08AC718C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CD6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D00.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/files.hpp"
#include "gt/platform/modules.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tears the global state down: clears the byte at 0x08CFFF99, releases the shared block at 0x08CFFF9C and clears it,
// spins on the byte at 0x08CFFF98 through 0x08B2EFDC while it is zero, then runs the shutdown calls and tail-calls
// 0x08B2EE2C(0x08CFFF58).
GT_FUNCTION(0x08AC87E4u, Class_08CD67A0_shut_down_and_unload_modules, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        const u32 state = g_worker_thread;
        g_busy_flag = 0u;
        destroy_and_delete_global_thread(game, state);
        const u32 flag = g_update_flag;
        g_worker_thread = 0u;
        if (flag == 0u) {
            for (;;) {
                func_08B2EFDC(game, 0xFFFFFFFFu, 0xFFFFFFFFu);
                if (g_update_flag != 0u) break;
            }
        }
        const u32 result = get_current_thread_id(game);
        func_08AD9784(game, result);
        shut_down_module(game);
        unload_module_2(game, &g_module_entry_302);
        unload_module_2(game, &g_module_entry_301);
    }
    return unload_module_2(game, &g_module_entry_300);
}

// Runs 0x08AD5B80(self+8) and then links self: word at +4 = self, word at +0 = 0.
GT_FUNCTION(0x08AC8B7Cu, func_08AC8B7C, Word, (Game &game, Ptr<Object_08AC8B7C> self)) {
    GT_FRAME(0x10u);
    const u32 result = Class_08CD6EA0_construct(game, address_of(self->f8));
    self->self_pointer = self;
    self->f0 = 0u;
    return result;
}

// Same as 08AC8B7C: runs 0x08AD5B80(self+8) and then links self (word at +4 = self, word at +0 = 0).
GT_FUNCTION(0x08AC8BACu, reinitialize_pooled_block, Void, (Game &game, Ptr<Object_08AC8BAC> self)) {
    GT_FRAME(0x10u);
    Class_08CD6EA0_construct(game, address_of(self->f8));
    self->self_pointer = self;
    self->owner = 0u;
}

// (a1 = a holder whose word +4 is a block): releases the nonzero pointers in [block+0x30, block+0x34) through 0x08AD5358,
// then walks them again clearing each slot, running 0x08AD5394(pointer) and the pointer's virtual +4; finally
// tail-calls 0x08AC9240(block). Returns immediately when the block is null.
GT_FUNCTION(0x08AC98C0u, Class_08CD6890_release_record_block, Void, (Game &game, Ptr<Object_08AC9294>, Ptr<Object_08AC98C0_1> owner, Ptr<Object_08AC9294>, Ptr<Object_08AC9294>, Ptr<Object_08AC9294>, Ptr<Object_08AC9294>, Ptr<Object_08AC9294>, Ptr<Object_08AC9294>)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08AC9240> block = owner->block;
    if (block == 0u) return;
    const Ptr<u32> begin = address_of(block->record_list.begin->f0[0u]);
    const u32 end = block->record_list.end;
    if (begin != end) {
        Ptr<u32> cursor = begin;
        do {
            const Ptr<Object_08AD5358> value = *cursor;
            if (value != 0u) release_held_record(game, value);
            ++cursor;
        } while (cursor != block->record_list.end);
    }
    Ptr<u32> cursor = address_of(block->record_list.begin->f0[0u]);
    if (cursor != block->record_list.end) {
        do {
            const Ptr<Object_08AD5358> value = *cursor;
            const Ptr<u32> address = cursor;
            ++cursor;
            if (value != 0u) {
                *address = 0u;
                release_record_and_free_buffer(game, value);
                call_virtual(game, value, 4u, {value});
            }
        } while (cursor != block->record_list.end);
    }
    frame.close();
    remove_and_delete(game, block);
}

// (a1 = a string, a2 = a destination buffer, a3 = its length): when the string passes 0x08ACA4BC and the buffer and
// length are set, copies the text at string+8 into a 0x40-byte buffer (0x08ACA30C), reads the count at string+0x22C
// through 0x08ACA438 and formats with snprintf(destination, length, 0x08CB49A4, buffer, count).
// v0 = the last status (0x80001000 when nothing ran).
GT_FUNCTION(0x08ACA674u, format_name_and_count, Word, (Game &game, u32, Ptr<Object_08ACA674_1> text, u32 destination, u32 length)) {
    GT_FRAME(0x70u);
    GT_LOCAL(Object_08ACA378_2, count_slot, 0u);
    const u32 buffer = frame.at(0x4u);
    const u32 default_status = 0x80001000u;
    if (text == 0u) {
        return default_status;
    }
    if (func_08ACA4BC(game, address_of(text->f0)) == 0u) {
        return default_status;
    }
    if (destination == 0u || length == 0u) {
        return default_status;
    }
    count_slot.entry = 0u;
    u32 status = format_value_string(game, address_of(text->value_string), buffer, 0x40u);
    if (static_cast<s32>(status) < 0) {
        return status;
    }
    status = get_held_entry_by_index(game, address_of(text->held_entries), &count_slot);
    if (static_cast<s32>(status) < 0) {
        return status;
    }
    gt_libc_snprintf(game, destination, length, text_08CB49A4, buffer, static_cast<u32>(count_slot.entry));
    return status;
}

// Only for a0 == 1 and a1 == 0xFFFF: calls 0x08B2EE10(0x08D003E8, 2, 0x500), then tail-calls 0x08ACA4A4(0x08D001B4).
// Otherwise returns with v0 = 1 (a0 != 1) or 0xFFFF (a1 != 0xFFFF).
GT_FUNCTION(0x08ACA9B4u, initialize_statics, Word, (Game &game, u32 first, u32 second)) {
    if (first != 1u) {
        return 1u;
    }
    if (second != 0xFFFFu) {
        return 0xFFFFu;
    }
    {
        GT_FRAME(0x10u);
        init_module_entry(game, &g_module_entry, 2u, 0x500u);
    }
    return func_08ACA4A4(game, &g_08D001B4);
}

// When a1 and a2 are both set: platform::open(a1, 0x40000001, 0) gives a handle; a negative handle tail-calls 0x08ACA144(handle).
// Otherwise the handle is stored at [a2] and platform::np_drm_edata_setup_key(handle) answers, which tail-calls 0x08ACA144(handle) when negative.
// Without a tail, v0 = v1 = 0x80001000 when no call was made, and v0 = v1 = 0 after the second call.
GT_FUNCTION(0x08ACADA8u, open_drm_file, Word, (Game &game, u32, u32 object, Ptr<Object_08ACADA8_2> out)) {
    u32 result = 0x80001000u;
    {
        GT_FRAME(0x10u);
        if (object != 0u && out != 0u) {
            const s32 handle = platform::open(game, object, 0x40000001, 0);
            if (handle < 0) {
                frame.close();
                return translate_error_code(game, handle);
            }
            out->handle = handle;
            const s32 status = platform::np_drm_edata_setup_key(game, handle);
            if (status < 0) {
                frame.close();
                return translate_error_code(game, status);
            }
            result = 0u;
        }
        return result;
    }
}

// Constructs the object at a0: 0x08ABFD0C(self, 0x08D77204, 0x08D771D0), sets its vtable word to 0x08CD6A18,
// clears the two bytes at +0xA4/+0xA5, then tail-jumps to 0x08B28D34 on the sub-object at self+0xA8.
GT_FUNCTION(0x08ACB73Cu, Class_08CD6A18_construct, Void, (Game &game, Ptr<Object_08ACB73C> self)) {
    {
        GT_FRAME(0x10u);
        Class_08CD6450_construct_2(game, pointer_cast<Object_08A1AA24>(self), table_screen_frame_callbacks, &g_screen_frame_entries);
        self->method_table = methods_08CD6A18;
        self->answer_received = 0u;
        self->fA5 = 0u;
    }
    RecursiveLock_reset(game, address_of(self->recursive_lock));
}

// Same as 08ACB73C: constructs the object at a0 with 0x08ABFD0C, sets its vtable to 0x08CD6A18, clears the bytes at
// +0xA4/+0xA5, then tail-jumps to 0x08B28D34(self+0xA8).
GT_FUNCTION(0x08ACBA80u, Class_08CD6A18_construct_2, Word, (Game &game, Ptr<Object_08ACB73C> self)) {
    {
        GT_FRAME(0x10u);
        Class_08CD6450_construct_2(game, pointer_cast<Object_08A1AA24>(self), table_screen_frame_callbacks, &g_screen_frame_entries);
        self->method_table = methods_08CD6A18;
        self->answer_received = 0u;
        self->fA5 = 0u;
    }
    return RecursiveLock_reset(game, address_of(self->recursive_lock));
}

} // namespace gt::game
