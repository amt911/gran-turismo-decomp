// Structured rewrites of functions from 08C1E914 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C1E914 {

using namespace gt::game::structured;

namespace {

// Resolves a pointer to member {function or vtable offset, this offset << 1 | virtual} against base.
static u32 member_target_202(Runtime &rt, u32 base, u32 function, u32 encoded, u32 &adjusted) {
    adjusted = base + static_cast<u32>(signed_of(encoded) >> 1);
    if ((encoded & 1u) == 0u) return function;
    return word(rt, word(rt, adjusted) + function);
}

// Drops one use of the string whose characters start at data (header 0xC bytes below); the shared empty string is left alone.
static void release_string_202(Runtime &rt, AllegrexContext &ctx, u32 data, u32 tag) {
    const u32 header = data - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {header, tag});
}

} // namespace

} // namespace st_08C1E914
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C1E914;

// Calls the object's pointer to member at +0x14 on base (argument 1), then the one at +0x1C on what the first returns.
GT_FUNCTION(0x08C1E914u, Class_08CD22D0_call_chained_member_pointers, Word, (Game &game, Ptr<Object_08C1E914> object, u32 base)) {
    GT_FRAME(0x10u);
    const u32 encoded = object->encoded;
    const u32 function = object->f14;
    u32 adjusted = 0u;
    const u32 target = member_target_202(game, base, function, encoded, adjusted);
    low_word_before(game, (encoded & 1u) != 0u ? *Ptr<u32>{adjusted} + function : 0u);
    const u32 result = call_address(game, target, {adjusted, base, function, target}).v0;

    const u32 next_encoded = object->next_encoded;
    const u32 next_function = object->next_function;
    u32 next_adjusted = 0u;
    const u32 next_target = member_target_202(game, result, next_function, next_encoded, next_adjusted);
    return call_pointer(game, next_target, {next_adjusted, result}).v0;
}

// Builds holders from the cell of the second argument through its object's virtuals (+0xC0, +0x60, +0xC4) and the data at this + 8.
GT_FUNCTION(0x08C20540u, Class_08CD2DB8_execute_unary_assignment, Word, (Game &game, Ptr<Object_08A626F8> self, Ptr<Object_08A61584> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08A61584_1, local_8, 8u);
    const Ptr<Object_08C20540_cell> cell = func_08A6158C(game, source);
    Holder_make_empty(game, address_of(local_0));
    u32 object = cell->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xC0u, {object, address_of(local_0)});
    const u32 held = local_0;
    if (held == 0u) gt_core_null_object_check(game);
    call_virtual(game, held, 0x60u, {address_of(local_4), held});
    Holder_make_empty(game, address_of(local_8));
    apply_binary_operator(game, address_of(local_8), address_of(self->symbol), 1u, pointer_cast<Object_08A7858C_3>(&local_4));
    object = cell->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xC4u, {object, address_of(local_4)});
    func_08A61584(game, source, &local_8);
    gt_core_holder_destroy(game, &local_8.holder);
    gt_core_holder_destroy(game, &local_4);
    return gt_core_holder_destroy(game, &local_0);
}

// Appends to a string, once per element counted at this + 8, the text of the object in the second argument's cell, then stores it there.
GT_FUNCTION(0x08C22B54u, Class_08CD2D40_concatenate_element_strings, Void, (Game &game, Ptr<Object_08A61750> self, Ptr<Object_08A61584> target)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08A61584_1, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    const s32 count = signed_of(self->count.count);
    local_10 = &g_empty_string_table;
    if (count > 0) {
        s32 index = 0;
        do {
            const Ptr<Object_08C22B54_cell> cell = func_08A6158C(game, target);
            const u32 object = cell->f0;
            ++index;
            if (object != 0u) {
                call_virtual(game, object, 0xCu, {address_of(local_8), object});
                concatenate_strings(game, address_of(local_C), &local_8, &local_10);
                String_assign(game, &local_10, &local_C);
                release_string_202(game.rt, game.ctx, local_C, frame.at(2u));
                release_string_202(game.rt, game.ctx, local_8, frame.at(1u));
            }
        } while (index < signed_of(self->count.count));
    }
    StringObject_make(game, &local_4.holder, &local_10);
    func_08A61584(game, target, &local_4);
    gt_core_holder_destroy(game, &local_4.holder);
    release_string_202(game.rt, game.ctx, local_10, frame.at(0u));
}

