// Structured rewrites of functions from 08C16480 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C16480 {

using namespace gt::game::structured;

namespace {

// Assigns one 0x2C-byte heap element (two words, two 16-byte groups, one last word) and returns that last word.
static u32 copy_element_666(Game &game, u32 destination, u32 source) {
    const u32 first_word = word(game, source);
    const u32 second_word = word(game, source + 4u);
    put(game, destination, first_word);
    put(game, destination + 4u, second_word);
    for (const u32 group : {8u, 0x18u}) {
        if (destination == source) break;
        const u32 x = word(game, source + group);
        const u32 y = word(game, source + group + 4u);
        const u32 z = word(game, source + group + 8u);
        const u32 w = word(game, source + group + 0xCu);
        put(game, destination + group, x);
        put(game, destination + group + 4u, y);
        put(game, destination + group + 8u, z);
        put(game, destination + group + 0xCu, w);
    }
    const u32 last_word = word(game, source + 0x28u);
    put(game, destination + 0x28u, last_word);
    return last_word;
}

} // namespace

} // namespace st_08C16480
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C16480;

// Heap push of 0x2C-byte elements: moves parents down from `hole` (no higher than `top`) while the comparator object says so,
// then stores *value there. Arguments: first, hole, top, value, comparator.
GT_FUNCTION(0x08C16480u, push_heap_entry, Void, (Game &game, Ptr<Object_08A15800_1> first, s32 hole, s32 top, Ptr<Object_08A15800_1> value, Ptr<Object_08A15534> comparator)) {
    GT_FRAME(0x20u);
    s32 parent = (hole - 1) / 2;
    while (top < hole) {
        const Ptr<Object_08A15800_1> parent_element = first + static_cast<u32>(parent) * 44u;
        if (compare_entries_by_mode(game, comparator, parent_element, value) == 0u) break;
        copy_element_666(game, first + static_cast<u32>(hole) * 44u, parent_element);
        hole = parent;
        parent = (hole - 1) / 2;
    }
    (void)(copy_element_666(game, first + static_cast<u32>(hole) * 44u, value));
}

// Heap repair: walks the hole down to a leaf through the children the comparator picks, then pushes a stack copy of *value
// back up with a copy of the comparator. Arguments: first, hole, length, value, comparator.
GT_FUNCTION(0x08C174D4u, sift_heap_entry, Void, (Game &game, Ptr<Object_08A15800_1> first, u32 top, s32 length, u32 value, Ptr<Object_08A15534> comparator)) {
    GT_FRAME(0xB0u);
    u32 hole = top;
    u32 child = top * 2u + 2u;
    while (signed_of(child) < length) {
        const u32 left = child - 1u;
        const u32 chosen =
            compare_entries_by_mode(game, comparator, first + child * 44u, first + left * 44u) != 0u ? left : child;
        copy_element_666(game, first + hole * 44u, first + chosen * 44u);
        hole = chosen;
        child = chosen * 2u + 2u;
    }
    if (child == static_cast<u32>(length)) {
        copy_element_666(game, first + hole * 44u, first + (child - 1u) * 44u);
        hole = child - 1u;
    }

    const u32 value_copy = frame.at(4u);
    for (u32 offset = 0u; offset <= 0x28u; offset += 4u) put(game, value_copy + offset, word(game, value + offset));
    const u32 comparator_copy = frame.at(0x30u);
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, comparator_copy + offset, word(game, comparator + offset));
    const u32 flag_10 = comparator->f10;
    const u32 flag_11 = comparator->f11;
    put8(game, comparator_copy + 0x10u, flag_10);
    put8(game, comparator_copy + 0x11u, flag_11);
    for (u32 offset = 0x14u; offset <= 0x38u; offset += 4u) put(game, comparator_copy + offset, word(game, comparator + offset));

    // The comparator's vector of 16-byte entries (at +0x3C) is copied into new storage.
    const Ptr<Object_08C174D4_vector_copy> vector_copy = comparator_copy + 0x3Cu;
    const u32 bytes = (comparator->entry_list.end - comparator->entry_list.begin) & ~15u;
    vector_copy->f0 = 0u;
    vector_copy->f4 = 0u;
    vector_copy->f8 = 0u;
    const u32 storage = allocate_memory(game, bytes, 4u);
    const u32 source_end = comparator->entry_list.end;
    const Ptr<Object_08C15F9C> source_begin = comparator->entry_list.begin;
    vector_copy->f8 = storage + bytes;
    vector_copy->f0 = storage;
    vector_copy->f4 = storage;
    const u32 end = copy_block_range(game, source_begin, source_end, storage);
    const u32 field_48 = comparator->f48;
    vector_copy->f4 = end;
    put(game, comparator_copy + 0x48u, field_48);

    push_heap_entry(game, first, hole, top, value_copy, comparator_copy);
    func_08BF5B28(game, vector_copy->f0, vector_copy->f4);
    const u32 block = vector_copy->f0;
    if (block != 0u) free_memory(game, block);
}

