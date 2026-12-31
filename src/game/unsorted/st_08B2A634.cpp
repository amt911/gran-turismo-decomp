// Structured rewrites of functions from 08B2A634 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C93.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D68.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/clock.hpp"
#include "gt/platform/dialogs.hpp"
#include "gt/platform/machine.hpp"
#include "gt/platform/modules.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Forwards a0-a2 with a3 = 0x08B2A3D0 and a fifth argument pointing to a stack pair {a3, t0}. With t0 == 0 it tail-jumps
// to 0x08C501D8, otherwise it calls 0x08C501E0.
GT_FUNCTION(0x08B2A634u, unshuffle_elements_2, Void, (Game &game, Ptr<Object_08B2A634> first, u32 second, Ptr<Object_08B1EDE8> third, u32 value, u32 extra)) {
    {
        GT_FRAME(0x20u);
        GT_LOCAL(Object_08C501E0_4, local_0, 0u);
        if (extra != 0u) {
            local_0.limit = value;
            local_0.span = extra;
            unshuffle_ring_elements(game, first, second, third, 0x08B2A3D0u, &local_0);
            return;
        }
    }
    func_08C501D8(game, first, second, third, 0x08B2A3D0u);
}

// Asks 0x08B2A680(a2, a3, t0, 0; two float constants) for a length; unless negative, copies that many bytes from a2 + 8
// to a0. Returns 1 when copied, 0 otherwise.
GT_FUNCTION(0x08B2A7ECu, copy_decrypted_data, Word, (Game &game, Ptr<Object_0880D054_2> destination, u32, Ptr<Object_08B2A680> source, u32 second, u32 third)) {
    GT_FRAME(0x10u);
    const s32 length = signed_of(decrypt_and_verify_buffer(game, source, second, third, 0u, float_of(0x3EA770CAu), float_of(0x3F5BC524u)));
    u32 copied = 0u;
    if (length >= 0) {
        gt_libc_memcpy(game, destination, address_of(source->body), static_cast<u32>(length));
        copied = 1u;
    }
    return copied;
}

// Unlinks the node at a1 from the table a0: previous at +8, next at +0xC, list heads at table + 0x10 + 4 * index, the index
// given by 0x08B2C4A4. Returns table + 4 * index.
GT_FUNCTION(0x08B2C720u, unlink_free_block, Void, (Game &game, Ptr<Object_08B2C2E0> table, Ptr<Object_08B2C42C_1> node)) {
    GT_FRAME(0x10u);
    const u32 index = get_size_class_index(game, table, node->next - node);
    const Ptr<Object_08B2C42C_1> previous = node->previous_free;
    const Ptr<Object_08B2C42C_1> next = node->next_free;
    if (previous == 0u) {
        table->free_lists[index] = next;
    } else {
        previous->next_free = next;
    }
    if (next != 0u) next->previous_free = previous;
}

// Sets the vtable 0x08CDA710 of object a0, runs 0x08B2C2C8 on its member at +0x58, then tail-calls 0x08B2C8A0(a0, a1, a2).
GT_FUNCTION(0x08B2C9B0u, Class_08CDA710_construct_2, Word, (Game &game, Ptr<Object_08B2C2E0> object, u32 first, u32 second)) {
    {
        GT_FRAME(0x10u);
        object->method_table = methods_08CDA710;
        func_08B2C2C8(game, address_of(object->lock));
    }
    return init_memory_pool(game, object, first, second);
}

// Event handler: a1 + 4 holds event bits. Unless 0x08D68CF8 is 1, bit 0x80 with bit 1 starts a worker (handle kept at
// 0x08D68D58); with other bits it sets the state 0x08D68D40. The busy byte is 0x08D68D4C. Returns 0.
GT_FUNCTION(0x08B2D314u, handle_event_bits, Word, (Game &game, u32, Ptr<Object_08B2D314_1> message)) {
    constexpr Ptr<Object_08B2D314_state_address> state_address = &g_usb_event_state;
    constexpr Ptr<u8> busy_address = &g_usb_transfer_busy;
    constexpr Ptr<Object_08B2D314_handle_address> handle_address = &g_event_handle;
    GT_FRAME(0x20u);
    const u32 running = g_usb_send_state;
    *busy_address = 1u;
    if (running == 1u) {
        *busy_address = 0u;
        return 0u;
    }
    const u32 events = message->events;
    if ((events & 0x80u) == 0u) {
        *busy_address = 0u;
        return 0u;
    }
    if ((events & 1u) != 0u) {
        put(game, frame.at(0u), 0xFFu);
        state_address->state = 1u;
        const s32 handle = platform::create_thread(game, text_08CB53E8, 0x08B2D824u, 0x20u, 0x1000, 0x00200000u, 0u);
        handle_address->f0 = handle;
        if (handle < 0) {
            state_address->state = 2u;
        } else {
            platform::start_thread(game, handle, 4, frame.at(0u));
            *busy_address = 0u;
        }
        return 0u;
    }
    u32 state = 8u;
    if ((events & 2u) != 0u) {
        state = 3u;
    } else if ((events & 0x40u) != 0u) {
        state = 4u;
    } else if ((events & 0x20u) != 0u) {
        state = 5u;
    } else if ((events & 8u) != 0u) {
        state = 6u;
    } else if ((events & 0x10u) != 0u) {
        state = 7u;
    }
    state_address->state = state;
    *busy_address = 0u;
    return 0u;
}

