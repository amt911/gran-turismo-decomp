// Structured rewrites of functions from 08880BAC on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x08881C38u, func_08881C38, Void, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x10u);
    const u32 status = word(game, word(game, self + 0xCu) + 0x16F0u);
    if (static_cast<s32>(status) < 0) {
        return;
    }
    const u32 object = func_0886B080(game, word(game, self + 8u));
    const u32 slot = word(game, word(game, self + 0xCu) + 0x16F0u);
    frame.close();
    call_address(game, word(game, word(game, object) + 0x30u), {object, slot, value});
}

// self = a0, source = a1: while the count at self+0x16F4 is positive, asks the virtual 0x20 of the object at self+0x4C; when it answers nonzero,
// zeroes the count, runs 0x0886BAF8(source) and returns 1, else 0.
GT_FUNCTION(0x0888244Cu, func_0888244C, Void, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x10u);
    if (static_cast<s32>(word(game, self + 0x16F4u)) <= 0) {
        return;
    }
    const u32 holder = word(game, self + 0x4Cu);
    if (holder == 0u) {
        return;
    }
    if (call_virtual(game, holder, 0x20u, {holder}).v0 == 0u) {
        return;
    }
    put(game, self + 0x16F4u, 0u);
    func_0886BAF8(game, source);
}

// self = a0: calls 0x0886B2C4(word(self+8)) and, when the result is nonnegative, stores its low half at self+0x12.
GT_FUNCTION(0x08884758u, func_08884758, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 result = func_0886B2C4(game);
    if (static_cast<s32>(result) >= 0) put16(game, self + 0x12u, result);
}

// object = a0: when 0x08AF2924(object) is zero, the code is 0x08AF2954(object) if it is 1, 2 or 3, else 0; returns the code in v0 and a0.
GT_FUNCTION(0x08884B1Cu, func_08884B1C, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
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
GT_FUNCTION(0x08884E54u, func_08884E54, Void, (Game &game, u32 object, s32 index)) {
    {
        Frame frame(game, 0x10u);
        if (index < 0) {
            frame.close();
            func_08884DA0(game, object, 1u);
            return;
        }
        func_08884DA0(game, object, 0u);
    }
    func_08884DF4(game, object, static_cast<u32>(index), 1u);
}

// self = a0, value = a1: when the object at self+0x40 exists, calls 0x08AFBDB0(word(held+0x4C), value != 0) and stores value at self+0x70
// (the store is the call's delay slot); v0 is the result, or the held word when there is no object.
GT_FUNCTION(0x08884FA0u, func_08884FA0, Void, (Game &game, u32 self, u32 value, u32 a2)) {
    Frame frame(game, 0x10u);
    const u32 held = word(game, self + 0x40u);
    if (held != 0u) {
        func_08AFBDB0(game, word(game, held + 0x4Cu), value != 0u ? 1u : 0u, a2);
        put(game, self + 0x70u, value);
    }
}

// owner = a0, mode = a1, candidate = a2: slot 0x190 (mode 0) or 0x194 (mode 1) of the container at owner+0xC is released through virtual 0x2C
// and cleared; when candidate exists, its virtual 0x18 builds the new object stored in the slot, which then gets virtual 8(id), 0xC(name, mask),
// 0x14(owner) and 0x18(label), and its virtual 0x28 is the tail call. Returns 1 for another mode, else the container or 0 when candidate is null.
GT_FUNCTION(0x0888504Cu, func_0888504C, Word, (Game &game, u32 owner, u32 mode, u32 candidate)) {
    if (mode > 1u) {
        return 1u;
    }
    const bool second = mode == 1u;
    const u32 offset = second ? 0x194u : 0x190u;
    const u32 slot_id = second ? 0x10u : 0xBu;
    const u32 name = second ? 0x08CA0680u : 0x08CA0670u;
    const u32 mask = second ? 0xFF8080FFu : 0x80FF00FFu;
    const u32 label = second ? 0x08BA60B4u : 0x08BA60ACu;
    {
        Frame frame(game, 0x10u);
        u32 container = word(game, owner + 0xCu);
        const u32 existing = word(game, container + offset);
        if (existing != 0u) {
            call_virtual(game, existing, 0x2Cu, {existing});
            container = word(game, owner + 0xCu);
            put(game, container + offset, 0u);
        }
        if (candidate == 0u) {
            return word(game, owner + 0xCu);
        }
        container = word(game, owner + 0xCu);
        const u32 built = call_virtual(game, candidate, 0x18u, {candidate}).v0;
        put(game, container + offset, built);
        container = word(game, owner + 0xCu);
        const u32 stored = word(game, container + offset);
        if (stored == 0u) {
            return container;
        }
        const u32 destructor = word(game, word(game, stored) + 8u);
        const u32 helper = func_0887BD94(game, slot_id);
        call_pointer(game, destructor, {stored, helper});
        container = word(game, owner + 0xCu);
        const u32 named = word(game, container + offset);
        call_virtual(game, named, 0xCu, {named, name, mask});
        container = word(game, owner + 0xCu);
        const u32 owned = word(game, container + offset);
        call_virtual(game, owned, 0x14u, {owned, owner});
        container = word(game, owner + 0xCu);
        const u32 labelled = word(game, container + offset);
        call_virtual(game, labelled, 0x18u, {labelled, label});
        container = word(game, owner + 0xCu);
        const u32 tail = word(game, container + offset);
        const u32 tail_vtable = word(game, tail);
        frame.close();
        low_word_before(game, tail_vtable);
        return call_address(game, word(game, tail_vtable + 0x28u), {tail}).v0;
    }
}

// self = a0, record = a1, index = a2: when 0 <= index < s16(self+0x7A), calls virtual 0x34 of the object at self+0x48 with the signed half-word at
// self+0x7C+2*index and copies the four words at result+0x30..+0x3C to record; returns 1 when copied, else 0.
GT_FUNCTION(0x088854DCu, func_088854DC, Word, (Game &game, u32 self, u32 record, s32 index)) {
    Frame frame(game, 0x10u);
    u32 copied = 0u;
    if (index >= 0 && index < s16_at(game, self + 0x7Au)) {
        const u32 object = word(game, self + 0x48u);
        const u32 key = static_cast<u32>(s16_at(game, self + 0x7Cu + static_cast<u32>(index) * 2u));
        const u32 source = call_virtual(game, object, 0x34u, {object, key}).v0;
        put(game, record, word(game, source + 0x30u));
        put(game, record + 4u, word(game, source + 0x34u));
        put(game, record + 8u, word(game, source + 0x38u));
        put(game, record + 0xCu, word(game, source + 0x3Cu));
        copied = 1u;
    }
    return copied;
}

} // namespace gt::game
