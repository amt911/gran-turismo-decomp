// Structured rewrites of functions from 08BBE8D0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/08BC.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BBE8D0 {

using namespace gt::game::structured;

namespace {

// Copy-constructs the 0x10-byte records of [source, end) at dest (0x08B9432C, then the words at +0xC, +4, +8); a null
// destination is skipped. Returns the end of the copies.
static u32 copy_records_143(Runtime &rt, AllegrexContext &ctx, u32 source, u32 end, u32 dest) {
    for (; source != end; source += 0x10u, dest += 0x10u) {
        if (dest == 0u) continue;
        call(rt, ctx, 0x08B9432Cu, {dest, source});
        const u32 field_C = word(rt, source + 0xCu);
        const u32 field_4 = word(rt, source + 4u);
        const u32 field_8 = word(rt, source + 8u);
        put(rt, dest + 0xCu, field_C);
        put(rt, dest + 4u, field_4);
        put(rt, dest + 8u, field_8);
    }
    return dest;
}

// Releases the counted string whose characters start at `data`, unless it is the static empty one.
static void release_text_143(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 text = data - 0xCu;
    if (text == data_shared_empty_cell) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B93554u, {text, scratch});
}

// Removes every node from `node` on (next at +4) from `list` with 0x08BBD1B8 and runs its virtual +4. `entry` and `copy` are
// stack slots for the iterator passed in and the one returned. Leaves the last node (or 0) in v0.
static void destroy_nodes_143(Runtime &rt, AllegrexContext &ctx, u32 list, u32 node, u32 entry, u32 copy) {
    u32 previous = 0u;
    while (node != 0u) {
        const u32 next = word(rt, node + 4u);
        put(rt, entry, node);
        put(rt, entry + 4u, previous);
        give(ctx, previous);
        const u64 result = call_wide(rt, ctx, 0x08BBD1B8u, {list, entry});
        const u32 low = static_cast<u32>(result);
        const u32 high = static_cast<u32>(result >> 32);
        put(rt, entry + 8u, low);
        put(rt, entry + 0xCu, high);
        put(rt, copy, low);
        put(rt, copy + 4u, high);
        call_virtual(rt, ctx, node, 4u, {node});
        previous = node;
        node = next;
    }
    give(ctx, previous);
}

// The function a member pointer names: `function` itself, or with bit 0 of `adjust` set the vtable entry at that offset.
static u32 member_target_143(Runtime &rt, u32 self, u32 adjust, u32 object) {
    if ((adjust & 1u) == 0u) return word(rt, object + 0x30u);
    const u32 table = word(rt, self);
    const u32 slot = word(rt, object + 0x30u);
    return word(rt, table + slot);
}

} // namespace

} // namespace st_08BBE8D0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BBE8D0;

// Copy-constructs the records of [a0, a1) into the storage at a2 and returns the end of the copies.
GT_FUNCTION(0x08BBE8D0u, copy_construct_record_range, Word, (Game &game, u32 first, u32 end, Ptr<Object_088B0AA0> dest)) {
    GT_FRAME(0x20u);
    return copy_records_143(game.rt, game.ctx, first, end, dest);
}

// Fills the 0x14-byte records of [a0, a1) with copies of the one record at a2.
GT_FUNCTION(0x08BBEED0u, fill_twenty_byte_record_range, Void, (Game &game, u32 first, Ptr<Object_088B0AA0> end, Ptr<Object_08BBEED0_2> source)) {
    GT_FRAME(0x20u);
    for (u32 dest = first; dest != end; dest += 0x14u) {
        assign_shared_string(game, dest, pointer_cast<Object_088B0AA0>(source));
        assign_vector_3(game, dest + 4u, address_of(source->vector));
        put(game, dest + 0x10u, source->vector.fC);
    }
}

// Copy-constructs the 0x10-byte records of [a0, a1) at a2 (0x08B9432C, then the words at +4, +8, +0xC); returns the end.
GT_FUNCTION(0x08BBEF50u, copy_construct_string_records, Void, (Game &game, u32 source, Ptr<Object_088B0AA0> end, u32 dest)) {
    GT_FRAME(0x10u);
    for (; source != end; source += 0x10u, dest += 0x10u) {
        if (dest == 0u) continue;
        copy_construct_string(game, dest, source);
        const u32 field_4 = word(game, source + 4u);
        const u32 field_8 = word(game, source + 8u);
        const u32 field_C = word(game, source + 0xCu);
        put(game, dest + 4u, field_4);
        put(game, dest + 8u, field_8);
        put(game, dest + 0xCu, field_C);
    }
}

