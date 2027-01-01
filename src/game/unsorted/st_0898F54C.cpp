// Structured rewrites of functions from 0898F54C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA3.hpp"
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CC8.hpp"
#include "gt/globals/08CC9.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0898F54C {

using namespace gt::game::structured;

namespace {

// Builds a temporary string from `name` in the caller's frame, passes it to the object's virtual +0x108 and releases it.
static void apply_string_344(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 object, u32 name) {
    const u32 text = frame.at(4u);
    const u32 vtable = word(rt, object);
    const u32 method = word(rt, vtable + 0x108u);
    give(ctx, vtable);
    call(rt, ctx, 0x08B85EB8u, {text, name, frame.at(1u)});
    call(rt, ctx, method, {object, text});
    const u32 characters = word(rt, text);
    const u32 header = characters - 0xCu;
    constexpr u32 empty_header = &g_empty_string_sentinel;
    give(ctx, empty_header);
    if (header != empty_header) {
        const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu}));
        if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
}

// Takes a weak reference on `created` and puts it in the object's field +0x38, dropping the one held there.
static void replace_weak_member_344(Runtime &rt, AllegrexContext &ctx, u32 object, u32 created) {
    if (created != 0u) call(rt, ctx, guest::object_retain_weak, {created});
    const u32 previous = word(rt, object + 0x38u);
    give(ctx, previous);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, object + 0x38u, created);
}

} // namespace

} // namespace st_0898F54C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0898F54C;

// The float-property accessor shared by the slot writers: mode 0 wraps the resolved object's float field in a new float
// object and stores it in `out`; mode 1 sets the field from the argument object's virtual +0x54; other modes do nothing.
static u32 float_property_344(Game &game, u32 out, u32 receiver, u32 mode, u32 source, u32 resolver, u32 holder_name, u32 source_name, u32 field) {
    GT_FRAME(0x20u);
    if (mode == 0u) {
        GT_LOCAL(u32, handle, 4u);
        call_address(game, resolver, {address_of(handle), receiver});
        const u32 holder = handle;
        if (holder == 0u) gt_core_null_object_check(game);
        const float value = float_at(game, holder + field);
        GT_LOCAL(u32, result, 8u);
        adhoc_new_float_object(game, address_of(result), value);
        const u32 created = result;
        if (out != address_of(result)) gt_core_holder_reset(game, out, created);
        gt_core_holder_destroy(game, &result);
        return gt_core_holder_destroy(game, &handle);
    }
    if (mode != 1u) return 1u;
    GT_LOCAL(u32, handle, 0u);
    call_address(game, resolver, {address_of(handle), receiver});
    const u32 holder = handle;
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 object = word(game, source);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 method = word(game, word(game, object) + 0x54u);
    low_word_before(game, method);
    const float value = call_address(game, method, {object}).f0;
    put_float(game, holder + field, value);
    return gt_core_holder_destroy(game, &handle);
}

// Float property at holder +0x1F0: with count (a2) <= 0 returns it as a new float object in *a0; otherwise sets it (and its
// copy at +0x174, flag +0x1F4) from the virtual +0x54 of the object at *a3.
GT_FUNCTION(0x0898F54Cu, mTextBoxFace_scale_y, Word, (Game &game, u32 out, u32 receiver, s32 count, Ptr<Object_0898F54C_3> source)) {
    GT_FRAME(0x20u);
    if (count > 0) {
        GT_LOCAL(u32, handle, 0u);
        mTextBoxFace_holder_from(game, address_of(handle), receiver);
        const Ptr<Object_0898F54C_holder> holder = handle;
        if (holder == 0u) gt_core_null_object_check(game);
        const Ptr<Object_0898F54C_object> object = source->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 method = object->method_table->f54;
        low_word_before(game, method);
        const float value = call_pointer(game, method, {object}).f0;
        holder->f1F4 = 1u;
        holder->f1F0 = value;
        holder->f174 = value;
        return gt_core_holder_destroy(game, &handle);
    }
    GT_LOCAL(u32, handle, 4u);
    mTextBoxFace_holder_from(game, address_of(handle), receiver);
    const Ptr<Object_0898F54C_holder_v2> holder = handle;
    if (holder == 0u) gt_core_null_object_check(game);
    const float value = holder->f1F0;
    GT_LOCAL(u32, result, 8u);
    adhoc_new_float_object(game, address_of(result), value);
    const u32 created = result;
    if (out != address_of(result)) gt_core_holder_reset(game, out, created);
    gt_core_holder_destroy(game, &result);
    return gt_core_holder_destroy(game, &handle);
}

// Get (a2 == 0, result in *a0) or set (a2 == 1, from the object at *a3) the float property at +0x178.
GT_FUNCTION(0x0898F644u, mTextBoxFace_shadow_value, Word, (Game &game, u32 out, u32 receiver, u32 mode, Ptr<Object_0898F644_3> source)) {
    return float_property_344(game, out, receiver, mode, source, 0x0898E170u, text_08CA3CB8, text_08CA3C7C, 0x178u);
}

