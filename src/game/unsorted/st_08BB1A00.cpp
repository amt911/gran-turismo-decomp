// Structured rewrites of functions from 08BB1A00 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08BB.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BB1A00 {

using namespace gt::game::structured;

namespace {

// Returns a block of `size` bytes to the free list of its bucket in the pool of 0x08BB1F48 (a null block only refreshes the
// cached bucket). `size_slot` is the stack word the bucket search reads the size from.
static void free_to_pool_142(Runtime &rt, AllegrexContext &ctx, u32 size_slot, u32 size, u32 block) {
    const u32 pool = call(rt, ctx, 0x08BB1F48u);
    put(rt, size_slot, size);
    u32 bucket = word(rt, pool + 0x34u);
    if (bucket == 0u || word(rt, bucket + 0x10u) != size) {
        const u32 found =
            call(rt, ctx, 0x08BB1D0Cu, {word(rt, pool + 0x24u), word(rt, pool + 0x28u), size_slot, 0x08BB1B40u});
        bucket = word(rt, found);
        put(rt, pool + 0x34u, bucket);
    }
    if (block == 0u) return;
    const u32 used = word(rt, bucket + 0x1Cu) - 1u;
    const u32 free_head = word(rt, bucket + 0xCu);
    put(rt, bucket + 0x1Cu, used);
    put(rt, block, free_head);
    put(rt, bucket + 0xCu, block);
}

// Drops one reference (+0x10) of an intrusively counted object; the last one frees its child (+0xC) and the object.
static void drop_reference_142(Runtime &rt, AllegrexContext &ctx, u32 object, u32 size_slot) {
    if (object == 0u) return;
    const u32 uses = word(rt, object + 0x10u) - 1u;
    put(rt, object + 0x10u, uses);
    if (uses != 0u) return;
    const u32 child = word(rt, object + 0xCu);
    free_to_pool_142(rt, ctx, size_slot, 4u, child);
    put(rt, object + 0xCu, 0u);
    call(rt, ctx, 0x08BB1FF0u, {object});
    free_to_pool_142(rt, ctx, size_slot, 0x14u, object);
}

} // namespace

} // namespace st_08BB1A00
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BB1A00;

// Sift-down of a binary heap of words at `base`: the larger child moves up into the hole until the bottom, then 0x08BB191C
// sifts `value` up from there. `compare(a, b)` non-zero picks b, the left child.
GT_FUNCTION(0x08BB1A00u, sift_down_heap_2, Void, (Game &game, Ptr<u32> base, u32 top, u32 length, u32 value, u32 compare)) {
    u32 hole = top;
    {
        GT_FRAME(0x30u);
        u32 child = top * 2u + 2u;
        while (signed_of(child) < signed_of(length)) {
            if (call_pointer(game, compare, {base[child], word(game, base + child * 4u - 4u)}).v0 != 0u) {
                --child;
            }
            const u32 moved = base[child];
            base[hole] = moved;
            hole = child;
            child = child * 2u + 2u;
        }
        if (child == length) {
            // Only a left child at the end.
            base[hole] = word(game, base + child * 4u - 4u);
            hole = child - 1u;
        }
    }
    sift_up_heap_2(game, pointer_cast<Object_08BB191C>(base), hole, top, value, compare);
}

// for_each over an array [first, last) of intrusive pointers: `function` gets a counted copy of each, which is dropped
// afterwards. Returns `function`.
GT_FUNCTION(0x08BB27BCu, for_each_counted_pointer, Void, (Game &game, Ptr<u32> value, Ptr<u32> range_end, u32 callback)) {
    const Ptr<u32> first = value;
    const Ptr<u32> last = range_end;
    const u32 function = callback;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    for (Ptr<u32> cursor = first; cursor != last; ++cursor) {
        const Ptr<Object_08BB27BC_element> element = *cursor;
        local_0 = element;
        if (element != 0u) element->reference_count += 1u;
        call_pointer(game, function, {address_of(local_0)});
        drop_reference_142(game.rt, game.ctx, local_0, frame.at(0x4u));
    }
}

