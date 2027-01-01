// Structured rewrites of functions from 08BDDCC8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/08BE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Destroys the 0x1C-byte records in [first, end): 0x08BDD7C8 on the words at +0x10/+0x14 and free of the +0x10 pointer,
// then 0x08BDD7B8 on the words at +0/+4 and free of the +0 pointer. Leaves the last free's result in v0.
GT_FUNCTION(0x08BDDCC8u, destroy_records_2, Void, (Game &game, Ptr<Object_08BDDCC8> first, Ptr<Object_08BDDCC8> end)) {
    GT_FRAME(0x30u);
    if (first == end) return;
    u32 current = first;
    Ptr<Object_08BDDCC8_slot> slot = address_of(first->slot);
    for (;;) {
        const u32 upper = slot->upper;
        func_08BDD7C8(game, upper, slot->f10);
        const u32 first_pointer = slot->upper;
        if (first_pointer != 0u) gt_libc_free(game, first_pointer);
        const u32 lower = slot->lower;
        func_08BDD7B8(game, lower, slot->f4);
        const u32 second_pointer = slot->lower;
        ++slot;
        if (second_pointer != 0u) gt_libc_free(game, second_pointer);
        current += 0x1Cu;
        if (current == end) return;
    }
}

// Stores vtable 0x08CC68C0 into the object, calls the method at the table entry indexed by flags>>1 (direct at +0xC when
// flags bit 0 is clear, else the entry's pointer offset by +0xC), then stores vtable 0x08CC52E0; leaves 0x08CC52E0 in v0.
GT_FUNCTION(0x08BE06B0u, Class_08CC68C0_destroy, Word, (Game &game, Ptr<Object_08BE06B0> self)) {
    GT_FRAME(0x10u);
    const u32 flags = self->flags;
    self->method_table = methods_08CC68C0;
    const u32 index = static_cast<u32>(signed_of(flags) >> 1);
    const u32 base = self->base;
    const Ptr<Object_08BE06B0_entry> entry = base + index;
    if ((flags & 1u) == 0u) {
        call_pointer(game, self->method_offset, {entry});
    } else {
        const u32 record = entry->record;
        const u32 offset = self->method_offset;
        const u32 target = word(game, record + offset);
        call_pointer(game, target, {entry});
    }
    self->method_table = methods_08CC52E0;
    return methods_08CC52E0;
}

} // namespace gt::game