// Looks up an object from the key and this + 8, has its virtual +0x1C fill a holder for a default name, and stores that under the key.
GT_FUNCTION(0x08C23080u, Class_08CD2BD8_push_key_scope_with_default_name, Word, (Game &game, Ptr<Object_08A616DC> self, Ptr<Object_08A61584> key)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A7FD4C_1, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    func_08A5D438(game, &local_4.f0);
    Holder_copy(game, &local_8, &g_empty_holder);
    const Ptr<Object_08808D54> converted = func_08A61624(game, key);
    resolve_or_create_path_2(game, converted, &local_4, address_of(self->symbol));
    const Ptr<Object_08C23080_object> object = local_4.f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08C23080_vtable> vtable = object->method_table;
    const u32 method = vtable->method;
    Holder_make_empty(game, address_of(local_0));
    call_address(game, method, {object, address_of(local_8), address_of(local_0)});
    gt_core_holder_destroy(game, &local_0);
    push_scope_and_run(game, key, local_8);
    gt_core_holder_destroy(game, &local_8);
    return gt_core_holder_destroy(game, &local_4.f0);
}

// Inserts a copy of value at position in the vector {begin, end, capacity end} of 4-byte holders, doubling the storage when full.
GT_FUNCTION(0x08C25730u, insert_symbol_at, Void, (Game &game, Ptr<Object_08A75ED8> vector, Ptr<u32> position, Ptr<u32> value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A6A23C_1, local_4, 4u);
    Ptr<u32> end = vector->end;
    if (end != vector->capacity) {
        if (end != 0u) {
            Symbol_copy(game, end, end - 4u);
            end = vector->end;
        }
        vector->end = end + 4u;
        Symbol_copy(game, pointer_cast<u32>(&local_4), value);
        const Ptr<u32> top = vector->end;
        const s32 moves = signed_of(top - 8u - position) >> 2;
        u32 destination = top - 8u;
        for (s32 i = 0; i < moves; ++i) {
            assign_reference_2(game, destination, destination - 4u);
            destination -= 4u;
        }
        assign_reference_2(game, position, &local_4);
        Symbol_release(game, pointer_cast<u32>(&local_4));
        return;
    }

    u32 size = static_cast<u32>(signed_of(end - vector->begin) >> 2);
    if (size == 0x3FFFFFFFu) size = static_cast<u32>(throw_length_error(game, text_08CB0DEC));
    const u32 capacity = size == 0u ? 1u : size * 2u;
    const u32 bytes = size != 0u && capacity < size ? 0xFFFFFFFCu : capacity * 4u;
    const Ptr<u32> storage = allocate_memory(game, bytes, 4u);
    const Ptr<u32> slot = copy_symbol_elements(game, vector->begin, position, storage);
    if (slot != 0u) Symbol_copy(game, slot, value);
    const Ptr<u32> new_end = copy_symbol_elements(game, position, vector->end, slot + 4u);
    release_symbol_range_2(game, vector->begin, vector->end);
    const Ptr<u32> begin = vector->begin;
    if (begin != 0u) free_memory(game, begin);
    vector->capacity = storage + bytes;
    vector->end = new_end;
    vector->begin = storage;
}