// Shutdown: closes the handle at 0x08CE0C78 if not negative (and sets it to -1), then releases and clears the positive
// value at 0x08D68D64.
GT_FUNCTION(0x08B2DD88u, unregister_power_callback, Void, (Game &game)) {
    constexpr Ptr<u32> handle_address = &g_08CE0C78;
    constexpr Ptr<u32> block_address = &g_08D68D64;
    GT_FRAME(0x10u);
    const s32 handle = signed_of(*handle_address);
    if (handle >= 0) {
        platform::power_unregister_callback(game, handle);
        *handle_address = 0xFFFFFFFFu;
    }
    const s32 block = signed_of(*block_address);
    if (block > 0) {
        platform::delete_callback(game, block);
        *block_address = 0u;
    }
}

// Reads a 64-bit value through platform::rtc_get_current_tick, platform::rtc_convert_utc_to_local_time, platform::rtc_set_tick and 0x08B2DE94 using stack buffers; returns -1 (both
// words) when the first or third step answers nonzero.
GT_FUNCTION(0x08B2DEE4u, get_local_time_seconds, DoubleWord, (Game &game)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08B2DE94, local_10, 0x10u);
    if (platform::rtc_get_current_tick(game, frame.at(0u)) != 0) {
        return pair(0xFFFFFFFFu, 0xFFFFFFFFu);
    }
    platform::rtc_convert_utc_to_local_time(game, frame.at(0u), frame.at(8u));
    if (platform::rtc_set_tick(game, address_of(local_10), frame.at(8u)) != 0) {
        return pair(0xFFFFFFFFu, 0xFFFFFFFFu);
    }
    return get_record_total_seconds(game, &local_10);
}

// Samples the 64-bit difference 0x08B2DEE4() - 0x08B2DF58() until it comes out the same twice in a row, and returns it.
GT_FUNCTION(0x08B2DFB4u, get_local_time_offset, DoubleWord, (Game &game)) {
    GT_FRAME(0x20u);
    u64 previous = ~u64{0};
    while (true) {
        const u64 minuend = get_local_time_seconds(game);
        const u64 subtrahend = get_current_time_seconds(game);
        const u64 difference = minuend - subtrahend;
        if (difference == previous) break;
        previous = difference;
    }
    return pair(static_cast<u32>(previous), static_cast<u32>(previous >> 32));
}

// Step of the state object a0. State 1 with a name at +8: builds the path, opens it (retrying), keeps the handle at +0x10
// and sets byte +4. State 2: checks the result of platform::utility_load_module(word +0xC). Any other state returns 2.
GT_FUNCTION(0x08B2EEB8u, step_module_load, Void, (Game &game, Ptr<Object_08B2EDD4> object)) {
    GT_FRAME(0x220u);
    const u32 state = object->state;
    if (state == 2u) {
        const s32 code = platform::utility_load_module(game, object->module_id);
        if (code == 0x80111102u) {
            return;
        }
        if (code != 0x80020139u && code >= 0) object->active = 1u;
        return;
    }
    if (state != 1u) {
        return;
    }
    const Ptr<u8> name = object->name;
    if (name == 0u) return;
    const u32 path = frame.at(0u);
    const u32 builder = frame.at(0x100u);
    const u32 text = frame.at(0x10Cu);
    put(game, builder + 4u, 0x100u);
    put(game, builder, text);
    put(game, builder + 8u, 0u);
    put8(game, text, 0u);
    copy_normalized_path(game, builder, text_08CB5488);
    append_path_components(game, builder, object->name);
    append_string_to_buffer(game, builder, table_module_load_text);
    call_on_resolved_object(game, word(game, builder), path, 0x100u);
    s32 handle = platform::load_module(game, path, 0u, 0u);
    while (handle <= 0) {
        delay_briefly(game);
        handle = platform::load_module(game, path, 0u, 0u);
    }
    object->handle = handle;
    platform::start_module(game, handle, 0u, 0u, 0u, 0u);
    object->active = 1u;
}

} // namespace gt::game

