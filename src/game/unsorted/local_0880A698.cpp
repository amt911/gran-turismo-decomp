// Functions that share the helpers of this file.
#include "gt/globals/08C91.hpp"
#include "gt/globals/08CB6.hpp"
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
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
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
    Holder_make_empty(game, address_of(local_0));
    u32 moved = 0u;
    if (local_0 != 0u) {
        gt_core_holder_reset(game, destination, local_0);
        moved = 1u;
    }
    gt_core_holder_destroy(game, &local_0);
    return moved;
}

// --- the conditional copy assignment (0x08A5BAD8 / 0x08A76F20 / 0x08A76AA0 / 0x08A5B9EC) ---
// a0 = the destination holder, a1 = the source holder. The source word at +0 is the object: null moves null into the
// destination and answers 1. Otherwise `accessor(a0, 0)` builds a handle, 0x08A76F20(object, handle) answers whether
// the source's object can be adopted (non-zero: 0x08A5BAD8(destination, source word) and 1), and the fallback builds
// a temporary at sp (0x08A76AA0), moves its word into the destination when it is not null (answering 1) and releases
// it (0x08A5B9EC). v0 = the flag the original keeps in s3.
void assign_from_holder_void(Game &game, u32 destination, u32 source, u32 accessor) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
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
    Holder_make_empty(game, address_of(local_0));
    if (local_0 != 0u) {
        gt_core_holder_reset(game, destination, local_0);
    }
    gt_core_holder_destroy(game, &local_0);
}

u32 holder_cast(Game &game, u32 out, u32 source, u32 class_of, u32 fallback, bool fallback_takes_source) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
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
    call_address(game, fallback, {address_of(local_0), fallback_takes_source ? source : cls});
    u32 holds = 0u;
    if (const u32 made = local_0; made != 0u) {
        gt_core_holder_reset(game, out, made);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &local_0);
    return holds;
}

} // namespace

// --- the conditional copy assignments, one per accessor ---
GT_FUNCTION(0x0880A698u, mRenderControlFace_take_or_empty, Word, (Game &game, u32 destination, u32 source)) {
    return assign_from_holder(game, destination, source, 0x0880A530u);
}

GT_FUNCTION(0x08835334u, mRaceFadeActor_take_or_empty, Void, (Game &game, u32 destination, u32 source)) {
    assign_from_holder_void(game, destination, source, 0x088350ACu);
}

GT_FUNCTION(0x089BA138u, mNodeEvent_take_or_empty, Word, (Game &game, u32 destination, u32 source)) {
    return assign_from_holder(game, destination, source, 0x089B9E9Cu);
}

GT_FUNCTION(0x089C218Cu, mMoveActor_take_or_empty, Word, (Game &game, u32 destination, u32 source)) {
    return assign_from_holder(game, destination, source, 0x089C16F4u);
}

GT_FUNCTION(0x089ED128u, mHScrollbar_take_or_empty, Word, (Game &game, u32 destination, u32 source)) {
    return assign_from_holder(game, destination, source, 0x089ECFA8u);
}

GT_FUNCTION(0x089F5574u, mFocusLeaveEvent_take_or_empty, Word, (Game &game, u32 destination, u32 source)) {
    return assign_from_holder(game, destination, source, 0x089F5478u);
}

GT_FUNCTION(0x089F7DB0u, mFaceColorInterpolator_take_or_empty, Word, (Game &game, u32 destination, u32 source)) {
    return assign_from_holder(game, destination, source, 0x089F789Cu);
}

GT_FUNCTION(0x08A0817Cu, mColorFace_take_or_empty, Word, (Game &game, u32 destination, u32 source)) {
    return assign_from_holder(game, destination, source, 0x08A06E50u);
}

GT_FUNCTION(0x08A2D22Cu, mPDINetworkUserId_take_or_empty, Void, (Game &game, Ptr<u32> destination, u32 source)) {
    assign_from_holder_void(game, destination, source, 0x08A2D114u);
}

GT_FUNCTION(0x08A2E4C8u, mPDINetwork_take_or_empty, Word, (Game &game, Ptr<u32> out, u32 source)) {
    constexpr u32 kNilHolder = 0x08A76AA0u; return holder_cast(game, out, source, 0x08A2DDACu, kNilHolder, false); }

