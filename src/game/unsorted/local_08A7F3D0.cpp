// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

static void release_name(Game &game, u32 text) {
    constexpr u32 empty_holder = &g_empty_string_sentinel;
    if (text - 0xCu == empty_holder) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, text - 0xCu);
}

} // namespace

// Takes the head node of the doubly-linked `list` of `self` (a map): looks up an object by the node's name, asks it (slot 0x1C) for a
// temporary; when set, the node is dropped, the temporary's slot 0x100 runs and a new node with the same name goes before the next one.
// An empty list goes to insert_entries_under_lock(self, second). `first` and `second` are the caller's values passed through.
GT_FUNCTION(0x08A7F3D0u, hModule_dispatch_head_node_insert, Void, (Game &game, Ptr<Object_08808D54> self, u32 first, Ptr<Object_089BA6E8_2> second, Ptr<Object_08A76E94_3> list)) {
    GT_FRAME(0x50u);
    hObject_dispatch_to_class_method(game, self, first, second, list);
    GT_LOCAL(u32, name, 8u);
    GT_LOCAL(u32, object, 0xCu);
    GT_LOCAL(Object_08A69654, copied, 4u);
    GT_LOCAL(u32, temporary, 0x10u);
    if (list->f0 == list) {
        insert_entries_under_lock(game, self, second);
        return;
    }
    String_copy(game, pointer_cast<Object_08B88F44>(&name), address_of(list->f0->name_entry.f8));
    func_08A5D438(game, &object);
    set_interned_name(game, &copied, address_of(name));
    find_value_through_cache(game, self, address_of(object), &copied.name);
    Symbol_release(game, &copied.name);
    if (object != 0u) {
        Holder_make_empty(game, address_of(temporary));
        const u32 handle = object;
        if (handle == 0u) gt_core_null_object_check(game);  // "HValue" 0x08CB1358
        call_virtual(game, handle, 0x1Cu, {handle, address_of(temporary), first});
        if (temporary != 0u) {
            const Ptr<Object_08A7F3D0_next> node = list->f0;
            func_08B5C094(game, pointer_cast<Object_08B5C094>(node));
            release_name(game, node->name_entry.f8);
            free_memory(game, node);
            const u32 result = temporary;
            if (result == 0u) gt_core_null_object_check(game);  // "HObject" 0x08CB1350
            call_virtual(game, result, 0x100u, {result, first, second, list});
            const Ptr<Object_08A7F3D0_next> next = list->f0;  // read in the allocator call's delay slot
            const u32 fresh = allocate_memory(game, 0xCu, 4u);
            if (fresh + 8u != 0u) String_copy(game, fresh + 8u, &name);
            ListNode_hook(game, fresh, address_of(next->name_entry));
        }
        gt_core_holder_destroy(game, &temporary);
    }
    gt_core_holder_destroy(game, &object);
    release_name(game, name);
}

} // namespace gt::game
