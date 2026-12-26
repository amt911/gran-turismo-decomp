// Structured rewrites of functions from 08C3A0A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls two member function pointers of self (+0x14/+0x18, then +0x1C/+0x20) starting at *holder (a2) to build a text, and
// stores it in `text` (a1). t0 and `text` are the arguments of 0x08AA2920, whose result goes to the second member.
GT_FUNCTION(0x08C3A0A8u, func_08C3A0A8, Word, (Game &game, u32 self, u32 text, u32 holder, u32, u32 a4)) {
    Frame frame(game, 0x30u);
    const u32 parameter = func_08AA2920(game, a4);

    const u32 member = word(game, self + 0x18u);
    const u32 object = word(game, holder);
    const u32 slot = word(game, self + 0x14u);
    const u32 adjusted = object + static_cast<u32>(signed_of(member) >> 1);
    u32 target = slot;
    if ((member & 1u) != 0u) {
        const u32 entry = word(game, adjusted) + slot;
        target = word(game, entry);
    }
    const u32 first = call_address(game, target, {adjusted, member, slot, target}).v0;

    const u32 next_member = word(game, self + 0x20u);
    const u32 next_adjusted = first + static_cast<u32>(signed_of(next_member) >> 1);
    u32 next_target;
    if ((next_member & 1u) != 0u) {
        const u32 next_slot = word(game, self + 0x1Cu);
        next_target = word(game, word(game, next_adjusted) + next_slot);
    } else {
        next_target = word(game, self + 0x1Cu);
    }
    const u32 built = frame.at(0u);
    const u32 shaped = frame.at(4u);
    call_pointer(game, next_target, {built, next_adjusted, parameter});

    func_08C2DC0C(game, shaped, built);
    if (text != shaped) gt_core_holder_reset(game, text, word(game, shaped));
    gt_core_holder_destroy(game, shaped);
    return gt_core_holder_destroy(game, built);
}

// Destructor of the object at a0: clears the list at +0x14 and frees its storage, then destroys the base parts and the
// object itself (0x20 bytes).
GT_FUNCTION(0x08C3BDF8u, func_08C3BDF8, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 list = self + 0x14u;
    put(game, self, 0x08CD5E80u);
    const u32 list_end = word(game, list + 4u);
    func_08C351DC(game, word(game, list), list_end, frame.at(0u));
    const u32 begin = word(game, list);
    if (begin != 0u) func_08A5BC54(game, begin);
    put(game, self, 0x08CD5E30u);
    gt_core_holder_destroy(game, self + 0xCu);
    func_08A5BB5C(game, self);
    func_08A5BC54(game, self);
}

// Destructor of the object at a0: drops its reference on the string at +0x14 (unless it is the shared empty one), then
// destroys the base parts and the object itself (0x18 bytes).
GT_FUNCTION(0x08C3BE94u, func_08C3BE94, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 text = word(game, self + 0x14u);
    const u32 header = text - 0xCu;
    put(game, self, 0x08CD5E58u);
    if (header != 0x08D74FD0u) {
        const s32 uses = signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu));
        if (uses <= 0) func_08B8542C(game, header);
    }
    put(game, self, 0x08CD5E30u);
    gt_core_holder_destroy(game, self + 0xCu);
    func_08A5BB5C(game, self);
    func_08A5BC54(game, self);
}

// Destructor of the object at a0 that keeps its memory: drops its reference on the string at +0x14 (unless it is the shared
// empty one), then destroys the base parts.
GT_FUNCTION(0x08C3BFB8u, func_08C3BFB8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 text = word(game, self + 0x14u);
    const u32 header = text - 0xCu;
    put(game, self, 0x08CD5E58u);
    if (header != 0x08D74FD0u) {
        const s32 uses = signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu));
        if (uses <= 0) func_08B8542C(game, header);
    }
    put(game, self, 0x08CD5E30u);
    gt_core_holder_destroy(game, self + 0xCu);
    return func_08A5BB5C(game, self);
}

// Address of entry `index` (a1) in the area described by a0: base (+4) and entry size (+0xC) rounded up to 128 bytes. 0 when
// the index is negative or the address is not below base + size (+8).
GT_FUNCTION(0x08C3C3C8u, func_08C3C3C8, Word, (Game &game, u32 area, u32 index)) {
    if (signed_of(index) < 0) {
        return 0u;
    }
    const u32 base = word(game, area + 4u);
    const u32 entry_size = word(game, area + 0xCu);
    const u32 size = word(game, area + 8u);
    const u32 address = ((base + 0x7Fu) & ~0x7Fu) + index * ((entry_size + 0x7Fu) & ~0x7Fu);
    return address < base + size ? address : 0u;
}

