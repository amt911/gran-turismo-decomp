// Structured rewrites of functions from 08A670C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A670C0 {

using namespace gt::game::structured;

} // namespace st_08A670C0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A670C0;

// Constructor: stores byte 0x26 at self+4 (clearing the other three bytes), sets vtable 0x08CD2E80, builds self+8 and clears self+0x14.
GT_FUNCTION(0x08A670C0u, Class_08CD2E80_construct_2, Void, (Game &game, Ptr<Object_08A67074> self, u32 src)) {
    GT_FRAME(0x10u);
    put8(game, self + 4u, 0x26u);
    const u32 flags = self->flags;
    self->method_table = methods_08CD2E80;
    self->flags = flags & 0xFFu;
    copy_construct_symbol_vector(game, address_of(self->f8), src);
    put(game, self + 0x14u, 0u);
}

// Initialises the object (argument 0): formats a text (0x08CB0A24) into the frame slot, passes it to virtual +0x108,
// releases the text, replaces the handle at +0x38 and registers five name/handler pairs and the four-argument pair 0x08CB0A58.
GT_FUNCTION(0x08A71844u, hStreamReader_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x20u);
    const u32 text = frame.at(4u);
    const u32 method = object->method_table->registration_method;
    String_from_text(game, text, text_08CB0A24, frame.at(1u));
    call_pointer(game, method, {object, text});
    const u32 data = word(game, text);
    const u32 header = data - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const u32 count = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
        if (signed_of(count) <= 0) String_free_block(game, header);
    }
    const Ptr<Object_08808D54> handle = hObject_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> old = word(game, object + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, object + 0x38u, handle);
    register_native_method(game, object, text_08CB0A34, 0x08A71370u);
    register_native_method(game, object, text_08CB0A3C, 0x08A70F80u);
    register_native_method(game, object, text_08CB0A44, 0x08A7150Cu);
    register_native_method(game, object, text_08CB0A48, 0x08A70FD4u);
    register_native_method(game, object, text_08CB0A50, 0x08A71594u);
    return register_attribute(game, object, text_08CB0A58, 0x08A71294u, 0x08A71294u);
}

// Constructor: formats 0x08CB0AC8 into the buffer at frame+4, calls the object's virtual +0x108 (object, text),
// sets the +0x38 handle from 0x08A76A94 and registers four name/handler pairs and 0x08B8D51C(object, 0x08CB0AF0, 0x08A724B4, 0).
GT_FUNCTION(0x08A72364u, hStream_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x20u);
    const u32 text = frame.at(4u);
    const u32 method = object->method_table->registration_method;
    String_from_text(game, text, text_08CB0AC8, frame.at(1u));
    call_pointer(game, method, {object, text});
    const u32 data = word(game, text);
    const u32 header = data - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const u32 count = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
        if (signed_of(count) <= 0) String_free_block(game, header);
    }
    const Ptr<Object_08808D54> handle = hObject_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> old = word(game, object + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, object + 0x38u, handle);
    register_native_method(game, object, text_08CB0AD0, 0x08A71F70u);
    register_native_method(game, object, text_08CB0AD8, 0x08A7210Cu);
    register_native_method(game, object, text_08CB0AE0, 0x08A71EC8u);
    register_native_method(game, object, text_08CB0AE8, 0x08A71F1Cu);
    return register_attribute_with_one_handler(game, object, text_08CB0AF0, 0x08A724B4u, 0u);
}

// Copies the tree at `src` into `dst`: releases dst's old +0x10 block, copies the +0xC field, and when src has a +0x10
// block builds a new 0x240-byte one for dst, copies the root chain (0x08C2605C) and sets its leftmost/rightmost links.
// Returns dst.
GT_FUNCTION(0x08A781D4u, assign_tree, Void, (Game &game, Ptr<Object_08A5B8B0> dst, Ptr<Object_08A5D888_1> src)) {
    GT_FRAME(0x10u);
    if (dst == src) {
        return;
    }
    func_08A5B8B0(game, dst);
    const u32 field_c = src->fC;
    const Ptr<Object_089BA6E8_2> old = dst->f10;
    dst->fC = field_c;
    if (old != 0u) {
        destroy_symbol_keyed_subtree(game, old, old->member_list.f4);
        free_memory(game, old);
    }
    if (src->source_block == 0u) {
        dst->f10 = 0u;
        return;
    }
    const Ptr<Object_089BA6E8_2> node = allocate_memory(game, 0x240u, 4u);
    const Ptr<Object_08A781D4_src_block> src_block = src->source_block;
    const Ptr<Object_08B5F174> links = node + 4u;
    node->member_list.f4 = 0u;
    const u32 subtree = src_block->subtree;
    node->member_list.key = 0u;
    node->member_list.f0 = 0u;
    node->member_list.f8 = pointer_cast<Object_08B93AE8_result>(links);
    node->member_list.fC = pointer_cast<Object_08B93AE8_result>(links);
    if (subtree != 0u) {
        const Ptr<Object_08B5F174> copy = clone_subtree(game, node, subtree, links);
        node->member_list.f4 = copy;
        Ptr<Object_08B5F174> left = copy;
        for (Ptr<Object_08B5F174> next = left->leftmost.leftmost; next != 0u; next = left->leftmost.leftmost) left = next;
        node->member_list.f8 = pointer_cast<Object_08B93AE8_result>(left);
        Ptr<Object_08B5F174> right = node->member_list.f4;
        for (Ptr<Object_08B5F174> next = right->rightmost.f0; next != 0u; next = right->rightmost.f0) right = next;
        node->member_list.fC = pointer_cast<Object_08B93AE8_result>(right);
        node->member_list.key = src_block->key;
    }
    dst->f10 = node;
}

// Calls the virtual +0x40 of the helper at *helper_slot (asserted non-null), passes both result words of it to
// 0x08A83160(&temp, helper_slot, low, high), stores the temp into `self` unless it is the temp, then destroys it.
// Arguments: self, helper_slot.
GT_FUNCTION(0x08A78F54u, Object_toLong, Word, (Game &game, u32 self, Ptr<Object_08A78F54_1> helper_slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 helper = helper_slot->f0;
    if (helper == 0u) gt_core_null_object_check(game);
    const GuestResult both = call_virtual(game, helper, 0x40u, {helper});
    const u32 answer = both.v0;
    new_long_holder_from_words(game, &local_0, helper_slot, answer, both.v1);
    if (self != address_of(local_0)) gt_core_holder_reset(game, self, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game

