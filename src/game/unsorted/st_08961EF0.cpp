// Structured rewrites of functions from 08961EF0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA2.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CF3.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08961EF0 {

using namespace gt::game::structured;

namespace {

// Drops one reference on the string whose characters are at `text` (header 0xC bytes before them, count at text-4); the
// shared empty string is left alone. `scratch` is the byte the deallocation is given.
static void release_string_340(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    const s32 count = signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
    if (count <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// Takes one more reference on the owner (count at +0x2C) under its lock.
static void add_owner_reference_340(Runtime &rt, AllegrexContext &ctx, u32 owner) {
    call(rt, ctx, 0x08B34888u, {owner});
    put(rt, owner + 0x2Cu, word(rt, owner + 0x2Cu) + 1u);
    call(rt, ctx, 0x08B34B24u, {owner});
}

// Drops one reference on the owner under its lock. With no reference left to drop it is torn down at once; when the
// last one goes, the object held at +0x34 is taken out, disposed of and handed to its deleter (+0x38).
static void drop_owner_reference_340(Runtime &rt, AllegrexContext &ctx, u32 owner) {
    call(rt, ctx, 0x08B34888u, {owner});
    if (word(rt, owner + 0x2Cu) == 0u) {
        call(rt, ctx, 0x08B34B24u, {owner});
        const u32 slot = owner + 0x34u;
        const u32 deleter = word(rt, slot + 4u);
        if (deleter != 0u) {
            call_virtual(rt, ctx, deleter, 0u, {deleter, word(rt, owner + 0x34u)});
            put(rt, slot + 4u, 0u);
            put(rt, owner + 0x34u, 0u);
        }
        call(rt, ctx, 0x08B28BE0u, {owner});
        call(rt, ctx, 0x08B64654u, {owner});
        return;
    }
    u32 deleter = 0u;
    u32 object = 0u;
    put(rt, owner + 0x2Cu, word(rt, owner + 0x2Cu) - 1u);
    if (word(rt, owner + 0x2Cu) == 0u) {
        const u32 held = word(rt, owner + 0x34u);
        if (held != 0u) {
            deleter = word(rt, owner + 0x38u);
            object = held;
            put(rt, owner + 0x34u, 0u);
            put(rt, owner + 0x38u, 0u);
        }
        if (u8_at(rt, owner + 0x30u) != 0u) call(rt, ctx, 0x08B34C1Cu, {owner});
    }
    call(rt, ctx, 0x08B34B24u, {owner});
    if (object != 0u) call_virtual(rt, ctx, object, 8u, {object});
    if (deleter != 0u) call_virtual(rt, ctx, deleter, 0u, {deleter, object});
}

} // namespace

} // namespace st_08961EF0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08961EF0;

// Looks up two cells for `object`: returns how far the first content's size exceeds 0x80 (else 0) and what 0x08BE3B38
// answers for the second content with 0x80 (0 without content).
GT_FUNCTION(0x089626C8u, get_free_block_sizes, DoubleWord, (Game &game, u32 object)) {
    GT_FRAME(0x30u);
    const Ptr<Object_089626C8_first_content> first_content = Ptr<Object_089626C8_given_v2>(func_089624EC(game, object))->f0;
    u32 excess = 0u;
    if (first_content != 0u) {
        const s32 size = signed_of(get_largest_free_block_size(game, address_of(first_content->heap)));
        if (size >= 0x81) excess = static_cast<u32>(size) - 0x80u;
    }
    const Ptr<Object_089626C8_second_content> second_content = Ptr<Object_089626C8_given>(func_089624F4(game, object))->f0;
    u32 second = 0u;
    if (second_content != 0u) second = get_largest_aligned_free_size(game, address_of(second_content->heap), 0x80u);
    return pair(excess, second);
}

// Sets up `object`: feeds its first word and the third argument to the member at +8, caches that member's 0x80 query at
// +0x3C and calls 0x08B28D34 on the member at +0x40.
GT_FUNCTION(0x08962918u, initialize_shared_object, Void, (Game &game, Ptr<Object_08962918> object, u32 from, u32 value)) {
    GT_FRAME(0x20u);
    copy_and_add_ref(game, pointer_cast<Object_08BE43B0>(object), from);
    const Ptr<Object_08BE3F0C> member = address_of(object->block_nodes);
    initialize_block_lists(game, member, object->block_lists, value);
    object->block_nodes.lock.channel.waiters = get_largest_aligned_free_size(game, pointer_cast<Object_08BE3B38>(member), 0x80u);
    RecursiveLock_reset(game, object + 0x40u);
}

// Property accessor of the integer global at 0x08CF38F4: mode 0 stores it as a new integer object into the holder `out`,
// mode 1 sets it from the object held by the holder in the third argument.
GT_FUNCTION(0x0896429Cu, access_global_integer, Word, (Game &game, u32 out, u32 mode, Ptr<Object_0896429C_2> in)) {
    u32 result = 0u;
    GT_FRAME(0x20u);
    if (mode == 0u) {
        GT_LOCAL(u32, holder, 0u);
        adhoc_new_integer_object(game, address_of(holder), g_global_integer_value);
        if (out != address_of(holder)) gt_core_holder_reset(game, out, holder);
        return gt_core_holder_destroy(game, &holder);
    }
    if (mode != 1u) return 1u;
    const u32 object = in->f0;
    if (object == 0u) gt_core_null_object_check(game);
    g_global_integer_value = (result = call_virtual(game, object, 0x3Cu, {object}).v0);
    return result;
}

// Walks the candidates of `object` (first from virtual +0x118, next from 0x08965CE0) and returns the first non-zero
// answer of virtual +0x11C(object, key, candidate), or 0.
GT_FUNCTION(0x0896545Cu, find_first_candidate_answer, Word, (Game &game, Ptr<mWidgetEvent> object, u32 key)) {
    GT_FRAME(0x20u);
    u32 found = 0u;
    for (Ptr<Object_08808D54> candidate = call_virtual(game, object, 0x118u, {object}).v0; candidate != 0u;
         candidate = func_08965CE0(game, candidate)) {
        found = call_virtual(game, object, 0x11Cu, {object, key, candidate}).v0;
        if (found != 0u) break;
    }
    return found;
}

// Asks virtual +0x108 of `object` with a temporary string, swaps the weak reference at +0x38 for the current one of
// 0x089B9E60 and registers the handler 0x0896585C on the object.
GT_FUNCTION(0x089655B4u, mWidgetEvent_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x20u);
    const u32 method = object->method_table->registration_method;
    String_from_text(game, frame.at(4u), text_08CA2498, frame.at(1u));
    call_pointer(game, method, {object, frame.at(4u)});
    release_string_340(game.rt, game.ctx, word(game, frame.at(4u)), frame.at(0u));
    const Ptr<Object_08808D54> current = mNodeEvent_the_class(game);
    if (current != 0u) gt_core_object_retain_weak(game, current);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, current);
    return register_attribute_with_one_handler(game, object, text_08CA24A8, 0x0896585Cu, 0u);
}

