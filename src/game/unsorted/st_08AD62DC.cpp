// Structured rewrites of functions from 08AD62DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C90.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08AD.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD62DC {

using namespace gt::game::structured;

namespace {

// Shuts down the seven sub-modules, then releases the three allocations of the module state at 0x08D405D0 that are still set.
static void tear_down_modules_613(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 state = &g_sound_system_state;
    for (const u32 shutdown : {0x08AEA0A4u, 0x08ADDF3Cu, 0x08AE2EB4u, 0x08AE687Cu, 0x08ADB4BCu, 0x08AD9FF0u, 0x08AEB3BCu}) call(rt, ctx, shutdown);
    const u32 second_handle = word(rt, state + 0x28u);
    if (second_handle != 0u) call(rt, ctx, 0x08AEB8C8u, {second_handle});
    const u32 first_handle = word(rt, state + 0x24u);
    if (first_handle != 0u) call(rt, ctx, 0x08AEB8C8u, {first_handle});
    const u32 block = word(rt, state + 0x18u);
    if (block != 0u) call(rt, ctx, 0x08AD85C8u, {block});
}

} // namespace

} // namespace st_08AD62DC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AD62DC;

// Forwards to the virtual function at slot +0x1C of the object (self), with the arguments untouched.
GT_FUNCTION(0x08AD62DCu, func_08AD62DC, Word, (Game &game, Ptr<Object_08AD62DC> self)) {
    const Ptr<Object_08AD62DC_table> table = self->table;
    low_word_before(game, table);
    return call_address(game, table->callback, {self}).v0;
}

// When item (a1) is set: 0x08C3E24C on (object, item), its result goes to 0x08B2A934 for object + 0x1C with flag 0, then 0x08B2B800(object, item).
GT_FUNCTION(0x08AD6334u, release_pool_item, Void, (Game &game, Ptr<Object_08AD6334> object, Ptr<Object_08AD6334_1> item)) {
    {
        GT_FRAME(0x10u);
        if (item == 0u) return;
        const u32 value = Class_08CD6FA8_get_slot_index(game, object, item);
        set_bit_4(game, address_of(object->allocation_bitmap), value, 0u);
    }
    push_node_onto_pool_free_list(game, object, pointer_cast<Object_08B2B800_1>(item));
}

