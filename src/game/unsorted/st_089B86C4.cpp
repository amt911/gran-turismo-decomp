// Structured rewrites of functions from 089B86C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA5.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089B86C4 {

using namespace gt::game::structured;

namespace {

// Releases a reference-counted string given its characters; the shared empty string at 0x08D74FD0 is never freed.
static void release_string_069(Runtime &rt, AllegrexContext &ctx, u32 data, u32 allocator) {
    const u32 header = data - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, allocator});
}
// Reads one byte from `stream` through its virtual +8, with a temporary string in the caller's frame.
static u32 read_byte_069(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 stream) {
    const u32 table = word(rt, stream);
    put(rt, frame.at(8u), &g_empty_string_table);
    put(rt, frame.at(0xCu), 0xFFFFFFFFu);
    put(rt, frame.at(0x10u), frame.at(1u));
    put(rt, frame.at(4u), methods_08CCD9C0);
    call_virtual(rt, ctx, stream, 8u, {stream, frame.at(4u), table});
    const u32 data = word(rt, frame.at(8u));
    put(rt, frame.at(4u), methods_08CCD990);
    release_string_069(rt, ctx, data, frame.at(0u));
    return u8_at(rt, frame.at(1u));
}

} // namespace

} // namespace st_089B86C4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089B86C4;

// Reads a byte from the stream (argument 1) and stores it at +0x144 of the object (argument 0).
GT_FUNCTION(0x089B86C4u, mOptionMenu_load_repeat, Word, (Game &game, Ptr<mOptionMenu> self, u32 stream)) {
    Frame frame(game, 0x30u);
    const u32 value = read_byte_069(game.rt, game.ctx, frame, stream);
    self->repeat = value;
    return value;
}

// Removes the nodes first..last (arguments 1 and 2) from the list (argument 0): notifies each, unlinks the chain, then releases each node.
GT_FUNCTION(0x089B8A6Cu, remove_node_range, Word, (Game &game, Ptr<Object_089B8804> list, Ptr<Object_08808D54> first, Ptr<Object_08808D54> last)) {
    GT_FRAME(0x20u);
    u32 result = first | last;
    if ((first | last) == 0u) return result;
    for (Ptr<Object_08808D54> node = first; node != 0u; node = node->next_sibling) {
        const Ptr<Object_08808D54> owner = list->owner;
        call_virtual(game, owner, 0x18Cu, {owner, node});
        if (node == last) break;
    }
    lock_recursive_mutex(game, &g_nested_lock_mutex);
    const Ptr<Object_08808D54> previous = first->prev_sibling;
    const Ptr<Object_08808D54> following = last->next_sibling;
    if (previous != 0u) {
        previous->next_sibling = following;
    } else {
        list->head = following;
    }
    if (following != 0u) {
        following->prev_sibling = previous;
    } else {
        list->tail = previous;
    }
    Ptr<Object_08808D54> node = first;
    do {
        set_reference_and_cached_word(game, node, 0u);
        list->node_count -= 1u;
        if (last == node) break;
        node = node->next_sibling;
    } while (node != 0u);
    unlock_mutex_2(game, pointer_cast<Object_08B34584>(&g_nested_lock_mutex));
    while (true) {
        first->prev_sibling = 0u;
        const Ptr<Object_08808D54> next = first->next_sibling;
        first->next_sibling = 0u;
        const Ptr<Object_08808D54> owner = list->owner;
        const u32 key = func_08A7BCC0(game, first);
        remove_registry_entry_by_key(game, owner, key);
        result = gt_core_object_release(game, pointer_cast<Object_08A5B970>(first));
        if (last == first || next == 0u) break;
        first = next;
    }
    return result;
}

