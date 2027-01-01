// Structured rewrites of functions from 08AEDC44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C92.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08D41.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/08AE.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/matrices.hpp"
#include "gt/render/pixels.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls 0x08AEDA20(0x08C92370) and, when it returns an object, stores the low byte of scope into its byte at +0x3B.
GT_FUNCTION(0x08AEDC44u, set_record_option_byte, Void, (Game &game, u32 a0, Ptr<Object_08AEDBF8_1> scope)) {
    const u32 self = a0;
    const Ptr<Object_08AEDBF8_1> value = scope;
    GT_FRAME(0x10u);
    const Ptr<Object_08AEDA20_result> object = get_available_record(game, self, text_08C92370);
    if (object != 0u) object->option = value;
}

// Takes the 0x08D41AD0 lock, scans the word table at +0x500 for `target` (count at +0x510), releases the lock; with a
// non-zero `wait` it signals platform::wait_event_flag(+0x4FC, 1 << target) and starts over while the target is found or held at +0x514.
// Returns 1 when found (or held at +0x514), else 0.
GT_FUNCTION(0x08AEEFD4u, check_or_wait_request, Word, (Game &game, u32 target, u32 wait_requested)) {
    constexpr u32 kState = &g_08D41AD0;
    const bool wait = wait_requested != 0u;
    GT_FRAME(0x30u);
    for (;;) {
        platform::wait_semaphore(game, word(game, kState + 0x4F8u), 1, 0u);
        u32 found = 0u;
        const s32 limit = signed_of(word(game, kState + 0x510u));
        if (limit > 0) {
            const u32 base = word(game, kState + 0x50Cu);
            const Ptr<Object_08AEEFD4_slot> table = word(game, kState + 0x500u);
            const s32 divisor = signed_of(word(game, kState + 0x504u));
            u32 index = 0u;
            for (;;) {
                const s32 position = signed_of(base + index);
                const Ptr<Object_08AEEFD4_slot> slot = table + static_cast<u32>(remainder(position, divisor)) * 32u;
                index += 1u;
                if (slot->target == target) {
                    found = 1u;
                    break;
                }
                if (signed_of(index) >= limit) break;
            }
        }
        const u32 answer = word(game, kState + 0x514u) == target ? 1u : found;
        platform::signal_semaphore(game, word(game, kState + 0x4F8u), 1);
        if (answer == 0u || !wait) {
            return answer;
        }
        platform::wait_event_flag(game, word(game, kState + 0x4FCu), 1u << (target & 31u), 0x20u, 0u, 0u);
    }
}

// Calls 0x08AF07C8(index, value) for every entry of the 0x08D41AD0 table (count at +0x544); v0 = 0x08D41AD0 when empty,
// else the result of the last count test.
GT_FUNCTION(0x08AF0910u, stop_all_channels_2, Void, (Game &game, u32 value)) {
    constexpr u32 kTable = &g_08D41AD0;
    GT_FRAME(0x10u);
    const s32 count = signed_of(word(game, kTable + 0x544u));
    if (count <= 0) return;
    u32 index = 0u;
    u32 more;
    do {
        stop_and_free_channel(game, index, value);
        const u32 limit = word(game, kTable + 0x544u);
        index += 1u;
        more = signed_of(index) < signed_of(limit) ? 1u : 0u;
    } while (more != 0u);
}