// When count > 0, calls the member function pointer at *holder on the object 0x08A23C8C answers for a1, passing the float
// that 0x08A87824 derives from the object looked up with a3. Arguments: -, a1, count, key, holder.
GT_FUNCTION(0x08C194B8u, call_method_with_looked_up_float, Void, (Game &game, u32, u32 source, s32 count, u32 key, Ptr<Object_08C194B8_4> holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, outer, 4u);
    const u32 function = holder->function;
    const u32 adjustment = holder->adjustment;
    if (count <= 0) return;
    mEngineSound_holder_from(game, &outer, source);
    const u32 base = outer;
    const Ptr<Object_08C194B8_self> self = base + static_cast<u32>(signed_of(adjustment) >> 1);
    u32 target = function;
    if ((adjustment & 1u) != 0u) {
        const Ptr<Object_08C194B8_entry> entry = self->method_table + function;
        target = entry->target;
    }
    construct_entry_and_assign(game, &local_0, key);
    const Ptr<Object_08A87824> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const float amount = func_08A87824(game, object);
    call_address(game, target, {self}, {amount});
    gt_core_holder_destroy(game, &local_0);
    gt_core_holder_destroy(game, &outer);
}

// Forwards to virtual +0xC of the object at +0x14, with the low byte of flag_word; nothing without an object.
GT_FUNCTION(0x08C1A114u, set_bool_value, Void, (Game &game, Ptr<Object_08C1A114> self, u32 flag_word)) {
    const Ptr<Object_08C1A114_object> object = self->f14;
    const u32 flag = flag_word & 0xFFu;
    if (object == 0u) return;
    const Ptr<Object_08C1A114_table> table = object->f0;
    call_address(game, table->method, {object, flag});
}

// Forwards to virtual +8 of the object at +0x14 for its float; 0.0 without an object.
GT_FUNCTION(0x08C1A13Cu, get_float_value, Float, (Game &game, Ptr<Object_08C1A13C> self)) {
    const u32 object = self->f14;
    if (object == 0u) return 0.0f;
    float_before(game, 0.0f);
    return call_slot(game, object, 8u, {object}).f0;
}

// Forwards to virtual +8 of the object at +0x14; 0 without an object.
GT_FUNCTION(0x08C1A18Cu, get_dynres_blob_first_value, Word, (Game &game, Ptr<Object_08C1A18C> self)) {
    const Ptr<Object_08C1A18C_object> object = self->f14;
    if (object == 0u) return 0u;
    const u32 method = object->f0->f8;
    return call_pointer(game, method, {object}).v0;
}

// Constructor: base 0x08B1E2D4, vtable 0x08CD1D40, +0x14 cleared, then 0x08B1E1C0 on the object.
GT_FUNCTION(0x08C1A1E4u, Class_08CD1D40_construct, Void, (Game &game, Ptr<Object_08C1A1E4> self, u32 value)) {
    {
        GT_FRAME(0x10u);
        Class_08CD9370_construct_2(game, pointer_cast<Object_08B1E11C>(self), value);
        self->method_table = methods_08CD1D40;
        self->f14 = 0u;
    }
    apply_item_if_enabled(game, self);
}

// Constructor: base 0x08B1E2D4, vtable 0x08CD1DA0, +0x14 cleared, then 0x08B1E1C0 on the object.
GT_FUNCTION(0x08C1A254u, Class_08CD1DA0_construct, Void, (Game &game, Ptr<Object_08C1A254> self, u32 value)) {
    {
        GT_FRAME(0x10u);
        Class_08CD9370_construct_2(game, pointer_cast<Object_08B1E11C>(self), value);
        self->method_table = methods_08CD1DA0;
        self->f14 = 0u;
    }
    apply_item_if_enabled(game, self);
}

// Constructor: base 0x08B1E2D4, vtable 0x08CD1DB8, +0x14 cleared, then 0x08B1E1C0 on the object.
GT_FUNCTION(0x08C1A28Cu, Class_08CD1DB8_construct, Void, (Game &game, Ptr<Object_08C1A28C> self, u32 value)) {
    {
        GT_FRAME(0x10u);
        Class_08CD9370_construct_2(game, pointer_cast<Object_08B1E11C>(self), value);
        self->method_table = methods_08CD1DB8;
        self->f14 = 0u;
    }
    apply_item_if_enabled(game, self);
}

// Constructor: base 0x08B1E334 (object, key, low byte of a2), vtable 0x08CD1D40, +0x14 cleared, then 0x08B1E1C0.
GT_FUNCTION(0x08C1A47Cu, Class_08CD1D40_construct_2, Void, (Game &game, Ptr<Object_08C1A1E4> self, u32 key, u32 a2)) {
    {
        GT_FRAME(0x10u);
        Class_08CD9370_construct_4(game, pointer_cast<Object_08B1E11C>(self), key, a2 & 0xFFu);
        self->method_table = methods_08CD1D40;
        self->f14 = 0u;
    }
    apply_item_if_enabled(game, self);
}

// Constructor: base 0x08B1E334 (object, key, low byte of a2), vtable 0x08CD0E18, +0x14 cleared, then 0x08B1E1C0.
GT_FUNCTION(0x08C1A4FCu, Class_08CD0E18_construct_2, Void, (Game &game, Ptr<Object_08C19C20> self, u32 key, u32 a2)) {
    {
        GT_FRAME(0x10u);
        Class_08CD9370_construct_4(game, pointer_cast<Object_08B1E11C>(self), key, a2 & 0xFFu);
        self->method_table = methods_08CD0E18;
        self->f14 = 0u;
    }
    apply_item_if_enabled(game, self);
}

} // namespace gt::game
