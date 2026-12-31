// Structured rewrites of functions from 08880BAC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA0.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// self = a0, value = a1: when word(word(self+0xC)+0x16F0) is negative returns it; otherwise the object from 0x0886B080(word(self+8)) gets the
// virtual 0x30(object, word(word(self+0xC)+0x16F0), value) as tail call.
GT_FUNCTION(0x08881C38u, set_value_by_handle, Void, (Game &game, Ptr<Object_08881C38> self, u32 value)) {
    GT_FRAME(0x10u);
    const u32 status = self->inner->f16F0;
    if (static_cast<s32>(status) < 0) {
        return;
    }
    const Ptr<Object_08881C38_object> object = func_0886B080(game, self->handle);
    const u32 slot = self->inner->f16F0;
    frame.close();
    call_address(game, object->method_table->f30, {object, slot, value});
}

// self = a0, source = a1: while the count at self+0x16F4 is positive, asks the virtual 0x20 of the object at self+0x4C; when it answers nonzero,
// zeroes the count, runs 0x0886BAF8(source) and returns 1, else 0.
GT_FUNCTION(0x0888244Cu, clear_count_when_ready, Void, (Game &game, Ptr<Object_0888244C> self, Ptr<Object_0886AF24> source)) {
    GT_FRAME(0x10u);
    if (static_cast<s32>(self->count) <= 0) {
        return;
    }
    const Ptr<Object_0889DD64> holder = self->holder;
    if (holder == 0u) {
        return;
    }
    if (call_virtual(game, holder, 0x20u, {holder}).v0 == 0u) {
        return;
    }
    self->count = 0u;
    decrement_count_atomically(game, source);
}

// self = a0: calls 0x0886B2C4(word(self+8)) and, when the result is nonnegative, stores its low half at self+0x12.
GT_FUNCTION(0x08884758u, update_halfword_from_lookup, Void, (Game &game, Ptr<Object_08884758> self)) {
    GT_FRAME(0x10u);
    const u32 result = func_0886B2C4(game);
    if (static_cast<s32>(result) >= 0) self->lookup_result = result;
}

// object = a0: when 0x08AF2924(object) is zero, the code is 0x08AF2954(object) if it is 1, 2 or 3, else 0; returns the code in v0 and a0.
GT_FUNCTION(0x08884B1Cu, get_valid_state_code, Word, (Game &game, u32 object)) {
    GT_FRAME(0x10u);
    if (func_08AF2924(game, object) == 0u) {
        const u32 state = func_08AF2954(game, object);
        if (state == 1u || state == 2u || state == 3u) {
            return state;
        }
    }
    return 0u;
}

// object = a0, index = a1: for a negative index tail-calls 0x08884DA0(object, 1); otherwise calls 0x08884DA0(object, 0) and tail-calls
// 0x08884DF4(object, index, 1).
GT_FUNCTION(0x08884E54u, select_one_or_all_flags, Void, (Game &game, Ptr<Object_088737EC> object, s32 index)) {
    {
        GT_FRAME(0x10u);
        if (index < 0) {
            frame.close();
            fill_all_flags(game, object, 1u);
            return;
        }
        fill_all_flags(game, object, 0u);
    }
    set_flag_bit_2(game, object, static_cast<u32>(index), 1u);
}

// self = a0, value = a1: when the object at self+0x40 exists, calls 0x08AFBDB0(word(held+0x4C), value != 0) and stores value at self+0x70
// (the store is the call's delay slot); v0 is the result, or the held word when there is no object.
GT_FUNCTION(0x08884FA0u, set_named_entry_enabled, Void, (Game &game, Ptr<Object_08884FA0> self, u32 value, Ptr<u8> a2)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08884FA0_held> held = self->held_object;
    if (held != 0u) {
        set_named_entry_flags(game, held->entry, value != 0u ? 1u : 0u, a2);
        self->enabled = value;
    }
}

