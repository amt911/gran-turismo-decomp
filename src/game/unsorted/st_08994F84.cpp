// Structured rewrites of functions from 08994F84 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08994F84 {

using namespace gt::game::structured;

// Returns 0x08CF0000 in v0 and tail-calls 0x08994E6C with the global word at 0x08CF4468 as its argument.
void func_08994F84(Runtime &rt, AllegrexContext &ctx) {
    const u32 global = word(rt, 0x08CF4468u);
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08994E6Cu, {global});
}

// Tail-calls 0x08995188 with (1, 0xFFFF).
void func_089952B0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08995188u, {1u, 0xFFFFu});
}

// Writes the two vtables 0x08CC9D40 (+0x38) and 0x08CC9AE8 (+0) into the object and tail-calls 0x08994D78(object).
void func_08995714(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    put(rt, object + 0x38u, 0x08CC9D40u);
    put(rt, object, 0x08CC9AE8u);
    tail_call(ctx, 0x08994D78u, {object});
}

// Same as 0x08995714: writes the vtables 0x08CC9D40 (+0x38) and 0x08CC9AE8 (+0) and tail-calls 0x08994D78(object).
void func_08995730(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    put(rt, object + 0x38u, 0x08CC9D40u);
    put(rt, object, 0x08CC9AE8u);
    tail_call(ctx, 0x08994D78u, {object});
}

// Returns 0x08CF0000 in v0 and tail-calls 0x08995794 with the global word at 0x08CF44BC as its argument.
void func_08995894(Runtime &rt, AllegrexContext &ctx) {
    const u32 global = word(rt, 0x08CF44BCu);
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08995794u, {global});
}

// Calls 0x08BF0A98(); if the word at result+0x14 is null, tail-calls 0x08A027C8(object).
void func_089959D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08BF0A98u);
        if (word(rt, given(ctx) + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x08A027C8u, {object});
}

// Tail-calls 0x08995F54 with (1, 0xFFFF).
void func_0899619C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08995F54u, {1u, 0xFFFFu});
}

// Tail-calls 0x08995F54 with (0, 0xFFFF).
void func_089961A8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08995F54u, {0u, 0xFFFFu});
}

// When flag (a1) is set: calls 0x089966DC(object, flag, &x, &y) to fill two floats, copies them (y into the second slot)
// and calls 0x0896A9C4(word(object+0x130), &x, &y, 0, 0).
void func_089969BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 flag = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 x = frame.at(0u);
    const u32 y = frame.at(4u);
    if (flag == 0u) return;
    call(rt, ctx, 0x089966DCu, {object, flag, x, y});
    put(rt, frame.at(0xCu), word(rt, x));
    put(rt, frame.at(8u), word(rt, y));
    call(rt, ctx, 0x0896A9C4u, {word(rt, object + 0x130u), frame.at(0xCu), frame.at(8u), 0u, 0u});
}

// Calls 0x08BF19D4(); if the word at result+0x14 is null, tail-calls 0x08A027C8(object).
void func_089978C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08BF19D4u);
        if (word(rt, given(ctx) + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x08A027C8u, {object});
}

// Destructor (a0 = object): writes the vtables 0x08CCBE20 (+0) and 0x08CCC078 (+0x38), destroys the members at +0x184
// and +0x180, tears down the two 0xC-byte vector records at +0x164 and +0x158, releases the weak member at +0x154 and
// continues in 0x08994D78(object).
void func_0899796C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CCBE20u);
    put(rt, self + 0x38u, 0x08CCC078u);
    call(rt, ctx, guest::holder_destroy, {self + 0x184u});
    call(rt, ctx, guest::holder_destroy, {self + 0x180u});
    if (self + 0x158u != 0u && self + 0x158u != self + 0x170u) {
        for (u32 record = self + 0x164u; record >= self + 0x158u; record -= 0xCu) {
            call(rt, ctx, 0x08BF0F4Cu, {word(rt, record), word(rt, record + 4u), frame.at(0u)});
            const u32 current = word(rt, record);
            const u32 bytes = static_cast<u32>(static_cast<s32>(word(rt, record + 8u) - current) >> 2) << 2;
            if (current != 0u) call(rt, ctx, 0x08A5BC54u, {current, bytes, 4u});
        }
    }
    const u32 member = word(rt, self + 0x154u);
    if (member != 0u) call(rt, ctx, guest::object_release_weak, {member});
    call(rt, ctx, 0x08994D78u, {self});
}

// Returns 0x08CF0000 in v0 and tail-calls 0x08998CF4 with the global word at 0x08CF4518 as its argument.
void func_08999208(Runtime &rt, AllegrexContext &ctx) {
    const u32 global = word(rt, 0x08CF4518u);
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08998CF4u, {global});
}

} // namespace st_08994F84
} // namespace gt::game

GT_DECOMP(0x08994F84u, gt::game::st_08994F84::func_08994F84, gt::ReturnKind::Word);
GT_DECOMP(0x089952B0u, gt::game::st_08994F84::func_089952B0, gt::ReturnKind::Word);
GT_DECOMP(0x08995714u, gt::game::st_08994F84::func_08995714, gt::ReturnKind::Word);
GT_DECOMP(0x08995730u, gt::game::st_08994F84::func_08995730, gt::ReturnKind::Word);
GT_DECOMP(0x08995894u, gt::game::st_08994F84::func_08995894, gt::ReturnKind::Word);
GT_DECOMP(0x089959D4u, gt::game::st_08994F84::func_089959D4, gt::ReturnKind::Word);
GT_DECOMP(0x0899619Cu, gt::game::st_08994F84::func_0899619C, gt::ReturnKind::Word);
GT_DECOMP(0x089961A8u, gt::game::st_08994F84::func_089961A8, gt::ReturnKind::Word);
GT_DECOMP(0x089969BCu, gt::game::st_08994F84::func_089969BC, gt::ReturnKind::Word);
GT_DECOMP(0x089978C8u, gt::game::st_08994F84::func_089978C8, gt::ReturnKind::Word);
GT_DECOMP(0x0899796Cu, gt::game::st_08994F84::func_0899796C, gt::ReturnKind::Word);
GT_DECOMP(0x08999208u, gt::game::st_08994F84::func_08999208, gt::ReturnKind::Word);