// Constructor of the object at a0 (vtable 0x08CD6350): the base constructor 0x08B24954 with a1, a size of 8 and a2.
GT_FUNCTION(0x08C3C4E0u, func_08C3C4E0, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    func_08B24954(game, self, a1, 8u, a2);
    put(game, self, 0x08CD6350u);
}

// Constructor of the object at a0 (vtable 0x08CD6708): the base constructor 0x08B24954 with a1, a size of 0x1000 and a2.
GT_FUNCTION(0x08C3CC64u, func_08C3CC64, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    func_08B24954(game, self, a1, 0x1000u, a2);
    put(game, self, 0x08CD6708u);
}

// Slot number of the address a1 in the pool a0 (+4 first slot, +8 area size, +0xC slot size, both rounded up to 4), or -1
// when it is outside the area or not at the start of a slot.
GT_FUNCTION(0x08C3E24Cu, func_08C3E24C, Word, (Game &game, u32 pool, u32 address)) {
    const u32 start = word(game, pool + 4u);
    const u32 first = (start + 3u) & ~3u;
    u32 number = 0xFFFFFFFFu;
    if (address >= first && address < start + word(game, pool + 8u)) {
        const u32 offset = address - first;
        const u32 slot_size = (word(game, pool + 0xCu) + 3u) & ~3u;
        if (slot_size != 0u && offset % slot_size == 0u) number = offset / slot_size;
    }
    return number;
}

// Calls the first virtual function of the object of every 8-byte entry in [a0, a1) with a2, and returns a2.
GT_FUNCTION(0x08C3EB78u, func_08C3EB78, Word, (Game &game, u32 first, u32 end, u32 parameter)) {
    Frame frame(game, 0x10u);
    for (u32 entry = first; entry != end; entry += 8u) {
        const u32 object = word(game, entry);
        call_virtual(game, object, 0u, {object, parameter});
    }
    return parameter;
}

// Partial sort of the 8-byte pairs (value, float key) by key: 0x08C3E840 makes a heap of [a0, a1), each pair of [a1, a2) with
// a smaller key than the top replaces it (0x08C3E6F0 sifts), and 0x08C3ED78 finishes on [a0, a1).
GT_FUNCTION(0x08C3EE20u, func_08C3EE20, Void, (Game &game, u32 base, u32 middle, u32 end)) {
    {
        Frame frame(game, 0x30u);
        func_08C3E840(game, base, middle);
        if (middle < end) {
            const u32 count = static_cast<u32>(signed_of(middle - base) >> 3);
            for (u32 entry = middle; entry < end; entry += 8u) {
                const float key = float_at(game, entry + 4u);
                if (key < float_at(game, base + 4u)) {
                    const u32 value = word(game, entry);
                    put_float(game, frame.at(4u), key);
                    const u32 top_value = word(game, base);
                    put(game, frame.at(0u), value);
                    const u32 top_key = word(game, base + 4u);
                    put(game, entry, top_value);
                    put(game, entry + 4u, top_key);
                    func_08C3E6F0(game, base, 0u, count, frame.at(0u));
                }
            }
        }
          // the failed `entry < end` test
    }
    func_08C3ED78(game, base, middle);
}

// Destructor step of the object at a0 (vtable 0x08CD7000): hands the word at +4 to the first virtual function of the object
// at +8, if there is one, clears both and goes on to 0x08AF20E8.
GT_FUNCTION(0x08C3F180u, func_08C3F180, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD7000u);
        const u32 owner = word(game, self + 8u);
        if (owner != 0u) {
            call_virtual(game, owner, 0u, {owner, word(game, self + 4u)});
            put(game, self + 8u, 0u);
            put(game, self + 4u, 0u);
        }
    }
    return func_08AF20E8(game, self);
}

// Destructor of the object at a0: releases the contents at +4/+8 (0x08B8E4D0), frees the storage at +4 and runs the base
// destructor 0x08B64654.
GT_FUNCTION(0x08C3F524u, func_08C3F524, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 begin = word(game, self + 4u);
    const u32 end = word(game, self + 8u);
    put(game, self, 0x08CD70F8u);
    func_08B8E4D0(game, begin, end);
    const u32 storage = word(game, self + 4u);
    if (storage != 0u) gt_libc_free(game, storage);
    put(game, self, 0x08CD7118u);
    func_08B64654(game, self);
}

} // namespace gt::game
