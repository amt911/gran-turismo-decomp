// Structured rewrites of functions from 089B34B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA5.hpp"
#include "gt/globals/08CBB.hpp"
#include "gt/globals/08CCA.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089B34B0 {

using namespace gt::game::structured;

namespace {

// Drops one reference to the shared string whose characters are at `text`; the last one frees its header (at text - 0xC).
// The empty string is static and left alone. `scratch` is the stack byte handed to the deallocator.
static void release_string_348(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_089B34B0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089B34B0;

// Calls 0x08BFD1D0(node, flag byte) on every node of the list at object + 0xF4 (next link at node + 0x54).
GT_FUNCTION(0x089B34B0u, set_flag_on_list_nodes, Void, (Game &game, Ptr<Object_089B34B0> object, u32 flag_word)) {
    GT_FRAME(0x10u);
    const u32 flag = flag_word & 0xFFu;
    for (Ptr<Object_08BFD1D0> node = object->fF4; node != 0u; node = node->next) {
        func_08BFD1D0(game, node, flag);
    }
}

// Initialiser of the object: its virtual +0x108 receives a name string, a new child replaces the one at +0x38 and four
// callbacks are registered on the object.
GT_FUNCTION(0x089B3BB0u, mProject_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x20u);
    const u32 name = frame.at(4u);
    const u32 method = object->method_table->registration_method;
    String_from_text(game, name, text_08CA567C, frame.at(1u));
    call_address(game, method, {object, name});
    release_string_348(game.rt, game.ctx, word(game, name), frame.at(0u));
    const Ptr<Object_08808D54> child = mComposite_the_class(game);
    if (child != 0u) gt_core_object_retain_weak(game, child);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, child);
    register_method_by_symbol(game, object, &g_method_symbol, 0x089B4158u);
    register_native_method(game, object, text_08CA56B4, 0x089B3DC0u);
    register_native_method(game, object, text_08CA56C0, 0x089B3880u);
    return register_native_method(game, object, text_08CA56D4, 0x089B3CE4u);
}

// Constructor of the object: base constructor, the two vtables, an empty string at +0x118, the members at +0x11C and
// +0x120, then flag 8 of the word at +0x60.
GT_FUNCTION(0x089B4098u, mProject_construct, Void, (Game &game, Ptr<Object_089B3448> object)) {
    GT_FRAME(0x10u);
    mComposite_construct_2(game, pointer_cast<mComposite>(object));
    object->method_table = pointer_cast<Object_089B3448_0>(methods_of_mProject);
    object->second_method_table = methods_08CBB578;
    object->string = &g_empty_string_table;
    func_08A03794(game, object + 0x11Cu, &g_empty_holder);
    func_08B487AC(game, object + 0x120u);
    const u32 flags = object->flags | 8u;
    object->flags = flags;
}

// (owner, record): the record's virtual +8 reads through a four-word reader on the stack into a holder, which goes to the
// owner; the holder's object and a second one built by 0x089C9C34 are then set up, and both holders destroyed.
GT_FUNCTION(0x089B439Cu, load_and_set_held_object, Word, (Game &game, Ptr<Object_08808D54> owner, u32 record)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, second_holder, 4u);
    GT_LOCAL(Object_089B396C_1, holder, 8u);
    const u32 reader = frame.at(0xCu);
    mComponent_new_object_2(game, address_of(holder));
    put(game, frame.at(0x10u), &g_empty_string_table);
    put(game, frame.at(0x14u), 0xFFFFFFFFu);
    put(game, reader, methods_08CCED90);
    put(game, frame.at(0x18u), address_of(holder));
    call_virtual(game, record, 8u, {record, reader});
    const u32 text = word(game, frame.at(0x10u));
    put(game, reader, methods_08CCD990);
    release_string_348(game.rt, game.ctx, text, frame.at(0u));
    set_and_define_held_object(game, owner, &holder);
    func_08966040(game, pointer_cast<Object_08966040>(owner), 2u);
    const Ptr<Object_089B439C_first> first = holder.held_object;
    if (first == 0u) gt_core_null_object_check(game);
    const Ptr<Object_089B439C_vtable> vtable = first->method_table;
    low_word_before(game, vtable);
    call_address(game, vtable->f12C, {first});
    get_shared_manager_singleton(game, address_of(second_holder));
    const Ptr<mManager> second = second_holder;
    if (second == 0u) gt_core_null_object_check(game);
    register_children_by_path(game, second, address_of(holder));
    gt_core_holder_destroy(game, &second_holder);
    return gt_core_holder_destroy(game, &holder.held_object);
}

