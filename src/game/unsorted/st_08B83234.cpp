// Structured rewrites of functions from 08B83234 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08D73.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B83234 {

using namespace gt::game::structured;

namespace {

static constexpr u32 kSampleBuffer_136 = &g_channel_data_2;     // pointer to the 0x70 bytes of samples to mix

} // namespace

} // namespace st_08B83234
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B83234;

// Asks the object held at *a2 (virtual +0x4C) for a value and passes it to the virtual +0x84 of a1, with a0 and a1.
// Returns a0.
GT_FUNCTION(0x08B858C8u, hString_get_item, Word, (Game &game, Ptr<hString> result, Ptr<Object_08B858C8_1> target, Ptr<Object_08B858C8_2> holder)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B858C8_table> table = target->table;
    const u32 source = holder->source;
    const u32 handler = table->handler;
    if (source == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, source, 0x4Cu, {source}).v0;
    call_pointer(game, handler, {result, target, value});
    return result;
}

// Assigns the pointer at a2 to every holder in [a0, a1) except a2 itself. Returns a1 when the range is not empty.
GT_FUNCTION(0x08B85B5Cu, fill_holder_range, Void, (Game &game, u32 first, u32 end, Ptr<Object_08B85B5C_2> source)) {
    GT_FRAME(0x10u);
    if (first == end) return;
    u32 cursor = first;
    do {
        if (source != cursor) gt_core_holder_reset(game, cursor, source->f0);
        cursor += 4u;
    } while (cursor != end);
}

// Destructor of the object at a0: sets its vtable, releases the counted string at +0x14 unless it is the shared empty one,
// runs the base destructor and frees the 0x18 bytes.
GT_FUNCTION(0x08B86254u, hException_destroy_and_free, Void, (Game &game, Ptr<hException> object)) {
    GT_FRAME(0x20u);
    const u32 text = object->f14;
    const u32 header = text - 0xCu;
    object->method_table = methods_of_hException;
    if (header != &g_empty_string_sentinel) {
        const s32 uses = signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (uses <= 0) String_free_block(game, header);
    }
    SlotObject_destroy(game, pointer_cast<Object_0881C378>(object));
    free_memory(game, object);
}

// Copies the 16-byte records of [a0, a1) to a2 (a null destination is not written). Returns the end of the destination.
GT_FUNCTION(0x08B891ECu, copy_sixteen_byte_records, Void, (Game &game, Ptr<Object_08B891EC> source, u32 end, Ptr<Object_08B891EC_2> destination)) {
    if (source != end) {
        do {
            if (destination != 0u) {
                const u32 first = source->f0;
                const u32 second = source->f4;
                const u32 third = source->f8;
                const u32 fourth = source->fC;
                destination->f0 = first;
                destination->f4 = second;
                destination->f8 = third;
                destination->fC = fourth;
            }
            ++source;
            ++destination;
        } while (end != source);
    }
}

// Creates a 0x18-byte record (base built from a1, vtable 0x08CD45C8, a3 at +0x14), wraps it in a holder and hands the holder
// to 0x08A7C5C8 for the object a0.
GT_FUNCTION(0x08B89F70u, register_value_member, Word, (Game &game, Ptr<Object_08808D54> owner, u32 name, u32, u32 value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A9718C> record = allocate_memory(game, 0x18u, 4u);
    Class_08CD4120_construct(game, address_of(record->method_table), name);
    record->method_table = methods_08CD45C8;
    GT_LOCAL(Object_08A7C5C8_1, holder, 4u);
    record->callback = value;
    local_0 = record;
    func_08A5D414(game, &holder.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, owner, &holder);
    return gt_core_holder_destroy(game, &holder.value_holder);
}

// Fills the holders of the array at (*a0)+0x14 with one new long object per 24-byte element of the vector a1, in order when
// the low byte of flag is set and reversed when it is not. Returns 0, or 0xAAAAAAAB for an empty vector.
GT_FUNCTION(0x08B8A8A8u, fill_array_with_long_objects, Void, (Game &game, Ptr<u32> self, Ptr<Object_08B8A8A8_1> list, u32 flag)) {
    const u32 forward = flag & 0xFFu;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    const s32 bytes = signed_of(list->end - list->begin);
    const u32 count = static_cast<u32>(bytes >> 3) * 0xAAAAAAABu;  // exact division of the size by 24
    if (count == 0u) {
        return;
    }
    u32 index = 0u;
    do {
        const Ptr<Object_08B8A8A8_element> elements = list->begin;
        const u32 chosen = forward != 0u ? index : count - 1u - index;
        const Ptr<Object_0881B068> object = *self;
        const Ptr<Object_08B8A8A8_element> element = elements + chosen * 24u;
        const Ptr<Object_0899CB44_from> slot = object->interface_objects[1u].begin + index * 4u;
        adhoc_new_long_object(game, &local_0, elements, element->f0, element->f4);
        ++index;
        if (slot != address_of(local_0)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(slot), local_0);
        gt_core_holder_destroy(game, &local_0);
    } while (index < count);
}

} // namespace gt::game
