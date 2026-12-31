// Structured rewrites of functions from 08AA6178 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD5.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AA6178 {

using namespace gt::game::structured;

} // namespace st_08AA6178
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AA6178;

// `self` (argument 0) and `slot` (argument 1): calls 0x08AA5E90(self, the offset word(slot) - 0xC) first, then tail-calls
// 0x08AA5D2C(self, word(slot), that offset), or returns 0 when the offset is zero.
GT_FUNCTION(0x08AA6178u, write_length_prefixed_string, Word, (Game &game, Ptr<Object_08AA5D2C> self, Ptr<Object_08AA6178_1> slot)) {
    {
        GT_FRAME(0x10u);
        write_variable_length_integer_2(game, self, word(game, slot->string - 0xCu));
        const u32 object = slot->string;
        const u32 offset = word(game, object - 0xCu);
        if (offset == 0u) return offset;
        frame.close();
        return write_bytes_via_held_object(game, self, object, offset);
    }
}

// `self` (argument 0) and `out` (argument 1): 0x08AA623C(self) gives a 64-bit value that is stored at out and out + 4;
// returns self.
GT_FUNCTION(0x08AA6298u, read_uint64_2, Word, (Game &game, u32 self, Ptr<Object_08AA6298_1> out)) {
    GT_FRAME(0x10u);
    const u64 result = read_uint64(game, self);
    out->low_word = static_cast<u32>(result);
    out->high_word = static_cast<u32>(result >> 32);
    return self;
}

// Copies up to `width` bytes from the run that *out points to into the buffer word(word(self) + 0x14), capped by the room
// (`limit` minus *out), through 0x08A951B8; backwards when the low byte of `reverse_flag` is set. Then advances *out by the
// copied count.
GT_FUNCTION(0x08AA6CBCu, copy_bytes_to_new_buffer, Void, (Game &game, Ptr<u32> self, u32 reverse_flag, Ptr<Object_08AA6CBC_2> out, u32 limit, u32 width)) {
    const bool reverse = (reverse_flag & 0xFFu) != 0u;
    const u32 room = limit - out->write_cursor;
    const u32 count = width < room ? width : room;
    GT_FRAME(0x20u);
    store_new_sized_holder(game, self, count);
    if (count != 0u) {
        const Ptr<u8> destination = word(game, *self + 0x14u);
        const Ptr<u8> source = out->write_cursor;
        for (u32 i = 0u; i != count; ++i) {
            const u32 offset = reverse ? count - 1u - i : i;
            destination[offset] = source[i];
        }
    }
    out->write_cursor = out->write_cursor + count;
}

