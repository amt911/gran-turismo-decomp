// Structured rewrites of functions from 08A3F258 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB8.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Cast to the class 0x08A3F1AC: resets the holder `out` (a0) to the shared empty holder (0x08CF6ED8) and tail-calls the cast
// with the source holder `source` (a1).
GT_FUNCTION(0x08A3F684u, mGameInputData_holder_from_2, Void, (Game &game, Ptr<u32> out, u32 source)) {
    GT_FRAME(0x10u);
    Holder_copy(game, out, &g_empty_holder);
    frame.close();
    mGameInputData_take_or_empty(game, out, source);
}

// Cast to the class 0x08A3F320: resets the holder `out` (a0) to the shared empty holder (0x08CF6ED8) and tail-calls the cast
// with the source holder `source` (a1).
GT_FUNCTION(0x08A3F76Cu, mGamePort_holder_from_2, Void, (Game &game, Ptr<u32> out, u32 source)) {
    GT_FRAME(0x10u);
    Holder_copy(game, out, &g_empty_holder);
    frame.close();
    mGamePort_take_or_empty(game, out, source);
}

// (owner, list, value): inserts `value` into the list at list + 0x2C (0x08C1B954); when the returned end is the list's own
// sentinel (list + 0x30) it reports 0x08CF6ED8 with 0x08A40C14, otherwise the element at end + 0x14 with 0x08A40C24. Returns owner.
GT_FUNCTION(0x08A40FB0u, get_attribute, Void, (Game &game, u32 owner, Ptr<Object_08A40FB0_1> list, u32 value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08C00DB4_result> end = find_attribute_map_entry(game, list + 0x2Cu, value);
    if (end == list + 0x30u) {
        func_08A40C14(game, owner, &g_empty_holder);
    } else {
        func_08A40C24(game, owner, address_of(end->f14));
    }
}

// (owner, list, value): inserts `value` into the list at list + 0x14 (0x08C1BB98); when the returned end is the list's own
// sentinel (list + 0x18) it reports 0x08CF6ED8 with 0x08A40C34, otherwise the element at end + 0x14 with 0x08A40C44. Returns owner.
GT_FUNCTION(0x08A4101Cu, get_entry_or_empty, Void, (Game &game, Ptr<u32> owner, Ptr<Object_08A40FB0_1> list, u32 value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A4101C_end> end = find_mdom_node_map_entry(game, address_of(list->map), value);
    if (end == list + 0x18u) {
        func_08A40C34(game, owner, &g_empty_holder);
    } else {
        func_08A40C44(game, owner, address_of(end->f14));
    }
}

// (object, source): fills the holder on the frame with 0x08A4101C(object, source) (the list element is at object + 0x18) and
// reports it to 0x08A40C14 (empty, 0x08CF6ED8) or 0x08A41258 (the object at frame.at(0)) with a zero third argument; destroys
// the holder and returns object.
GT_FUNCTION(0x08A41348u, get_list_element_or_default, Void, (Game &game, u32 object, Ptr<Object_08A40FB0_1> source, u32 value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, holder, 0u);
    get_entry_or_empty(game, &holder, source, value);
    const Ptr<Object_08A40BF8> result = holder;
    if (result == 0u) {
        func_08A40C14(game, object, &g_empty_holder);
    } else {
        get_item_or_default(game, object, result, 0u);
    }
    gt_core_holder_destroy(game, &holder);
}

// Constructor body: runs 0x08A76ACC(self), installs the vtable 0x08CB88A8 and sets up two empty list headers at self + 0x14
// and self + 0x2C (each with its sentinel at +4 and its end at +0x10, pointing at self + 0x18 / self + 0x30) plus the shared
// sentinel 0x08D74FDC at self + 0x44. Leaves 0x08D74FDC in v0.
GT_FUNCTION(0x08A43180u, mDomNode_construct, Void, (Game &game, Ptr<mDomNode> self)) {
    const Ptr<Object_0896BF44> first_list = address_of(self->item_map);
    const Ptr<Object_08B5F174> first_sentinel = address_of(self->item_map.string_tree);
    const Ptr<Object_08B87B60> second_list = self + 0x2Cu;
    const u32 second_sentinel = self + 0x30u;
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mDomNode;
    first_list->string_tree.entry.f0 = 0u;
    first_list->string_tree.rightmost.f0 = first_sentinel;
    first_list->string_tree.node_colour = 0u;
    first_list->string_tree.parent.root = 0u;
    first_list->string_tree.leftmost.leftmost = first_sentinel;
    second_list->f10 = second_sentinel;
    second_list->f4 = 0u;
    second_list->f14 = 0u;
    second_list->f8 = 0u;
    second_list->fC = second_sentinel;
    put(game, self + 0x44u, &g_empty_string_table);
}

// Script native (out, argc, args): with a positive argc (a1), asks 0x08A44CCC for the factory in the holder at frame.at(4)
// (0x08CADD64), takes the name (virtual +0xDC) and length (virtual +0xD8) of args[0] (0x08CADD5C), builds a name with the
// factory's +0xE0 (the level is virtual +0x3C of args[1] when argc >= 2, else 0x3039), formats it into a buffer (0x08B2A3B0,
// 0x08B2B5E0, 0x08B2A7EC) and, when that succeeds, stores the text made by 0x08A44D9C in `out` and destroys the temporaries.
GT_FUNCTION(0x08A43F60u, MCipher_decrypt, Void, (Game &game, u32 out, s32 argc, Ptr<Object_08A43F60_2> args)) {
    GT_FRAME(0x40u);
    if (argc <= 0) return;
    GT_LOCAL(u32, factory_holder, 4u);
    GT_LOCAL(u32, text_holder, 0u);
    mBlob_new_object_2(game, &factory_holder);
    const Ptr<Object_08A43F60_factory> factory = factory_holder;
    if (factory == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A43F60_factory_table> factory_table = factory->factory_table;
    const u32 create = factory_table->create;
    u32 object = args->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 name = call_virtual(game, object, 0xDCu, {object, 0u}).v0;
    object = args->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 length = call_virtual(game, object, 0xD8u, {object}).v0;
    call_address(game, create, {factory, 0u, name, length});
    Ptr<Object_08A43F60_current> current = factory_holder;
    const Ptr<Object_08A43F60_current> previous = current;
    if (current == 0u) {
        gt_core_null_object_check(game);
        current = factory_holder;
    }
    const Ptr<Object_08B2A680> data = previous->f14;
    if (current == 0u) gt_core_null_object_check(game);
    const u32 size = current->f18;
    const u32 bound = func_08B2A3B0(game, size);
    const Ptr<Object_0880D054_2> buffer = allocate_with_retry(game, bound);
    u32 level = 0x3039u;
    if (argc >= 2) {
        const u32 second = args->f4;
        if (second == 0u) gt_core_null_object_check(game);
        level = call_virtual(game, second, 0x3Cu, {second}).v0;
    }
    if (copy_decrypted_data(game, buffer, bound, data, size, level) != 0u) {
        create_blob_holder_2(game, &text_holder, buffer, bound, 1u);
        const u32 built = text_holder;
        if (out != address_of(text_holder)) gt_core_holder_reset(game, out, built);
        gt_core_holder_destroy(game, &text_holder);
    }
    gt_core_holder_destroy(game, &factory_holder);
}

// Destructor helper: when the byte flag at self + 0x1C is set, frees the member at self + 0x14 (guest::free) and clears that
// pointer, the flag and the word at self + 0x18. v0 is the flag byte as read.
GT_FUNCTION(0x08A4455Cu, free_owned_buffer, Void, (Game &game, Ptr<mBlob> self)) {
    GT_FRAME(0x10u);
    const u32 flag = self->ownership_flag;
    if (flag != 0u) {
        const Ptr<Object_0880D054_2> member = self->buffer;
        self->buffer = 0u;
        gt_libc_free(game, member);
        self->ownership_flag = 0u;
        self->size = 0u;
    }
}

} // namespace gt::game
