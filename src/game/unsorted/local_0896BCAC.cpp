// Functions that share the helpers of this file.
#include "gt/globals/08CB9.hpp"
#include "gt/globals/08CCA.hpp"
#include "gt/globals/08CCB.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 ins(u32 base, u32 value, unsigned position, unsigned size) {
    const u32 low = size >= 32u ? 0xFFFFFFFFu : ((1u << size) - 1u);
    const u32 mask = low << position;
    return (base & ~mask) | ((value << position) & mask);
}

} // namespace

// 0x0896BCAC: constructor — vtable, a 128.0f pair at +0x78, a name/descriptor call, a wide flag word at +0xE0 and the float
// block at +0xA4..+0xDC; v0 is the +0xE0 word.
GT_FUNCTION(0x0896BCACu, mWidget_construct, Word, (Game &game, Ptr<mWidget> self)) {
    GT_FRAME(0x10u);
    mNode_construct(game, pointer_cast<mNode>(self));
    self->f0 = methods_08CB92F8;
    self->f38 = methods_08CB9530;
    self->height = 128.0f;
    self->width = 128.0f;
    self->y = 0u;
    self->x = 0u;
    self->f80 = 0u;
    Class_08CCEF10_construct_2(game, address_of(self->f84), pointer_cast<Object_08808D54>(self));
    func_0897D9C0(game, address_of(self->fA0), &g_08CF6ED8);
    u32 flags = ins(self->fE0, 0u, 0u, 14u);
    flags |= 0x4000u;
    flags = ins(flags, 0u, 15u, 1u);
    flags |= 0x10000u;
    flags = ins(flags, 0u, 17u, 4u);
    flags = ins(flags, 2u, 21u, 2u);
    flags = ins(flags, 0u, 23u, 1u);
    flags |= 0x1000000u;
    flags = ins(flags, 0u, 25u, 1u);
    flags |= 0x04000000u;
    flags |= 0x8000000u;
    flags |= 0x10000000u;
    flags |= 0x20000000u;
    flags |= 0x40000000u;
    flags |= 0x80000000u;
    const u32 control = ins(self->fE4, 0u, 0u, 9u);
    self->fE4 = control;
    self->opacity = 1.0f;
    self->tooltip_key = &g_08D74FDC;
    self->cursor_align_y = 0.5f;
    self->cursor_angle = -22.5f;
    self->fE0 = flags;
    self->center_x = 0.5f;
    self->center_y = 0.5f;
    put(game, self + 0xACu, 0u);
    self->skew_y = 0u;
    self->scale_x = 1.0f;
    self->scale_y = 1.0f;
    self->translate_x = 0u;
    self->fC0 = 0u;
    self->rotate = 0u;
    self->fD0 = 0u;
    self->cursor_align_x = 0.5f;
    return flags;
}

// 0x08983CE8: fills the graphics state object at 0x08CF68E8 from a0 (position, four sub-matrices, flag bits) and hands it to
// three submit calls; v0 ends as the flag word at state+0x58 with bit 16 set from a0+0xA9.
GT_FUNCTION(0x08983CE8u, draw_styled_text, Word, (Game &game, Ptr<Object_08983CE8> self, u32 arg1, u32 arg2, float in12, float in13, float in14, float in15)) {
    GT_FRAME(0x30u);
    const float high_x = in13 + in15;
    const float high_y = in12 + in14;
    const Ptr<Object_08A4CDD8> state = g_08CF68E8;
    select_entry_with_scale(game, state, self->f30);
    state->f20 = self->fBC;
    state->f24 = self->fC0;
    state->f5C = self->f48;
    const u32 first = pack_color_scaled_alpha(game, self + 0x50u, 1.0f);
    state->f40 = first;
    state->f60 = self->f70;
    const u32 second = pack_color_scaled_alpha(game, self + 0x80u, 1.0f);
    state->f44 = second;
    state->f68 = self->fA0;
    state->f64 = self->fA4;
    u32 flags = state->f58;
    flags = ins(flags, self->f34, 10u, 1u);
    state->f58 = flags;
    flags = ins(flags, self->f35, 11u, 1u);
    state->f58 = flags;
    flags = ins(flags, self->f39, 14u, 1u);
    state->f58 = flags;
    flags = ins(flags, self->f36, 9u, 1u);
    state->f58 = flags;
    const u32 third = pack_color_scaled_alpha(game, self + 0x10u, 1.0f);
    state->f3C = third;
    flags = ins(state->f58, self->fA8, 12u, 1u);
    state->f58 = flags;
    state->f50 = high_y;
    state->f54 = high_x;
    state->f48 = in12;
    state->f4C = in13;
    func_08A4CF58(game, state, 1u);
    const u32 slot = get_table_entry_or_default(game, state, arg2);
    put8(game, state + 0x58u, slot);
    const u32 bits = state->f58 | 0x100u;
    state->f58 = bits;
    lay_out_text(game, state, arg1, 0u, 0u, 0u);
    const u32 result = ins(state->f58, self->fA9, 16u, 1u);
    state->f58 = result;
    return result;
}

