// Functions that share the helpers of this file.
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0892.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

GuestResult call_virtual_v1(Game &game, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(game, object);
    const u32 target = word(game, table + slot);
    low_word_before(game, table);
    const GuestResult result = call_address(game, target, arguments, {});
    return result;
}

} // namespace

// 0x08924B30 (a0 = this, a2, a3): a constructor. Base init 0x08925FE4(this), the vtable 0x08CC5FC0 at +0, ten sub-objects initialised
// by 0x089263EC (offsets 0x10, 0x3C, 0x68, 0x94, 0xC0, 0xEC, 0x118, 0x144, 0x174, 0x1A0) each followed by its vtable word, six
// records of 0x2C at +0x1E0 and +0x264 by 0x08926398, a2 / a3 at +8 / +0xC, 0x08926488 on four of the members, 0x08926514 on
// +0x118 / +0x174 with a table chosen by a3 == 2, then a virtual call (slot 8) on the six records; ends with +0x1D0..+0x1DC zeroed, v0 = this + 0x1D0.
GT_FUNCTION(0x08924B30u, construct_builder_chain_member, Void, (Game &game, Ptr<Object_08920E78_1> self, u32 value, Ptr<Object_0891FC34_3> arg_c, u32 arg_d)) {
    GT_FRAME(0x40u);
    func_08925FE4(game, pointer_cast<Object_08925FE4>(self), value);
    self->method_table = methods_08CC5FC0;
    constexpr u32 kPlain = methods_08CC61C0;
    constexpr u32 kAlt = methods_08CC6150;
    constexpr u32 kBase = methods_08CC6198;
    Class_08CC6130_construct_2(game, self + 0x10u);
    self->ground_x.method_table = kPlain;
    Class_08CC6130_construct_2(game, self + 0x3Cu);
    self->ground_y.method_table = kPlain;
    Class_08CC6130_construct_2(game, address_of(self->f68));
    self->f68.method_table = kPlain;
    Class_08CC6130_construct_2(game, address_of(self->f94));
    self->f94.method_table = kPlain;
    Class_08CC6130_construct_2(game, self + 0xC0u);
    self->pitch_slip.method_table = kPlain;
    Class_08CC6130_construct_2(game, self + 0xECu);
    self->yaw_slip.method_table = kPlain;
    Class_08CC6130_construct_2(game, self + 0x118u);
    self->pitch_engine.method_table = kBase;
    Class_08CC6130_construct_2(game, self + 0x144u);
    self->pitch_engine.extra_value.method_table = kAlt;
    Class_08CC6130_construct_2(game, self + 0x174u);
    self->yaw_engine.method_table = kBase;
    Class_08CC6130_construct_2(game, self + 0x1A0u);
    self->yaw_engine.extra_value.method_table = kAlt;
    for (u32 record = 0; record < 3u; ++record) Class_08CC6130_construct(game, address_of(self->filters[record]));
    for (u32 record = 0; record < 3u; ++record) Class_08CC6130_construct(game, address_of(self->filters[record + 3u]));
    self->f8 = arg_c;
    self->fC = arg_d;
    constexpr u32 kText = &g_08CDDC60;
    set_values_and_notify(game, self + 0x10u, kText, 1u);
    set_values_and_notify(game, self + 0x3Cu, kText, 1u);
    set_values_and_notify(game, self + 0xC0u, kText, 1u);
    set_values_and_notify(game, self + 0xECu, kText, 1u);
    const Ptr<Object_08926488_1> text_b = arg_d == 2u ? (&g_08CDDC18).address : (&g_08CDDC30).address;
    Class_08CC6198_set_values_and_reset_extra(game, address_of(self->pitch_engine), text_b, 1u);
    Class_08CC6198_set_values_and_reset_extra(game, address_of(self->yaw_engine), text_b, 1u);
    for (u32 record = 0; record < 3u; ++record) {
        const Ptr<Object_08926398> first = address_of(self->filters[record]);
        call_virtual_v1(game, first, 8u, {first, data_08CDDC00, 1u});
        const Ptr<Object_08926398> second = address_of(self->filters[record + 3u]);
        call_virtual_v1(game, second, 8u, {second, data_08CDDBE8, 1u});
    }
    const Ptr<Object_089248A8_result> block = address_of(self->f1D0);
    block->f0 = 0u;
    block->fC = 0u;
    block->f4 = 0u;
    block->f8 = 0u;
}

} // namespace gt::game
