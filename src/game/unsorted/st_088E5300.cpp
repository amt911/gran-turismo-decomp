// Structured rewrites of functions from 088E5300 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088E.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Returns 1 when the object's +0x548 word is not -1 and equals its +0x54C word and its virtual +0x38 returns nonzero
// and its virtual +0x34 returns nonzero; 0 otherwise.
GT_FUNCTION(0x088E5300u, func_088E5300, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, self);
    const u32 field = word(game, object + 0x548u);
    u32 result = 0u;
    if (field != 0xFFFFFFFFu && field == word(game, object + 0x54Cu)) {
        if (call_virtual(game, object, 0x38u, {object, field, 0u}).v0 != 0u) {
            const u32 owner = word(game, self);
            if (call_virtual(game, owner, 0x34u, {owner, 0u, 0u}).v0 != 0u) result = 1u;
        }
    }
    return result;
}

// Locks the object's +0x50 record path: locks +0xEC, stores a2 and a3 at +0x30/+0x34 of the record from
// virtual +0x50(object, -1), then unlocks +0xEC (tail call).
GT_FUNCTION(0x088E642Cu, func_088E642C, Word, (Game &game, u32 self, u32, u32 first, u32 second)) {
    u32 owner;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, word(game, self) + 0xECu);
        owner = word(game, self);
        const u32 record = call_virtual(game, owner, 0x50u, {owner, 0xFFFFFFFFu}).v0;
        if (record != 0u) {
            put(game, record + 0x30u, first);
            put(game, record + 0x34u, second);
        }
        owner = word(game, self);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, owner + 0xECu));
}

// If 0x088E511C(object) is nonzero, calls 0x088E6548(object) and the object's virtual +0x68(inner, a1 & 0xFF, a2). Always returns 1.
GT_FUNCTION(0x088E65E0u, func_088E65E0, Void, (Game &game, u32 object, u32 a1, u32 extra)) {
    Frame frame(game, 0x10u);
    const u32 value = a1 & 0xFFu;
    if (func_088E511C(game, object) != 0u) {
        func_088E6548(game, object);
        const u32 inner = word(game, object);
        call_virtual(game, inner, 0x68u, {inner, value, extra});
    }
}

// Locks +0xEC, sets byte +7 of the record from virtual +0x50(inner, -1), unlocks +0x50's member +0xEC,
// then returns 0x088E511C(self) with its low bit flipped.
GT_FUNCTION(0x088E66C0u, func_088E66C0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, word(game, self) + 0xECu);
    const u32 current = word(game, self);
    const u32 entry = call_virtual(game, current, 0x50u, {current, 0xFFFFFFFFu}).v0;
    if (entry != 0u) put8(game, entry + 7u, 1u);
    gt_libc_page_heap_heap_unlock(game, word(game, self) + 0xECu);
    return (func_088E511C(game, self) ^ 1u) & 0xFFu;
}

// Locks the object's +0xEC, stores a2 and a3 at +0x28/+0x2C of the record from its virtual +0x50(object, -1),
// then unlocks +0xEC (tail call).
GT_FUNCTION(0x088E6A9Cu, func_088E6A9C, Void, (Game &game, u32 self, u32, u32 first, u32 second)) {
    u32 member;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, word(game, self) + 0xECu);
        const u32 object = word(game, self);
        const u32 found = call_virtual(game, object, 0x50u, {object, 0xFFFFFFFFu}).v0;
        if (found != 0u) {
            put(game, found + 0x28u, first);
            put(game, found + 0x2Cu, second);
        }
        member = word(game, self) + 0xECu;
    }
    gt_libc_page_heap_heap_unlock(game, member);
}

// If the object's signed byte +0x52D is 1: locks +0xEC, virtual +0x50(inner, -1), clears byte +6 of the record and the
// object's +0x52D, then unlocks +0xEC (tail call). Otherwise returns v0 = the object.
GT_FUNCTION(0x088E6B84u, func_088E6B84, Void, (Game &game, u32 self)) {
    bool tail = false;
    {
        Frame frame(game, 0x10u);
        const u32 object = word(game, self);
        if (s8_at(game, object + 0x52Du) == 1) {
            gt_libc_page_heap_heap_lock(game, object + 0xECu);
            const u32 current = word(game, self);
            const u32 record = call_virtual(game, current, 0x50u, {current, 0xFFFFFFFFu}).v0;
            if (record != 0u) {
                put8(game, record + 6u, 0u);
                put8(game, word(game, self) + 0x52Du, 0u);
            }
            tail = true;
        }
    }
    if (tail) gt_libc_page_heap_heap_unlock(game, word(game, self) + 0xECu);
}

// Locks +0x50 record path: locks +0xEC, reads the signed half at +0x1C of the record from virtual +0x50(inner, a1)
// (0 when none), unlocks +0xEC and returns it.
GT_FUNCTION(0x088E6F94u, func_088E6F94, Word, (Game &game, u32 self, u32 which)) {
    Frame frame(game, 0x10u);
    u32 result = 0u;
    gt_libc_page_heap_heap_lock(game, word(game, self) + 0xECu);
    const u32 object = word(game, self);
    const u32 found = call_virtual(game, object, 0x50u, {object, which}).v0;
    if (found != 0u) result = static_cast<u32>(s16_at(game, found + 0x1Cu));
    gt_libc_page_heap_heap_unlock(game, word(game, self) + 0xECu);
    return result;
}

// Stores a1 at +0, a2 at +4, a3 at +8 and t0 at +0xC of the object at a0.
GT_FUNCTION(0x088E7790u, func_088E7790, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3, u32 a4)) {
    put(game, self, a1);
    put(game, self + 4u, a2);
    put(game, self + 8u, a3);
    put(game, self + 0xCu, a4);
}

} // namespace gt::game
