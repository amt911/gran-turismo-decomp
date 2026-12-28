// CarDriverParameter: the engine side and the natives of MCarDriverParameter, how one car is driven —
// human or AI, the driver aids, the AI level (layout and evidence: include/gt/game/car_driver_parameter.hpp;
// names from GT's registration, config/symbol_addrs.txt).
//
// Engine functions take the CarDriverParameterHandle (the engine object the script wraps) in a0 and work on
// the data its first word points to. Attribute accessors are named after the attribute (`manual` reads,
// `set_manual` writes); the rest after the method whose native calls them. Registered functions replace the
// recompiled originals; the ones commented out at the end were not compared in any fast, dense or full run
// of the PR, so the gate can't verify them.
//
// Modding: the driver aids and the AI level a car gets are decided here; a mod that wants, say, every
// driver to have the traction-control aid, or a different AI range, changes the setters (set_assist_tcs,
// set_ai_level). Keep the original behaviour for the differential gate and make such changes opt-in.
#include "gt/types/0889.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/car_driver_parameter.hpp"
#include "gt/game/natives.hpp"


namespace gt::game {

using namespace structured;

namespace {

using ::gt::guest::View;
using namespace gt::game::natives;

// The data of the handle in `self`.
View<CarDriverParameterData> data_of(Game &game, u32 self) {
    return *View<CarDriverParameterHandle>(game.rt.memory(), self).data();
}

// A flag's getter answers whether the byte is set, negative bytes included.
u32 nonzero(s8 value) { return value != 0 ? 1u : 0u; }
u32 sign_extended(s8 value) { return static_cast<u32>(static_cast<s32>(value)); }

// A percentage as GT stores it: clamped to 0..100, plus one.
u8 percent_plus_one(u32 value) {
    const auto percent = static_cast<s32>(value);
    const u32 clamped =
        percent > 100 ? 100u : percent < 0 ? 0u : static_cast<u32>(static_cast<s32>(static_cast<s8>(percent)));
    return static_cast<u8>(clamped + 1u);
}

// The engine object of `self`, with the holder in the caller's frame, dropped before returning.
u32 core_of_self(Game &game, u32 self, u32 holder) {
    func_0884D660(game, holder, self);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 core = func_0884D3D8(game, object);
    (void)gt_core_holder_destroy(game, holder);
    return core;
}

// Argument `index` as a whole number, with the null check of the original.
u32 checked_int_argument(Game &game, u32 arguments, u32 index) {
    const u32 object = word(game, arguments + 4u * index);
    if (object == 0u) gt_core_null_object_check(game);
    return to_int(game, object);
}

} // namespace

// set_manual(value): stores the manual flag byte.
GT_FUNCTION(0x08896FD0u, CarDriverParameter_set_manual, Void, (Game &game, u32 self, u32 value)) {
    data_of(game, self).manual() = static_cast<s8>(value);
}

// manual(): whether the manual flag byte is set.
GT_FUNCTION(0x08896FC0u, CarDriverParameter_manual, Word, (Game &game, u32 self)) {
    return nonzero(data_of(game, self).manual());
}

// set_assist_tcs(value): stores the traction-control flag byte.
GT_FUNCTION(0x08896FECu, CarDriverParameter_set_assist_tcs, Void, (Game &game, u32 self, u32 value)) {
    data_of(game, self).assist_tcs() = static_cast<s8>(value);
}

// set_assist_asm(value): stores the ASM flag byte.
GT_FUNCTION(0x08897008u, CarDriverParameter_set_assist_asm, Void, (Game &game, u32 self, u32 value)) {
    data_of(game, self).assist_asm() = static_cast<s8>(value);
}

// assist_asm(): whether the ASM flag byte is set.
GT_FUNCTION(0x08896FF8u, CarDriverParameter_assist_asm, Word, (Game &game, u32 self)) {
    return nonzero(data_of(game, self).assist_asm());
}

// set_active_steering(value): stores the active-steering flag byte.
GT_FUNCTION(0x08897054u, CarDriverParameter_set_active_steering, Void, (Game &game, u32 self, u32 value)) {
    data_of(game, self).active_steering() = static_cast<s8>(value);
}

// active_steering(): the sign-extended active-steering byte.
GT_FUNCTION(0x08897048u, CarDriverParameter_active_steering, Word, (Game &game, u32 self)) {
    return sign_extended(data_of(game, self).active_steering());
}

// set_physics_pro(value): stores the physics-pro flag byte.
GT_FUNCTION(0x08897024u, CarDriverParameter_set_physics_pro, Void, (Game &game, u32 self, u32 value)) {
    data_of(game, self).physics_pro() = static_cast<s8>(value);
}

// physics_pro(): whether the physics-pro flag byte is set.
GT_FUNCTION(0x08897014u, CarDriverParameter_physics_pro, Word, (Game &game, u32 self)) {
    return nonzero(data_of(game, self).physics_pro());
}

// set_type(value): stores the type and leaves the data address in v0.
GT_FUNCTION(0x08897574u, CarDriverParameter_set_type, Word, (Game &game, u32 self, u32 value)) {
    const View<CarDriverParameterData> data = data_of(game, self);
    data.type() = value;
    return data.address();
}

// type(): the driver type.
GT_FUNCTION(0x088977D4u, CarDriverParameter_type, Word, (Game &game, Ptr<Object_0885C1D0_3> self)) {
    return data_of(game, self).type();
}

// set_ai_level(value): the percentage clamped to 0..100, plus one.
GT_FUNCTION(0x08897290u, CarDriverParameter_set_ai_level, Void, (Game &game, u32 self, u32 value)) {
    data_of(game, self).ai_level() = percent_plus_one(value);
}

// is_human(): the type is 0.
GT_FUNCTION(0x08897788u, CarDriverParameter_is_human, Word, (Game &game, u32 self)) {
    return data_of(game, self).type() == 0u ? 1u : 0u;
}

// is_human with other constants: the type is 0.
GT_FUNCTION(0x088977C0u, func_088977C0, Word, (Game &game, u32 self)) {
    return data_of(game, self).type() == 0u ? 1u : 0u;
}

// set_player(number): the driver is human (type 0) with that number.
GT_FUNCTION(0x08897554u, CarDriverParameter_set_player, Void, (Game &game, u32 self, u32 value)) {
    const View<CarDriverParameterData> data = data_of(game, self);
    data.type() = 0u;
    data.unk_A0() = value;
}

// get_controller_port: the user number of a human driver, else -1.
GT_FUNCTION(0x0889779Cu, CarDriverParameter_get_controller_port, Word, (Game &game, u32 self)) {
    const View<CarDriverParameterData> data = data_of(game, self);
    return data.type() != 0u ? 0xFFFFFFFFu : data.unk_A0().value();
}

// set_default: clears the driver's settings (140 bytes), marks it as having no player (type -1), resets the AI
// bytes, then hands the data to func_08896D94.
GT_FUNCTION(0x0889793Cu, CarDriverParameter_set_default, Word, (Game &game, Ptr<Object_0889793C> self)) {
    const Ptr<Object_0889793C_block> block = self->f0;
    Frame frame(game, 0x10u);
    (void)gt_libc_memset(game, address_of(block->f0[0u]), 0u, 140u);
    (void)func_0894BEFC(game, address_of(block->f8C));
    const View<CarDriverParameterData> data(game.rt.memory(), block);
    data.type() = 0xFFFFFFFFu;
    data.unk_B0() = 0;
    data.unk_A0() = 0u;
    block->fB7 = 0u;
    block->fAC = 0u;
    block->fA4 = 0u;
    block->fA8 = 0u;
    for (u32 at = 0xB1u; at <= 0xB6u; ++at) block->f0[at] = 0u;
    frame.close();
    return func_08896D94(game, address_of(self->f8));
}

// isHuman() -> boolean.
GT_FUNCTION(0x0884D81Cu, MCarDriverParameter_isHuman, Void, (Game &game, u32 result, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 core = core_of_self(game, self, frame.at(0x4u));
    const u32 human = CarDriverParameter_is_human(game, core);
    return_bool(game, result, frame.at(0x0u), human);
}

// setAILevel(level), with at least one argument.
GT_FUNCTION(0x0884D77Cu, MCarDriverParameter_setAILevel, Void, (Game &game, u32, u32 self, u32 argc, Ptr<u32> argv)) {
    if (static_cast<s32>(argc) <= 0) return;
    Frame frame(game, 0x20u);
    const u32 core = core_of_self(game, self, frame.at(0x0u));
    const u32 level = checked_int_argument(game, argv, 0u);
    CarDriverParameter_set_ai_level(game, core, level);
}

// setPlayer(number), with at least one argument.
GT_FUNCTION(0x0884D950u, MCarDriverParameter_setPlayer, Void, (Game &game, u32, u32 self, u32 argc, Ptr<u32> argv)) {
    if (static_cast<s32>(argc) <= 0) return;
    Frame frame(game, 0x20u);
    const u32 core = core_of_self(game, self, frame.at(0x0u));
    const u32 number = checked_int_argument(game, argv, 0u);
    CarDriverParameter_set_player(game, core, number);
}

// setDefault().
GT_FUNCTION(0x0884D9F0u, MCarDriverParameter_setDefault, Void, (Game &game, u32, u32 self)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_0889793C> core = core_of_self(game, self, frame.at(0x0u));
    CarDriverParameter_set_default(game, core);
}

} // namespace gt::game
