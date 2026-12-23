// Structured rewrites of functions from 08A589C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A589C4 {

using namespace gt::game::structured;

// Tail call 0x08A58974 with a0 = 1, a1 = 0xFFFF (arguments set in the delay slot).
void func_08A589C4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A58974u, {1u, 0xFFFFu});
}

// Builds a string local through 0x08A76AA0/0x08A77C54 from *(self + 4), retains the body pointer it yields (reporting
// 0x08CAF878 if null through 0x08A5BB7C), destroys the string and returns the body pointer.
void func_08A58BB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A76AA0u, {frame.at(0u)});
    call(rt, ctx, 0x08A77C54u, {word(rt, self + 4u), frame.at(0u), 0x08CF6FE0u, 0u, 0u});
    const u32 body = word(rt, frame.at(0u));
    if (body == 0u) {
        call(rt, ctx, 0x08A5BB7Cu, {0x08CAF878u});
    }
    call(rt, ctx, 0x08A5BA28u, {body});
    const u32 result = word(rt, frame.at(0u));
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    give(ctx, result);
}

// Tail call 0x08A58CE8 with a0 = *(0x08CF6E40); v0 holds 0x08CF0000 on entry to the callee.
void func_08A58DE0(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A58CE8u, {word(rt, 0x08CF6E40u)});
}

// Tail call 0x08A591A4 with a0 = 1, a1 = 0xFFFF.
void func_08A591F4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A591A4u, {1u, 0xFFFFu});
}

// Tail call 0x08A594A8 with a0 = *(0x08CF6E60); v0 holds 0x08CF0000 on entry to the callee.
void func_08A59588(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A594A8u, {word(rt, 0x08CF6E60u)});
}

// Tail call 0x08A59674 with a0 = 1, a1 = 0xFFFF.
void func_08A596C4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A59674u, {1u, 0xFFFFu});
}

// target = a1's slot at +0x1C, or +0xC of the object at a1+0x18 (reported as 0x08CAF9AC if null through 0x08A5BB7C);
// if *a2 is non-null, stores virtual slot 0x3C of it into *target.
void func_08A598FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 1);
    const u32 source_holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    u32 target = word(rt, owner + 0x1Cu);
    give(ctx, target);
    if (target == 0u) {
        const u32 object = word(rt, owner + 0x18u);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAF9ACu});
        target = word(rt, object + 0xCu);
    }
    const u32 source = word(rt, source_holder);
    if (source != 0u) {
        const u32 result = call_virtual(rt, ctx, source, 0x3Cu, {source});
        put(rt, target, result);
    }
}

// Tail call 0x08A5996C with a0 = *(0x08CF6E7C); v0 holds 0x08CF0000 on entry to the callee.
void func_08A59A4C(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A5996Cu, {word(rt, 0x08CF6E7Cu)});
}

// Tail call 0x08A59B38 with a0 = 1, a1 = 0xFFFF.
void func_08A59B88(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A59B38u, {1u, 0xFFFFu});
}

// slot = a1's float slot at +0x1C, or +0xC of the object at a1+0x18 (reported as 0x08CAFA24 if null through 0x08A5BB7C);
// if *a2 is non-null, stores the f0 result of its virtual slot 0x54 into *slot. v0 is *a2 (0 if none).
void func_08A59DC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 1);
    const u32 out = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    u32 slot = word(rt, holder + 0x1Cu);
    if (slot == 0u) {
        const u32 object = word(rt, holder + 0x18u);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAFA24u});
        slot = word(rt, object + 0xCu);
    }
    const u32 object = word(rt, out);
    give(ctx, object);
    if (object != 0u) {
        const float result = call_float(rt, ctx, word(rt, word(rt, object) + 0x54u), {object});
        put_float(rt, slot, result);
    }
}

// Tail call 0x08A59E34 with a0 = *(0x08CF6E98); v0 holds 0x08CF0000 on entry to the callee.
void func_08A59F14(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A59E34u, {word(rt, 0x08CF6E98u)});
}

// Tail call 0x08A5A000 with a0 = 1, a1 = 0xFFFF.
void func_08A5A050(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A5A000u, {1u, 0xFFFFu});
}

} // namespace st_08A589C4
} // namespace gt::game

GT_DECOMP(0x08A589C4u, gt::game::st_08A589C4::func_08A589C4, gt::ReturnKind::Word);
GT_DECOMP(0x08A58BB8u, gt::game::st_08A589C4::func_08A58BB8, gt::ReturnKind::Word);
GT_DECOMP(0x08A58DE0u, gt::game::st_08A589C4::func_08A58DE0, gt::ReturnKind::Word);
GT_DECOMP(0x08A591F4u, gt::game::st_08A589C4::func_08A591F4, gt::ReturnKind::Word);
GT_DECOMP(0x08A59588u, gt::game::st_08A589C4::func_08A59588, gt::ReturnKind::Word);
GT_DECOMP(0x08A596C4u, gt::game::st_08A589C4::func_08A596C4, gt::ReturnKind::Word);
GT_DECOMP(0x08A598FCu, gt::game::st_08A589C4::func_08A598FC, gt::ReturnKind::Void);
GT_DECOMP(0x08A59A4Cu, gt::game::st_08A589C4::func_08A59A4C, gt::ReturnKind::Word);
GT_DECOMP(0x08A59B88u, gt::game::st_08A589C4::func_08A59B88, gt::ReturnKind::Word);
GT_DECOMP(0x08A59DC4u, gt::game::st_08A589C4::func_08A59DC4, gt::ReturnKind::Word);
GT_DECOMP(0x08A59F14u, gt::game::st_08A589C4::func_08A59F14, gt::ReturnKind::Word);
GT_DECOMP(0x08A5A050u, gt::game::st_08A589C4::func_08A5A050, gt::ReturnKind::Word);
