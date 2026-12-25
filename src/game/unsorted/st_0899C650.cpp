// Structured rewrites of functions from 0899C650 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0899C650 {

using namespace gt::game::structured;

// Returns the global object at 0x08CF46E0 by tail-calling 0x0899C558 with it; v0 holds 0x08CF0000 at entry.
void func_0899C650(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x0899C558u, {word(rt, 0x08CF46E0u)});
}

// Runs the update for self: 0x0897006C(self), then 0x0899D0D0 and 0x0899D108 with self and the float at self+0x120; returns 1.
void func_0899D38C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x0897006Cu, {self});
    call(rt, ctx, 0x0899D0D0u, {self}, {float_at(rt, self + 0x120u)});
    call(rt, ctx, 0x0899D108u, {self}, {float_at(rt, self + 0x120u)});
    give(ctx, 1u);
}

// Tail-calls 0x0899D690 with the constants (1, 0xFFFF).
void func_0899D8B8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0899D690u, {1u, 0xFFFFu});
}

// If the record from 0x08BF4318() has its word at +0x14 set, returns it; otherwise tail-calls 0x08A0E050(self).
void func_0899E1A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08BF4318u);
        if (word(rt, given(ctx) + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x08A0E050u, {self});
}

// Returns the global object at 0x08CF470C by tail-calling 0x0899E370 with it; v0 holds 0x08CF0000 at entry.
void func_0899E65C(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x0899E370u, {word(rt, 0x08CF470Cu)});
}

// Rebuilds the list of owner (a0) and walks it (rebuilding through 0x08A36C3C when 0x0899D044 and 0x0899D3CC accept it), then
// hands argument (a1) to the object at owner+0x160 and runs 0x089AA910, 0x089AF5E8 and 0x089AB114 on it; copies the float
// at owner+0x120 to owner+0x150 (also the returned f0) and sets the flags at owner+0x13C.
void func_0899FAB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 argument_value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 cursor = frame.at(8u);
    if (call(rt, ctx, 0x0899D044u, {owner}) != 0u) {
        if (call(rt, ctx, 0x0899D3CCu, {owner}) != 0u) {
            put(rt, frame.at(0xCu), 0u);
            call(rt, ctx, 0x0896A9C4u, {word(rt, owner + 0x158u), frame.at(0xCu), 0u, 0u, 0u});
            const u32 holder = word(rt, owner + 0x158u);
            call(rt, ctx, 0x0896A35Cu, {owner, 0u, 0u, frame.at(0xCu), 0u});
            call(rt, ctx, 0x0896A9C4u, {holder, 0u, 0u, frame.at(0xCu), 0u});
        } else {
            put(rt, frame.at(0xCu), 0u);
            call(rt, ctx, 0x0896A9C4u, {word(rt, owner + 0x158u), 0u, frame.at(0xCu), 0u, 0u});
            const u32 holder = word(rt, owner + 0x158u);
            call(rt, ctx, 0x0896A35Cu, {owner, 0u, 0u, 0u, frame.at(0xCu)});
            call(rt, ctx, 0x0896A9C4u, {holder, 0u, 0u, 0u, frame.at(0xCu)});
        }
    }
    call(rt, ctx, 0x08A36C3Cu, {cursor});
    const u32 head = word(rt, frame.at(8u));
    if (head == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA4A0Cu, 0x08CA0000u});
    call(rt, ctx, 0x08A34DA8u, {head, 0x08CA4A14u});
    call(rt, ctx, 0x08A5B9ECu, {cursor});
    put(rt, owner + 0x13Cu, (word(rt, owner + 0x13Cu) | 8u) & ~0x10u);
    if (word(rt, owner + 0x160u) != 0u) {
        const u32 first = frame.at(0x10u);
        const u32 second = frame.at(0x14u);
        const u32 temporary = frame.at(4u);
        call(rt, ctx, 0x08A76AA0u, {first});
        call(rt, ctx, 0x08A76AA0u, {second});
        put(rt, frame.at(0u), argument_value);
        call(rt, ctx, 0x08A76AACu, {temporary, frame.at(0u)});
        if (second != temporary) call(rt, ctx, 0x08A5BAD8u, {second, word(rt, frame.at(4u))});
        call(rt, ctx, 0x08A5B9ECu, {temporary});
        const u32 target = word(rt, owner + 0x160u);
        if (target == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA485Cu});
        call_virtual(rt, ctx, target, 0xCCu, {target, first, 1u, second});
        call(rt, ctx, 0x08A5B9ECu, {second});
        call(rt, ctx, 0x08A5B9ECu, {first});
    }
    const u32 state = call(rt, ctx, 0x089AA910u, {argument_value});
    put(rt, owner + 0x13Cu, with_bit_field(word(rt, owner + 0x13Cu), state, 2u, 1u));
    call(rt, ctx, 0x089AF5E8u, {argument_value, 0u});
    call(rt, ctx, 0x089AB114u, {argument_value, word(rt, owner + 0x154u)});
    const float moved = float_at(rt, owner + 0x120u);
    put_float(rt, owner + 0x150u, moved);
    give_float(ctx, moved);
}