// Static initializer of this file: runs only for (initialize = 1, priority = 0xFFFF) and registers its class and two entries.
GT_FUNCTION(0x089B93ACu, mNodeGroup_enlist_class, Word, (Game &game, u32 initialize, u32 priority)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08BFE5C8_2, local_0, 0u);
    GT_LOCAL(Object_08BFE5C8_2, local_8, 8u);
    if (initialize != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    ClassRecord_enlist(game, &g_node_group_class_record, text_08CA5B00, 0x80u, 0x089B92B8u, 0x089B9B3Cu, 0x089B92DCu);
    func_0897D534(game, &g_node_group_class_info, text_08CA5B00, 0x089B9D00u, 0x089B9CBCu);

    const u32 first_low = method_08C8C9E0[0u];
    const u32 first_high = g_08C8C9E4;
    local_8.f0 = first_low;
    local_8.f4 = first_high;
    init_mnodegroup_global_node(game, &g_node_group_global_node2, text_08CA5B0C, &local_8);

    const u32 second_low = method_08C8C9D8[0u];
    const u32 second_high = g_08C8C9DC;
    local_0.f0 = second_low;
    local_0.f4 = second_high;
    return init_mnodegroup_global_node(game, &g_node_group_global_node1, text_08CA5B14, &local_0);
}

// The first time (bit 5 of +0x60) it runs virtual +0x138 of self; then virtual +0x150(value) on every child of every node of
// the list at +0x44. On that first time, with bit 2 of +0x60 set, it also builds some holders and calls virtual +0xCC of one.
GT_FUNCTION(0x089BBF8Cu, mNode_dispatch_to_children, Void, (Game &game, Ptr<Object_089BBF8C> self, u32 value)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 flags = self->flags;
    const u32 was_set = bit_field(flags, 5u, 1u);
    if (was_set == 0u) {
        const Ptr<Object_089BBF8C_table> table = self->table;
        self->flags = flags | 0x20u;
        const u32 method = table->f138;
        call_address(game, method, {self, value, method});
    }
    for (Ptr<Object_089BBF8C_node> node = self->node; node != 0u; node = node->next) {
        for (Ptr<Object_089BBF8C_child> child = node->child; child != 0u; child = child->f54) {
            call_virtual(game, child, 0x150u, {child, value});
        }
    }
    if (was_set != 0u) return;
    const u32 mode = self->flags & 4u;
    if (mode == 0u) return;

    GT_LOCAL(u32, holder, 0xCu);
    GT_LOCAL(Object_08A69B3C, name, 8u);
    Holder_make_empty(game, address_of(holder));
    Symbol_from_text(game, &name, text_08CA5CF4);
    lookup_named_value_by_key(game, pointer_cast<Object_08A7BFD0>(self), address_of(holder), address_of(name));
    Symbol_release(game, &name.symbol);
    const u32 found = holder;
    if (found != 0u) {
        GT_LOCAL(u32, result_holder, 0x10u);
        GT_LOCAL(Object_08A5BAD8, argument_holder, 0x14u);
        GT_LOCAL(u32, source_holder, 4u);
        Holder_make_empty(game, address_of(result_holder));
        Holder_make_empty(game, address_of(argument_holder));
        local_0 = value;
        Holder_copy_2(game, address_of(source_holder), address_of(local_0));
        // The asm skips this when the two stack slots are the same, which they never are.
        gt_core_holder_reset(game, &argument_holder, source_holder);
        gt_core_holder_destroy(game, &source_holder);
        const Ptr<Object_089BBF8C_target> target = holder;
        if (target == 0u) gt_core_null_object_check(game);
        const Ptr<Object_089BBF8C_table_v2> table = target->table;
        low_word_before(game, table);
        call_address(game, table->fCC, {target, address_of(result_holder), 1u, address_of(argument_holder)});
        gt_core_holder_destroy(game, &argument_holder.core);
        gt_core_holder_destroy(game, &result_holder);
    }
    gt_core_holder_destroy(game, &holder);
}