// Once per object (byte flag at +0x310 set on entry; a set flag returns it in v0): runs the vtable +0xC of the handler at
// +0x2B0 (or 0x08B56790 with 6) and 0x08B4E734 / 0x08B507B8 on the block at +0x2C0, then stores the negated floats
// +0x20..+0x28 of the block into +0x300..+0x308 and clears +0x30C.
GT_FUNCTION(0x08AF1378u, update_matrix_once, Void, (Game &game, Ptr<Object_08AF1378> self)) {
    GT_FRAME(0x50u);
    const u32 flag = u8_at(game, self + 0x310u);
    if (flag != 0u) return;
    put8(game, self + 0x310u, 1u);
    const Ptr<Object_0886CBE8_1> block = address_of(self->block);
    const u32 object = self->f2B0;
    if (object != 0u) {
        call_virtual(game, object, 0xCu, {frame.at(0u), object, 0u, 1u});
        copy_matrix4_vfpu(game, block, frame.at(0u));
        func_08B507B8(game, block);
    } else {
        render::get_matrix(game, 6u, block, 0u, 1u);
    }
    self->block.position.x = -block->m20;
    self->block.position.y = -block->m21;
    put(game, self + 0x30Cu, 0u);
    self->block.position.z = -block->m22;
}

// Switches the graphics state around a draw: fills a 0x40-byte frame block, scales its +0x38 float by this[0x20], hands it
// back, draws through 0x08AF22A4(this, drawn_object) between state toggles and calls 0x08B58218(4) when byte this[0x24] is set.
GT_FUNCTION(0x08AF219Cu, Class_08CD7068_draw_with_scaled_matrix, Word, (Game &game, Ptr<Object_08AF219C> value, Ptr<Object_08AF1068_1> drawn_argument)) {
    const Ptr<Object_08AF219C> self = value;
    const Ptr<Object_08AF1068_1> drawn_object = drawn_argument;
    GT_FRAME(0x50u);
    render::select_matrices(game, 1u);
    render::push_matrix(game);
    render::store_matrix(game, frame.at(0u));
    const float scale = self->scale;
    put_float(game, frame.at(0x38u), psp_mul(float_at(game, frame.at(0x38u)), scale));
    render::load_matrix(game, frame.at(0u));
    render::select_matrices(game, 0u);
    Class_08CD7098_draw_with_depth_range(game, pointer_cast<Object_08AF22A4>(self), drawn_object);
    render::select_matrices(game, 1u);
    render::pop_matrix(game);
    render::select_matrices(game, 0u);
    const u32 result = self->f24;
    if (result != 0u) return render::clear(game, 4u);
    return result;
}

// Calls vtable[0x10](object, first, second) on every object pointer in the list [self+4, self+8).
GT_FUNCTION(0x08AF2500u, Class_08CD70F8_forward_pair_to_items, Void, (Game &game, Ptr<Object_08869D1C_1> self, u32 first, u32 second)) {
    GT_FRAME(0x20u);
    const u32 end = self->end;
    for (Ptr<u32> cursor = self->begin; cursor != end; ++cursor) {
        const u32 object = *cursor;
        call_virtual(game, object, 0x10u, {object, first, second});
    }
}

// Calls vtable[0xC](object, first, second) on every object pointer in the list [self+4, self+8).
GT_FUNCTION(0x08AF25D0u, Class_08CD70F8_dispatch_pair_to_items, Void, (Game &game, Ptr<Object_08869D1C_1> self, u32 first, u32 second)) {
    GT_FRAME(0x20u);
    const u32 end = self->end;
    for (Ptr<u32> cursor = self->begin; cursor != end; ++cursor) {
        const u32 object = *cursor;
        call_virtual(game, object, 0xCu, {object, first, second});
    }
}

// Stores target into destination, gets a 16-byte record from 0x08AF296C(target) and tail-calls 0x08BD3210(record, record[0], record[4]).
GT_FUNCTION(0x08AF2B70u, set_target_and_clear_elements, Void, (Game &game, Ptr<Object_08AF2B70> destination, Ptr<Object_08AF1068_1> target)) {
    const Ptr<Object_08AF2B70> self = destination;
    const Ptr<Object_08AF1068_1> value = target;
    {
        GT_FRAME(0x10u);
        self->target = value;
        const Ptr<Object_08AF2B70_record> record = func_08AF296C(game, value);
        const u32 first = record->f0;
        const u32 second = record->f4;
        frame.close();
        erase_8byte_element_range(game, pointer_cast<Object_08BD3210>(record), first, second);
    }
}

