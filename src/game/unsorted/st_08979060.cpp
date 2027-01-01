// Structured rewrites of functions from 08979060 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA2.hpp"
#include "gt/globals/08CA3.hpp"
#include "gt/globals/08CB8.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08979060 {

using namespace gt::game::structured;

namespace {

// The object in `*entry` (a null one is reported) is asked for its value through virtual +0x3C.
static u32 entry_value_342(Runtime &rt, AllegrexContext &ctx, u32 entry) {
    const u32 object = word(rt, entry);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {text_08CA2F84});
    return call_virtual(rt, ctx, object, 0x3Cu, {object});
}

// Releases the string whose data pointer is in `*text` (the shared empty string is left alone); `scratch` is a stack byte
// slot for the deallocation.
static void release_text_342(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    give(ctx, &g_empty_string_sentinel);
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

} // namespace st_08979060
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08979060;

// Two-argument native: passes the two entries' values to `combine` and stores its float answer as a new object in *out.
static u32 combine_entries_342(Game &game, u32 value, u32 source, u32 argument_count, u32 entry_array, u32 combine) {
    const u32 out = value;
    const u32 count = argument_count;
    const u32 entries = entry_array;
    GT_FRAME(0x30u);
    if (count != 2u) return 2u;
    GT_LOCAL(u32, holder, 4u);
    GT_LOCAL(u32, created, 0u);
    mUpdateContext_holder_from(game, &holder, source);
    const u32 self = holder;
    if (self == 0u) gt_core_null_object_check(game);
    const u32 first = entry_value_342(game.rt, game.ctx, entries);
    const u32 second = entry_value_342(game.rt, game.ctx, entries + 4u);
    const float result = call_address(game, combine, {self, first, second}).f0;
    adhoc_new_float_object(game, address_of(created), result);
    if (out != address_of(created)) gt_core_holder_reset(game, out, created);
    gt_core_holder_destroy(game, &created);
    return gt_core_holder_destroy(game, &holder);
}

// Property accessor for the signed halfword at +0x176: with no arguments returns it as a new integer in *out,
// with one sets it from the object in the argument list.
GT_FUNCTION(0x08979060u, mUpdateContext_repeat_speed, Word, (Game &game, u32 out, u32 source, u32 count, u32 entries)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, holder, 4u);
    if (count == 0u) {
        GT_LOCAL(u32, created, 0u);
        mUpdateContext_holder_from(game, &holder, source);
        const Ptr<Object_08979060_self> self = holder;
        if (self == 0u) gt_core_null_object_check(game);
        adhoc_new_integer_object(game, address_of(created), static_cast<u32>(self->f176));
        if (out != address_of(created)) gt_core_holder_reset(game, out, created);
        gt_core_holder_destroy(game, &created);
        return gt_core_holder_destroy(game, &holder);
    }
    if (count != 1u) return 1u;
    mUpdateContext_holder_from(game, &holder, source);
    const Ptr<Object_08979060_self_v2> self = holder;
    if (self == 0u) gt_core_null_object_check(game);
    const u32 value = entry_value_342(game.rt, game.ctx, entries);
    self->f176 = value;
    return gt_core_holder_destroy(game, &holder);
}

// Native of two arguments: the float from 0x089771F4, put in the result holder `out`.
GT_FUNCTION(0x0897930Cu, MUpdateContext_getPadAnalogChannel, Word, (Game &game, u32 out, u32 source, u32 count, u32 entries)) {
    return combine_entries_342(game, out, source, count, entries, 0x089771F4u);
}

// Native of two arguments: the float from 0x08977290, put in the result holder `out`.
GT_FUNCTION(0x08979410u, MUpdateContext_getLastPadAnalogChannel, Word, (Game &game, u32 out, u32 source, u32 count, u32 entries)) {
    return combine_entries_342(game, out, source, count, entries, 0x08977290u);
}