// Copy-constructs the records of [a0, a1) into the storage at a2 and returns the end of the copies.
GT_FUNCTION(0x08BBF048u, copy_construct_record_range_2, Void, (Game &game, Ptr<Object_088B0AA0> first, Ptr<Object_088B0AA0> end, Ptr<Object_088B0AA0> dest)) {
    GT_FRAME(0x20u);
    (void)(copy_records_143(game.rt, game.ctx, first, end, dest));
}

// Destroys the 0x14-byte records of [a0, a1): 0x08BBEBE4 on the range at +4 / +8, frees the buffer at +4 and releases the
// string at +0.
GT_FUNCTION(0x08BBF3A8u, destroy_named_list_range, Void, (Game &game, Ptr<Object_088B0AA0> first, u32 end)) {
    GT_FRAME(0x30u);
    for (u32 record = first; record != end; record += 0x14u) {
        destroy_record_range_3(game, word(game, record + 4u), word(game, record + 8u));
        const u32 buffer = word(game, record + 4u);
        if (buffer != 0u) gt_libc_free(game, buffer);
        const u32 data = word(game, record);
        release_text_143(game.rt, game.ctx, data, frame.at(0u));
    }
}

// Copy-constructs the 0x14-byte records of [a0, a1) at a2: the name (0x08B9432C), a new buffer holding the 16-byte elements of
// the range at +4 / +8, and the word at +0x10. Returns the end of the copies.
GT_FUNCTION(0x08BBF640u, copy_construct_named_records, Word, (Game &game, u32 source, u32 end, u32 dest)) {
    GT_FRAME(0x30u);
    for (; source != end; source += 0x14u, dest += 0x14u) {
        if (dest == 0u) continue;
        copy_construct_string(game, dest, source);
        const u32 begin = word(game, source + 4u);
        const u32 limit = word(game, source + 8u);
        put(game, dest + 4u, 0u);
        const s32 count = signed_of(limit - begin) >> 4;
        put(game, dest + 8u, 0u);
        put(game, dest + 0xCu, 0u);
        u32 bytes = 0u;
        Ptr<Object_088B0AA0> buffer = 0u;
        if (count != 0) {
            bytes = static_cast<u32>(count) * 16u;
            buffer = static_cast<u32>(gt_libc_malloc(game, bytes));
        }
        put(game, dest + 8u, buffer);
        put(game, dest + 4u, buffer);
        const u32 range_end = word(game, source + 8u);
        const Ptr<Object_088B0AA0> range_begin = word(game, source + 4u);
        put(game, dest + 0xCu, buffer + bytes);
        put(game, dest + 8u, copy_construct_records_to(game, range_begin, range_end, buffer));
        put(game, dest + 0x10u, word(game, source + 0x10u));
    }
    return dest;
}

// Destroys the object at a1: its list of nodes at +0x18, the weak reference at +0x10, the string at +8 and the object itself.
// Returns the word it held at +0.
GT_FUNCTION(0x08BBFE68u, destroy_and_free_entry, Word, (Game &game, u32, Ptr<Object_08BBEA18> object)) {
    GT_FRAME(0x50u);
    const Ptr<Object_08BBEA18> field_0 = object->next;
    func_08B5C094(game, pointer_cast<Object_08B5C094>(object));
    const Ptr<Object_08BBD5F8> first_node = object->list.head;
    destroy_nodes_143(game.rt, game.ctx, object + 0x18u, first_node, frame.at(4u), frame.at(0x20u));
    const Ptr<Object_08BBEA18_owner> block = object->slot.previous_value;
    if (block != 0u && count_down(game, block + 8u)) call_virtual(game, block, 0xCu, {block});
    const Ptr<Object_08838DA8_1> data = object->name;
    release_text_143(game.rt, game.ctx, data, frame.at(0u));
    gt_libc_free(game, object);
    return field_0;
}

// Calls the member pointer (+0x30 / +0x34) on the object at +0x28 with a1 published at +0x18, keeping the shared block at +0x2C
// alive meanwhile. Returns the word the call left at +0x1C.
GT_FUNCTION(0x08BC0090u, invoke_member_with_value, Word, (Game &game, Ptr<Object_08BC0090> object, u32 value)) {
    GT_FRAME(0x10u);
    const u32 block = object->block;
    retain_block(game, block);
    const u32 adjust = object->adjust;
    object->f18 = value;
    object->fE = 0u;
    object->f1C = 0u;
    const u32 base = object->base;
    const u32 self = base + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 target = member_target_143(game, self, adjust, object);
    call_address(game, target, {self, base, adjust});
    object->f18 = 0u;
    const u32 result = object->f1C;
    release_block(game, block);
    return result;
}