// Looks up the current item of the object (a0); when there is one, 0x08B2A934 gets its 0x08C3E24C value with flag 1. Returns the item.
GT_FUNCTION(0x08AD63FCu, acquire_pool_item, Word, (Game &game, Ptr<Object_08AD6334> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AD63FC_result> found = pop_free_node(game, object);
    if (found != 0u) {
        const u32 value = Class_08CD6FA8_get_slot_index(game, object, found);
        set_bit_4(game, address_of(object->allocation_bitmap), value, 1u);
    }
    return found;
}

// Fills out (a1) with {0x08ABB9E8(key a2), extra t0} and returns 1; returns 0 when busy (a3), extra is 0 or nothing is found.
GT_FUNCTION(0x08AD650Cu, find_listeners_by_name, Word, (Game &game, Ptr<Object_08AD1D38_1>, Ptr<Object_08AD1F9C_2> out, u32 key, u32 busy, u32 extra)) {
    GT_FRAME(0x10u);
    out->f0 = 0u;
    u32 stored = 0u;
    if (busy == 0u && extra != 0u) {
        const u32 found = query_listeners_by_name(game, key);
        out->f0 = found;
        if (found != 0u) {
            out->flags = extra;
            stored = 1u;
        }
    }
    return stored;
}

// Teardown of the object (a0): frees what 0x08B2B6F4 returns, releases the pointer at +0x20 when set, then goes to 0x08C3E128.
GT_FUNCTION(0x08AD690Cu, func_08AD690C, Word, (Game &game, Ptr<Object_08AD68C8> object)) {
    {
        GT_FRAME(0x10u);
        const u32 buffer = func_08B2B6F4(game, object);
        gt_libc_free(game, buffer);
        const u32 field_20 = object->f20;
        if (field_20 != 0u) operator_delete(game, field_20);
    }
    return Class_08CD6FA8_destroy(game, pointer_cast<Object_08AD6334>(object));
}

// Shuts down the module whose state is at 0x08D405D0 and clears that state; logs an error when it was not running.
GT_FUNCTION(0x08AD9404u, shut_down_module, Void, (Game &game)) {
    constexpr Ptr<Object_08AD9404_state> state = pointer_cast<Object_08AD9404_state>(&g_sound_system_state);
    constexpr Ptr<Object_08AD9404_log_flags> log_flags = pointer_cast<Object_08AD9404_log_flags>(&g_log_flags);
    GT_FRAME(0x10u);
    const u32 running = state->running;
    if (running == 0u) {
        const u32 flags = log_flags->flags;
          // the address half loaded in the branch's delay slot
        if ((flags & 1u) != 0u) log_formatted_message(game, g_logger->log_handle, text_08C9085C, 0x335u, text_08C909B8);
        return;
    }
    const u32 flags = log_flags->flags;
    state->f4 = 1u;
    if ((flags & 4u) != 0u) print_formatted_message(game, text_08C909D0);
    stop_unflagged_entries_immediately(game, 0u);
    apply_changes_and_update_submodules(game, 0.0f);
    release_listed_records(game);
    wait_until_entries_inactive(game);
    tear_down_modules_613(game.rt, game.ctx);
    const u32 final_flags = log_flags->flags;
    state->running = 0u;
    state->f28 = 0u;
    for (u32 offset = 4u; offset <= 0x24u; offset += 4u) put(game, state + offset, 0u);
    if ((final_flags & 4u) != 0u) print_formatted_message(game, text_08C909F4);
}

// Per-frame update with a time step (f12): clamps it to [0, limit at 0x08CB6070] and runs the sub-module updates between two calls on the handle.
GT_FUNCTION(0x08AD95ECu, update_submodules, Void, (Game &game, float step)) {
    constexpr Ptr<Object_08AD95EC_state> state = pointer_cast<Object_08AD95EC_state>(&g_sound_system_state);
    GT_FRAME(0x20u);
    wait_semaphore_if_present(game, state->semaphore);
    const float limit = g_submodule_limit;
    float clamped = limit;  // also for a NaN step
    if (step < limit) clamped = step < 0.0f ? 0.0f : step;
    for (const u32 update : {0x08ADE5A4u, 0x08AE63E0u, 0x08AE9250u, 0x08AEB4CCu, 0x08ADE8C4u}) call_address(game, update, {}, {clamped});
    signal_semaphore_if_present(game, state->semaphore);
}

// Selects the current index (a0, below 3) of the module state and returns the previous one; logs and returns -1 for any other index.
GT_FUNCTION(0x08AD97D8u, set_current_index, Word, (Game &game, u32 index)) {
    constexpr Ptr<Object_08AD97D8_state> state = pointer_cast<Object_08AD97D8_state>(&g_sound_system_state);
    GT_FRAME(0x10u);
    const u32 previous = state->current_index;
    if (index < 3u) {
        if (previous != index) {
            state->current_index = index;
            mark_all_entries_changed(game);
            return previous;
        }
        return previous;
    }
    if ((g_log_flags->flags & 1u) != 0u) {
        log_formatted_message(game, g_logger->log_handle, text_08C9085C, 0x43Cu, text_08C90A18, index);
    }
    return 0xFFFFFFFFu;
}

// Unless blocked (a0, returned as is): when 0x08AE0968(object a2) has bit 0 set, calls callback (a1) with (object, value a3). Returns 0 otherwise.
GT_FUNCTION(0x08AD98F0u, call_if_entry_enabled, Void, (Game &game, u32 blocked, u32 callback, u32 object, u32 value)) {
    GT_FRAME(0x10u);
    if (blocked != 0u) return;
    const u32 enabled = get_entry_word_2(game, object) & 1u;
    low_word_before(game, enabled);
    if (enabled != 0u) call_address(game, callback, {object, value});
}

// Byte size of an image: format (a0), bytes per unit (a1; a3 for format 6), whether it has the 0x100 header (t0), pixel count (t1).
GT_FUNCTION(0x08AD9B14u, get_image_byte_size, Word, (Game &, u32 format, u32 unit, u32, u32 frame_bytes, u32 has_header, u32 pixels)) {
    u32 result = 0u;
    const s32 count = signed_of(pixels);
    if (count < 0) {
        return pixels;
    }
    switch (format) {
    case 3u: result = static_cast<u32>(count / 28) * unit * 16u; break;
    case 5u: result = static_cast<u32>(count / 6) * unit * 4u; break;
    case 6u:
        if (has_header != 0u) {
            const s32 frames = signed_of(pixels - 0x100u) / 1536;
            const s32 size = signed_of(static_cast<u32>(frames) * frame_bytes);
            result = static_cast<u32>(size > 0 ? size : 0);
        } else {
            const s32 frames = signed_of(pixels + 0x5FFu) / 1536;
            result = static_cast<u32>(frames) * frame_bytes;
        }
        break;
    case 16u:
    case 17u: result = unit * pixels * 4u; break;
    default: result = unit * pixels * 2u; break;
    }
    return result;
}

// Pixel count of an image from its byte size (t1): format (a0), bytes per unit (a1; a3 for format 6). A negative size is returned as is.
GT_FUNCTION(0x08AD9C18u, get_pixel_count, Word, (Game &, u32 format, u32 unit, u32, s32 frame_bytes, u32, s32 size)) {
    u32 result = 0u;
    if (size < 0) {
        return static_cast<u32>(size);
    }
    switch (format) {
    case 3u: result = static_cast<u32>(quotient(size, signed_of(unit * 16u))) * 28u; break;
    case 5u: result = static_cast<u32>(quotient(size, signed_of(unit * 4u))) * 6u; break;
    case 6u: result = static_cast<u32>(quotient(size, frame_bytes)) * 1536u; break;
    case 16u:
    case 17u: result = static_cast<u32>(quotient(size, signed_of(unit * 4u))); break;
    default: result = static_cast<u32>(quotient(size, signed_of(unit * 2u))); break;
    }
    return result;
}

} // namespace gt::game