// With at least one argument (a2 > 0), passes the value of the first one (a3) to 0x089798C0 on the current object.
GT_FUNCTION(0x08979910u, MUpdateContext_removeTickCallback, Void, (Game &game, u32, u32 source, s32 count, u32 entries)) {
    GT_FRAME(0x20u);
    if (count <= 0) return;
    GT_LOCAL(u32, holder, 0u);
    mUpdateContext_holder_from(game, &holder, source);
    const u32 self = holder;
    if (self == 0u) gt_core_null_object_check(game);
    const u32 value = entry_value_342(game.rt, game.ctx, entries);
    clear_tick_callback_slot(game, self, value);
    gt_core_holder_destroy(game, &holder);
}

// Resets the four holders at a0 + 0x19C, each from a temporary built by 0x08A76AAC with 0x08CF6ED8.
GT_FUNCTION(0x0897999Cu, clear_tick_callbacks, Void, (Game &game, Ptr<Object_089771F4> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, temporary, 0u);
    u32 slot = self + 0x19Cu;
    for (u32 i = 0u; i != 4u; ++i, slot += 4u) {
        Holder_copy_2(game, address_of(temporary), &g_empty_holder);
        if (slot != address_of(temporary)) gt_core_holder_reset(game, slot, temporary);
        gt_core_holder_destroy(game, &temporary);
    }
}

// Resets the object a0: clears its flags and holders, updates its view, copies the pair at +0x74 to +0x7C, empties the
// list at +0x18 under the lock at +0x20, and ends in 0x08A5BC6C.
GT_FUNCTION(0x08979A6Cu, mUpdateContext_reset_state, Word, (Game &game, Ptr<Object_089771F4> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_089FD5AC> list = address_of(self->event_list);
        const u32 lock = self + 0x20u;
        self->callback = 0u;
        self->enabled = 0u;
        clear_tick_callbacks(game, self);
        reset_two_holder_lists(game, self);
        const u32 view = func_08977260(game, pointer_cast<Object_08977260>(self));
        call_virtual(game, view, 0x198u, {view});
        const Ptr<Object_0897876C_end_word> first = self->signal_waiter.node.f0;
        const u32 second = self->signal_waiter.node.f4;
        self->signal_waiter.node.f8.count = first;
        self->signal_waiter.node.f8.interrupt_state = second;
        gt_libc_page_heap_heap_lock(game, lock);
        clear_release_handle_holder_list(game, pointer_cast<Object_08BEDD64>(list));
        self->event_list.head = pointer_cast<Object_08BEDE24_1>(list);
        list->tail = list;
        gt_libc_page_heap_heap_unlock(game, lock);
    }
    return func_08A5BC6C(game);
}

// Constructor from a 3x3 float matrix source_matrix: base 0x08A76ACC, vtable 0x08CB8E48, then copies the matrix to +0x14, column by column.
GT_FUNCTION(0x0897D76Cu, mTransform_construct, Void, (Game &game, Ptr<mTransform> value, u32 source_matrix)) {
    const Ptr<mTransform> self = value;
    const u32 source = source_matrix;
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mTransform;
    const Ptr<Object_0897D76C_matrix> matrix = address_of(self->matrix);
    for (u32 column = 0u; column < 3u; ++column) {
        for (u32 row = 0u; row < 3u; ++row) {
            const u32 offset = row * 0xCu + column * 4u;
            put_float(game, matrix + offset, float_at(game, source + offset));
        }
    }
}

