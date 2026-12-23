// Structured rewrites of functions from 088E5300 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088E5300 {

using namespace gt::game::structured;

// Returns 1 when the object's +0x548 word is not -1 and equals its +0x54C word and its virtual +0x38 returns nonzero
// and its virtual +0x34 returns nonzero; 0 otherwise.
void func_088E5300(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, self);
    const u32 field = word(rt, object + 0x548u);
    u32 result = 0u;
    if (field != 0xFFFFFFFFu && field == word(rt, object + 0x54Cu)) {
        if (call_virtual(rt, ctx, object, 0x38u, {object, field, 0u}) != 0u) {
            const u32 owner = word(rt, self);
            if (call_virtual(rt, ctx, owner, 0x34u, {owner, 0u, 0u}) != 0u) result = 1u;
        }
    }
    give(ctx, result);
}

// Locks the object's +0x50 record path: locks +0xEC, stores a2 and a3 at +0x30/+0x34 of the record from
// virtual +0x50(object, -1), then unlocks +0xEC (tail call).
void func_088E642C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    u32 owner;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {word(rt, self) + 0xECu});
        owner = word(rt, self);
        const u32 record = call_virtual(rt, ctx, owner, 0x50u, {owner, 0xFFFFFFFFu});
        if (record != 0u) {
            put(rt, record + 0x30u, first);
            put(rt, record + 0x34u, second);
        }
        owner = word(rt, self);
    }
    tail_call(ctx, guest::heap_unlock, {owner + 0xECu});
}

// If 0x088E511C(object) is nonzero, calls 0x088E6548(object) and the object's virtual +0x68(inner, a1 & 0xFF, a2). Always returns 1.
void func_088E65E0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1) & 0xFFu;
    const u32 extra = argument(ctx, 2);
    if (call(rt, ctx, 0x088E511Cu, {object}) != 0u) {
        call(rt, ctx, 0x088E6548u, {object});
        const u32 inner = word(rt, object);
        call_virtual(rt, ctx, inner, 0x68u, {inner, value, extra});
    }
    give(ctx, 1u);
}

// Locks +0xEC, sets byte +7 of the record from virtual +0x50(inner, -1), unlocks +0x50's member +0xEC,
// then returns 0x088E511C(self) with its low bit flipped.
void func_088E66C0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = argument(ctx, 0);
    call(rt, ctx, guest::heap_lock, {word(rt, self) + 0xECu});
    const u32 current = word(rt, self);
    const u32 entry = call_virtual(rt, ctx, current, 0x50u, {current, 0xFFFFFFFFu});
    if (entry != 0u) put8(rt, entry + 7u, 1u);
    call(rt, ctx, guest::heap_unlock, {word(rt, self) + 0xECu});
    give(ctx, (call(rt, ctx, 0x088E511Cu, {self}) ^ 1u) & 0xFFu);
}

// Locks the object's +0xEC, stores a2 and a3 at +0x28/+0x2C of the record from its virtual +0x50(object, -1),
// then unlocks +0xEC (tail call).
void func_088E6A9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    u32 member;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {word(rt, self) + 0xECu});
        const u32 object = word(rt, self);
        const u32 found = call_virtual(rt, ctx, object, 0x50u, {object, 0xFFFFFFFFu});
        if (found != 0u) {
            put(rt, found + 0x28u, first);
            put(rt, found + 0x2Cu, second);
        }
        member = word(rt, self) + 0xECu;
    }
    tail_call(ctx, guest::heap_unlock, {member});
}

// If the object's signed byte +0x52D is 1: locks +0xEC, virtual +0x50(inner, -1), clears byte +6 of the record and the
// object's +0x52D, then unlocks +0xEC (tail call). Otherwise returns v0 = the object.
void func_088E6B84(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = word(rt, self);
        give(ctx, object);
        if (s8_at(rt, object + 0x52Du) == 1) {
            call(rt, ctx, guest::heap_lock, {object + 0xECu});
            const u32 current = word(rt, self);
            const u32 record = call_virtual(rt, ctx, current, 0x50u, {current, 0xFFFFFFFFu});
            if (record != 0u) {
                put8(rt, record + 6u, 0u);
                put8(rt, word(rt, self) + 0x52Du, 0u);
            }
            tail = true;
        }
    }
    if (tail) tail_call(ctx, guest::heap_unlock, {word(rt, self) + 0xECu});
}