// (output string, object, container): joins the object's name plus a separator with the string at +0x130 of the
// container's entry into `output`, which is returned.
GT_FUNCTION(0x089B4614u, build_joined_path, Void, (Game &game, u32 output, Ptr<Object_089B3448> object, Ptr<Object_08968668> container)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, suffix, 4u);
    GT_LOCAL(u32, converted, 8u);
    GT_LOCAL(u32, prefix, 0xCu);
    const u32 name = func_08A7BDB0(game, pointer_cast<Object_08A7BDB0>(object));
    String_from_text(game, pointer_cast<Object_08B85EB8>(&converted), name, frame.at(3u));
    String_copy(game, pointer_cast<Object_08B88F44>(&prefix), &converted);
    String_append_text(game, pointer_cast<Object_08BEED1C>(&prefix), text_08CA573C, 2u);
    const Ptr<Object_089B4614_entry> entry = func_089BD5D4(game, container);
    String_copy(game, pointer_cast<Object_08B88F44>(&suffix), address_of(entry->path));
    concatenate_strings(game, output, &prefix, &suffix);
    release_string_348(game.rt, game.ctx, suffix, frame.at(2u));
    release_string_348(game.rt, game.ctx, prefix, frame.at(1u));
    release_string_348(game.rt, game.ctx, converted, frame.at(0u));
}

// (object, argument): when object + 0x124 is set, pairs the result of 0x089AAC8C(argument) with that of
// 0x089B5E10(object) through 0x089A301C. Returns the latter, or 0.
GT_FUNCTION(0x089B601Cu, focus_current_item, Void, (Game &game, Ptr<Object_0896F9DC> object, Ptr<Object_08809BB0_1> source)) {
    GT_FRAME(0x10u);
    if (object->child_list != 0u) {
        const Ptr<Object_08968668> first = mRenderContext_getRootWindow(game, source);
        const Ptr<Object_08808D54> result = func_089B5E10(game, object);
        if (result != 0u) set_focused_widget(game, first, result);
    }
}

