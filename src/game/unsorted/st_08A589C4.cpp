// Structured rewrites of functions from 08A589C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A589C4 {

using namespace gt::game::structured;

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

} // namespace st_08A589C4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A589C4;

// Tail call 0x08A58974 with a0 = 1, a1 = 0xFFFF (arguments set in the delay slot).
GT_FUNCTION(0x08A589C4u, func_08A589C4, Word, (Game &game)) {
    return func_08A58974(game, 1u, 0xFFFFu);
}

// Builds a string local through 0x08A76AA0/0x08A77C54 from *(self + 4), retains the body pointer it yields (reporting
// 0x08CAF878 if null through 0x08A5BB7C), destroys the string and returns the body pointer.
GT_FUNCTION(0x08A58BB8u, func_08A58BB8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    func_08A76AA0(game, frame.at(0u));
    func_08A77C54(game, word(game, self + 4u), frame.at(0u), 0x08CF6FE0u, 0u, 0u);
    const u32 body = word(game, frame.at(0u));
    if (body == 0u) {
        gt_core_null_object_check(game);
    }
    gt_core_object_retain(game, body);
    const u32 result = word(game, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
    return result;
}

// Tail call 0x08A58CE8 with a0 = *(0x08CF6E40); v0 holds 0x08CF0000 on entry to the callee.
GT_FUNCTION(0x08A58DE0u, func_08A58DE0, Word, (Game &game)) {
    return func_08A58CE8(game, word(game, 0x08CF6E40u));
}

// Tail call 0x08A591A4 with a0 = 1, a1 = 0xFFFF.
GT_FUNCTION(0x08A591F4u, func_08A591F4, Word, (Game &game)) {
    return func_08A591A4(game, 1u, 0xFFFFu);
}

// Tail call 0x08A594A8 with a0 = *(0x08CF6E60); v0 holds 0x08CF0000 on entry to the callee.
GT_FUNCTION(0x08A59588u, func_08A59588, Word, (Game &game)) {
    return func_08A594A8(game, word(game, 0x08CF6E60u));
}

// Tail call 0x08A59674 with a0 = 1, a1 = 0xFFFF.
GT_FUNCTION(0x08A596C4u, func_08A596C4, Word, (Game &game)) {
    return func_08A59674(game, 1u, 0xFFFFu);
}

// target = a1's slot at +0x1C, or +0xC of the object at a1+0x18 (reported as 0x08CAF9AC if null through 0x08A5BB7C);
// if *a2 is non-null, stores virtual slot 0x3C of it into *target.
GT_FUNCTION(0x08A598FCu, func_08A598FC, Void, (Game &game, u32, u32 owner, u32 source_holder)) {
    Frame frame(game, 0x10u);
    u32 target = word(game, owner + 0x1Cu);
    if (target == 0u) {
        const u32 object = word(game, owner + 0x18u);
        if (object == 0u) gt_core_null_object_check(game);
        target = word(game, object + 0xCu);
    }
    const u32 source = word(game, source_holder);
    if (source != 0u) {
        const u32 result = call_virtual(game, source, 0x3Cu, {source}).v0;
        put(game, target, result);
    }
}

// Tail call 0x08A5996C with a0 = *(0x08CF6E7C); v0 holds 0x08CF0000 on entry to the callee.
GT_FUNCTION(0x08A59A4Cu, func_08A59A4C, Word, (Game &game)) {
    return func_08A5996C(game, word(game, 0x08CF6E7Cu));
}

// Tail call 0x08A59B38 with a0 = 1, a1 = 0xFFFF.
GT_FUNCTION(0x08A59B88u, func_08A59B88, Word, (Game &game)) {
    return func_08A59B38(game, 1u, 0xFFFFu);
}

// Tail call 0x08A59E34 with a0 = *(0x08CF6E98); v0 holds 0x08CF0000 on entry to the callee.
GT_FUNCTION(0x08A59F14u, func_08A59F14, Word, (Game &game)) {
    return func_08A59E34(game, word(game, 0x08CF6E98u));
}

// Tail call 0x08A5A000 with a0 = 1, a1 = 0xFFFF.
GT_FUNCTION(0x08A5A050u, func_08A5A050, Word, (Game &game)) {
    return func_08A5A000(game, 1u, 0xFFFFu);
}

} // namespace gt::game

GT_DECOMP(0x08A59DC4u, gt::game::st_08A589C4::func_08A59DC4, gt::ReturnKind::Word);