// Builds in *out (argument 0) the string of the node (argument 1): first, recursively, that of its child at +0x4C (unless it is
// `stop`, argument 2) followed by the separator (argument 3), then the node's own name. Returns out.
GT_FUNCTION(0x089BCE20u, build_node_path, Void, (Game &game, Ptr<u32> out, Ptr<Object_08808D54> node, Ptr<Object_08808D54> stop, Ptr<u8> separator)) {
    GT_FRAME(0x30u);
    *out = pointer_cast<u32>(&g_empty_string_table);
    const Ptr<Object_08808D54> child = node->parent;
    if (child != 0u && stop != child) {
        GT_LOCAL(u32, prefix, 4u);
        GT_LOCAL(u32, joined, 8u);
        build_node_path(game, &prefix, child, stop, separator);
        String_copy(game, pointer_cast<Object_08B88F44>(&joined), &prefix);
        const u32 separator_length = gt_libc_strlen(game, separator);
        String_append_text(game, pointer_cast<Object_08BEED1C>(&joined), separator, separator_length);
        String_assign(game, out, &joined);
        release_string_069(game.rt, game.ctx, joined, frame.at(1u));
        release_string_069(game.rt, game.ctx, prefix, frame.at(0u));
    }
    const Ptr<u8> name = func_08A7BDB0(game, pointer_cast<Object_08A7BDB0>(node));
    const u32 length = gt_libc_strlen(game, name);
    String_append_text(game, pointer_cast<Object_08BEED1C>(out), name, length);
}

// Opens an object (0x089BB3A8), turns the value 0x089BD4DC gets from it into a holder and assigns that to the destination (argument 0).
GT_FUNCTION(0x089BDF0Cu, mNode_root_window, Word, (Game &game, u32 destination, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, opened, 0u);
    GT_LOCAL(u32, holder, 8u);
    mNode_holder_from(game, address_of(opened), source);
    const u32 object = opened;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 result = resolve_cached_live_target(game, object);
    local_4 = result;
    func_089A32B4(game, address_of(holder), address_of(local_4));
    if (destination != address_of(holder)) gt_core_holder_reset(game, destination, holder);
    gt_core_holder_destroy(game, &holder);
    return gt_core_holder_destroy(game, &opened);
}

// Reads a byte from the stream (argument 1); when it is not zero runs 0x089BCF5C on the object (argument 0).
GT_FUNCTION(0x089BE26Cu, mNode_load_has_alias, Void, (Game &game, Ptr<Object_08808D54> self, u32 stream)) {
    Frame frame(game, 0x30u);
    const u32 value = read_byte_069(game.rt, game.ctx, frame, stream);
    if (value != 0u) lookup_by_ancestor_path(game, self);
}

