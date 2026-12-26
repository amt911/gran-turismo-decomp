// Structured rewrites of functions from 08A4E084 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// With a positive count: walks the entries from `first` through 0x08A4DF6C, putting each next entry into object->+0x20's
// +0x70, summing the sizes, making a 6-byte reference with 0x08A4F5C0 and handing it to 0x08A4F3CC (nonzero returns -1
// at once); clears the +0x70 at the end. Returns the size sum, or -1 on failure.
GT_FUNCTION(0x08A4E084u, func_08A4E084, Word, (Game &game, u32 self, u32 first, s32 count)) {
    Frame frame(game, 0x50u);
    if (count <= 0) {
        return 0u;
    }
    const u32 cursor = frame.at(0u);
    put(game, cursor, first);
    u32 current = func_08A4DF6C(game, cursor, cursor + 4u);
    u32 total = word(game, cursor + 4u);
    while (current != 0u) {
        const u32 next = func_08A4DF6C(game, cursor, cursor + 8u);
        const u32 target = word(game, self + 0x20u);
        const u32 size = word(game, cursor + 8u);
        put(game, target + 0x70u, next);
        total += size;
        const u32 owner = word(game, self + 0x20u);
        const u64 made = func_08A4F5C0(game, current);
        const u32 low = static_cast<u32>(made);
        put16(game, cursor + 0x24u, static_cast<u32>(made >> 32));
        const u32 flag = u8_at(game, self + 0x24u);
        const u32 high = u16_at(game, cursor + 0x24u);
        put(game, cursor + 0xCu, low);
        put16(game, cursor + 0x10u, high);
        put(game, cursor + 0x20u, low);
        const u32 stop = func_08A4F3CC(game, owner, cursor + 0xCu, flag);
        if (stop != 0u) {
            return 0xFFFFFFFFu;
        }
        put(game, cursor + 4u, word(game, cursor + 8u));
        current = next;
    }
    put(game, word(game, self + 0x20u) + 0x70u, 0u);
    return total;
}

// Registers a handler (a1) with 0x08B0C5C0(a1, 0, a2, 0) and answers 0; a null a1 is ignored and answers 0x80460008.
GT_FUNCTION(0x08A50250u, func_08A50250, Word, (Game &game, u32, u32 handler, u32 extra)) {
    Frame frame(game, 0x10u);
    if (handler == 0u) return 0x80460008u;
    func_08B0C5C0(game, handler, 0u, extra, 0u);
    return 0u;
}

// a0 = object, a1 = a reference whose halfword at +4 picks the target: 0 the list at +0x10 (else +8), otherwise the one at +0xC,
// or, when that is null, the list at +8 with a new reference made by 0x08A4F5C0.
GT_FUNCTION(0x08A50288u, func_08A50288, Word, (Game &game, u32 object, u32 reference)) {
    Frame frame(game, 0x30u);
    if (u16_at(game, reference + 4u) == 0u) {
        u32 target = word(game, object + 0x10u);
        if (target == 0u) target = word(game, object + 8u);
        return func_08A4F73C(game, target, reference);
    }
    const u32 child = word(game, object + 0xCu);
    if (child != 0u) {
        return func_08A50F48(game, child);
    }
    const u32 list = word(game, object + 8u);
    const u64 made = func_08A4F5C0(game, 0x20u);
    const u32 low = static_cast<u32>(made);
    put16(game, frame.at(0x14u), static_cast<u32>(made >> 32));
    const u32 high = u16_at(game, frame.at(0x14u));
    put(game, frame.at(0u), low);
    put16(game, frame.at(4u), high);
    put(game, frame.at(0x10u), low);
    return func_08A4F73C(game, list, frame.at(0u));
}