GT_FUNCTION(0x08A52264u, stUInt_take_or_empty, Word, (Game &game, u32 out, u32 source)) {
    constexpr u32 kNilHolder = 0x08A76AA0u; return holder_cast(game, out, source, 0x08A52164u, kNilHolder, false); }

GT_FUNCTION(0x08A5973Cu, stInt_take_or_empty, Word, (Game &game, u32 out, u32 source)) {
    constexpr u32 kNilHolder = 0x08A76AA0u; return holder_cast(game, out, source, 0x08A5963Cu, kNilHolder, false); }

GT_FUNCTION(0x08A59C00u, stFloat_take_or_empty, Word, (Game &game, u32 out, u32 source)) {
    constexpr u32 kNilHolder = 0x08A76AA0u; return holder_cast(game, out, source, 0x08A59B00u, kNilHolder, false); }

GT_FUNCTION(0x08A5A0C8u, stByte_take_or_empty, Word, (Game &game, u32 out, u32 source)) {
    constexpr u32 kNilHolder = 0x08A76AA0u; return holder_cast(game, out, source, 0x08A59FC8u, kNilHolder, false); }

// 0x08A82EC0: the one instance whose fallback takes the source instead of the class.
GT_FUNCTION(0x08A82EC0u, func_08A82EC0, Word, (Game &game, Ptr<u32> out, u32 source)) {
    return holder_cast(game, out, source, 0x08A82A68u, 0x08AA23A8u, true);
}

GT_FUNCTION(0x08A8A3B8u, hElementVariable_take_or_empty, Word, (Game &game, u32 out, u32 source)) {
    constexpr u32 kNilHolder = 0x08A76AA0u; return holder_cast(game, out, source, 0x08A8A178u, kNilHolder, false); }

GT_FUNCTION(0x08A8C1ECu, hCompiler_take_or_empty, Word, (Game &game, Ptr<u32> out, u32 source)) {
    constexpr u32 kNilHolder = 0x08A76AA0u; return holder_cast(game, out, source, 0x08A8BF90u, kNilHolder, false); }

GT_FUNCTION(0x08A9B8FCu, hAny_take_or_empty, Word, (Game &game, Ptr<u32> out, u32 source)) {
    constexpr u32 kNilHolder = 0x08A76AA0u; return holder_cast(game, out, source, 0x08A9B7A4u, kNilHolder, false); }

// ---------------------------------------------------------------------------------------------------------------
// 0x08AE074C (index = an index into the global object table, f12 = a float): look the object up with
// 0x08ADDCD4(index, 0x08C91180); a null answer returns v0 = 0. Otherwise clamp the float to [0, float at 0x08CB60B0]
// (the upper bound first: a NaN fails `x < bound` and becomes the bound), scale it by the float at 0x08CB60B4,
// truncate toward zero and hand it to 0x08AD8CB0(object + 0x3C, 10, value). v0 = that call's result.
// Branches: the null lookup; the three clamp outcomes (below zero, inside, not below the upper bound). The
// `mov.s f1, f0` in the bc1fl delay slot runs only when the branch is taken, so it is the "x >= bound" answer;
// the compare's answer is not re-read where the branch was taken.
GT_FUNCTION(0x08AE074Cu, func_08AE074C, Word, (Game &game, u32 index, u32, u32, u32, u32, u32, u32, u32, float input)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08ADDF88> object = get_available_entry(game, index, text_08C91180);
    if (object == 0u) return object;
    const float upper = g_upper_bound;
    float value = 0.0f;
    if (!(input < upper)) {  // bc1fl taken: f1 = the upper bound in its delay slot
        value = upper;
    } else if (input < 0.0f) {  // f1 was 0.0f (0x44800800 mtc1)
        value = 0.0f;
    } else {
        value = input;  // the asm's remaining `x < upper ? x : upper`; x < upper holds here
    }
    const float scaled = hot::psp_mul(value, g_value_scaling_factor);
    const u32 count = static_cast<u32>(trunc_w_s(scaled));
    return set_sound_parameter(game, address_of(object->sound_parameters[0u].f0), 0xAu, count);
}

} // namespace gt::game