// Property accessor: mode 0 gets the object of 0x08969244 and runs 0x089B8BA0 on its member +0x84; mode 1 converts
// `value` with 0x089AB370 and passes it to the object's virtual +0x1D0. Other modes do nothing.
GT_FUNCTION(0x08969438u, MWidget_clearActor, Word, (Game &game, u32, Ptr<Object_0880B184_2> context, u32 mode, u32 value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, holder, 0u);
    if (mode == 0u) {
        mWidget_holder_from(game, address_of(holder), context);
        const Ptr<Object_08969438_object> object = holder;
        if (object == 0u) gt_core_null_object_check(game);
        func_089B8BA0(game, address_of(object->f84));
        return gt_core_holder_destroy(game, &holder);
    }
    if (mode != 1u) return 1u;
    GT_LOCAL(u32, converted, 4u);
    mWidget_holder_from(game, address_of(holder), context);
    mRenderContext_holder_from(game, &converted, value);
    const u32 object = holder;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0x1D0u, {object, converted});
    gt_core_holder_destroy(game, &converted);
    return gt_core_holder_destroy(game, &holder);
}

// Calls virtual +0x1C4 of the object of 0x08969244: kind 2 passes two values converted from `source` and source+4,
// kind 1 passes 0 and one value converted from `source`; other kinds only release the object.
GT_FUNCTION(0x08969770u, MWidget_removeActor, Word, (Game &game, u32, Ptr<Object_0880B184_2> context, u32 kind, Ptr<Object_08969500_3> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, holder, 0u);
    GT_LOCAL(u32, first, 4u);
    GT_LOCAL(u32, second, 8u);
    mWidget_holder_from(game, address_of(holder), context);
    if (kind == 2u) {
        mRenderContext_holder_from(game, &first, pointer_cast<Object_089AB2C4_1>(source));
        mActor_holder_from_2(game, address_of(second), source + 4u);
        const u32 object = holder;
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0x1C4u, {object, first, second});
        gt_core_holder_destroy(game, &second);
        gt_core_holder_destroy(game, &first);
    } else if (kind == 1u) {
        mActor_holder_from_2(game, address_of(second), source);
        const u32 object = holder;
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0x1C4u, {object, 0u, second});
        gt_core_holder_destroy(game, &second);
    }
    return gt_core_holder_destroy(game, &holder);
}

// Has `reader` (virtual +8) fill a string through a stack record, applies it to `object` with 0x08965DF8 and sets flag
// 0x20 at +0xE4; the first time it also sets the nibble at bits 4-7 of +0xE0. Returns the new flags.
GT_FUNCTION(0x08970A94u, mWidget_load_cond_active, Word, (Game &game, Ptr<mWidget> object, Ptr<Object_08970A94_1> reader)) {
    GT_FRAME(0x30u);
    const u32 empty_text = &g_empty_string_table;
    if ((object->control_flags & 0x20u) == 0u) {
        object->fE0 = with_bit_field(object->fE0, 0xFu, 4u, 4u);
    }
    const Ptr<Object_08970A94_table> table = reader->f0;
    GT_LOCAL(u32, text, 4u);
    const u32 record = frame.at(8u);
    put(game, record + 8u, 0xFFFFFFFFu);
    put(game, record + 0xCu, address_of(text));
    put(game, record + 4u, empty_text);
    put(game, record, methods_08CCD978);
    call_pointer(game, table->f8, {reader, record, table, empty_text});
    const u32 record_text = word(game, record + 4u);
    put(game, record, methods_08CCD990);
    release_string_340(game.rt, game.ctx, record_text, frame.at(0u));
    edit_two_flag_fields(game, object, 1u, text);
    const u32 flags = object->control_flags | 0x20u;
    object->control_flags = flags;
    return flags;
}

} // namespace gt::game