// Get (a2 == 0, result in *a0) or set (a2 == 1, from the object at *a3) the float property at +0x1A0.
GT_FUNCTION(0x0898F95Cu, mTextBoxFace_outline_value, Word, (Game &game, u32 out, u32 receiver, u32 mode, Ptr<Object_0898F644_3> source)) {
    return float_property_344(game, out, receiver, mode, source, 0x0898E170u, text_08CA3CB8, text_08CA3C7C, 0x1A0u);
}

// Calls virtual +0x1A0 on each node of the object's list (+0x84, next at +0x54), then virtual +0x1A4 on the object picks
// the head (+0x84) or the other end (+0x88) for +0x9C; copies +0x94 to +0xA0.
GT_FUNCTION(0x08992008u, mSequenceActor_choose_sequence_attachment, Word, (Game &game, Ptr<mSequenceActor> object)) {
    GT_FRAME(0x10u);
    for (Ptr<Object_08991E44_result> node = object->area.head; node != 0u; node = node->next) {
        call_virtual(game, node, 0x1A0u, {node});
    }
    const bool use_head = call_virtual(game, object, 0x1A4u, {object}).v0 != 0u;
    const Ptr<Object_08991E44_result> chosen = use_head ? Ptr<Object_08991E44_result>(object->area.head) : Ptr<Object_08991E44_result>(object->area.f10);
    object->current_child = chosen;
    const u32 value = object->loop_count;
    object->current_index = value;
    return value;
}

// Destructor: restores the class vtables, drops the weak reference at +0x144, runs the base destructor and tail-calls
// 0x08A5BC54(object, 0x150, 4).
GT_FUNCTION(0x08993F6Cu, mScrollbar_destroy_and_free, Void, (Game &game, Ptr<mScrollbar> object)) {
    {
        GT_FRAME(0x10u);
        const u32 member = object->f144;
        object->method_table = methods_of_mScrollbar;
        object->second_method_table = methods_08CC8C28;
        if (member != 0u) gt_core_object_release_weak(game, member);
        mBox_destroy_2(game, pointer_cast<mBox>(object));
    }
    free_memory(game, object);
}

// Sets up the object: passes the string at 0x08CA4160 to its virtual +0x108, replaces the weak member +0x38 with a new
// object from 0x08A0CF80 and registers the handler 0x08993CAC.
GT_FUNCTION(0x08993FCCu, mScrollbar_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x20u);
    apply_string_344(game.rt, game.ctx, frame, object, text_08CA4160);
    const u32 created = mBox_the_class(game);
    replace_weak_member_344(game.rt, game.ctx, object, created);
    return register_attribute(game, object, text_08CA416C, 0x08993CACu, 0x08993CACu);
}

// Destructor: restores the class vtables, destroys the smart pointers at +0x11C and +0x118 and tail-calls the base
// destructor 0x08A0298C.
GT_FUNCTION(0x08994D78u, mScrollable_destroy_2, Word, (Game &game, Ptr<mScrollable> object)) {
    {
        GT_FRAME(0x10u);
        object->method_table = methods_of_mScrollable;
        object->second_method_table = methods_08CC9118;
        gt_core_holder_destroy(game, object + 0x11Cu);
        gt_core_holder_destroy(game, address_of(object->holder));
    }
    return mComposite_destroy_2(game, pointer_cast<mComposite>(object));
}

// Sets up the object: passes the string at 0x08CA41DC to its virtual +0x108, replaces the weak member +0x38 with a new
// object from 0x08A003B4 and registers three handlers.
GT_FUNCTION(0x08994E6Cu, mScrollable_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x20u);
    apply_string_344(game.rt, game.ctx, frame, object, text_08CA41DC);
    const u32 created = mComposite_the_class(game);
    replace_weak_member_344(game.rt, game.ctx, object, created);
    register_method_by_symbol(game, object, &g_method_symbol, 0x08994B2Cu);
    register_attribute(game, object, text_08CA41E8, 0x08994C80u, 0x08994C80u);
    return register_attribute(game, object, text_08CA41F8, 0x08994994u, 0x08994994u);
}

// Get (a2 == 0, result in *a0) or set (a2 == 1, from the object at *a3) the float property at +0x128.
GT_FUNCTION(0x089954A0u, mScrollRange_spacing, Word, (Game &game, u32 out, u32 receiver, u32 mode, Ptr<Object_0898F644_3> source)) {
    return float_property_344(game, out, receiver, mode, source, 0x08995460u, text_08CA4294, text_08CA4208, 0x128u);
}

// Returns the float at +0x178 of the object, read while holding the lock at 0x08CF4598.
GT_FUNCTION(0x08996308u, mScrollClip_get_follow_path_position, Float, (Game &game, Ptr<Object_089699D8> object)) {
    GT_FRAME(0x20u);
    gt_libc_page_heap_heap_lock(game, &g_scroll_clip_mutex);
    const float value = object->follow_path_position;
    gt_libc_page_heap_heap_unlock(game, &g_scroll_clip_mutex);
    return value;
}

} // namespace gt::game