// Constructor of the object: base constructor, vtables, three empty members at +0x12C..+0x134, the state block at
// +0x138..+0x174, a 128 by 24 setup through 0x0896A9C4, then the flags at +0x110 and +0xE0.
GT_FUNCTION(0x089B6698u, mOptionMenu_construct, Void, (Game &game, Ptr<Object_0896F9DC> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    construct_box_base(game, pointer_cast<mBox>(object));
    object->method_table = methods_of_mOptionMenu;
    object->secondary_method_table = methods_08CCAE6C;
    const Ptr<Object_08B2068C> state = object + 0x138u;
    object->fader = 0u;
    object->child_list = 0u;
    object->f128 = 0u;
    Holder_make_empty(game, object + 0x12Cu);
    Holder_make_empty(game, object + 0x130u);
    Holder_make_empty(game, object + 0x134u);
    state->end = 1u;
    state->flag_a = 1u;
    state->position = 0u;
    state->out_of_range = 0u;
    put(game, object + 0x138u, 0u);
    put(game, object + 0x148u, 0u);
    put(game, object + 0x150u, 0u);
    put(game, object + 0x14Cu, 0u);
    object->motion.f0 = 0u;
    put8(game, object + 0x15Au, 1u);
    put(game, object + 0x154u, 0u);
    put8(game, object + 0x158u, 0u);
    put8(game, object + 0x159u, 0u);
    put(game, object + 0x15Cu, 0u);
    put(game, object + 0x160u, 0u);
    object->upper_bound = 0.0f;
    object->motion.z_position = 0.0f;
    object->motion.f4 = 0u;
    object->target_level = 0.0f;
    local_4 = 128.0f;
    local_0 = 24.0f;
    set_bounds_2(game, pointer_cast<Object_08808D54>(object), 0u, 0u, &local_4, &local_0);
    const u32 style = object->style_flags | 0x20000u;
    const u32 flags = object->mode_flags & ~1u;
    object->mode_flags = flags;
    object->style_flags = style;
    state->flag_a = 0u;
}

// (object, request, key): adds the value 0x089B5BD8 finds for `key`, unless negative, to the member at +0x138. With a
// request, runs 0x089B7A08 and then 0x089B6E88 on it.
GT_FUNCTION(0x089B7C80u, set_index_and_notify, Void, (Game &game, Ptr<Object_0896F9DC> object, u32 request, u32 key)) {
    {
        GT_FRAME(0x10u);
        const u32 value = find_unflagged_index_from(game, object, key);
        if (signed_of(value) >= 0) func_08B207A4(game, object + 0x138u, value);
        if (request == 0u) return;
        build_labelled_option_item(game, object, request);
    }
    call_handler_with_value_and_index(game, object, request);
}

// (phase, priority): at priority 0xFFFF, phase 1 jumps to 0x08B28DCC and phase 0 to 0x08B28DC4, both on the object at
// 0x08CF4C2C. Anything else does nothing.
GT_FUNCTION(0x089B88A4u, init_or_destroy_static_lock, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if ((phase != 0u && phase != 1u) || priority != 0xFFFFu) return 0xFFFFu;
    return call_address(game, phase == 1u ? 0x08B28DCCu : 0x08B28DC4u, {&g_nested_lock_mutex}).v0;
}

// Initialiser of the object: its virtual +0x108 receives a name string, a new child replaces the one at +0x38 and five
// callbacks are registered on the object.
GT_FUNCTION(0x089B99E4u, mNodeGroup_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x30u);
    const u32 name = frame.at(4u);
    const u32 method = object->method_table->registration_method;
    String_from_text(game, name, text_08CA5B6C, frame.at(1u));
    call_address(game, method, {object, name});
    release_string_348(game.rt, game.ctx, word(game, name), frame.at(0u));
    const Ptr<Object_08808D54> child = mNode_the_class(game);
    if (child != 0u) gt_core_object_retain_weak(game, child);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, child);
    register_method_by_symbol(game, object, &g_method_symbol, 0x089B98C8u);
    register_attribute_with_one_handler(game, object, text_08CA5B78, 0x089B9794u, 0u);
    register_attribute_with_one_handler(game, object, text_08CA5B80, 0x089B9700u, 0u);
    register_attribute_with_one_handler(game, object, text_08CA5B88, 0x089B9794u, 0u);
    return register_attribute_with_one_handler(game, object, text_08CA5B94, 0x089B9700u, 0u);
}

// Applies 0x089BA708 to a pair of nodes and recurses over their children in step: the child lists start at +0x44 (next at
// +0x18), each with a head node at +0xC (next at +0x54).
GT_FUNCTION(0x089BA9E4u, set_weak_references_recursive, Void, (Game &game, Ptr<Object_089BA708> node, Ptr<Object_089BA9E4_1> other)) {
    GT_FRAME(0x20u);
    set_weak_reference(game, node, other);
    Ptr<Object_089BA9E4_list> list = node->list;
    Ptr<Object_089BA9E4_other_list> other_list = other->f44;
    while (list != 0u) {
        Ptr<Object_089BA708> child = list->first_child;
        Ptr<Object_089BA9E4_1> other_child = other_list->other_child;
        while (child != 0u) {
            set_weak_references_recursive(game, child, other_child);
            child = child->next_child;
            other_child = other_child->next;
        }
        list = list->next;
        other_list = other_list->next;
    }
}

// (value, slot, extra): when *slot holds an object, wraps `value` in a holder with 0x08A76AAC and passes it with `extra`
// to the object's virtual +0x20.
GT_FUNCTION(0x089BAB88u, mNode_call_held_object_with_value, Word, (Game &game, u32 value, Ptr<Object_089BAB88_1> slot, u32 extra)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (slot->f0 == 0u) {
        return 0u;
    }
    GT_LOCAL(u32, holder, 4u);
    local_0 = value;
    Holder_copy_2(game, address_of(holder), address_of(local_0));
    const u32 object = slot->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0x20u, {object, address_of(holder), extra});
    return gt_core_holder_destroy(game, &holder);
}

} // namespace gt::game