// Allocates a 0xA8-byte record with 0x08B62344 and fills it with first, second, 0.5f at +0x18, 2000.0f at +0x60, 1.0f at +0x50,
// +0x58, +0x5C, bytes 1 at +0x4C, +0x54, +0x55 and zero elsewhere; out[0] = record. The guarded static at 0x08D77280 is
// acquired once (0x08B6441C / 0x08B64494, setting 0x08D77288 = 0x08CD7138); out[4] = 0x08D77288.
GT_FUNCTION(0x08AF2ECCu, Class_08CD7138_construct_2, Void, (Game &game, Ptr<Object_08AF1068_1> out, u32 first, u32 second)) {
    constexpr Ptr<s8> kGuard = &g_08D77280;
    constexpr u32 kInstance = &g_08D77288;
    GT_FRAME(0x20u);
    const Ptr<Object_08AF26C0_object> record = static_cast<u32>(operator_new(game, 0xA8u));
    record->f48 = 0u;
    record->f44 = 0u;
    record->f0 = first;
    record->f4 = second;
    record->f18 = 0.5f;
    record->f60 = 2000.0f;
    record->f54 = 1u;
    record->f50 = 1.0f;
    record->f40 = 0u;
    for (const u32 offset : {8u, 0xCu, 0x10u, 0x14u, 0x1Cu, 0x20u, 0x24u, 0x34u}) put(game, record + offset, 0u);
    record->f55 = 1u;
    record->f58 = 1.0f;
    record->f5C = 1.0f;
    record->f38 = 0u;
    record->f3C = 0u;
    record->f4C = 1u;
    record->fA4 = 0u;
    record->f28 = 0u;
    record->f2C = 0u;
    record->f30 = 0u;
    out->state = pointer_cast<Object_08AF29B8_answer>(record);
    const u32 guard = static_cast<u32>(*kGuard);
    if (guard == 0u) {
        const u32 acquired = static_cast<u32>(cxa_guard_acquire(game, kGuard));
        if (acquired != 0u) {
            put(game, kInstance, methods_08CD7138);
            cxa_guard_release(game, pointer_cast<Object_08B64494>(kGuard));
        }
    }
    out->instance = kInstance;
}

// Lets the handler at object[4] (or object[8]) fill a frame block through its vtable +0xC, lowers the frame's +0x30
// float by object[0xC] and passes the block to 0x08B4E734(self, block); with no handler 0x08AF4088(self, object) runs.
// v0 = self.
GT_FUNCTION(0x08AF3000u, Class_08CD7168_build_view_matrix, Word, (Game &game, Ptr<u32> value, Ptr<Object_08AF3000_1> handler_owner)) {
    const Ptr<u32> self = value;
    const Ptr<Object_08AF3000_1> object = handler_owner;
    GT_FRAME(0x50u);
    Ptr<Object_08AF3000_handler> handler = object->handler;
    if (handler == 0u) handler = object->fallback_handler;
    if (handler == 0u) {
        get_source_view_matrix(game, self, object);
    } else {
        call_virtual(game, handler, 0xCu, {frame.at(0u), handler});
        const float lowered = float_at(game, frame.at(0x30u)) - object->fC;
        put_float(game, frame.at(0x30u), lowered);
        copy_matrix4_vfpu(game, self, frame.at(0u));
    }
    return self;
}

// Calls 0x08AF43B4(this) and 0x08AF43D0(this, second), then tail-calls 0x08AF43EC(this, third).
GT_FUNCTION(0x08AF4408u, set_look_at_vectors, Void, (Game &game, Ptr<Object_08872548_1> self, u32 first, Ptr<Object_08AF43D0_1> second, Ptr<Object_08AF43EC_1> third)) {
    {
        GT_FRAME(0x10u);
        set_position_3(game, pointer_cast<Object_08AF43B4>(self), first);
        set_forward_vector(game, self, second);
        frame.close();
        set_up_vector(game, pointer_cast<Object_08AF43EC>(self), third);
    }
}

} // namespace gt::game