// for_each over the nodes [first, last) of a container stepped by 0x08B5F16C: `function` gets a counted copy of the
// intrusive pointer at node +0x10, which is dropped afterwards. Returns `function`.
GT_FUNCTION(0x08BB295Cu, for_each_node_pointer, Void, (Game &game, Ptr<Object_08BB295C> value, Ptr<Object_08BB295C> header, u32 callback)) {
    const Ptr<Object_08BB295C> first = value;
    const Ptr<Object_08BB295C> last = header;
    const u32 function = callback;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    for (Ptr<Object_08BB295C> node = first; node != last; node = func_08B5F16C(game, node)) {
        const Ptr<Object_08BB295C_element> element = node->element;
        local_0 = element;
        if (element != 0u) element->reference_count += 1u;
        call_pointer(game, function, {address_of(local_0)});
        drop_reference_142(game.rt, game.ctx, local_0, frame.at(0x4u));
    }
}

// Erases a range of 0x20-byte slots from the vector at `self` (end at +4): the slots from `from` on move down to `to`,
// the leftover tail goes to 0x08BBA69C and the end drops. Returns `to`.
GT_FUNCTION(0x08BBA6ACu, erase_vector_record_range, Void, (Game &game, Ptr<Object_08BBA6AC> self, Ptr<Object_088FFFF8> to, Ptr<u32> from)) {
    GT_FRAME(0x20u);
    const s32 count = signed_of(self->end - from) >> 5;
    u32 source = from;
    Ptr<Object_088FFFF8> destination = to;
    for (s32 i = 0; i < count; ++i) {
        u32 words[8];
        for (u32 n = 0u; n < 8u; ++n) words[n] = word(game, source + n * 4u);
        for (u32 n = 0u; n < 8u; ++n) destination->f0[n] = words[n];
        source += 0x20u;
        ++destination;
    }
    func_08BBA69C(game, destination, self->end);
    const Ptr<Object_08BBA69C_1> old_end = self->end;
    self->end = old_end - ((from - to) & ~0x1Fu);
}

// Fills the 0x20-byte slots [first, last) with copies of the one at `source`.
GT_FUNCTION(0x08BBA77Cu, fill_vector_record_range, Void, (Game &game, Ptr<Object_08BBA69C_1> first, Ptr<Object_08BBA69C_1> last, Ptr<u32> source)) {
    for (Ptr<Object_08BBA69C_1> destination = first; destination != last; ++destination) {
        u32 words[8];
        for (u32 n = 0u; n < 8u; ++n) words[n] = source[n];
        destination->f0[0u] = words[0];
        destination->f0[7u] = words[7];
        for (u32 n = 1u; n < 7u; ++n) destination->f0[n] = words[n];
    }
}

// For each entry of the list at self +0xC (virtual +8 counts, virtual +0xC describes one into a stack record), looks up
// the object of the entry and calls 0x08AFCC14 on `target` with the object's float at +0x20.
GT_FUNCTION(0x08BBA8C0u, apply_entry_floats_to_target, Void, (Game &game, Ptr<Object_08BBA8C0> self, u32 count_argument, u32 target)) {
    GT_FRAME(0x30u);
    const u32 counted_list = self->counted_list;
    const s32 count = signed_of(call_virtual(game, counted_list, 8u, {counted_list, count_argument}).v0);
    for (s32 i = 0; i < count; ++i) {
        const u32 list = self->counted_list;
        call_virtual(game, list, 0xCu, {list, static_cast<u32>(i), frame.at(0x0u)});
        func_08AFCC14(game);
    }
}

// Copies the 0x20-byte slots [first, last) to `destination` (a null slot is skipped). Returns the end of the copy.
GT_FUNCTION(0x08BBAF0Cu, copy_slot_range, Void, (Game &game, Ptr<Object_08BBA69C_1> position, Ptr<Object_08BBA69C_1> finish, u32 destination)) {
    const Ptr<Object_08BBA69C_1> first = position;
    const Ptr<Object_08BBA69C_1> last = finish;
    for (Ptr<Object_08BBA69C_1> source = first; source != last; ++source) {
        if (destination != 0u) {
            u32 slot[8];
            slot[7] = source->f0[7u];
            for (u32 n = 0u; n < 7u; ++n) slot[n] = source->f0[n];
            for (u32 n = 0u; n < 8u; ++n) put(game, destination + n * 4u, slot[n]);
        }
        destination += 0x20u;
    }
}

