// Functions that share the helpers of this file.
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

GT_FUNCTION(0x0880AE58u, func_0880AE58, Word, (Game &game, Ptr<Object_0880AE58> self)) {
    {
        Frame frame(game, 0x10u);
        self->f0 = 0x08CBA3A0u;
        self->f38 = 0x08CBA5D8u;
        release_held(game, self, 0xE8u);
    }
    return func_0896BC0C(game, pointer_cast<Object_0896BABC>(self));
}

GT_FUNCTION(0x0880F55Cu, func_0880F55C, Word, (Game &game, Ptr<Object_0880F55C> self)) {
    {
        Frame frame(game, 0x10u);
        self->f0 = 0x08CB97A8u;
        self->f38 = 0x08CB99E0u;
        release_held(game, self, 0xE8u);
    }
    return func_0896BC0C(game, pointer_cast<Object_0896BABC>(self));
}

GT_FUNCTION(0x0886FA90u, func_0886FA90, Word, (Game &game, Ptr<Object_0886FA90> self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CBF840u);
    release_held(game, self, 0xCu);
    put(game, self, 0x08CBF428u);
    return 0x08CBF428u;
}

GT_FUNCTION(0x0886FC3Cu, func_0886FC3C, Word, (Game &game, Ptr<Object_0886FA90> self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CBF868u);
    release_held(game, self, 0xCu);
    put(game, self, 0x08CBF428u);
    return 0x08CBF428u;
}

GT_FUNCTION(0x0886FDE8u, func_0886FDE8, Word, (Game &game, Ptr<Object_0886FA90> self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CBF890u);
    release_held(game, self, 0xCu);
    put(game, self, 0x08CBF428u);
    return 0x08CBF428u;
}

GT_FUNCTION(0x0886FF94u, func_0886FF94, Word, (Game &game, Ptr<Object_0886FA90> self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CBF8B8u);
    release_held(game, self, 0xCu);
    put(game, self, 0x08CBF428u);
    return 0x08CBF428u;
}

GT_FUNCTION(0x08870140u, func_08870140, Word, (Game &game, Ptr<Object_0886FA90> self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CBF8E0u);
    release_held(game, self, 0xCu);
    put(game, self, 0x08CBF428u);
    return 0x08CBF428u;
}

GT_FUNCTION(0x088716C4u, func_088716C4, Word, (Game &game, Ptr<Object_0886FA90> self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CBF9A0u);
    release_held(game, self, 0xCu);
    put(game, self, 0x08CBF428u);
    return 0x08CBF428u;
}

// func_0886FA90 with other constants:
GT_FUNCTION(0x0887AD14u, func_0887AD14, Word, (Game &game, Ptr<u32> self)) {
    Frame frame(game, 0x10u);
    *self = 0x08CBFDA8u;
    release_held(game, self, 0x4u);
    *self = 0x08CBFDE8u;
    return 0x08CBFDE8u;
}

GT_FUNCTION(0x0887C5DCu, func_0887C5DC, Word, (Game &game, Ptr<u32> self)) {
    Frame frame(game, 0x10u);
    *self = 0x08CBFE88u;
    release_held(game, self, 0x4u);
    *self = 0x08CBFEB0u;
    return 0x08CBFEB0u;
}

GT_FUNCTION(0x08880918u, func_08880918, Word, (Game &game, Ptr<Object_0886FA90> self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CC12A0u);
    release_held(game, self, 0xCu);
    put(game, self, 0x08CBF428u);
    return 0x08CBF428u;
}

// 0x08927AC0 (f12 = a scale): 0x08927120() answers an object; the float at 0x08C8A884 times the scale, truncated, is passed with the
// object to the virtual at +0x3C of the object's vtable (a tail call).
GT_FUNCTION(0x08927AC0u, func_08927AC0, Word, (Game &game, Ptr<Object_0891FC34_3> a0, float scale)) {
    u32 object;
    {
        Frame frame(game, 0x20u);
        object = func_08927120(game, a0);
    }
    const s32 amount = trunc_w_s(hot::psp_mul(float_at(game, 0x08C8A884u), scale));
    const u32 function = Ptr<Object_08927AC0_object>(object)->f0->f3C;
    return call_address(game, function, {object, static_cast<u32>(amount)}).v0;
}

// func_0886FA90 with other constants:
GT_FUNCTION(0x08BB9374u, func_08BB9374, Word, (Game &game, Ptr<Object_088F27F0> self)) {
    Frame frame(game, 0x10u);
    self->f0 = 0x08CC3BF8u;
    release_held(game, self, 0x8u);
    self->f0 = 0x08CBF518u;
    return 0x08CBF518u;
}

GT_FUNCTION(0x08BBB008u, func_08BBB008, Word, (Game &game, Ptr<Object_088F95A8> self)) {
    Frame frame(game, 0x10u);
    self->f0 = 0x08CC3F08u;
    release_held(game, self, 0x8u);
    self->f0 = 0x08CBF518u;
    return 0x08CBF518u;
}

} // namespace gt::game