// Under the lock at +0x2B0, forwards arguments 1-3 to virtual +0x5C of the object at +0x264; returns its result, or 0 without one.
GT_FUNCTION(0x089BF318u, set_seek_pts, Word, (Game &game, Ptr<Object_089BF318> self, u32 context, u32 third, u32 fourth)) {
    GT_FRAME(0x20u);
    const u32 lock = self + 0x2B0u;
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 object = self->f264;
    u32 result = 0u;
    if (object != 0u) {
        // context is not set again after the lock call: the method gets what that left there.
        result = call_virtual(game, object, 0x5Cu, {object, context, third, fourth}).v0;
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    return result;
}

// Under the lock at +0x2B0, calls 0x08A19BA0 on the part at +0x22C with 1 and argument 1.
GT_FUNCTION(0x089BF818u, set_key_locked, Void, (Game &game, Ptr<Object_089BF818> self, Ptr<Object_089BF818_1> value)) {
    const u32 lock = self + 0x2B0u;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, lock);
        set_value_and_cache_answers(game, address_of(self->key_lock_cache), 1u, value);
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// With two or more values (count, argument 2) at argument 3: reads the two, gets the object for argument 1 and runs 0x089BF6C0 on it.
GT_FUNCTION(0x089BF978u, MMovieFace_setVideoSize, Void, (Game &game, u32, u32 context, s32 count, u32 values)) {
    GT_FRAME(0x30u);
    if (count < 2) return;
    GT_LOCAL(u32, target_holder, 0u);
    GT_LOCAL(u32, first_holder, 4u);
    GT_LOCAL(u32, second_holder, 8u);
    convert_to_integer_2(game, &first_holder, values);
    convert_to_integer_2(game, &second_holder, values + 4u);
    mMovieFace_holder_from(game, address_of(target_holder), context);
    const Ptr<Object_089BF6C0> target = target_holder;
    if (target == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0881B068> first = first_holder;
    if (first == 0u) gt_core_null_object_check(game);
    const u32 first_value = func_08A855E8(game, first);
    const Ptr<Object_0881B068> second = second_holder;
    if (second == 0u) gt_core_null_object_check(game);
    const u32 second_value = func_08A855E8(game, second);
    set_video_size(game, target, first_value, second_value);
    gt_core_holder_destroy(game, &target_holder);
    gt_core_holder_destroy(game, &second_holder);
    gt_core_holder_destroy(game, &first_holder);
}

// With a positive count (argument 2): asks the object at *argument 3 for a value (virtual +0x40), passes it to 0x089BF318 and
// assigns the answer, as an integer object, to the destination (argument 0).
GT_FUNCTION(0x089C0094u, MMovieFace_setSeekPts, Void, (Game &game, u32 destination, u32 context, s32 count, Ptr<Object_089C0094_3> source)) {
    GT_FRAME(0x30u);
    if (count <= 0) return;
    GT_LOCAL(u32, target_holder, 0u);
    GT_LOCAL(u32, result_holder, 4u);
    mMovieFace_holder_from(game, address_of(target_holder), context);
    const Ptr<Object_089BF318> target = target_holder;
    if (target == 0u) gt_core_null_object_check(game);
    const u32 object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult both = call_virtual(game, object, 0x40u, {object});
    const u32 value = both.v0;
    const u32 value_high = both.v1;
    const u32 answer = set_seek_pts(game, target, context, value, value_high);
    adhoc_new_integer_object(game, address_of(result_holder), answer);
    if (destination != address_of(result_holder)) gt_core_holder_reset(game, destination, result_holder);
    gt_core_holder_destroy(game, &result_holder);
    gt_core_holder_destroy(game, &target_holder);
}

// A boolean property (byte +0x243 of the object for argument 1): with a positive count (argument 2) sets it from virtual +0x3C of
// the object at *argument 3; otherwise assigns it, as an integer object, to the destination (argument 0).
GT_FUNCTION(0x089C0270u, mMovieFace_AC3, Word, (Game &game, u32 destination, u32 context, s32 count, Ptr<Object_089C0270_3> source)) {
    GT_FRAME(0x20u);
    if (count > 0) {
        GT_LOCAL(u32, target_holder, 8u);
        mMovieFace_holder_from(game, address_of(target_holder), context);
        const Ptr<Object_089C0270_target> target = target_holder;
        if (target == 0u) gt_core_null_object_check(game);
        const u32 object = source->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 flag = call_virtual(game, object, 0x3Cu, {object}).v0 != 0u ? 1u : 0u;
        target->f243 = flag;
        return gt_core_holder_destroy(game, &target_holder);
    } else {
        GT_LOCAL(u32, target_holder, 0u);
        GT_LOCAL(u32, result_holder, 4u);
        mMovieFace_holder_from(game, address_of(target_holder), context);
        const Ptr<Object_089C0270_target_v2> target = target_holder;
        if (target == 0u) gt_core_null_object_check(game);
        const u32 flag = target->f243;
        adhoc_new_integer_object(game, address_of(result_holder), flag != 0u ? 1u : 0u);
        const u32 result = result_holder;
        if (destination != address_of(result_holder)) gt_core_holder_reset(game, destination, result);
        gt_core_holder_destroy(game, &result_holder);
        return gt_core_holder_destroy(game, &target_holder);
    }
}

} // namespace gt::game