// Builds a string of `length` copies of the byte `fill` in a new node from 0x08B93B20 (+0 length, +8 zeroed, +0xC the
// characters). Returns the characters; a zero length gives the shared empty string.
GT_FUNCTION(0x08BBD2DCu, create_filled_string, Word, (Game &game, u32 length, u32 signed_byte)) {
    const u32 fill = static_cast<u32>(static_cast<s32>(static_cast<s8>(signed_byte)));
    GT_FRAME(0x20u);
    Ptr<u8> characters = pointer_cast<u8>(table_shared_text);
    if (length != 0u) {
        const Ptr<Object_08BBD2DC_node> node = func_08B93B20(game, length, 0u);
        characters = address_of(node->characters);
        if (length == 1u) {
            *characters = fill;
        } else {
            gt_libc_memset(game, characters, fill, length);
        }
        const u32 terminator = g_counted_string_terminator;
        node->length = length;
        node->f8 = 0u;
        characters[length] = terminator;
    }
    return characters;
}

// Destructor of a bound member call: runs the member function held at +0xC / +0x10 (bit 0: virtual; the rest: the `this`
// adjustment) on the object at +8, between the two vtables of `self`.
GT_FUNCTION(0x08BBD5F8u, Class_08CC52D0_destroy, Word, (Game &game, Ptr<Object_08BBD5F8> self)) {
    GT_FRAME(0x10u);
    const u32 flags = self->adjustment;
    self->method_table = pointer_cast<Object_08BBD5F8_0>(methods_08CC52D0);
    const s32 adjustment = signed_of(flags) >> 1;
    const Ptr<Object_08BBD5F8_object> object = self->f8 + static_cast<u32>(adjustment);
    u32 function = 0u;
    if ((flags & 1u) != 0u) {
        const u32 table = object->table;
        function = word(game, table + self->function_offset);
    } else {
        function = self->function_offset;
    }
    call_pointer(game, function, {object, static_cast<u32>(adjustment)});
    self->method_table = pointer_cast<Object_08BBD5F8_0>(methods_08CC52E0);
    return methods_08CC52E0;
}

// Unless self is busy (+4 object's +0x2C zero and 0x08906398 true) or `name` differs from the string at 0x08CA0DBC, runs
// `object`'s virtual +0xC. Returns 1 when it ran, 0 otherwise.
GT_FUNCTION(0x08BBD828u, invoke_if_name_matches_2, Word, (Game &game, Ptr<Object_08BBD828> self, Ptr<u8> name, u32 object)) {
    GT_FRAME(0x10u);
    if (self->f4->f2C == 0u && func_08906398(game, address_of(self->f34)) != 0u) {
        return 0u;
    }
    if (gt_libc_strcmp(game, name, text_08CA0DBC) != 0u) {
        return 0u;
    }
    const Ptr<Object_08BBD828_source> source = self->source;
    const u32 value = source->f48->f18;
    call_virtual(game, object, 0xCu, {object, value, 0u});
    return 1u;
}

// Fills the 0x10-byte slots [first, last) from `source`: 0x08B957D8 takes each slot and the source, then the words at
// +4, +8 and +0xC are copied.
GT_FUNCTION(0x08BBD954u, fill_string_record_range, Void, (Game &game, Ptr<Object_088B0AA0> first, Ptr<Object_088B0AA0> last, Ptr<Object_08BBD954_2> source)) {
    GT_FRAME(0x20u);
    for (u32 slot = first; slot != last; slot += 0x10u) {
        assign_shared_string(game, slot, pointer_cast<Object_088B0AA0>(source));
        const u32 field_4 = source->f4;
        const u32 field_8 = source->f8;
        const u32 field_c = source->fC;
        put(game, slot + 4u, field_4);
        put(game, slot + 0xCu, field_c);
        put(game, slot + 8u, field_8);
    }
}

} // namespace gt::game
