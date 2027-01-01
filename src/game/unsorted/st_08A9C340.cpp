// Structured rewrites of functions from 08A9C340 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8F.hpp"
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A9C340 {

using namespace gt::game::structured;

namespace {

// Releases the counted string whose characters start at `data` (header 0xC bytes below; the shared empty one stays). `scratch`
// is the second argument of the free.
static void release_string_102(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

// Returns `object` after reporting it (with the class name at `name`) when it is null.
static u32 required_102(Runtime &rt, AllegrexContext &ctx, u32 object, u32 name) {
    if (object == 0u) call(rt, ctx, guest::null_object_check, {name});
    return object;
}

// Points the holder at `field` at what `routine` makes from the global handle 0x08CF6ED8, through the temporary holder `temporary`.
static void reset_holder_102(Runtime &rt, AllegrexContext &ctx, u32 routine, u32 field, u32 temporary) {
    call(rt, ctx, routine, {temporary, &g_empty_holder});
    if (field != temporary) call(rt, ctx, guest::holder_reset, {field, word(rt, temporary)});
    call(rt, ctx, guest::holder_destroy, {temporary});
}

} // namespace

} // namespace st_08A9C340
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A9C340;

// One-time setup of the object (flag byte at +0x7C): runs the two hooks of every node of the list from 0x08A920E0, then builds
// the holders at +0x34 and +0x38 and links them to the members at +0x3C and +0x40.
GT_FUNCTION(0x08A9C340u, initialize_once, Word, (Game &game, Ptr<Object_08A9C340> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 ready = self->is_ready;
    if (ready != 0u) {
        return ready;
    }
    self->is_ready = 1u;

    const Ptr<Object_08A9C340_list> list = push_class_record_global_list(game, 0u);
    if (list != 0u) {
        for (Ptr<Object_08A9C340_list> node = list; node != 0u; node = node->f10) call_pointer(game, node->callback, {});
        for (Ptr<Object_08A9C340_list> node = list; node != 0u; node = node->f10) call_pointer(game, node->f8, {});
    }

    GT_LOCAL(u32, found, 8u);
    create_root_module(game, &found);
    if (self + 0x34u != address_of(found)) gt_core_holder_reset(game, self + 0x34u, found);
    gt_core_holder_destroy(game, &found);

    const Ptr<hModule> object = allocate_memory(game, 0x38u, 4u);
    hModule_construct(game, object, table_module_definition);
    local_0 = object;
    GT_LOCAL(u32, made, 4u);
    Holder_copy(game, &made, address_of(local_0));
    if (self + 0x38u != address_of(made)) gt_core_holder_reset(game, self + 0x38u, made);
    gt_core_holder_destroy(game, &made);

    const u32 child = required_102(game.rt, game.ctx, self->requirement, text_08CB2570);
    set_attached_object(game, child, self->attached_object);
    const u32 first = required_102(game.rt, game.ctx, self->attached_object, text_08CB2570);
    lookup_named_value_by_key(game, first, self + 0x3Cu, table_builtin_module);
    const u32 second = required_102(game.rt, game.ctx, self->attached_object, text_08CB2570);
    return lookup_named_value_by_key(game, second, self + 0x40u, table_08CF6FEC);
}

// Builds a string in `out` from `source` and the string at `slot`; with an empty one, `out` gets the string at 0x08C8FA68.
// Returns `out`.
GT_FUNCTION(0x08A9CD70u, build_relative_path, Void, (Game &game, u32 out, Ptr<Object_08A9BE00> source, Ptr<u32> slot)) {
    GT_FRAME(0x40u);
    if (word(game, *slot - 0xCu) == 0u) {
        String_from_text(game, out, table_relative_path_default_text, frame.at(4u));
        return;
    }

    GT_LOCAL(Object_08AA553C_1, prefix, 0xCu);
    GT_LOCAL(u32, middle, 8u);
    GT_LOCAL(u32, suffix, 0x10u);
    GT_LOCAL(u32, joined, 0x14u);
    const Ptr<u32> text = get_fifth_member_after_lock(game, source);
    String_copy(game, pointer_cast<Object_08B88F44>(&prefix), text);
    construct_fixed_string(game, address_of(middle));
    resolve_relative_path(game, address_of(suffix), address_of(middle), pointer_cast<u32>(slot));
    release_string_102(game.rt, game.ctx, middle, frame.at(3u));

    make_relative_path(game, address_of(joined), &prefix, &suffix);
    String_copy(game, out, &joined);

    release_string_102(game.rt, game.ctx, joined, frame.at(2u));
    release_string_102(game.rt, game.ctx, suffix, frame.at(1u));
    release_string_102(game.rt, game.ctx, prefix.string, frame.at(0u));
}

// Teardown of an object set up once (flag byte at +0x7C): notifies the nodes of the list at +0x24, resets the holders at
// +0x34..+0x40, +0x74 and +0x78, re-initialises the list at +0x2C and empties the tree at +0xC.
GT_FUNCTION(0x08A9CEFCu, Class_08CD48C0_shut_down, Void, (Game &game, Ptr<Object_08A9CEFC> object)) {
    GT_FRAME(0x40u);
    func_08A5B8B8(game);
    reset_cache_locked(game);
    const u32 ready = u8_at(game, object + 0x7Cu);
    const Ptr<Object_08C2F9A4> head = address_of(object->list_head);
    if (ready == 0u) {
        return;
    }

    const Ptr<Object_08A9CEFC_end> end = head->head;
    put8(game, object + 0x7Cu, 0u);
    if (head != end) {
        Ptr<Object_08C2F9A4> node = head;
        do {
            call_pointer(game, node->f4->f8, {1u});
            node = node->f4;
        } while (end != node);
    }

    reset_holder_102(game.rt, game.ctx, 0x08A983D8u, object + 0x78u, frame.at(0x14u));
    reset_holder_102(game.rt, game.ctx, 0x08A983D8u, object + 0x74u, frame.at(0x10u));
    reset_holder_102(game.rt, game.ctx, 0x08A7C0E0u, object + 0x40u, frame.at(0xCu));
    reset_holder_102(game.rt, game.ctx, 0x08A7C0E0u, object + 0x3Cu, frame.at(8u));
    reset_holder_102(game.rt, game.ctx, 0x08A7C0E0u, object + 0x38u, frame.at(4u));
    reset_holder_102(game.rt, game.ctx, 0x08A7C0E0u, object + 0x34u, frame.at(0u));

    const Ptr<Object_08C2F9F0> list = object + 0x2Cu;
    destroy_list_nodes(game, list);
    list->f4 = list;
    list->f0 = list;

    const Ptr<Object_08C301B0> tree = address_of(object->string_tree);
    const u32 sentinel = object + 0x10u;
    for (u32 node = tree->first_node; node != sentinel;) node = tree_increment(game, node);
    destroy_string_subtree(game, tree, tree->subtree);
    tree->sentinel = sentinel;
    tree->f14 = 0u;
    tree->first_node = sentinel;
    tree->subtree = 0u;
}

// Fills `out` with a value looked up for `input` (the global handle 0x08CF6ED8 when `input` is null). Returns `out`.
GT_FUNCTION(0x08A9FA9Cu, get_global_value_by_name, Void, (Game &game, Ptr<u32> out, u32 input)) {
    GT_FRAME(0x30u);
    if (input == 0u) {
        Holder_copy_2(game, out, &g_empty_holder);
        return;
    }
    GT_LOCAL(u32, owner, 4u);
    GT_LOCAL(u32, result, 8u);
    GT_LOCAL(Object_08A69B3C, name, 0u);
    acquire_initialized_instance(game, address_of(owner));
    Holder_make_empty(game, address_of(result));
    const u32 handle = required_102(game.rt, game.ctx, owner, text_08CB277C);
    const Ptr<u32> slot = get_third_member_after_lock_2(game, handle);
    const u32 object = required_102(game.rt, game.ctx, *slot, text_08CB2784);
    Symbol_from_text(game, &name, input);
    lookup_named_value_by_key(game, object, address_of(result), address_of(name));
    Symbol_release(game, &name.symbol);
    Holder_copy_3(game, out, &result);
    gt_core_holder_destroy(game, &result);
    gt_core_holder_destroy(game, &owner);
}

// Looks up the number named by `source` and writes it as a float to *out. Returns 1 when it was written, else 0.
GT_FUNCTION(0x08AA027Cu, get_float_global_by_name, Void, (Game &game, Ptr<float> out, u32 source)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, text, 8u);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&text), source, frame.at(1u));
    const u32 accepted = forward_to_global_object(game, &text);
    const u32 data = text;
    release_string_102(game.rt, game.ctx, data, frame.at(0u));
    if (accepted == 0u) {
        return;
    }

    GT_LOCAL(u32, owner, 0xCu);
    GT_LOCAL(u32, number, 0x10u);
    GT_LOCAL(Object_08A69B3C, key, 4u);
    acquire_initialized_instance(game, address_of(owner));
    adhoc_new_float_object(game, address_of(number), 0.0f);
    const u32 handle = required_102(game.rt, game.ctx, owner, text_08CB277C);
    const Ptr<u32> slot = get_third_member_after_lock_2(game, handle);
    const u32 object = required_102(game.rt, game.ctx, *slot, text_08CB2784);
    Symbol_from_text(game, &key, source);
    lookup_named_value_by_key(game, object, address_of(number), address_of(key));
    Symbol_release(game, &key.symbol);

    const Ptr<Object_08A87824> result = number;
    if (result != 0u) {
        *out = func_08A87824(game, result);
    }
    gt_core_holder_destroy(game, &number);
    gt_core_holder_destroy(game, &owner);
}

