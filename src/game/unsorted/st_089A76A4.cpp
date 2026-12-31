// Structured rewrites of functions from 089A76A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CA5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089A76A4 {

using namespace gt::game::structured;

namespace {

// The holder that 0x089AB370 puts at `holder` (with the function's own second argument) and the object in it.
static u32 fetch_object_066(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    call(rt, ctx, 0x089AB370u, {holder, argument(ctx, 1)});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {text_08CA50C4});
    return object;
}

// Stores the new value held at `result` in `slot`, then destroys the two temporary holders.
static void return_value_066(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 result, u32 holder) {
    if (slot != result) call(rt, ctx, guest::holder_reset, {slot, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Virtual +0x1B8 and +0x19C on the object in `holder`, if there is one.
static void notify_held_066(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    const u32 first = word(rt, holder);
    if (first == 0u) return;
    call_virtual(rt, ctx, first, 0x1B8u, {first});
    const u32 target = word(rt, holder);
    if (target == 0u) call(rt, ctx, guest::null_object_check, {text_08CA4FA4});
    call_virtual(rt, ctx, target, 0x19Cu, {target});
}

// Calls virtual +0xCC of the word at object + `member_offset` with two argument handles made from `value` and `object`.
// `stack` is the caller's 0x20 bytes of locals.
static void send_event_066(Runtime &rt, AllegrexContext &ctx, u32 stack, u32 object, u32 value, u32 member_offset) {
    const u32 object_source = stack;
    const u32 object_handle = stack + 0x4u;
    const u32 value_source = stack + 0x8u;
    const u32 value_handle = stack + 0xCu;
    const u32 result = stack + 0x14u;
    const u32 arguments = stack + 0x18u;
    const u32 arguments_end = stack + 0x20u;
    call(rt, ctx, 0x08A76AA0u, {result});
    for (u32 slot = arguments; slot != arguments_end; slot += 4u) call(rt, ctx, 0x08A76AA0u, {slot});

    put(rt, value_source, value);
    call(rt, ctx, 0x08A76AACu, {value_handle, value_source});
    call(rt, ctx, guest::holder_reset, {arguments, word(rt, value_handle)});
    call(rt, ctx, guest::holder_destroy, {value_handle});

    put(rt, object_source, object);
    call(rt, ctx, 0x08A76AACu, {object_handle, object_source});
    call(rt, ctx, guest::holder_reset, {arguments + 4u, word(rt, object_handle)});
    call(rt, ctx, guest::holder_destroy, {object_handle});

    const u32 member = word(rt, object + member_offset);
    if (member == 0u) call(rt, ctx, guest::null_object_check, {text_08CA4F34});
    call_virtual(rt, ctx, member, 0xCCu, {member, result, 2u, arguments});

    for (u32 slot = arguments_end; slot != arguments;) {
        slot -= 4u;
        call(rt, ctx, guest::holder_destroy, {slot});
    }
    call(rt, ctx, guest::holder_destroy, {result});
}

} // namespace

} // namespace st_089A76A4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089A76A4;

// Sets up `object`: runs its virtual +0x108 on a temporary string, stores a new weak handle at +0x38 and registers
// its handlers and constant pairs.
GT_FUNCTION(0x089A76A4u, mRootTransition_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x80u);
    GT_LOCAL(Object_08BF7F14_2, local_8, 8u);
    const u32 string = frame.at(4u);

    const u32 method = object->method_table->registration_method;
    String_from_text(game, string, text_08CA4F8C, frame.at(1u));
    call_pointer(game, method, {object, string});

    // Drop the string: the shared empty one is never released.
    const u32 text = word(game, string);
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const s32 uses = signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (uses <= 0) String_free_block(game, header);
    }

    const Ptr<Object_08808D54> handle = hObject_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);

    register_method_by_symbol(game, object, &g_method_symbol, 0x089A79F4u);
    register_value_member_with_pair(game, object, table_member_registrations, 0x089A6E24u);
    register_native_method(game, object, text_08CA4F9C, 0x089A7C00u);
    register_native_method(game, object, text_08CA4FAC, 0x089A8144u);
    register_native_method(game, object, text_08CA4FF0, 0x089A7EFCu);
    register_native_method(game, object, text_08CA4FF8, 0x089A7E7Cu);
    register_native_method(game, object, text_08CA5000, 0x089A6964u);

    // Six named ranges, each given as two 8-byte constants copied to the stack.
    const u32 names[] = {text_08CA5008, text_08CA5014, text_08CA501C, text_08CA5030, text_08CA5040, text_08CA5054};
    for (u32 i = 0u; i < 6u; ++i) {
        const Ptr<Object_089A76A4_high_source> high_source = method_08C8C744 - i * 0x10u;
        const Ptr<Object_089A76A4_low_source> low_source = high_source - 8u;
        const u32 high_copy = frame.at(0x68u - i * 0x10u);
        const u32 low_copy = frame.at(0x60u - i * 0x10u);
        const u32 high_first = high_source->f0;
        const u32 high_second = high_source->f4;
        const u32 low_first = low_source->f0;
        const u32 low_second = low_source->f4;
        put(game, high_copy, high_first);
        put(game, high_copy + 4u, high_second);
        put(game, low_copy, low_first);
        put(game, low_copy + 4u, low_second);
        const u32 add_range = i < 2u ? 0x08BF81FCu : 0x08BF8080u;
        call_address(game, add_range, {object, names[i], high_copy, low_copy});
    }

    const u32 first = method_08C8C6E4[0u];
    const u32 second = g_08C8C6E8;
    local_8.f0 = first;
    local_8.f4 = second;
    return register_root_transition_method_pair(game, object, text_08CA5064, &local_8, 0u);
}