// a0 = object, a1 = a reference whose halfword at +4 picks the target: 0 the list at +0x10 (else +8), otherwise the one at +0xC,
// or, when that is null, the list at +8 with a new reference made by 0x08A4F5C0.
GT_FUNCTION(0x08A50328u, func_08A50328, Word, (Game &game, u32 object, u32 reference)) {
    Frame frame(game, 0x30u);
    if (u16_at(game, reference + 4u) == 0u) {
        u32 target = word(game, object + 0x10u);
        if (target == 0u) target = word(game, object + 8u);
        return func_08A4F750(game, target, reference);
    }
    const u32 child = word(game, object + 0xCu);
    if (child != 0u) {
        return func_08A510B4(game, child, reference);
    }
    const u32 list = word(game, object + 8u);
    const u64 made = func_08A4F5C0(game, 0x20u);
    const u32 low = static_cast<u32>(made);
    put16(game, frame.at(0x14u), static_cast<u32>(made >> 32));
    const u32 high = u16_at(game, frame.at(0x14u));
    put(game, frame.at(0u), low);
    put16(game, frame.at(4u), high);
    put(game, frame.at(0x10u), low);
    return func_08A4F750(game, list, frame.at(0u));
}

// The map at a0+0x14: with a name (a1) erases the first node whose value has that name; with a null name destroys every value
// and empties the map.
GT_FUNCTION(0x08A508E0u, func_08A508E0, Void, (Game &game, u32 owner, u32 name)) {
    Frame frame(game, 0x40u);
    const u32 map = owner + 0x14u;
    const u32 header = map + 4u;
    const u32 size = word(game, map + 0x14u);
    if (size == 0u) return;
    if (name != 0u) {
        for (u32 node = word(game, map + 0xCu); node != header; node = func_08B5F16C(game, node)) {
            const u32 value = word(game, node + 0x10u);
            if (gt_libc_strcmp(game, word(game, value), name) != 0u) continue;
            if (value != 0u) {
                func_08A4FC60(game, value);
                func_08B64654(game, value);
            }
            put(game, frame.at(0u), node);
            const u32 unlinked = func_08B5F444(game, node, header);
            gt_libc_free(game, unlinked);
            const u32 remaining = word(game, map + 0x14u) - 1u;
            put(game, map + 0x14u, remaining);
            return;
        }
        return;
    }
    for (u32 node = word(game, map + 0xCu); node != header; node = func_08B5F16C(game, node)) {
        const u32 value = word(game, node + 0x10u);
        if (value != 0u) {
            func_08A4FC60(game, value);
            func_08B64654(game, value);
        }
    }
    func_08C1CC2C(game, map, word(game, map + 8u));
    put(game, map + 0x10u, header);
    put(game, map + 0xCu, header);
    put(game, map + 8u, 0u);
    put(game, map + 0x14u, 0u);
    // An empty map on the stack, exchanged with this one and then destroyed.
    put(game, frame.at(0x10u), frame.at(4u));
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0xCu), frame.at(4u));
    func_08C1CE44(game, map, frame.at(0u));
    func_08C1CC2C(game, frame.at(0u), word(game, frame.at(8u)));
}

// (self): builds a record on the stack, runs the self's method at vtable+0x108 on it, releases the text record it holds,
// installs a new object at self+0x38 and registers two callbacks on self.
GT_FUNCTION(0x08A55774u, func_08A55774, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 record = frame.at(4u);
    const u32 vtable = word(game, self);
    const u32 method = word(game, vtable + 0x108u);
    func_08B85EB8(game, record, 0x08CAF654u, frame.at(1u));
    call_pointer(game, method, {self, record});
    const u32 text = word(game, frame.at(4u));
    const u32 header = text - 0xCu;
    if (header != 0x08D74FD0u && signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
        func_08B8542C(game, header);
    }
    const u32 fresh = func_08A5261C(game);
    if (fresh != 0u) gt_core_object_retain_weak(game, fresh);
    const u32 old = word(game, self + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, self + 0x38u, fresh);
    func_08B8850C(game, self, 0x08CF6F14u, 0x08A555F0u);
    return func_08B8A004(game, self, 0x08CF6F24u, 0x08A55398u);
}

} // namespace gt::game
