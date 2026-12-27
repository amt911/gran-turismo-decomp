// Functions that share the helpers of this file.
#include "gt/types/08AD.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

// --- the conditional copy assignment (0x08A5BAD8 / 0x08A76F20 / 0x08A76AA0 / 0x08A5B9EC) ---
// a0 = the destination holder, a1 = the source holder. The source word at +0 is the object: null moves null into the
// destination and answers 1. Otherwise `accessor(a0, 0)` builds a handle, 0x08A76F20(object, handle) answers whether
// the source's object can be adopted (non-zero: 0x08A5BAD8(destination, source word) and 1), and the fallback builds
// a temporary at sp (0x08A76AA0), moves its word into the destination when it is not null (answering 1) and releases
// it (0x08A5B9EC). v0 = the flag the original keeps in s3.
u32 assign_from_holder(Game &game, u32 destination, u32 source, u32 accessor) {
    Frame frame(game, 0x30u);
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, destination, 0u);
        low_word_before(game, 1u); return 1u;
    }
    const u32 handle = call_address(game, accessor, {destination, 0u}).v0;
    if (gt_game_isInstanceOf(game, object, handle) != 0u) {
        gt_core_holder_reset(game, destination, word(game, source));
        return 1u;
    }
    // 08A76AA0 sets its own a1 (lui a1, 0x08CF6ED8): the original leaves the previous callee's a1, which it ignores.
    func_08A76AA0(game, frame.at(0));
    u32 moved = 0u;
    if (word(game, frame.at(0)) != 0u) {
        gt_core_holder_reset(game, destination, word(game, frame.at(0)));
        moved = 1u;
    }
    gt_core_holder_destroy(game, frame.at(0));
    return moved;
}

// --- the conditional copy assignment (0x08A5BAD8 / 0x08A76F20 / 0x08A76AA0 / 0x08A5B9EC) ---
// a0 = the destination holder, a1 = the source holder. The source word at +0 is the object: null moves null into the
// destination and answers 1. Otherwise `accessor(a0, 0)` builds a handle, 0x08A76F20(object, handle) answers whether
// the source's object can be adopted (non-zero: 0x08A5BAD8(destination, source word) and 1), and the fallback builds
// a temporary at sp (0x08A76AA0), moves its word into the destination when it is not null (answering 1) and releases
// it (0x08A5B9EC). v0 = the flag the original keeps in s3.
void assign_from_holder_void(Game &game, u32 destination, u32 source, u32 accessor) {
    Frame frame(game, 0x30u);
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, destination, 0u);
        low_word_before(game, 1u);
        return;
    }
    const u32 handle = call_address(game, accessor, {destination, 0u}).v0;
    if (gt_game_isInstanceOf(game, object, handle) != 0u) {
        gt_core_holder_reset(game, destination, word(game, source));
        return;
    }
    // 08A76AA0 sets its own a1 (lui a1, 0x08CF6ED8): the original leaves the previous callee's a1, which it ignores.
    func_08A76AA0(game, frame.at(0));
    if (word(game, frame.at(0)) != 0u) {
        gt_core_holder_reset(game, destination, word(game, frame.at(0)));
    }
    gt_core_holder_destroy(game, frame.at(0));
}

u32 holder_cast(Game &game, u32 out, u32 source, u32 class_of, u32 fallback, bool fallback_takes_source) {
    Frame frame(game, 0x30u);
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        low_word_before(game, 1u);
        return 1u;
    }
    const u32 cls = call_address(game, class_of, {out, 0u}).v0;
    if (gt_game_isInstanceOf(game, object, cls) != 0u) {
        gt_core_holder_reset(game, out, word(game, source));
        low_word_before(game, 1u);
        return 1u;
    }
    call_address(game, fallback, {frame.at(0u), fallback_takes_source ? source : cls});
    u32 holds = 0u;
    if (const u32 made = word(game, frame.at(0u)); made != 0u) {
        gt_core_holder_reset(game, out, made);
        holds = 1u;
    }
    gt_core_holder_destroy(game, frame.at(0u));
    return holds;
}

} // namespace

// --- the conditional copy assignments, one per accessor ---
GT_FUNCTION(0x0880A698u, func_0880A698, Word, (Game &game, u32 destination, u32 source)) {
    return assign_from_holder(game, destination, source, 0x0880A530u);
}

GT_FUNCTION(0x08835334u, func_08835334, Void, (Game &game, u32 destination, u32 source)) {
    assign_from_holder_void(game, destination, source, 0x088350ACu);
}

GT_FUNCTION(0x089BA138u, func_089BA138, Word, (Game &game, u32 destination, u32 source)) {
    return assign_from_holder(game, destination, source, 0x089B9E9Cu);
}

GT_FUNCTION(0x089C218Cu, func_089C218C, Word, (Game &game, u32 destination, u32 source)) {
    return assign_from_holder(game, destination, source, 0x089C16F4u);
}

GT_FUNCTION(0x089ED128u, func_089ED128, Word, (Game &game, u32 destination, u32 source)) {
    return assign_from_holder(game, destination, source, 0x089ECFA8u);
}