// When argument 0 is 1 and argument 1 is 0xFFFF, copies 17 words from the table 0x08CDF7D8..0x08CDF804 to 0x08CFF7D8 and
// returns 0x08CE0000; otherwise returns 1 or 0xFFFF, whichever test failed, without copying.
GT_FUNCTION(0x08AA8E00u, initialize_static_table, Word, (Game &game, u32 initialize, u32 priority)) {
    GT_FRAME(0x10u);
    if (initialize != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    static constexpr u32 source[17] = {&g_named_entry_kind_15, &g_named_entry_kind_14, &g_named_entry_kind_13, &g_named_entry_kind_12, &g_named_entry_kind_11,
                                       &g_named_entry_kind_10, &g_named_entry_kind_0f, &g_named_entry_kind_0e, &g_named_entry_kind_0d, &g_named_entry_kind_0c,
                                       &g_named_entry_kind_0b, &g_08CDF800, &g_08CDF7EC, &g_08CDF7E8, &g_08CDF7E4,
                                       &g_08CDF7E0, &g_08CDF7D8};
    for (u32 i = 0u; i < 17u; ++i) table_named_entries[i] = word(game, source[i]);
    return 0x08CE0000u;
}

// Destructor of `self` (argument 0): stores the vtable 0x08CD5358, tears down the list at +0x38 through 0x08C2FBF8 with a
// stack output, frees its buffer (0x08A5BC54, element size 4) when set, then +0x20 (0x08C32A04), +8 (0x08C3295C),
// +4 (0x08A5B9EC) and the object itself (0x08B64654).
GT_FUNCTION(0x08AA961Cu, Class_08CD5358_destroy_and_free, Void, (Game &game, Ptr<Object_08AA961C> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08AA961C_list> list = self + 0x38u;
    self->method_table = methods_08CD5358;
    release_string_range_2(game, list->begin, list->end);
    const Ptr<u32> begin = list->begin;
    if (begin != 0u) free_memory(game, begin);
    const Ptr<Object_0896BF44> part = address_of(self->f20);
    erase_subtree_3(game, part, part->string_tree.parent.root);
    destroy_string_tree_via_erase_str(game, self + 8u, word(game, self + 0x10u));
    gt_core_holder_destroy(game, address_of(self->source_holder));
    operator_delete(game, self);
}

// `self` (argument 0): for every node of the list at self + 0x14 (sentinel self + 0xC) calls the virtual +4 of the
// object at node + 0x14 when set and advances with 0x08B5F100; resets both lists (+8 and +0x20) through 0x08C3295C /
// 0x08C32A04, then empties the vector at +0x38 through 0x08C2FBF8(sp) and frees its buffer (0x08A5BC54) when set.
GT_FUNCTION(0x08AA97D4u, clear_all_containers, Void, (Game &game, Ptr<Object_08AA8F38> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    const Ptr<Object_0896BF44> head = address_of(self->map);
    const Ptr<Object_08AA97D4_node> sentinel = self + 0xCu;
    Ptr<Object_08AA97D4_node> node = pointer_cast<Object_08AA97D4_node>(self->map.string_tree.leftmost.leftmost);
    if (node != sentinel) {
        do {
            const Ptr<Object_08AA97D4_object> object = node->f14;
            if (object != 0u) (void)call_pointer(game, object->method_table->f4, {object});
            node = tree_increment(game, pointer_cast<Object_08B5F100>(node));
        } while (node != sentinel);
    }
    destroy_string_tree_via_erase_str(game, head, self->map.string_tree.parent.root);
    const Ptr<Object_0896BF44> second = self + 0x20u;
    self->map.string_tree.rightmost.f0 = pointer_cast<Object_08B5F174>(sentinel);
    self->map.string_tree.parent.root = 0u;
    self->map.string_tree.entry.f0 = 0u;
    self->map.string_tree.leftmost.leftmost = pointer_cast<Object_08B5F174>(sentinel);
    erase_subtree_3(game, second, second->string_tree.parent.root);
    second->string_tree.rightmost.f0 = self + 0x24u;
    second->string_tree.entry.f0 = 0u;
    second->string_tree.leftmost.leftmost = self + 0x24u;
    second->string_tree.parent.root = 0u;
    const Ptr<u32> begin = pointer_cast<u32>(self->vector.begin);
    const u32 middle = self->vector.end;
    const u32 end = self->vector.capacity;
    self->vector.begin = 0u;
    self->vector.capacity = 0u;
    self->vector.end = 0u;
    local_4 = begin;
    local_C = end;
    local_8 = middle;
    release_string_range_2(game, address_of(*begin), middle);
    const u32 freed = local_4;
    if (freed != 0u) free_memory(game, freed);
}

// `self` (argument 0), argument 1 (unused), argument 2 (object): takes the object at +0x1C or, when null, the one at
// +0x18 (reporting a null one with 0x08CB32D4) and its +0xC word; 0x08A97A6C builds a value from its first byte != 0
// on the stack, 0x08A76ABC(self, value) stores it and 0x08A5B9EC drops the temporary; returns self.
GT_FUNCTION(0x08AAC6BCu, stBool_get_value, Word, (Game &game, Ptr<stBool> self, u32, Ptr<Object_08AAC6BC_2> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    Ptr<s8> source = object->source;
    if (source == 0u) {
        const Ptr<Object_08AAC6BC_fallback> fallback = object->fallback;
        if (fallback == 0u) gt_core_null_object_check(game);
        source = fallback->source;
    }
    const s32 byte = *source;
    adhoc_new_bool_object(game, address_of(local_0), byte != 0 ? 1u : 0u);
    Holder_copy_3(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return self;
}

// `self` (argument 0): 0x08AACE40(self, 0), 0x08B28DC4(self + 0x84) and 0x08C345A8(self + 0x68, word(self + 0x70));
// when self is not null and not self + 0x68, calls 0x08A69D68 on 26 words before self + 0x68, from the last backwards.
GT_FUNCTION(0x08AAD510u, func_08AAD510, Void, (Game &game, Ptr<Object_08AACE40> self)) {
    GT_FRAME(0x10u);
    register_or_release_records(game, self, 0u);
    const Ptr<Object_08C345A8> member = address_of(self->f68);
    LightMutex_delete_mutex(game, self + 0x84u);
    destroy_string_nodes(game, member, pointer_cast<Object_08B5F174>(member->header.parent.root));
    if (self == 0u || self == member) return;
    u32 cursor = member;
    for (u32 remaining = 0x1Au; remaining != 0u; --remaining) {
        cursor -= 4u;
        Symbol_release(game, cursor);
    }
}

} // namespace gt::game