// If 0x089A717C(object, value) and 0x089A6EA4(object) accept, notifies the handle from 0x089A6FCC and sends `value`
// to the member at +0x28, then sets state 0.
GT_FUNCTION(0x089A7A38u, clear_root_transition_state, Void, (Game &game, Ptr<mRootTransition> object, u32 value)) {
    GT_FRAME(0x40u);
    if (mRootTransition_root_window(game, object) == 0u) return;
    if (get_first_state(game, object) == 0u) return;
    GT_LOCAL(u32, holder, 0x10u);
    mRootTransition_get_page_out(game, address_of(holder), object);
    notify_held_066(game.rt, game.ctx, address_of(holder));
    if (object->on_page_out_start != 0u) send_event_066(game.rt, game.ctx, frame.at(0u), object, value, 0x28u);
    set_first_state(game, object, 0u);
    set_second_state(game, object, 0u);
    gt_core_holder_destroy(game, &holder);
}

// If 0x089A717C(object, value) accepts and 0x089A6EA4(object) is not 2, notifies the handle from 0x089A7024 and sends
// `value` to the member at +0x30, then sets state 2.
GT_FUNCTION(0x089A7F7Cu, set_root_transition_state_two, Void, (Game &game, Ptr<mRootTransition> object, u32 value)) {
    GT_FRAME(0x40u);
    if (mRootTransition_root_window(game, object) == 0u) return;
    if (get_first_state(game, object) == 2u) return;
    GT_LOCAL(u32, holder, 0x10u);
    mRootTransition_get_page_in(game, address_of(holder), object);
    notify_held_066(game.rt, game.ctx, address_of(holder));
    if (object->on_page_in_start != 0u) send_event_066(game.rt, game.ctx, frame.at(0u), object, value, 0x30u);
    set_first_state(game, object, 2u);
    set_second_state(game, object, 0u);
    gt_core_holder_destroy(game, &holder);
}

// Builds `count` temporary 8-byte entries from `source` (with `values`), passes them to the object's virtual +0x10C
// and frees them.
GT_FUNCTION(0x089A90B4u, draw_scaled_points, Void, (Game &game, Ptr<Object_08809BB0_1> object, Ptr<Object_089A90B4_1> source, u32 count, u32 values)) {
    Ptr<Object_08B4AC54> entries = 0u;
    {
        GT_FRAME(0x20u);
        entries = static_cast<u32>(operator_new_array(game, count * 8u));
        if (signed_of(count) > 0) {
            for (u32 index = 0u; index != count; ++index) {
                multiply_vector2_componentwise(game, entries + index * 8u, source + index * 8u, values);
            }
        }
        call_virtual(game, object, 0x10Cu, {object, g_rounded_rect_texture, count, entries, 0u, 0u});
    }
    if (entries != 0u) operator_delete_array(game, entries);
}

} // namespace gt::game

