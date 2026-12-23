// Structured rewrites of functions from 0887BF44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0887BF44 {

using namespace gt::game::structured;

// Initialises the object: vtable 0x08CBFE58, four 1.0f values at +4..+0x10 and zero at +0x14. v0 ends at object + 0x10.
void func_0887BF44(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    put(rt, object, 0x08CBFE58u);
    put(rt, object + 0x14u, 0u);
    for (u32 i = 0u; i < 4u; ++i) put_float(rt, object + 4u + i * 4u, 1.0f);
    give(ctx, object + 0x10u);
}

// (a0 - a1) pulled toward zero by the dead zone a3 (0 inside it), divided by (a2 - a3), as a float.
void func_0887BF80(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const u32 offset = argument(ctx, 0) - argument(ctx, 1);
    const u32 range = argument(ctx, 2);
    const u32 dead_zone = argument(ctx, 3);
    float numerator = 0.0f;
    if (signed_of(offset) > 0) {
        const s32 above = signed_of(offset - dead_zone);
        if (above >= 0) numerator = static_cast<float>(above);
    } else {
        const s32 below = signed_of(offset + dead_zone);
        if (below <= 0) numerator = static_cast<float>(below);
    }
    give_float(ctx, numerator / static_cast<float>(signed_of(range - dead_zone)));
}

// Forwards to 0x0886A948 with the first word of what the object holds at +4.
void func_0887C5C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = word(rt, argument(ctx, 0) + 4u);
    give(ctx, holder);
    tail_call(ctx, 0x0886A948u, {word(rt, holder)});
}

// Forwards to 0x0887C894 with the object held at +4, a1 as given and the low bytes of a2 and a3.
void func_0887C8F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 4u);
    tail_call(ctx, 0x0887C894u, {object, argument(ctx, 1), argument(ctx, 2) & 0xFFu, argument(ctx, 3) & 0xFFu});
}

// Calls 0x0887CB50 with 1 and 0xFFFF.
void func_0887CC28(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x0887CB50u, {1u, 0xFFFFu});
}

// When the block (a1) is not null, passes it and the object's field at +8 to 0x08B9CC90. v0 is the object.
void func_0887CC34(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 block = argument(ctx, 1);
    give(ctx, object);
    if (block == 0u) return;
    tail_call(ctx, 0x08B9CC90u, {block, word(rt, object + 8u)});
}

// Forwards to 0x088807F8 with the object held at +0x70.
void func_0887E8F0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x088807F8u, {word(rt, argument(ctx, 0) + 0x70u)});
}

// Whether 0x088841D0 answers non-zero for the object held at +0x74, a1 and the low bytes of a2 and a3.
void func_0887EE40(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 first_byte = argument(ctx, 2) & 0xFFu;
    const u32 second_byte = argument(ctx, 3) & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    const u32 answer = call(rt, ctx, 0x088841D0u, {word(rt, self + 0x74u), value, first_byte, second_byte});
    give(ctx, answer != 0u ? 1u : 0u);
}

// True when the flag byte at +0x20 is set and 0x08883010 answers non-zero for the object held at +0x74.
void func_0887F37C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 flag = u8_at(rt, self + 0x20u);
    u32 result = 0u;
    if (flag != 0u) {
        give(ctx, flag);
        result = call(rt, ctx, 0x08883010u, {word(rt, self + 0x74u)}) != 0u ? 1u : 0u;
    }
    give(ctx, result);
}

// Destructor: hands the value at +0xC to the first virtual function of the owner at +0x10, clears both, leaves the base vtable.
void func_08880980(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, object, 0x08CC12A0u);
    const u32 owner = word(rt, object + 0x10u);
    if (owner != 0u) {
        call_virtual(rt, ctx, owner, 0u, {owner, word(rt, object + 0xCu)});
        put(rt, object + 0xCu, 0u);
        put(rt, object + 0x10u, 0u);
    }
    put(rt, object, 0x08CBF428u);
    give(ctx, 0x08CBF428u);
}

// Index of the first of the 14 words of the table at 0x08C89898 for which 0x08B7B8C4(a0, word) answers 0, or -1.
void func_088818A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = argument(ctx, 0);
    GuestFrame frame(ctx, 0x60u);
    for (u32 offset = 0u; offset < 0x38u; offset += 4u) put(rt, frame.at(offset), word(rt, 0x08C89898u + offset));
    for (u32 index = 0u; index < 14u; ++index) {
        if (call(rt, ctx, 0x08B7B8C4u, {key, word(rt, frame.at(index * 4u))}) == 0u) {
            give(ctx, index);
            return;
        }
    }
    give(ctx, 0xFFFFFFFFu);
}

// Forwards to 0x0889DD6C with the object at +0x4C of the owner (held at a0 + 0xC) and the owner, or returns 0 without one.
void func_08881FCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = word(rt, argument(ctx, 0) + 0xCu);
    give(ctx, 0u);
    const u32 object = word(rt, owner + 0x4Cu);
    if (object == 0u) return;
    tail_call(ctx, 0x0889DD6Cu, {object, owner});
}

} // namespace st_0887BF44
} // namespace gt::game

GT_DECOMP(0x0887BF44u, gt::game::st_0887BF44::func_0887BF44, gt::ReturnKind::Word);
GT_DECOMP(0x0887BF80u, gt::game::st_0887BF44::func_0887BF80, gt::ReturnKind::Float);
GT_DECOMP(0x0887C5C8u, gt::game::st_0887BF44::func_0887C5C8, gt::ReturnKind::Word);
GT_DECOMP(0x0887C8F0u, gt::game::st_0887BF44::func_0887C8F0, gt::ReturnKind::Word);
GT_DECOMP(0x0887CC28u, gt::game::st_0887BF44::func_0887CC28, gt::ReturnKind::Word);
GT_DECOMP(0x0887CC34u, gt::game::st_0887BF44::func_0887CC34, gt::ReturnKind::Word);
GT_DECOMP(0x0887E8F0u, gt::game::st_0887BF44::func_0887E8F0, gt::ReturnKind::Word);
GT_DECOMP(0x0887EE40u, gt::game::st_0887BF44::func_0887EE40, gt::ReturnKind::Word);
GT_DECOMP(0x0887F37Cu, gt::game::st_0887BF44::func_0887F37C, gt::ReturnKind::Word);
GT_DECOMP(0x08880980u, gt::game::st_0887BF44::func_08880980, gt::ReturnKind::Word);
GT_DECOMP(0x088818A0u, gt::game::st_0887BF44::func_088818A0, gt::ReturnKind::Word);
GT_DECOMP(0x08881FCCu, gt::game::st_0887BF44::func_08881FCC, gt::ReturnKind::Word);