GT_FUNCTION(0x089F5574u, func_089F5574, Word, (Game &game, u32 destination, u32 source)) {
    return assign_from_holder(game, destination, source, 0x089F5478u);
}

GT_FUNCTION(0x089F7DB0u, func_089F7DB0, Word, (Game &game, u32 destination, u32 source)) {
    return assign_from_holder(game, destination, source, 0x089F789Cu);
}

GT_FUNCTION(0x08A0817Cu, func_08A0817C, Word, (Game &game, u32 destination, u32 source)) {
    return assign_from_holder(game, destination, source, 0x08A06E50u);
}

GT_FUNCTION(0x08A2D22Cu, func_08A2D22C, Void, (Game &game, Ptr<Object_08808608> destination, u32 source)) {
    assign_from_holder_void(game, destination, source, 0x08A2D114u);
}

GT_FUNCTION(0x08A2E4C8u, func_08A2E4C8, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    constexpr u32 kNilHolder = 0x08A76AA0u; return holder_cast(game, a0, a1, 0x08A2DDACu, kNilHolder, false); }

GT_FUNCTION(0x08A52264u, func_08A52264, Word, (Game &game, u32 a0, u32 a1)) {
    constexpr u32 kNilHolder = 0x08A76AA0u; return holder_cast(game, a0, a1, 0x08A52164u, kNilHolder, false); }

GT_FUNCTION(0x08A5973Cu, func_08A5973C, Word, (Game &game, u32 a0, u32 a1)) {
    constexpr u32 kNilHolder = 0x08A76AA0u; return holder_cast(game, a0, a1, 0x08A5963Cu, kNilHolder, false); }

GT_FUNCTION(0x08A59C00u, func_08A59C00, Word, (Game &game, u32 a0, u32 a1)) {
    constexpr u32 kNilHolder = 0x08A76AA0u; return holder_cast(game, a0, a1, 0x08A59B00u, kNilHolder, false); }

GT_FUNCTION(0x08A5A0C8u, func_08A5A0C8, Word, (Game &game, u32 a0, u32 a1)) {
    constexpr u32 kNilHolder = 0x08A76AA0u; return holder_cast(game, a0, a1, 0x08A59FC8u, kNilHolder, false); }

// 0x08A82EC0: the one instance whose fallback takes the source instead of the class.
GT_FUNCTION(0x08A82EC0u, func_08A82EC0, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return holder_cast(game, a0, a1, 0x08A82A68u, 0x08AA23A8u, true);
}

GT_FUNCTION(0x08A8A3B8u, func_08A8A3B8, Word, (Game &game, u32 a0, u32 a1)) {
    constexpr u32 kNilHolder = 0x08A76AA0u; return holder_cast(game, a0, a1, 0x08A8A178u, kNilHolder, false); }

GT_FUNCTION(0x08A8C1ECu, func_08A8C1EC, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    constexpr u32 kNilHolder = 0x08A76AA0u; return holder_cast(game, a0, a1, 0x08A8BF90u, kNilHolder, false); }

GT_FUNCTION(0x08A9B8FCu, func_08A9B8FC, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    constexpr u32 kNilHolder = 0x08A76AA0u; return holder_cast(game, a0, a1, 0x08A9B7A4u, kNilHolder, false); }

// ---------------------------------------------------------------------------------------------------------------
// 0x08AE074C (a0 = an index into the global object table, f12 = a float): look the object up with
// 0x08ADDCD4(a0, 0x08C91180); a null answer returns v0 = 0. Otherwise clamp the float to [0, float at 0x08CB60B0]
// (the upper bound first: a NaN fails `x < bound` and becomes the bound), scale it by the float at 0x08CB60B4,
// truncate toward zero and hand it to 0x08AD8CB0(object + 0x3C, 10, value). v0 = that call's result.
// Branches: the null lookup; the three clamp outcomes (below zero, inside, not below the upper bound). The
// `mov.s f1, f0` in the bc1fl delay slot runs only when the branch is taken, so it is the "x >= bound" answer;
// the compare's answer is not re-read where the branch was taken.
GT_FUNCTION(0x08AE074Cu, func_08AE074C, Word, (Game &game, u32 a0, u32, u32, u32, u32, u32, u32, u32, float input)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08ADDF88> object = func_08ADDCD4(game, a0, 0x08C91180u);
    if (object == 0u) return object;
    const float upper = float_at(game, 0x08CB60B0u);
    float value = 0.0f;
    if (!(input < upper)) {  // bc1fl taken: f1 = the upper bound in its delay slot
        value = upper;
    } else if (input < 0.0f) {  // f1 was 0.0f (0x44800800 mtc1)
        value = 0.0f;
    } else {
        value = input;  // the asm's remaining `x < upper ? x : upper`; x < upper holds here
    }
    const float scaled = hot::psp_mul(value, float_at(game, 0x08CB60B4u));
    const u32 count = static_cast<u32>(trunc_w_s(scaled));
    return func_08AD8CB0(game, address_of(object->f3C[0u].f0), 0xAu, count);
}

} // namespace gt::game