// owner = a0, mode = a1, candidate = a2: slot 0x190 (mode 0) or 0x194 (mode 1) of the container at owner+0xC is released through virtual 0x2C
// and cleared; when candidate exists, its virtual 0x18 builds the new object stored in the slot, which then gets virtual 8(id), 0xC(name, mask),
// 0x14(owner) and 0x18(label), and its virtual 0x28 is the tail call. Returns 1 for another mode, else the container or 0 when candidate is null.
GT_FUNCTION(0x0888504Cu, Class_08CC16E8_replace_slot_object, Word, (Game &game, Ptr<Object_0886AAA4_1> owner, u32 mode, u32 candidate)) {
    if (mode > 1u) {
        return 1u;
    }
    const bool second = mode == 1u;
    const u32 offset = second ? 0x194u : 0x190u;
    const u32 slot_id = second ? 0x10u : 0xBu;
    const u32 name = second ? text_08CA0680.address : text_08CA0670.address;
    const u32 mask = second ? 0xFF8080FFu : 0x80FF00FFu;
    const u32 label = second ? 0x08BA60B4u : 0x08BA60ACu;
    {
        GT_FRAME(0x10u);
        Ptr<Object_088737EC> container = pointer_cast<Object_088737EC>(owner->target);
        const u32 existing = word(game, container + offset);
        if (existing != 0u) {
            call_virtual(game, existing, 0x2Cu, {existing});
            container = pointer_cast<Object_088737EC>(owner->target);
            put(game, container + offset, 0u);
        }
        if (candidate == 0u) {
            return owner->target;
        }
        container = pointer_cast<Object_088737EC>(owner->target);
        const u32 built = call_virtual(game, candidate, 0x18u, {candidate}).v0;
        put(game, container + offset, built);
        container = pointer_cast<Object_088737EC>(owner->target);
        const Ptr<Object_0888504C_stored> stored = word(game, container + offset);
        if (stored == 0u) {
            return container;
        }
        const u32 destructor = stored->method_table->f8;
        const u32 helper = get_offset_table_value(game, slot_id);
        call_pointer(game, destructor, {stored, helper});
        container = pointer_cast<Object_088737EC>(owner->target);
        const u32 named = word(game, container + offset);
        call_virtual(game, named, 0xCu, {named, name, mask});
        container = pointer_cast<Object_088737EC>(owner->target);
        const u32 owned = word(game, container + offset);
        call_virtual(game, owned, 0x14u, {owned, owner});
        container = pointer_cast<Object_088737EC>(owner->target);
        const u32 labelled = word(game, container + offset);
        call_virtual(game, labelled, 0x18u, {labelled, label});
        container = pointer_cast<Object_088737EC>(owner->target);
        const Ptr<Object_0888504C_tail> tail = word(game, container + offset);
        const Ptr<Object_0888504C_tail_vtable> tail_vtable = tail->method_table;
        frame.close();
        low_word_before(game, tail_vtable);
        return call_address(game, tail_vtable->f28, {tail}).v0;
    }
}

// self = a0, record = a1, index = a2: when 0 <= index < s16(self+0x7A), calls virtual 0x34 of the object at self+0x48 with the signed half-word at
// self+0x7C+2*index and copies the four words at result+0x30..+0x3C to record; returns 1 when copied, else 0.
GT_FUNCTION(0x088854DCu, copy_listed_entry_words, Word, (Game &game, Ptr<Object_088737EC> self, Ptr<Object_088854DC_1> record, s32 index)) {
    GT_FRAME(0x10u);
    u32 copied = 0u;
    if (index >= 0 && index < s16_at(game, self + 0x7Au)) {
        const Ptr<Object_08884B98_object> object = bits(self->f48.f0);
        const u32 key = static_cast<u32>(s16_at(game, self + 0x7Cu + static_cast<u32>(index) * 2u));
        const Ptr<Object_088854DC_source> source = call_virtual(game, object, 0x34u, {object, key}).v0;
        record->x = source->x;
        record->y = source->y;
        record->z = source->z;
        record->w = source->w;
        copied = 1u;
    }
    return copied;
}

} // namespace gt::game
