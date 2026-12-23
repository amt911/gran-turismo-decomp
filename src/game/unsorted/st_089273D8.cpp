// Structured rewrites of functions from 089273D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089273D8 {

using namespace gt::game::structured;

// Address of one of two members of the object (argument 0): +0x2010 when the byte at +0x204C is set, else +0x1FD4.
void func_089273D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    give(ctx, u8_at(rt, object + 0x204Cu) != 0u ? object + 0x2010u : object + 0x1FD4u);
}

// Calls virtual +0xC with 0x20 on the member 0x089273D8 picks for the owner (argument 0). When it answers nonzero, the
// owner's counter at +0x2050 advances, wrapping to 0 at 2, and the result is 1; else 0.
void func_08927E4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 member = call(rt, ctx, 0x089273D8u, {owner});
    if (call_virtual(rt, ctx, member, 0xCu, {member, 0x20u}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 count = word(rt, owner + 0x2050u) + 1u;
    put(rt, owner + 0x2050u, count);
    if (signed_of(count) >= 2) put(rt, owner + 0x2050u, 0u);
    give(ctx, 1u);
}

// Calls 0x088DF13C on argument 1 with the word at +0x1FB0 of argument 0; true when the result has a nonzero word at +0x54.
void func_08927EAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 key = word(rt, object + 0x1FB0u);
    give(ctx, key);
    const u32 found = call(rt, ctx, 0x088DF13Cu, {target, key});
    give(ctx, word(rt, found + 0x54u) != 0u ? 1u : 0u);
}

// Reciprocal of the integer at +0x94 of the block 0x089277B4 returns for argument 0.
void func_08928124(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 block = call(rt, ctx, 0x089277B4u, {argument(ctx, 0)});
    give_float(ctx, 1.0f / static_cast<float>(s32_at(rt, block + 0x94u)));
}

// When the predicates on the record (argument 1) and on the object (argument 0) all answer and the record's entry that
// 0x088DA5F4 finds has a zero word at +0x10, continues in 0x089281E4(object, 0).
void func_089289D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        if (call(rt, ctx, guest::online_on, {record + 4u}) == 0u) return;
        if (call(rt, ctx, 0x089273B4u, {object}) == 0u) return;
        if (call(rt, ctx, 0x089277BCu, {object}) == 0u) return;
        const u32 index = call(rt, ctx, 0x089275A8u, {object});
        if (signed_of(index) < 0) return;
        const u32 entry = call(rt, ctx, 0x088DA5F4u, {record, index});
        if (entry == 0u || word(rt, entry + 0x10u) != 0u) return;
    }
    tail_call(ctx, 0x089281E4u, {object, 0u});
}

// The angle in degrees at +0x80 of the block 0x08927120 returns for argument 0, in radians.
void func_08928D44(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 block = call(rt, ctx, 0x08927120u, {argument(ctx, 0)});
    give_float(ctx, float_at(rt, block + 0x80u) * float_of(0x3C8EFA35u));
}

// Resets the pair at argument 0: word +0 to zero and float +4 to 0.1.
void func_089298A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 pair = argument(ctx, 0);
    put_float(rt, pair + 4u, 0.1f);
    put(rt, pair, 0u);
}

// Resets the object (argument 0): 0x0892B440 on it, then clears +0x20..+0x28, the pair at +0x2C and +0x34..+0x38.
void func_08929980(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x0892B440u, {object});
    put(rt, object + 0x20u, 0u);
    put(rt, object + 0x24u, 0u);
    put(rt, object + 0x28u, 0u);
    call(rt, ctx, 0x089298A8u, {object + 0x2Cu});
    put(rt, object + 0x38u, 0u);
    put(rt, object + 0x34u, 0u);
}

// 0x08929ADC with 0 and 0xFFFF.
void func_08929C38(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08929ADCu, {0u, 0xFFFFu});
}

// 0x08929ADC with 1 and 0xFFFF.
void func_08929C44(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08929ADCu, {1u, 0xFFFFu});
}

// 0x08929F14 with 1 and 0xFFFF.
void func_08929FC0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08929F14u, {1u, 0xFFFFu});
}

// 0x08929F14 with 0 and 0xFFFF.
void func_08929FCC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08929F14u, {0u, 0xFFFFu});
}

} // namespace st_089273D8
} // namespace gt::game

GT_DECOMP(0x089273D8u, gt::game::st_089273D8::func_089273D8, gt::ReturnKind::Word);
GT_DECOMP(0x08927E4Cu, gt::game::st_089273D8::func_08927E4C, gt::ReturnKind::Word);
GT_DECOMP(0x08927EACu, gt::game::st_089273D8::func_08927EAC, gt::ReturnKind::Word);
GT_DECOMP(0x08928124u, gt::game::st_089273D8::func_08928124, gt::ReturnKind::Float);
GT_DECOMP(0x089289D0u, gt::game::st_089273D8::func_089289D0, gt::ReturnKind::Word);
GT_DECOMP(0x08928D44u, gt::game::st_089273D8::func_08928D44, gt::ReturnKind::Float);
GT_DECOMP(0x089298A8u, gt::game::st_089273D8::func_089298A8, gt::ReturnKind::Word);
GT_DECOMP(0x08929980u, gt::game::st_089273D8::func_08929980, gt::ReturnKind::Word);
GT_DECOMP(0x08929C38u, gt::game::st_089273D8::func_08929C38, gt::ReturnKind::Word);
GT_DECOMP(0x08929C44u, gt::game::st_089273D8::func_08929C44, gt::ReturnKind::Word);
GT_DECOMP(0x08929FC0u, gt::game::st_089273D8::func_08929FC0, gt::ReturnKind::Word);
GT_DECOMP(0x08929FCCu, gt::game::st_089273D8::func_08929FCC, gt::ReturnKind::Word);
