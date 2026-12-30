// Functions that share the helpers of this file.
#include "gt/globals/08CAB.hpp"
#include "gt/globals/08CAD.hpp"
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08CB4.hpp"
#include "gt/types/08A6.hpp"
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
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    Symbol_from_text(game, &local_0, text);
    const u32 p = allocate_memory(game, 0x38u, 4u);
    hModule_construct(game, p, &local_0.symbol);
    put(game, frame.at(4u), p);
    Holder_copy(game, self, frame.at(4u));
    Symbol_release(game, &local_0.symbol);
    for (unsigned i = 0; i < count; ++i) {
        const u32 object = word(game, self);
        if (object == 0u) (void)gt_core_null_object_check(game);
        register_named_method(game, object, names[i], handlers[i]);
    }
    return self;
}

// MRaceOperator_getMemoryAssign_Standard / MRaceOperator_getMemoryAssign_WithGhost (out): the holder h (sp + 4) is filled by mRaceOperator_holder_from(h); o = h[0] (null: gt_core_null_object_check(D_08C99B4C) runs first), s = o[0x14]; gt_core_holder_destroy(h); r = `convert`(s); func_08824774(sp + 8);
// q = word at sp + 8 (null: gt_core_null_object_check(D_08C9A1A8) runs first); make_record_object(sp, q, r, -1, 0, 0); unless `out` is sp gt_core_holder_reset(out, [sp]) copies; gt_core_holder_destroy(sp) and gt_core_holder_destroy(sp + 8) end it. v0 is the last call's.
u32 convert_and_copy(Game &game, u32 out, u32 holder_source, u32 convert) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    mRaceOperator_holder_from(game, &local_4, holder_source);
    const u32 holder_object = local_4;
    if (holder_object == 0u) (void)gt_core_null_object_check(game);
    const u32 source = word(game, holder_object + 0x14u);
    gt_core_holder_destroy(game, &local_4);
    const u32 converted = call_address(game, convert, {source}).v0;
    func_08824774(game, address_of(local_8));
    const u32 target = local_8;
    if (target == 0u) (void)gt_core_null_object_check(game);
    make_record_object(game, &local_0, target, converted, 0xFFFFFFFFu, 0u, 0u);
    if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
    return gt_core_holder_destroy(game, &local_8);
}

} // namespace

// MRaceOperator_getMemoryAssign_Standard(out): convert_and_copy with RaceOperator_get_memory_assign_standard.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the holder object and the object at sp + 8 are never null (the gt_core_null_object_check assertion calls are skipped by the `bnez` at 0x08827EB0 and 0x08827EE8) and `out` is never sp (the copy gt_core_holder_reset always runs; `beq s2, sp` at 0x08827F14 would skip it).
GT_FUNCTION(0x08827E7Cu, MRaceOperator_getMemoryAssign_Standard, Word, (Game &game, u32 out, u32 source)) {
    return convert_and_copy(game, out, source, 0x0885C380u);
}

// MRaceOperator_getMemoryAssign_WithGhost(out): convert_and_copy with RaceOperator_get_memory_assign_with_ghost.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): as MRaceOperator_getMemoryAssign_Standard (the same words with RaceOperator_get_memory_assign_with_ghost): the null checks are not hit and `out` is never sp.
GT_FUNCTION(0x08827F50u, MRaceOperator_getMemoryAssign_WithGhost, Word, (Game &game, u32 out, u32 source)) {
    return convert_and_copy(game, out, source, 0x0885C38Cu);
}

// register_three_method_class(this): the text D_08CAB93C, the message D_08CAB950 and the three registrations (D_08CAB958, D_08A29540), (D_08CAB964, D_08A29530), (D_08CAB970, D_08A29538).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): this[0] is never null (the gt_core_null_object_check assertion calls are skipped by the `bnez`).
GT_FUNCTION(0x08A29588u, register_three_method_class, Word, (Game &game, Ptr<u32> self)) {
    static constexpr u32 kNames[3] = {text_08CAB958, text_08CAB964, text_08CAB970};
    static constexpr u32 kHandlers[3] = {0x08A29540u, 0x08A29530u, 0x08A29538u};
    return class_registration(game, self, text_08CAB93C, text_08CAB950, kNames, kHandlers, 3u);
}

// register_class_methods(this): the text D_08CAD800, the message D_08CAD808 and the three registrations (D_08CAD810, D_08A3D61C), (D_08CAD81C, D_08A3D588), (D_08CAD828, D_08A3D494).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): as register_three_method_class: this[0] is never null.
GT_FUNCTION(0x08A3D394u, register_class_methods, Void, (Game &game, Ptr<u32> self)) {
    static constexpr u32 kNames[3] = {text_08CAD810, text_08CAD81C, text_08CAD828};
    static constexpr u32 kHandlers[3] = {0x08A3D61Cu, 0x08A3D588u, 0x08A3D494u};
    class_registration(game, self, text_08CAD800, text_08CAD808, kNames, kHandlers, 3u);
}

// register_class_methods_2(this): the text D_08CB2F60, the message D_08CB2F68 and the two registrations (D_08CB2F70, D_08AA8088), (D_08CB2F78, D_08AA8D20).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): as register_three_method_class: this[0] is never null.
GT_FUNCTION(0x08AA6D68u, register_class_methods_2, Void, (Game &game, Ptr<u32> self)) {
    static constexpr u32 kNames[2] = {text_08CB2F70, text_08CB2F78};
    static constexpr u32 kHandlers[2] = {0x08AA8088u, 0x08AA8D20u};
    class_registration(game, self, text_08CB2F60, text_08CB2F68, kNames, kHandlers, 2u);
}

// register_class_methods_3(this): the text D_08CB41BC, the message D_08CB41C4 and the two registrations (D_08CB41CC, D_08AB6E80), (D_08CB41D8, D_08AB6BA0).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): as register_three_method_class: this[0] is never null.
GT_FUNCTION(0x08AB6AD0u, register_class_methods_3, Void, (Game &game, Ptr<u32> self)) {
    static constexpr u32 kNames[2] = {text_08CB41CC, text_08CB41D8};
    static constexpr u32 kHandlers[2] = {0x08AB6E80u, 0x08AB6BA0u};
    class_registration(game, self, text_08CB41BC, text_08CB41C4, kNames, kHandlers, 2u);
}

} // namespace gt::game
