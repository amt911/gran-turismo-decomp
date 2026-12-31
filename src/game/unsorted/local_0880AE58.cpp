// Functions that share the helpers of this file.
#include "gt/globals/08C8A.hpp"
#include "gt/globals/08CB9.hpp"
#include "gt/globals/08CBA.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

void release_held(Game &game, u32 self, u32 offset) {
    const u32 held = word(game, self + offset + 4u);
    if (held == 0u) return;
    const u32 function = word(game, word(game, held));
    call_pointer(game, function, {held, word(game, self + offset)});
    put(game, self + offset + 4u, 0u);
    put(game, self + offset, 0u);
}

} // namespace

GT_FUNCTION(0x0880AE58u, mSpectatorDisplayFace_destroy_2, Word, (Game &game, Ptr<mSpectatorDisplayFace> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mSpectatorDisplayFace;
        self->second_method_table = methods_08CBA5D8;
        release_held(game, self, 0xE8u);
    }
    return mWidget_destroy_2(game, pointer_cast<mWidget>(self));
}

GT_FUNCTION(0x0880F55Cu, mRaceDisplayFace_destroy_2, Word, (Game &game, Ptr<mRaceDisplayFace> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mRaceDisplayFace;
        self->second_method_table = methods_08CB99E0;
        release_held(game, self, 0xE8u);
    }
    return mWidget_destroy_2(game, pointer_cast<mWidget>(self));
}

GT_FUNCTION(0x0886FA90u, func_0886FA90, Word, (Game &game, Ptr<Object_0886FA90> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CBF840;
    release_held(game, self, 0xCu);
    self->method_table = methods_08CBF428;
    return methods_08CBF428;
}

GT_FUNCTION(0x0886FC3Cu, func_0886FC3C, Word, (Game &game, Ptr<Object_0886FA90> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CBF868;
    release_held(game, self, 0xCu);
    self->method_table = methods_08CBF428;
    return methods_08CBF428;
}

GT_FUNCTION(0x0886FDE8u, func_0886FDE8, Word, (Game &game, Ptr<Object_0886FA90> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CBF890;
    release_held(game, self, 0xCu);
    self->method_table = methods_08CBF428;
    return methods_08CBF428;
}

GT_FUNCTION(0x0886FF94u, func_0886FF94, Word, (Game &game, Ptr<Object_0886FA90> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CBF8B8;
    release_held(game, self, 0xCu);
    self->method_table = methods_08CBF428;
    return methods_08CBF428;
}

GT_FUNCTION(0x08870140u, func_08870140, Word, (Game &game, Ptr<Object_0886FA90> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CBF8E0;
    release_held(game, self, 0xCu);
    self->method_table = methods_08CBF428;
    return methods_08CBF428;
}

GT_FUNCTION(0x088716C4u, func_088716C4, Word, (Game &game, Ptr<Object_0886FA90> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CBF9A0;
    release_held(game, self, 0xCu);
    self->method_table = methods_08CBF428;
    return methods_08CBF428;
}

// func_0886FA90 with other constants:
GT_FUNCTION(0x0887AD14u, func_0887AD14, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    *self = methods_08CBFDA8;
    release_held(game, self, 0x4u);
    *self = methods_08CBFDE8;
    return methods_08CBFDE8;
}

GT_FUNCTION(0x0887C5DCu, func_0887C5DC, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    *self = methods_08CBFE88;
    release_held(game, self, 0x4u);
    *self = methods_08CBFEB0;
    return methods_08CBFEB0;
}

GT_FUNCTION(0x08880918u, release_held_member_2, Word, (Game &game, Ptr<Object_0886FA90> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CC12A0;
    release_held(game, self, 0xCu);
    self->method_table = methods_08CBF428;
    return methods_08CBF428;
}

// 0x08927AC0 (f12 = a scale): 0x08927120() answers an object; the float at 0x08C8A884 times the scale, truncated, is passed with the
// object to the virtual at +0x3C of the object's vtable (a tail call).
GT_FUNCTION(0x08927AC0u, pass_scaled_amount_to_object, Word, (Game &game, Ptr<Object_0891FC34_3> self, float scale)) {
    u32 object;
    {
        GT_FRAME(0x20u);
        object = func_08927120(game, self);
    }
    const s32 amount = trunc_w_s(hot::psp_mul(g_global_scale, scale));
    const u32 function = Ptr<Object_08927AC0_object>(object)->f0->f3C;
    return call_address(game, function, {object, static_cast<u32>(amount)}).v0;
}

// func_0886FA90 with other constants:
GT_FUNCTION(0x08BB9374u, Class_08CC3BF8_destroy, Word, (Game &game, Ptr<Object_088F27F0> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CC3BF8;
    release_held(game, self, 0x8u);
    self->method_table = methods_08CBF518;
    return methods_08CBF518;
}

GT_FUNCTION(0x08BBB008u, Class_08CC3F08_destroy, Word, (Game &game, Ptr<Object_088F95A8> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CC3F08;
    release_held(game, self, 0x8u);
    self->method_table = methods_08CBF518;
    return methods_08CBF518;
}

} // namespace gt::game