// Locks +0x50 record path: locks +0xEC, reads the signed half at +0x1C of the record from virtual +0x50(inner, a1)
// (0 when none), unlocks +0xEC and returns it.
void func_088E6F94(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 which = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    u32 result = 0u;
    call(rt, ctx, guest::heap_lock, {word(rt, self) + 0xECu});
    const u32 object = word(rt, self);
    const u32 found = call_virtual(rt, ctx, object, 0x50u, {object, which});
    if (found != 0u) result = static_cast<u32>(s16_at(rt, found + 0x1Cu));
    call(rt, ctx, guest::heap_unlock, {word(rt, self) + 0xECu});
    give(ctx, result);
}

// Stores a1 at +0, a2 at +4, a3 at +8 and t0 at +0xC of the object at a0.
void func_088E7790(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    put(rt, self, argument(ctx, 1));
    put(rt, self + 4u, argument(ctx, 2));
    put(rt, self + 8u, argument(ctx, 3));
    put(rt, self + 0xCu, argument(ctx, 4));
}

// When word(self + 0x10) equals a1: sets +0x14 = 0xB4, calls 0x08917E80(owner->+0x5C8, 0xB, 2, 0) and
// 0x088DA788(owner, word(self + 0x10)), records a delta in a table and tail-calls the virtual +0x78 of
// word(self + 8) with (a1 = a2, a2 = delta, a3 = 0). Else returns word(self + 0x10).
void func_088E77D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 wanted = argument(ctx, 1);
    const u32 index = argument(ctx, 2);
    u32 next;
    u32 difference;
    {
        GuestFrame frame(ctx, 0x10u);
        if (word(rt, self + 0x10u) != wanted) {
            give(ctx, word(rt, self + 0x10u));
            return;
        }
        put(rt, self + 0x14u, 0xB4u);
        const u32 owner = word(rt, self);
        call(rt, ctx, 0x08917E80u, {word(rt, owner + 0x5C8u), 0xBu, 2u, 0u});
        const u32 found = call(rt, ctx, 0x088DA788u, {owner, word(rt, self + 0x10u)});
        const u32 slot_index = word(rt, self + 0x1Cu);
        const u32 slot = self + 4u * slot_index;
        const u32 mark = word(rt, found + 0x74u);
        difference = mark - word(rt, self + 0x24u);
        put(rt, self + 0x28u, difference);
        put(rt, slot + 0x30u, difference);
        put(rt, self + 0x1Cu, slot_index + 1u);
        put(rt, self + 0x24u, mark);
        put8(rt, word(rt, word(rt, self) + 0x618u), 0u);
        next = word(rt, self + 8u);
        difference = word(rt, self + 0x28u);
    }
    const u32 table = word(rt, next);
    tail_call(ctx, word(rt, table + 0x78u), {next, index, difference, 0u});
}

// Calls 0x088D390C(owner->+0x61C, &first, &second, 6) with floats f12 = a2's float and f13 = 0, then
// 0x088E7894(self, a1, &first, &second) with float f12 = the f13 argument.
void func_088E798C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const float weight = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 owner = word(rt, self);
    call(rt, ctx, 0x088D390Cu, {word(rt, owner + 0x61Cu), frame.at(0u), frame.at(0xCu), 6u}, {weight, 0.0f});
    call(rt, ctx, 0x088E7894u, {self, value, frame.at(0u), frame.at(0xCu)}, {weight});
}

} // namespace st_088E5300
} // namespace gt::game

GT_DECOMP(0x088E5300u, gt::game::st_088E5300::func_088E5300, gt::ReturnKind::Word);
GT_DECOMP(0x088E642Cu, gt::game::st_088E5300::func_088E642C, gt::ReturnKind::Word);
GT_DECOMP(0x088E65E0u, gt::game::st_088E5300::func_088E65E0, gt::ReturnKind::Word);
GT_DECOMP(0x088E66C0u, gt::game::st_088E5300::func_088E66C0, gt::ReturnKind::Word);
GT_DECOMP(0x088E6A9Cu, gt::game::st_088E5300::func_088E6A9C, gt::ReturnKind::Word);
GT_DECOMP(0x088E6B84u, gt::game::st_088E5300::func_088E6B84, gt::ReturnKind::Word);
GT_DECOMP(0x088E6F94u, gt::game::st_088E5300::func_088E6F94, gt::ReturnKind::Word);
GT_DECOMP(0x088E7790u, gt::game::st_088E5300::func_088E7790, gt::ReturnKind::Word);
GT_DECOMP(0x088E77D0u, gt::game::st_088E5300::func_088E77D0, gt::ReturnKind::Word);
GT_DECOMP(0x088E798Cu, gt::game::st_088E5300::func_088E798C, gt::ReturnKind::Word);