// Runs the two chained pointers to member (+0x14, +0x1C) from *source into a temporary holder, converts it and stores it in out.
GT_FUNCTION(0x08C267E8u, Class_08CD3F60_get_chained_member_value, Word, (Game &game, Ptr<Object_08C267E8> self, u32 out, Ptr<Object_08C267E8_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 encoded = self->encoded;
    const u32 base = source->base;
    const u32 function = self->function;
    u32 adjusted = 0u;
    const u32 target = member_target_202(game, base, function, encoded, adjusted);
    const u32 result = call_pointer(game, target, {adjusted, function, base, encoded}).v0;

    const u32 next_encoded = self->f20;
    const u32 next_function = self->next_function;
    u32 next_adjusted = 0u;
    const u32 next_target = member_target_202(game, result, next_function, next_encoded, next_adjusted);
    call_pointer(game, next_target, {address_of(local_0), next_adjusted});
    convert_and_copy_holder(game, address_of(local_4), address_of(local_0));
    if (out != address_of(local_4)) gt_core_holder_reset(game, out, local_4);
    gt_core_holder_destroy(game, &local_4);
    return gt_core_holder_destroy(game, &local_0);
}

// Like 08C267E8, with a third holder built from argument 4 that the second member takes; the result is converted and stored in out.
GT_FUNCTION(0x08C268C0u, Class_08CD3ED0_call_chained_method_with_argument, Word, (Game &game, Ptr<Object_08C268C0> self, u32 out, Ptr<Object_08C268C0_2> source, u32, Ptr<u32> input)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    Holder_copy_3(game, address_of(local_8), input);
    const u32 encoded = self->encoded;
    const u32 base = source->base;
    const u32 function = self->function;
    u32 adjusted = 0u;
    const u32 target = member_target_202(game, base, function, encoded, adjusted);
    if ((encoded & 1u) != 0u) low_word_before(game, *Ptr<u32>{adjusted} + function);
    const u32 result = call_address(game, target, {adjusted, encoded, function, target}).v0;

    const u32 next_encoded = self->next_encoded;
    const u32 next_function = self->next_function;
    u32 next_adjusted = 0u;
    const u32 next_target = member_target_202(game, result, next_function, next_encoded, next_adjusted);
    call_pointer(game, next_target, {address_of(local_0), next_adjusted, address_of(local_8)});
    copy_holder_via_temporary(game, address_of(local_4), &local_0);
    if (out != address_of(local_4)) gt_core_holder_reset(game, out, local_4);
    gt_core_holder_destroy(game, &local_4);
    gt_core_holder_destroy(game, &local_0);
    return gt_core_holder_destroy(game, &local_8);
}

// Runs the two chained pointers to member from *source, the second taking a holder built from argument 4; converts and stores in out.
GT_FUNCTION(0x08C269C8u, Class_08CD3E88_call_bool_method_chain_with_argument, Word, (Game &game, Ptr<Object_08C269C8> self, u32 out, Ptr<Object_08C269C8_2> source, u32, Ptr<u32> input)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    Holder_copy_3(game, address_of(local_4), input);
    const u32 encoded = self->encoded;
    const u32 base = source->base;
    const u32 function = self->function;
    u32 adjusted = 0u;
    const u32 target = member_target_202(game, base, function, encoded, adjusted);
    if ((encoded & 1u) != 0u) low_word_before(game, *Ptr<u32>{adjusted} + function);
    const u32 result = call_address(game, target, {adjusted, encoded, function, target}).v0;

    const u32 next_encoded = self->next_encoded;
    const u32 next_function = self->next_function;
    u32 next_adjusted = 0u;
    const u32 next_target = member_target_202(game, result, next_function, next_encoded, next_adjusted);
    const u32 produced = call_pointer(game, next_target, {next_adjusted, address_of(local_4)}).v0;
    assign_bool_value(game, address_of(local_0), produced);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
    return gt_core_holder_destroy(game, &local_4);
}

// Tree assignment: empties this (header at +4, root +8, leftmost +0xC, rightmost +0x10, count +0x14) and copies other into it. Returns this.
GT_FUNCTION(0x08C280A0u, assign_tree_2, Void, (Game &game, Ptr<Object_08C00860> self, Ptr<Object_08C280A0_1> other)) {
    GT_FRAME(0x20u);
    if (self != other) {
        erase_subtree(game, self, pointer_cast<Object_08B5F174>(self->tree.parent.root));
        const Ptr<Object_08B5F174> header = address_of(self->tree);
        self->tree.leftmost.leftmost = header;
        self->tree.parent.root = 0u;
        self->tree.rightmost.f0 = header;
        const u32 other_root = other->root;
        self->tree.entry.f0 = 0u;
        if (other_root != 0u) {
            Ptr<Object_08B5F174> node = clone_subtree_2(game, self, other_root, header);
            self->tree.parent.root = pointer_cast<Object_08B5F2B8_1>(node);
            while (node->leftmost.leftmost != 0u) node = node->leftmost.leftmost;
            self->tree.leftmost.leftmost = node;
            node = pointer_cast<Object_08B5F174>(self->tree.parent.root);
            while (node->rightmost.f0 != 0u) node = node->rightmost.f0;
            self->tree.rightmost.f0 = node;
            self->tree.entry.f0 = other->tree_entry;
        }
    }
}

// Erases the nodes [first, last) of the tree (header +4, root +8, leftmost +0xC, count +0x14); the whole range clears it at once.
GT_FUNCTION(0x08C286C4u, erase_tree_range, Void, (Game &game, Ptr<Object_08C28648> self, Ptr<Object_08B5F174> first, u32 last)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08C28648_1> header = address_of(self->header);
    const Ptr<Object_08C28648_1> leftmost = self->header.left;
    if (leftmost == first && last == header) {
        destroy_map_tree_nodes(game, self, self->header.f4);
        self->header.next = header;
        self->header.holder = 0u;
        self->header.left = header;
        self->header.f4 = 0u;
        return;
    }
    Ptr<Object_08B5F174> current = first;
    while (current != last) {
        const Ptr<Object_08B5F174> next = tree_increment(game, pointer_cast<Object_08B5F100>(current));
        const Ptr<Object_08C286C4_erased> erased = unlink_tree_node_and_rebalance(game, current, pointer_cast<Object_08B5F174>(header));
        gt_core_holder_destroy(game, erased + 0x14u);
        gt_core_holder_destroy(game, address_of(erased->f10));
        free_memory(game, erased);
        const u32 count = self->header.holder - 1u;
        self->header.holder = count;
        current = next;
    }
}

} // namespace gt::game