// Calls 0x08961928 with a1, a2, a fixed address, a0, a3, t0, a stack copy of the shared pointer at t1 and a0 again, then
// releases the copy.
GT_FUNCTION(0x08BC0808u, start_load_task, Void, (Game &game, u32 first, Ptr<Object_088D8B20_1> second, u32 third, Ptr<Object_0889C2C0_5> fourth, u32 fifth, Ptr<Object_08BC0808_5> pointer)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08961928_6, local_0, 0u);
    const u32 block = pointer->block;
    const u32 value = pointer->f0;
    local_0.body = block;
    local_0.block = value;
    retain_block(game, block);
    create_and_step_load_task(game, second, third, 0x088FC2FCu, first, fourth, fifth, &local_0);
    release_block(game, local_0.body);
}

// Calls the member pointer (+0x30 / +0x34) on the object at +0x28, keeping the shared block at +0x2C alive meanwhile.
// Returns the word the call left at +0x1C.
GT_FUNCTION(0x08BC0F50u, invoke_member_pointer, Word, (Game &game, Ptr<Object_08BC0F50> object)) {
    GT_FRAME(0x10u);
    const u32 block = object->block;
    retain_block(game, block);
    const u32 adjust = object->adjust;
    object->fE = 0u;
    object->f1C = 0u;
    const u32 base = object->base;
    const u32 self = base + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 target = member_target_143(game, self, adjust, object);
    call_address(game, target, {self, adjust, base});
    const u32 result = object->f1C;
    release_block(game, block);
    return result;
}

// In the object *a0, finds the entry of the list at +0x98 whose string equals *a1, destroys all of that entry's nodes (+0x18),
// then calls 0x08BBCFA0(a0).
GT_FUNCTION(0x08BC1CB4u, clear_handlers_by_name, Void, (Game &game, Ptr<Object_08BBCFA0> holder, Ptr<Object_08BC1CB4_1> key_holder)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_08BBD3B4> object = holder->f0;
    if (object == 0u) return;
    RecursiveLock_acquire(game, address_of(object->lock));
    const Ptr<Object_08BBD3B4> owner = holder->f0;
    const Ptr<Object_08BBEA18> first = owner->lock.node.f0;
    const Ptr<Object_08BBEA18> head = owner + 0x98u;
    Ptr<Object_08BBEA18> entry = first;
    if (entry != head) {
        const Ptr<Object_08838DA8_1> key = key_holder->f0;
        do {
            const u32 length = word(game, entry->name - 0xCu);
            local_0 = length;
            const u32 key_length = word(game, key - 0xCu);
            local_4 = key_length;
            const u32 shorter = key_length < length ? key_length : length;
            const u32 difference = gt_libc_memcmp(game, entry->name, key, shorter);
            if (difference == 0u && length == key_length) break;
            entry = entry->next;
        } while (entry != head);
    }
    if (entry == head) {
        release_held_lock(game, holder);
        return;
    }
    const Ptr<Object_08BBD5F8> first_node = entry->list.head;
    entry->enabled = 0u;
    destroy_nodes_143(game.rt, game.ctx, entry + 0x18u, first_node, frame.at(8u), frame.at(0x20u));
    release_held_lock(game, holder);
}

// Destructor of the object at a0: when the member at +4 is set, removes from it (0x08BC1CB4) the name built from +8
// (0x08B93CD8); then the base destructor 0x08B64654.
GT_FUNCTION(0x08BC1E90u, Class_08CC5270_destroy_and_free, Void, (Game &game, Ptr<Object_08BC1DFC> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B93CD8, local_4, 4u);
    const Ptr<Object_08BBCFA0> member = object->f4;
    object->method_table = pointer_cast<Object_08BBD540_table>(methods_08CC5270);
    if (member != 0u) {
        String_construct_characters(game, &local_4, pointer_cast<u8>(object->string_data), frame.at(1u));
        clear_handlers_by_name(game, member, pointer_cast<Object_08BC1CB4_1>(&local_4));
        const u32 data = local_4.string_data;
        release_text_143(game.rt, game.ctx, data, frame.at(0u));
    }
    object->method_table = pointer_cast<Object_08BBD540_table>(methods_08CC5288);
    operator_delete(game, object);
}

} // namespace gt::game