// Sets up the object a0: passes a formatted string to its virtual +0x108, stores a weak reference to the handle of
// 0x08A76A94 at +0x38, and registers its handlers by name.
GT_FUNCTION(0x0897E0ACu, mTransform_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B85EB8, text, 4u);
    const Ptr<Object_0880FA20_table> table = object->method_table;
    const u32 set_text = table->registration_method;
    String_from_text(game, &text, text_08CA334C, frame.at(1u));
    call_address(game, set_text, {object, address_of(text)});
    release_text_342(game.rt, game.ctx, address_of(text), frame.at(0u));
    const Ptr<Object_08808D54> handle = hObject_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> old = word(game, object + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, object + 0x38u, handle);
    register_method_by_symbol(game, object, &g_method_symbol, 0x0897E00Cu);
    register_native_method(game, object, text_08CA3358, 0x0897DC1Cu);
    register_native_method(game, object, text_08CA3360, 0x0897DCECu);
    register_native_method(game, object, text_08CA336C, 0x0897DDBCu);
    register_native_method(game, object, text_08CA3374, 0x0897DE4Cu);
    register_native_method(game, object, text_08CA337C, 0x0897DEDCu);
    return register_native_method(game, object, text_08CA3384, 0x0897DB90u);
}

// Asks 0x089BD4DC about a0 and, when it answers non-null, continues in 0x089A2BF8(answer, a0).
GT_FUNCTION(0x0897E404u, notify_live_target_with_self, Void, (Game &game, Ptr<mToolTipFace> self)) {
    Ptr<Object_089A2BF8> found = 0u;
    {
        GT_FRAME(0x10u);
        found = resolve_cached_live_target(game, pointer_cast<Object_089BD4DC>(self));
    }
    if (found != 0u) func_089A2BF8(game, found, self);
}

// Stores in the holder a0 the object 0x08A6D2D4 builds from a temporary string made by 0x0897F134.
GT_FUNCTION(0x0897FDE0u, mToolTipFace_value, Word, (Game &game, u32 out, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, holder, 4u);
    GT_LOCAL(u32, text, 8u);
    GT_LOCAL(u32, created, 0xCu);
    mToolTipFace_holder_from(game, address_of(holder), source);
    const Ptr<mToolTipFace> self = holder;
    if (self == 0u) gt_core_null_object_check(game);
    get_text_locked(game, address_of(text), self);
    StringObject_make(game, &created, &text);
    if (out != address_of(created)) gt_core_holder_reset(game, out, created);
    gt_core_holder_destroy(game, &created);
    release_text_342(game.rt, game.ctx, address_of(text), frame.at(0u));
    return gt_core_holder_destroy(game, &holder);
}

// Property accessor for the float at +0x1B0: with no arguments (count <= 0) returns it as a new float in *out, else sets
// the fields at +0x134 / +0x1B0 (and the flag at +0x1B4) from virtual +0x54 of the object in the argument list.
GT_FUNCTION(0x08981718u, mToolTipFace_scale_y, Word, (Game &game, u32 out, u32 source, s32 count, Ptr<Object_08981718_3> entries)) {
    GT_FRAME(0x20u);
    if (count <= 0) {
        GT_LOCAL(u32, holder, 4u);
        GT_LOCAL(u32, created, 8u);
        mToolTipFace_holder_from(game, address_of(holder), source);
        const Ptr<Object_08981718_self> self = holder;
        if (self == 0u) gt_core_null_object_check(game);
        adhoc_new_float_object(game, address_of(created), self->f1B0);
        const u32 contents = created;
        if (out != address_of(created)) {
            gt_core_holder_reset(game, out, contents);
            gt_core_holder_destroy(game, &created);
        } else {
            gt_core_holder_destroy(game, &created);
        }
        return gt_core_holder_destroy(game, &holder);
    }
    GT_LOCAL(u32, holder, 0u);
    mToolTipFace_holder_from(game, address_of(holder), source);
    const Ptr<Object_08981718_self_v2> self = holder;
    if (self == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08981718_object> object = entries->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 get_float = object->method_table->f54;
    low_word_before(game, get_float);
    const float value = call_pointer(game, get_float, {object}).f0;
    const Ptr<Object_08981718_fields> fields = address_of(self->fF0);
    fields->fC4 = 1u;
    fields->fC0 = value;
    fields->f44 = value;
    return gt_core_holder_destroy(game, &holder);
}

} // namespace gt::game