// 0x0899DBA8: constructor — vtable, a flag word at +0x13C, float setup, four sub-objects and a two-float stack pair; v0 is
// the +0x110 word it stores last.
GT_FUNCTION(0x0899DBA8u, mScaleBar_construct_2, Word, (Game &game, Ptr<mScaleBar> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    construct_box_base(game, pointer_cast<mBox>(self));
    const u32 flags = ins(self->f13C | 3u, 0u, 2u, 5u);
    self->f0 = methods_08CCB5F8;
    self->f38 = methods_08CCB850;
    self->f13C = flags;
    self->f130 = 100.0f;
    self->f134 = 1.0f;
    self->f120 = 0.0f;
    self->f124 = 0.0f;
    self->f128 = 100.0f;
    self->f12C = 0.0f;
    self->f138 = 0.0f;
    self->f140.f0 = std::bit_cast<u32>(0.0f);
    self->f140.f4 = std::bit_cast<u32>(0.0f);
    self->f140.f8 = 0.0f;
    self->f150 = 0.0f;
    self->f14C = 0.0f;
    self->f154 = 0u;
    self->f158 = 0u;
    self->f15C = 0u;
    Holder_make_empty(game, self + 0x160u);
    Holder_make_empty(game, self + 0x164u);
    Holder_make_empty(game, self + 0x168u);
    Holder_make_empty(game, self + 0x16Cu);
    local_4 = 256.0f;
    local_0 = 24.0f;
    set_bounds_2(game, pointer_cast<Object_08808D54>(self), 0u, 0u, &local_4, &local_0);
    const u32 mode = ins(self->f110, 0u, 0u, 1u);
    self->f110 = mode;
    self->fE0 |= 0x20000u;
    return mode;
}

// 0x089B6584: constructor — vtable, four zeroed sub-objects, a byte flag block at +0x138 and a two-float stack pair;
// v0 is the +0x110 word it stores last.
GT_FUNCTION(0x089B6584u, mOptionMenu_construct_2, Word, (Game &game, Ptr<Object_0896F9DC> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    const Ptr<Object_08B2068C> flags = self + 0x138u;
    construct_box_base(game, pointer_cast<mBox>(self));
    self->f0 = methods_08CCAC10;
    self->f38 = methods_08CCAE6C;
    self->f120 = 0u;
    self->f124 = 0u;
    self->f128 = 0u;
    Holder_make_empty(game, self + 0x12Cu);
    Holder_make_empty(game, self + 0x130u);
    Holder_make_empty(game, self + 0x134u);
    flags->f8 = 1u;
    flags->fC = 1u;
    flags->f4 = 0u;
    flags->fD = 0u;
    put(game, self + 0x138u, 0u);
    put(game, self + 0x148u, 0u);
    put(game, self + 0x148u + 0x8u, 0u);
    put(game, self + 0x148u + 0x4u, 0u);
    self->f168.f0 = 0u;
    put8(game, self + 0x15Au, 1u);
    put(game, self + 0x154u, 0u);
    put8(game, self + 0x158u, 0u);
    put8(game, self + 0x159u, 0u);
    put(game, self + 0x15Cu, 0u);
    put(game, self + 0x160u, 0u);
    self->f164 = 0.0f;
    self->f168.f8 = 0.0f;
    self->f168.f4 = 0u;
    self->f174 = 0.0f;
    local_4 = 128.0f;
    local_0 = 24.0f;
    set_bounds_2(game, pointer_cast<Object_08808D54>(self), 0u, 0u, &local_4, &local_0);
    const u32 mode = ins(self->f110, 0u, 0u, 1u);
    self->f110 = mode;
    self->fE0 |= 0x20000u;
    flags->fC = 0u;
    return mode;
}

} // namespace gt::game
