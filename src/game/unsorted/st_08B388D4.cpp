// Structured rewrites of functions from 08B388D4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB5.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B388D4 {

using namespace gt::game::structured;

} // namespace st_08B388D4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B388D4;

// Calls 0x08B3A3D0(table 0x08CB5584, a0) and returns 0xE.
GT_FUNCTION(0x08B388D4u, report_pattern_error, Word, (Game &game, u32 value)) {
    GT_FRAME(0x10u);
    forward_variadic_arguments(game, text_08CB5584, value);
    return 0xEu;
}

// Aligns the range {start, length} at a1 to multiples of step a2 into out a0: a step below 2 copies the range; otherwise
// out = {start rounded up, remaining length rounded down to step}. Returns out.
GT_FUNCTION(0x08B3A410u, align_range_to_step, Void, (Game &game, Ptr<Object_08B3A410> out, Ptr<Object_08B2B918_1> range, u32 step)) {
    if (step < 2u) {
        const u32 length = range->length;
        const u32 start = range->start;
        out->length = length;
        out->f0 = start;
    } else {
        const u32 start = range->start;
        const u32 length = range->length;
        const u32 aligned = step * ((step + start - 1u) / step);
        const u32 skipped = aligned - start;
        u32 left = length - skipped;
        if (length < skipped) left = 0u;
        out->f0 = aligned;
        left = step * (left / step);
        out->length = left;
    }
}

// If self+0x28 holds a pointer, calls 0x08B7E89C(word(self+0x2C), word(self+0x20), pointer) and clears the slot. Returns 0.
GT_FUNCTION(0x08B3E06Cu, Class_08CDA960_release_held_pointer, Word, (Game &game, Ptr<Object_08B3DF88> self)) {
    GT_FRAME(0x10u);
    const u32 pointer = self->f28;
    if (pointer != 0u) {
        func_08B7E89C(game, self->f2C, self->f20, pointer);
        self->f28 = 0u;
    }
    return 0u;
}

// Hands out a0's buffer in chunks: copies a2 bytes through 0x08B79A88 from the list at self+0x20 (offset self+0x28,
// length self+0x24), advancing the buffer; when a chunk fills the list, calls self->vtable[0x14] and stops on a negative
// answer. Returns a2 when done.
GT_FUNCTION(0x08B3E1A8u, write_buffered_bytes, Word, (Game &game, Ptr<Object_08B3E1A8> self, Ptr<u8> cursor, u32 total)) {
    u32 result = 0u;
    GT_FRAME(0x20u);
    if (total == 0u) {
        return total;
    }
    u32 remaining = total;
    for (;;) {
        const u32 offset = self->offset;
        const u32 room = self->capacity - offset;
        u32 amount = remaining;
        if (static_cast<s32>(room) < static_cast<s32>(remaining)) {
            amount = room;
            remaining -= room;
        } else {
            remaining = 0u;
        }
        gt_libc_memcpy(game, self->buffer + offset, cursor, amount);
        const u32 advanced = self->offset + amount;
        const u32 length = self->capacity;
        cursor += amount;
        self->offset = advanced;
        if (advanced == length) {
            if (static_cast<s32>((result = call_virtual(game, self, 0x14u, {self}).v0)) < 0) return result;
        }
        if (remaining == 0u) break;
    }
    return total;
}

// True when a0+4 and a0+0xC are both non-zero.
GT_FUNCTION(0x08B3E6E8u, has_buffer_and_size, Word, (Game &game, Ptr<Object_08B3E65C> self)) {
    if (self->buffer == 0u) {
        return 0u;
    }
    return self->size != 0u ? 1u : 0u;
}

// Pointer to element a1 (of 0x18-byte stride) of the array at a0, or null when a1 >= 0x20.
GT_FUNCTION(0x08B3EBD0u, get_element_at, Word, (Game &, u32 base, u32 index)) {
    return index >= 0x20u ? 0u : base + index * 0x18u;
}

// Clears the record at a0 in the asm's order, sets a0+0x24 = 4 and a0+0x2C = a1, then tail-calls 0x08B3EBFC(a0, a1,
// a0+0x10, a0+0x20).
GT_FUNCTION(0x08B3F710u, reset_record_and_slot_map, Word, (Game &game, Ptr<Object_08B3F710> object, u32 second)) {
    object->f10 = 0u;
    object->f20 = 0u;
    object->f1C = 0u;
    object->f23 = 0u;
    object->f14 = 0u;
    object->f18 = 0u;
    object->f21 = 0u;
    object->f22 = 0u;
    object->f24 = 4u;
    object->f2C = second;
    object->f0 = 0u;
    object->f4 = 0u;
    object->f8 = 0u;
    object->fC = 0u;
    object->f28 = 0u;
    return clear_slot_map(game, pointer_cast<Object_08B3EBF4>(object));
}

// Clears the record at a0 in the asm's order, sets a0+0x24 = 4 and a0+0x2C = a1, then tail-calls 0x08B3EBFC(a0, a1,
// a0+0x10, a0+0x20).
GT_FUNCTION(0x08B3F75Cu, reset_record_and_slot_map_2, Void, (Game &game, Ptr<Object_08B3EBF4> object, u32 second)) {
    object->seen.f0[0u] = 0u;
    object->flags.f0[0u] = 0u;
    object->seen.fC = 0u;
    object->flags.f3 = 0u;
    object->seen.f0[1u] = 0u;
    object->seen.f8 = 0u;
    object->flags.f0[1u] = 0u;
    object->flags.f2 = 0u;
    object->count = 4u;
    object->pool = second;
    object->slots[0u].node = 0u;
    object->f4 = 0u;
    object->f8 = 0u;
    object->fC = 0u;
    object->used_count = 0u;
    clear_slot_map(game, object);
}

} // namespace gt::game

