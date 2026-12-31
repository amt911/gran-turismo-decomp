// Structured rewrites of functions from 08AC1F40 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CD6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/files.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// With a3 (the size) under 0x44 clears the two words at a0. Otherwise prepares a2 through 0x08AC1EAC when set, stores a2
// at a0, takes a 0x14-byte block with vtable 0x08CD65C0 and a2 as its data, links it at a0 + 4 and calls 0x08B8E380 on
// a0 + 4. Answers a0.
GT_FUNCTION(0x08AC1F40u, Class_08CD65C0_construct, Void, (Game &game, Ptr<Object_08AC1F40> self, Ptr<Object_08AC1E18_1> source, Ptr<Object_0887D38C> data, u32 size)) {
    GT_FRAME(0x10u);
    if (size < 0x44u) {
        self->f0 = 0u;
        self->f4 = 0u;
    } else {
        if (data != 0u) Class_08CD6530_construct_2(game, data, source);
        self->f0 = data;
        const Ptr<Object_08C3C850> answer = static_cast<u32>(operator_new(game, 0x14u));
        const Ptr<Object_08C3C850> block = answer;
        block->method_table = methods_08CD65C0;
        block->f4 = 1u;
        block->f8 = 1u;
        block->child = data;
        self->f4 = block;
        ignore_variadic_arguments(game, self + 4u, data, data, 1u);
    }
}

// When word(a0 + 4) is set, calls virtual +0x34 of the object word(a0) with a1 = word(a0 + 4), then virtual +0x38 of the
// object word(a0) with a1 = word(a0 + 4), and clears word(a0 + 4). Either way clears the byte at a0 + 8.
GT_FUNCTION(0x08AC2EECu, stop_and_release_handle, Word, (Game &game, Ptr<Object_08AC2EEC> self)) {
    GT_FRAME(0x10u);
    const u32 pointer = self->f4;
    u32 result = pointer;
    if (pointer != 0u) {
        const u32 object = self->f0;
        call_virtual(game, object, 0x34u, {object, pointer}, {0.0f});
        const u32 again = self->f0;
        result = call_virtual(game, again, 0x38u, {again, self->f4}).v0;
        self->f4 = 0u;
    }
    self->f8 = 0u;
    return result;
}

// Pumps up to `count` entries of the stream *self through platform::dread, advancing the cursor at self+8 each time.
// A negative stream or a non-positive answer gives 0; exhausting the count (or a non-positive count) gives 1.
GT_FUNCTION(0x08AC3570u, skip_directory_entries, Word, (Game &game, Ptr<Object_08AC2D10> self, u32 count)) {
    GT_FRAME(0x170u);
    const u32 stream = self->stream;
    if (signed_of(stream) < 0) {
        return 0u;
    }
    put(game, frame.at(0x158u), 0u);
    if (signed_of(count) <= 0) {
        return 1u;
    }
    u32 done = 0u;
    for (;;) {
        const s32 answer = platform::dread(game, self->stream, frame.at(0u));
        self->cursor += 1u;
        ++done;
        if (answer <= 0) {
            return 0u;
        }
        if (done == count) {
            return 1u;
        }
    }
}

// Mode `mode` (0 or 1) with priority `priority` == 0xFFFF: registers (mode 1) or unregisters (mode 0) the three
// script objects and tail-calls the frame builder. A wrong priority answers 0xFFFF, any other mode answers 1.
GT_FUNCTION(0x08AC46B8u, manage_three_script_objects, Word, (Game &game, u32 mode, u32 priority)) {
    {
        GT_FRAME(0x10u);
        if (mode == 1u) {
            if (priority != 0xFFFFu) return 0xFFFFu;
            Class_08CD6090_construct(game, &g_mp3_config, text_08CB470C, 1u);
            Class_08CD60A8_construct(game, pointer_cast<Object_08C3C1B4>(&g_mp3_pool));
            LightMutex_create(game, &g_mp3_pool_lock);
        } else if (mode == 0u) {
            if (priority != 0xFFFFu) return 0xFFFFu;
            LightMutex_delete_mutex(game, &g_mp3_pool_lock);
            Class_08CD60A8_destroy(game, pointer_cast<Object_08C3C1B4>(&g_mp3_pool));
        } else {
            return 1u;
        }
    }
    if (mode == 1u) {
        return init_module_entry(game, &g_mp3_module_entry, 2u, 0x304u);
    } else {
        return Class_08CD6090_destroy(game, &g_mp3_config);
    }
}

// Runs 0x08AC7140 on self (a0, with the other arguments as they came), then tail-calls 0x08B28DC4(self).
GT_FUNCTION(0x08AC718Cu, release_atrac_member_of_08ac766c, Void, (Game &game, Ptr<Object_08AC6FE0> self)) {
    {
        GT_FRAME(0x10u);
        release_atrac_id(game, self);
    }
    LightMutex_delete_mutex(game, self);
}

// (a0 = owner, a1 = name, flag_word = a flag byte, f12/f13/f14 = three floats): returns 0 when a1 is null or no object is
// available, otherwise takes an object under the heap lock, sets it up with the name and floats and returns it.
GT_FUNCTION(0x08AC800Cu, Class_08CD6740_start_stream_playback, Word,
            (Game &game, Ptr<Object_08AC6A10> owner, Ptr<u8> name, u32 flag_word, float first_value, float stored_value, float second_value)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x30u);
    if (name == 0u) {
        return 0u;
    }
    Ptr<Object_08AC69F4> object = 0u;
    gt_libc_page_heap_heap_lock(game, &g_stream_pool_lock);
    if (g_08CFFD70 != 0u) {
        object = pop_free_node(game, &g_stream_pool);
        if (object != 0u) reset_stream_playback_object(game, object);
    }
    gt_libc_page_heap_heap_unlock(game, &g_stream_pool_lock);
    if (object == 0u) {
        return 0u;
    }
    object->f0 = owner;
    libc_strncpy(game, object + 0x34u, name, 0x3FFu);
    start_fade_in_2(game, object, first_value);
    object->f438.archive_data.file_request.method_table = std::bit_cast<u32>(stored_value);
    object->f438.archive_data.file_request.f14 = flag;
    set_value_scaled_by_11250(game, object, second_value);
    dispatch_callback_to_worker(game, object);
    return object;
}

} // namespace gt::game
