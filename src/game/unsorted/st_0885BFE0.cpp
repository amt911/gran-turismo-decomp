// Structured rewrites of functions from 0885BFE0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0885.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0885BFE0 {

using namespace gt::game::structured;

// Chains 0x08916474, 0x08916194, 0x088C7F64 and 0x088C78B4 on `self`, toggles word(self)[0x5AC] to 1 (0x088D7214) and
// back to 0 (0x088DAFBC), then tail-calls 0x088D4D24 with word(self)[0x3F50]->+0x7C and 0.
void func_0885E430(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 target;
    u32 first_argument;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 first = call(rt, ctx, 0x08916474u, {self});
        const u32 second = call(rt, ctx, 0x08916194u, {first});
        const u32 third = call(rt, ctx, 0x088C7F64u, {second});
        call(rt, ctx, 0x088C78B4u, {third});
        call(rt, ctx, 0x088D7214u, {word(rt, word(rt, self) + 0x5ACu), 1u});
        call(rt, ctx, 0x088DAFBCu, {word(rt, word(rt, self) + 0x5ACu), 0u});
        target = 0x088D4D24u;
        first_argument = word(rt, word(rt, word(rt, self) + 0x3F50u) + 0x7Cu);
    }
    tail_call(ctx, target, {first_argument, 0u});
}

// Ten steps on word(self)[0x5AC] and the value each returns (0x088D6E9C, 0x088CBFD4, 0x088CBE6C, 0x088CA548,
// 0x088C9780, 0x08916474, 0x08916194, 0x088C7F64, 0x088C78B4, 0x08B1C47C), then tail-calls 0x08866FA8(word(self)).
void func_0885E940(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 result;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x088D6E9Cu, {word(rt, word(rt, self) + 0x5ACu)});
        result = call(rt, ctx, 0x088CBFD4u, {});
        result = call(rt, ctx, 0x088CBE6Cu, {result});
        result = call(rt, ctx, 0x088CA548u, {});
        result = call(rt, ctx, 0x088C9780u, {result});
        result = call(rt, ctx, 0x08916474u, {});
        result = call(rt, ctx, 0x08916194u, {result});
        result = call(rt, ctx, 0x088C7F64u, {});
        result = call(rt, ctx, 0x088C78B4u, {result});
        call(rt, ctx, 0x08B1C47Cu, {});
    }
    tail_call(ctx, 0x08866FA8u, {word(rt, self)});
}

} // namespace st_0885BFE0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0885BFE0;

// Locks the member at +8, calls 0x0885BF5C(this) when the byte at vtable +0x17 is set or 0x0885CF00(this) otherwise,
// unlocks and returns the pick's result.
GT_FUNCTION(0x0885D010u, func_0885D010, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 lock = self + 8u;
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 vtable = word(game, self);
    u32 result;
    if (u8_at(game, vtable + 0x17u) != 0u) result = func_0885BF5C(game, self);
    else result = func_0885CF00(game, self);
    gt_libc_page_heap_heap_unlock(game, lock);
    return result;
}

// Finds a slot of this + 0x118 (two words) that is free (-1) or holds `value`; the slot takes `value` and the object at
// this + 0xB8 + 0x30 * slot is set up by 0x08897470(record, extra). Returns 1 when a slot was taken, 0 otherwise.
GT_FUNCTION(0x0885D950u, func_0885D950, Word, (Game &game, u32 self, u32 value, u32 extra)) {
    Frame frame(game, 0x10u);
    for (u32 index = 0u; index < 2u; ++index) {
        const u32 slot_address = self + 0x118u + index * 4u;
        const u32 slot = word(game, slot_address);
        if (slot == 0xFFFFFFFFu || slot == value) {
            func_08897470(game, self + 0xB8u + index * 0x30u, extra);
            put(game, slot_address, value);
            return 1u;
        }
    }
    return 0u;
}

