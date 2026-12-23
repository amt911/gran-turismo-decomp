// Structured rewrites of functions from 0885BFE0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0885BFE0 {

using namespace gt::game::structured;

// Calls 0x0885D950 with the record at word(word(a0)) + 0x38 * a1 and passes a2 as its second argument, a3 as its third.
void func_0885C250(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    const u32 record = word(rt, word(rt, owner)) + index * 0x38u;
    call(rt, ctx, 0x0885D950u, {record, second, third});
}

// Locks the member at +8, calls 0x0885BF5C(this) when the byte at vtable +0x17 is set or 0x0885CF00(this) otherwise,
// unlocks and returns the pick's result.
void func_0885D010(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 lock = self + 8u;
    call(rt, ctx, guest::heap_lock, {lock});
    const u32 vtable = word(rt, self);
    u32 result;
    if (u8_at(rt, vtable + 0x17u) != 0u) result = call(rt, ctx, 0x0885BF5Cu, {self});
    else result = call(rt, ctx, 0x0885CF00u, {self});
    call(rt, ctx, guest::heap_unlock, {lock});
    give(ctx, result);
}

// Finds a slot of this + 0x118 (two words) that is free (-1) or holds `value`; the slot takes `value` and the object at
// this + 0xB8 + 0x30 * slot is set up by 0x08897470(record, extra). Returns 1 when a slot was taken, 0 otherwise.
void func_0885D950(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 extra = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    for (u32 index = 0u; index < 2u; ++index) {
        const u32 slot_address = self + 0x118u + index * 4u;
        const u32 slot = word(rt, slot_address);
        if (slot == 0xFFFFFFFFu || slot == value) {
            call(rt, ctx, 0x08897470u, {self + 0xB8u + index * 0x30u, extra});
            put(rt, slot_address, value);
            give(ctx, 1u);
            return;
        }
    }
    give(ctx, 0u);
}

// Creates a node with 0x08896CD8(self + 0x5BC, third, first, fourth, flag); when one is returned its word +4 takes
// `second`, 0x088F9480 registers it with a1 = node, a2 = first, a3 = fourth, 0x0889717C(third, node, first, fourth)
// gates 0x088F8924(node) and the byte at +0x50 is `flag`.
void func_0885DF24(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 fourth = argument(ctx, 4);
    const u32 flag = argument(ctx, 5) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    const u32 node = call(rt, ctx, 0x08896CD8u, {self + 0x5BCu, third, first, fourth, flag});
    if (node == 0u) return;
    put(rt, node + 4u, second);
    call(rt, ctx, 0x088F9480u, {word(rt, self + 0x5B4u), node, first, fourth});
    if (call(rt, ctx, 0x0889717Cu, {third, node, first, fourth}) != 0u) call(rt, ctx, 0x088F8924u, {node});
    put8(rt, node + 0x50u, flag);
}

// Calls 0x088CA548(first), then tail-calls 0x088C97A4(result, second, third & 0xFF).
void func_0885E25C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 third = argument(ctx, 2) & 0xFFu;
    u32 result;
    {
        GuestFrame frame(ctx, 0x10u);
        result = call(rt, ctx, 0x088CA548u, {first});
    }
    tail_call(ctx, 0x088C97A4u, {result, second, third});
}

// Registration (selector 1) or destruction (selector 0) of the script bindings at 0x08CE2D7C / 0x08CE2D90, only for
// priority 0xFFFF; tail-calls 0x08B88CD4 or 0x08B88DAC, and returns 1 otherwise.
void func_0885E360(Runtime &rt, AllegrexContext &ctx) {
    const u32 selector = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    give(ctx, 1u);
    if (selector == 1u) {
        give(ctx, 0xFFFFu);
        if (priority == 0xFFFFu) {
            {
                GuestFrame frame(ctx, 0x10u);
                call(rt, ctx, 0x0890974Cu, {0x08CE2D90u});
            }
            tail_call(ctx, 0x08B88CD4u, {0x08CE2D7Cu, 0x08C9F58Cu, 0x08CE2D90u});
        }
        return;
    }
    if (selector == 0u) {
        give(ctx, 0xFFFFu);
        if (priority == 0xFFFFu) tail_call(ctx, 0x08B88DACu, {0x08CE2D7Cu});
    }
}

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

// Runs the step 0x088DA394 on word(self)[0x5AC] while 0x088DA3EC reports work, waiting 1000 between steps while the
// 64-bit time pair returned alongside is positive. Returns 1 when done, 0 when time ran out.
void func_0885EAFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, word(rt, self) + 0x5ACu);
    call(rt, ctx, 0x088DA2F4u, {object, argument(ctx, 1), 0xFFFFFFFFu, 0xFFFFFFFFu});
    while (call(rt, ctx, 0x088DA3ECu, {object}) != 0u) {
        const u32 low = call(rt, ctx, 0x088DA394u, {object});
        const u32 high = given_high(ctx);
        if (call(rt, ctx, 0x08B1A844u, {}) != 0u) {
            give(ctx, 1u);
            return;
        }
        if (!(signed_of(high) > 0 || (high == 0u && low != 0u))) {
            call(rt, ctx, 0x088DC718u, {object});
            give(ctx, 0u);
            return;
        }
        call(rt, ctx, 0x08B2E2B8u, {0x3E8u});
    }
    give(ctx, 1u);
}

// Looks up an entry with 0x088F8D0C(word(self)[0x5B4], argument, index); a negative index is first replaced by
// 0x088F8A14(word(self)[0x5B4]) and answers 0 when still negative. Returns the entry + 0x20, or 0 when there is none.
void func_0885ECF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    s32 index = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x10u);
    if (index < 0) {
        index = signed_of(call(rt, ctx, 0x088F8A14u, {word(rt, word(rt, self) + 0x5B4u)}));
        if (index < 0) {
            give(ctx, 0u);
            return;
        }
    }
    const u32 entry = call(rt, ctx, 0x088F8D0Cu, {word(rt, word(rt, self) + 0x5B4u), value, static_cast<u32>(index)});
    give(ctx, entry != 0u ? entry + 0x20u : 0u);
}

} // namespace st_0885BFE0
} // namespace gt::game

GT_DECOMP(0x0885C250u, gt::game::st_0885BFE0::func_0885C250, gt::ReturnKind::Word);
GT_DECOMP(0x0885D010u, gt::game::st_0885BFE0::func_0885D010, gt::ReturnKind::Word);
GT_DECOMP(0x0885D950u, gt::game::st_0885BFE0::func_0885D950, gt::ReturnKind::Word);
GT_DECOMP(0x0885DF24u, gt::game::st_0885BFE0::func_0885DF24, gt::ReturnKind::Word);
GT_DECOMP(0x0885E25Cu, gt::game::st_0885BFE0::func_0885E25C, gt::ReturnKind::Word);
GT_DECOMP(0x0885E360u, gt::game::st_0885BFE0::func_0885E360, gt::ReturnKind::Word);
GT_DECOMP(0x0885E430u, gt::game::st_0885BFE0::func_0885E430, gt::ReturnKind::Word);
GT_DECOMP(0x0885E940u, gt::game::st_0885BFE0::func_0885E940, gt::ReturnKind::Word);
GT_DECOMP(0x0885EAFCu, gt::game::st_0885BFE0::func_0885EAFC, gt::ReturnKind::Word);
GT_DECOMP(0x0885ECF4u, gt::game::st_0885BFE0::func_0885ECF4, gt::ReturnKind::Word);
