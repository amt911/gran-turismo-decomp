// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 class_registration(Game &game, u32 self, u32 text, u32 message, const u32 *names, const u32 *handlers, unsigned count) {
    Frame frame(game, 0x20u);
    func_08A69B3C(game, frame.at(0u), text);
    const u32 p = func_08A5BC20(game, 0x38u, 4u);
    func_08A7E914(game, p, frame.at(0u));
    put(game, frame.at(4u), p);
    func_08A76AB4(game, self, frame.at(4u));
    func_08A69D68(game, frame.at(0u));
    for (unsigned i = 0; i < count; ++i) {
        const u32 object = word(game, self);
        if (object == 0u) (void)gt_core_null_object_check(game);
        func_08B86FB0(game, object, names[i], handlers[i]);
    }
    return self;
}

// func_08827E7C / func_08827F50 (out): the holder h (sp + 4) is filled by func_088248E4(h); o = h[0] (null: func_08A5BB7C(D_08C99B4C) runs first), s = o[0x14]; func_08A5B9EC(h); r = `convert`(s); func_08824774(sp + 8);
// q = word at sp + 8 (null: func_08A5BB7C(D_08C9A1A8) runs first); func_08A52AB8(sp, q, r, -1, 0, 0); unless `out` is sp func_08A5BAD8(out, [sp]) copies; func_08A5B9EC(sp) and func_08A5B9EC(sp + 8) end it. v0 is the last call's.
u32 convert_and_copy(Game &game, u32 out, u32 a1, u32 convert) {
    Frame frame(game, 0x30u);
    func_088248E4(game, frame.at(4u), a1);
    const u32 holder_object = word(game, frame.at(4u));
    if (holder_object == 0u) (void)gt_core_null_object_check(game);
    const u32 source = word(game, holder_object + 0x14u);
    gt_core_holder_destroy(game, frame.at(4u));
    const u32 converted = call_address(game, convert, {source}).v0;
    func_08824774(game, frame.at(8u));
    const u32 target = word(game, frame.at(8u));
    if (target == 0u) (void)gt_core_null_object_check(game);
    func_08A52AB8(game, frame.at(0u), target, converted, 0xFFFFFFFFu, 0u, 0u);
    if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
    return gt_core_holder_destroy(game, frame.at(8u));
}

} // namespace

// func_08827E7C(out): convert_and_copy with func_0885C380.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the holder object and the object at sp + 8 are never null (the func_08A5BB7C assertion calls are skipped by the `bnez` at 0x08827EB0 and 0x08827EE8) and `out` is never sp (the copy func_08A5BAD8 always runs; `beq s2, sp` at 0x08827F14 would skip it).
GT_FUNCTION(0x08827E7Cu, MRaceOperator_getMemoryAssign_Standard, Word, (Game &game, u32 out, u32 a1)) {
    return convert_and_copy(game, out, a1, 0x0885C380u);
}

// func_08827F50(out): convert_and_copy with func_0885C38C.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): as func_08827E7C (the same words with func_0885C38C): the null checks are not hit and `out` is never sp.
GT_FUNCTION(0x08827F50u, MRaceOperator_getMemoryAssign_WithGhost, Word, (Game &game, u32 out, u32 a1)) {
    return convert_and_copy(game, out, a1, 0x0885C38Cu);
}

// func_08A29588(this): the text D_08CAB93C, the message D_08CAB950 and the three registrations (D_08CAB958, D_08A29540), (D_08CAB964, D_08A29530), (D_08CAB970, D_08A29538).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): this[0] is never null (the func_08A5BB7C assertion calls are skipped by the `bnez`).
GT_FUNCTION(0x08A29588u, func_08A29588, Word, (Game &game, Ptr<Object_08808608> a0)) {
    static constexpr u32 kNames[3] = {0x08CAB958u, 0x08CAB964u, 0x08CAB970u};
    static constexpr u32 kHandlers[3] = {0x08A29540u, 0x08A29530u, 0x08A29538u};
    return class_registration(game, a0, 0x08CAB93Cu, 0x08CAB950u, kNames, kHandlers, 3u);
}

// func_08A3D394(this): the text D_08CAD800, the message D_08CAD808 and the three registrations (D_08CAD810, D_08A3D61C), (D_08CAD81C, D_08A3D588), (D_08CAD828, D_08A3D494).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): as func_08A29588: this[0] is never null.
GT_FUNCTION(0x08A3D394u, func_08A3D394, Void, (Game &game, Ptr<Object_08808608> a0)) {
    static constexpr u32 kNames[3] = {0x08CAD810u, 0x08CAD81Cu, 0x08CAD828u};
    static constexpr u32 kHandlers[3] = {0x08A3D61Cu, 0x08A3D588u, 0x08A3D494u};
    class_registration(game, a0, 0x08CAD800u, 0x08CAD808u, kNames, kHandlers, 3u);
}

// func_08AA6D68(this): the text D_08CB2F60, the message D_08CB2F68 and the two registrations (D_08CB2F70, D_08AA8088), (D_08CB2F78, D_08AA8D20).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): as func_08A29588: this[0] is never null.
GT_FUNCTION(0x08AA6D68u, func_08AA6D68, Void, (Game &game, Ptr<Object_08808608> a0)) {
    static constexpr u32 kNames[2] = {0x08CB2F70u, 0x08CB2F78u};
    static constexpr u32 kHandlers[2] = {0x08AA8088u, 0x08AA8D20u};
    class_registration(game, a0, 0x08CB2F60u, 0x08CB2F68u, kNames, kHandlers, 2u);
}

// func_08AB6AD0(this): the text D_08CB41BC, the message D_08CB41C4 and the two registrations (D_08CB41CC, D_08AB6E80), (D_08CB41D8, D_08AB6BA0).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): as func_08A29588: this[0] is never null.
GT_FUNCTION(0x08AB6AD0u, func_08AB6AD0, Void, (Game &game, Ptr<Object_08808608> a0)) {
    static constexpr u32 kNames[2] = {0x08CB41CCu, 0x08CB41D8u};
    static constexpr u32 kHandlers[2] = {0x08AB6E80u, 0x08AB6BA0u};
    class_registration(game, a0, 0x08CB41BCu, 0x08CB41C4u, kNames, kHandlers, 2u);
}

} // namespace gt::game