// Creates a node with 0x08896CD8(self + 0x5BC, third, first, fourth, flag); when one is returned its word +4 takes
// `second`, 0x088F9480 registers it with a1 = node, a2 = first, a3 = fourth, 0x0889717C(third, node, first, fourth)
// gates 0x088F8924(node) and the byte at +0x50 is `flag`.
GT_FUNCTION(0x0885DF24u, func_0885DF24, Void, (Game &game, u32 self, u32 first, u32 second, u32 third, u32 fourth, u32 a5)) {
    const u32 flag = a5 & 0xFFu;
    Frame frame(game, 0x20u);
    const u32 node = func_08896CD8(game, self + 0x5BCu, third, first, fourth, flag);
    if (node == 0u) return;
    put(game, node + 4u, second);
    func_088F9480(game, word(game, self + 0x5B4u), node, first, fourth);
    if (func_0889717C(game, third) != 0u) func_088F8924(game, node);
    put8(game, node + 0x50u, flag);
}

// Calls 0x088CA548(first), then tail-calls 0x088C97A4(result, second, third & 0xFF).
GT_FUNCTION(0x0885E25Cu, func_0885E25C, Word, (Game &game, u32 first, u32 second, u32 a2)) {
    const u32 third = a2 & 0xFFu;
    u32 result;
    {
        Frame frame(game, 0x10u);
        result = func_088CA548(game);
    }
    return func_088C97A4(game, result, second, third);
}

// Registration (selector 1) or destruction (selector 0) of the script bindings at 0x08CE2D7C / 0x08CE2D90, only for
// priority 0xFFFF; tail-calls 0x08B88CD4 or 0x08B88DAC, and returns 1 otherwise.
GT_FUNCTION(0x0885E360u, func_0885E360, Word, (Game &game, u32 selector, u32 priority)) {
    u32 result = 0u;
    result = 1u;
    if (selector == 1u) {
        if (priority == 0xFFFFu) {
            {
                Frame frame(game, 0x10u);
                func_0890974C(game, 0x08CE2D90u);
            }
            return func_08B88CD4(game, 0x08CE2D7Cu, 0x08C9F58Cu, 0x08CE2D90u);
        }
        return 0xFFFFu;
    }
    if (selector == 0u) {
        result = 0xFFFFu;
        if (priority == 0xFFFFu) return func_08B88DAC(game, 0x08CE2D7Cu);
    }
    return result;
}

// Runs the step 0x088DA394 on word(self)[0x5AC] while 0x088DA3EC reports work, waiting 1000 between steps while the
// 64-bit time pair returned alongside is positive. Returns 1 when done, 0 when time ran out.
GT_FUNCTION(0x0885EAFCu, func_0885EAFC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, word(game, self) + 0x5ACu);
    func_088DA2F4(game, object, 0u, 0xFFFFFFFFu, 0xFFFFFFFFu);
    while (func_088DA3EC(game, object) != 0u) {
        const u64 both = func_088DA394(game, object);
        const u32 low = static_cast<u32>(both);
        const u32 high = static_cast<u32>(both >> 32);
        if (func_08B1A844(game) != 0u) {
            return 1u;
        }
        if (!(signed_of(high) > 0 || (high == 0u && low != 0u))) {
            func_088DC718(game, object);
            return 0u;
        }
        func_08B2E2B8(game, 0x3E8u);
    }
    return 1u;
}

// Looks up an entry with 0x088F8D0C(word(self)[0x5B4], argument, index); a negative index is first replaced by
// 0x088F8A14(word(self)[0x5B4]) and answers 0 when still negative. Returns the entry + 0x20, or 0 when there is none.
GT_FUNCTION(0x0885ECF4u, Organizer_get_entried_driver_parameter, Word, (Game &game, u32 self, u32 value, s32 index)) {
    Frame frame(game, 0x10u);
    if (index < 0) {
        index = signed_of(func_088F8A14(game, word(game, word(game, self) + 0x5B4u), value));
        if (index < 0) {
            return 0u;
        }
    }
    const u32 entry = func_088F8D0C(game, word(game, word(game, self) + 0x5B4u), value, static_cast<u32>(index));
    return entry != 0u ? entry + 0x20u : 0u;
}

} // namespace gt::game

GT_DECOMP(0x0885E430u, gt::game::st_0885BFE0::func_0885E430, gt::ReturnKind::Word);
GT_DECOMP(0x0885E940u, gt::game::st_0885BFE0::func_0885E940, gt::ReturnKind::Word);