// Sets up the holder `out` with a new object, names it with two strings through a record from 0x08AA0DAC and attaches that
// record and a second new object to it. Returns `out`.
GT_FUNCTION(0x08AA0AA4u, create_root_module, Void, (Game &game, Ptr<u32> out)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(Object_08A7CE50_1, record, 0x14u);

    const Ptr<hModule> object = allocate_memory(game, 0x38u, 4u);
    hModule_construct(game, object, &g_first_symbol_tag);
    local_8 = object;
    Holder_copy(game, out, address_of(local_8));
    build_builtin_module(game, pointer_cast<u32>(&record));
    const Ptr<Object_08808D54> target = required_102(game.rt, game.ctx, *out, text_08CB28AC);
    define_holder_by_name(game, target, &record);

    const Ptr<Object_08808D54> named = required_102(game.rt, game.ctx, *out, text_08CB28AC);
    GT_LOCAL(u32, first_text, 0x10u);
    GT_LOCAL(u32, second_text, 0xCu);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&first_text), table_root_module_text, frame.at(3u));
    String_from_text(game, pointer_cast<Object_08B85EB8>(&second_text), text_08CB28B8, frame.at(2u));
    add_missing_entries_by_names(game, named, pointer_cast<Object_08A7E99C_1>(&record), address_of(first_text), address_of(second_text));
    release_string_102(game.rt, game.ctx, second_text, frame.at(1u));
    release_string_102(game.rt, game.ctx, first_text, frame.at(0u));

    const Ptr<hModule> extra = allocate_memory(game, 0x38u, 4u);
    GT_LOCAL(Object_08A7CE50_1, holder, 0x18u);
    hModule_construct(game, extra, table_08CF6FEC);
    local_4 = extra;
    Holder_copy(game, pointer_cast<u32>(&holder), address_of(local_4));
    const Ptr<Object_08808D54> receiver = required_102(game.rt, game.ctx, *out, text_08CB28AC);
    define_holder_by_name(game, receiver, &holder);
    gt_core_holder_destroy(game, pointer_cast<u32>(&holder));
    gt_core_holder_destroy(game, pointer_cast<u32>(&record));
}

} // namespace gt::game