// If bit 3 of owner's flags at +0x13C is set, sets bit 4 and calls 0x0899FD68, returning 2; otherwise returns 0.
void func_089A0120(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 flags = word(rt, owner + 0x13Cu);
    u32 result = 0u;
    if ((flags & 8u) != 0u) {
        put(rt, owner + 0x13Cu, flags | 0x10u);
        call(rt, ctx, 0x0899FD68u, {owner, argument(ctx, 1), argument(ctx, 2), 0u});
        result = 2u;
    }
    give(ctx, result);
}

// Tail-calls 0x089A07B0 with the constants (1, 0xFFFF).
void func_089A0974(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089A07B0u, {1u, 0xFFFFu});
}

// Returns the float at table (at object+0xA8) + index * 40 + 0x20.
void func_089A0B98(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 table = word(rt, object + 0xA8u);
    give_float(ctx, float_at(rt, table + index * 40u + 0x20u));
}

// Returns the float at table (at object+0xA8) + index * 40 + 0x24.
void func_089A0BB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 table = word(rt, object + 0xA8u);
    give_float(ctx, float_at(rt, table + index * 40u + 0x24u));
}

// If the record from 0x08BF4B68() has its word at +0x14 set, returns it; otherwise tail-calls 0x089D7D14(self).
void func_089A1584(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08BF4B68u);
        if (word(rt, given(ctx) + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x089D7D14u, {self});
}

// Calls 0x08BF4BE8(self); if its word at +0x14 is set returns it, otherwise tail-calls 0x089D8EB8(self).
void func_089A1628(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 record;
    {
        GuestFrame frame(ctx, 0x10u);
        record = call(rt, ctx, 0x08BF4BE8u, {self});
    }
    give(ctx, record);
    if (word(rt, record + 0x14u) == 0u) tail_call(ctx, 0x089D8EB8u, {self});
}

} // namespace st_0899C650
} // namespace gt::game

GT_DECOMP(0x0899C650u, gt::game::st_0899C650::func_0899C650, gt::ReturnKind::Word);
GT_DECOMP(0x0899D38Cu, gt::game::st_0899C650::func_0899D38C, gt::ReturnKind::Word);
GT_DECOMP(0x0899D8B8u, gt::game::st_0899C650::func_0899D8B8, gt::ReturnKind::Word);
GT_DECOMP(0x0899E1A8u, gt::game::st_0899C650::func_0899E1A8, gt::ReturnKind::Word);
GT_DECOMP(0x0899E65Cu, gt::game::st_0899C650::func_0899E65C, gt::ReturnKind::Word);
GT_DECOMP(0x0899FAB0u, gt::game::st_0899C650::func_0899FAB0, gt::ReturnKind::Word);
GT_DECOMP(0x089A0120u, gt::game::st_0899C650::func_089A0120, gt::ReturnKind::Word);
GT_DECOMP(0x089A0974u, gt::game::st_0899C650::func_089A0974, gt::ReturnKind::Word);
GT_DECOMP(0x089A0B98u, gt::game::st_0899C650::func_089A0B98, gt::ReturnKind::Float);
GT_DECOMP(0x089A0BB4u, gt::game::st_0899C650::func_089A0BB4, gt::ReturnKind::Float);
GT_DECOMP(0x089A1584u, gt::game::st_0899C650::func_089A1584, gt::ReturnKind::Word);
GT_DECOMP(0x089A1628u, gt::game::st_0899C650::func_089A1628, gt::ReturnKind::Word);
