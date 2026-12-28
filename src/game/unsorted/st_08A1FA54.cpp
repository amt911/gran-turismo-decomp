// Structured rewrites of functions from 08A1FA54 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08A1.hpp"
#include "gt/types/08A2.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A1FA54 {

using namespace gt::game::structured;

namespace {

// Drops the script string whose characters start at `text` (header at text - 0xC); the shared empty string is left alone.
static void release_text_r344(Runtime &rt, AllegrexContext &ctx, u32 text, u32 allocator) {
    const u32 block = text - 0xCu;
    give(ctx, 0x08D74FD0u);
    if (block == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {block, allocator});
}

} // namespace

} // namespace st_08A1FA54
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A1FA54;

// Script native (result, argc, argv): stores into `result` the text of argv[0], taken as a 64-bit value (virtual +0x40) when
// 0x08A76F20 accepts its type, else as a sign-extended 32-bit one (virtual +0x3C).
GT_FUNCTION(0x08A1FA54u, MAX_LAPTIME1000_GetDateTimeStringShort, Void, (Game &game, u32 result, s32 argc, Ptr<Object_08A1FA54_2> argv)) {
    GuestResult both{};
    Frame frame(game, 0xA0u);
    if (argc <= 0) return;
    const u32 first = argv->f0;
    if (first == 0u) gt_core_null_object_check(game);
    const u32 type = func_08A82A5C(game);
    const u32 is_long = gt_game_isInstanceOf(game, first, type);
    const u32 object = argv->f0;
    if (object == 0u) gt_core_null_object_check(game);
    u32 low = 0u;
    u32 high = 0u;
    if (is_long != 0u) {
        low = (both = call_virtual(game, object, 0x40u, {object})).v0;
        high = both.v1;
    } else {
        low = call_virtual(game, object, 0x3Cu, {object}).v0;
        high = static_cast<u32>(signed_of(low) >> 31);
    }
    func_08ABE778(game, low, high, frame.at(0xCu), 0x80u);
    func_08B85EB8(game, frame.at(4u), frame.at(0xCu), frame.at(1u));
    func_08A6D2D4(game, frame.at(8u), frame.at(4u));
    if (result != frame.at(8u)) gt_core_holder_reset(game, result, word(game, frame.at(8u)));
    gt_core_holder_destroy(game, frame.at(8u));
    release_text_r344(game.rt, game.ctx, word(game, frame.at(4u)), frame.at(0u));
}

// Script native (result, argc, argv): stores into `result` the float of argv[0] (virtual +0x54), passed through 0x08B48F54
// and rounded to an integer value.
GT_FUNCTION(0x08A25C7Cu, MUnit_GetTorqueForDisplay, Void, (Game &game, u32 destination, s32 count, Ptr<Object_08A25C7C_2> list)) {
    Frame frame(game, 0x20u);
    if (count <= 0) return;
    const Ptr<Object_08A25C7C_object> object = list->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const float value = call_pointer(game, object->f0->f54, {object}).f0;
    const float scaled = UnitSystem_get_torque_for_display(game, 0x08D6950Cu, value);
    const u32 whole = static_cast<u32>(gt::trunc_word(scaled + 0.5f));
    adhoc_new_integer_object(game, frame.at(0u), whole);
    if (destination != frame.at(0u)) gt_core_holder_reset(game, destination, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

// Script native (result, argc, argv): formats the float of argv[0] (virtual +0x54), converted by the unit object 0x08D6950C
// when set, in tenths with that unit's suffix, and stores the string into `result`.
GT_FUNCTION(0x08A265F8u, MUnit_GetVelocityString, Void, (Game &game, u32 destination, s32 count, Ptr<Object_08A265F8_2> handle_slot)) {
    Frame frame(game, 0xC0u);
    if (count <= 0) return;
    const u32 object = handle_slot->f0;
    if (object == 0u) gt_core_null_object_check(game);
    float value = call_slot(game, object, 0x54u, {object}).f0;
    constexpr u32 kUnit = 0x08D6950Cu;
    const u32 unit = word(game, kUnit);
    if (unit != 0u) value = UnitSystem_get_velocity_for_display(game, kUnit, value * float_of(0x3E8E38E4u));
    const u32 suffix = UnitSystem_get_unit_of_velocity(game, kUnit);
    const u32 tenths = static_cast<u32>(gt::trunc_word(value * 10.0f + 0.5f));
    const u32 converted = frame.at(4u);
    const u32 holder = frame.at(8u);
    const u32 text = frame.at(0xCu);
    gt_libc_sprintf(game, text, 0x08CAB284u, tenths, suffix);
    func_08B85EB8(game, converted, text, frame.at(1u));
    func_08A6D2D4(game, holder, converted);
    if (destination != holder) gt_core_holder_reset(game, destination, word(game, holder));
    gt_core_holder_destroy(game, holder);
    release_text_r344(game.rt, game.ctx, word(game, converted), frame.at(0u));
}

// Tail call to 0x08A3A4CC with the member at +0x1C of `self` and a float of 0, after checking the member is not null.
GT_FUNCTION(0x08A35088u, func_08A35088, Void, (Game &game, Ptr<Object_08A34DBC> self)) {
    Ptr<Object_08A3A480> member = 0u;
    {
        Frame frame(game, 0x10u);
        member = self->f14.f8;
        if (member == 0u) gt_core_null_object_check(game);
    }
    func_08A3A4CC(game, member, 0.0f);
}

// (-, name, count, holder): looks `name` up into a temporary; with a positive count passes the value found and the text of the
// object in *holder (virtual +0xC) to 0x08A35160, else passes the value found with the string 0x08CAD024.
GT_FUNCTION(0x08A3676Cu, MSound_load, Word, (Game &game, u32, u32 name, s32 count, Ptr<Object_08A3676C_3> holder)) {
    Frame frame(game, 0x40u);
    func_08A354EC(game, frame.at(0xCu), name);
    if (count > 0) {
        const u32 object = holder->f0;
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0xCu, {frame.at(0x10u), object});
        func_08A354EC(game, frame.at(8u), name);
        const Ptr<Object_08A34DBC> found = word(game, frame.at(8u));
        u32 text = word(game, frame.at(0x10u));
        if (found == 0u) {
            gt_core_null_object_check(game);
            text = word(game, frame.at(0x10u));
        }
        func_08A35160(game, found, text);
        gt_core_holder_destroy(game, frame.at(8u));
        release_text_r344(game.rt, game.ctx, word(game, frame.at(0x10u)), frame.at(0u));
    } else {
        func_08A354EC(game, frame.at(4u), name);
        const Ptr<Object_08A34DBC> found = word(game, frame.at(4u));
        if (found == 0u) gt_core_null_object_check(game);
        func_08A35160(game, found, 0x08CAD024u);
        gt_core_holder_destroy(game, frame.at(4u));
    }
    return gt_core_holder_destroy(game, frame.at(0xCu));
}

// (flag): a non-zero low byte clears the global 0x08CF6750; zero creates the 0x9DC-byte object held there if missing. Returns the global.
GT_FUNCTION(0x08A37DD0u, func_08A37DD0, Word, (Game &game, u32 a0)) {
    const u32 flag = a0 & 0xFFu;
    Frame frame(game, 0x10u);
    if (flag != 0u) {
        put(game, 0x08CF6750u, 0u);
    } else if (word(game, 0x08CF6750u) == 0u) {
        const Ptr<Object_08A37D58> object = func_08A5BC20(game, 0x9DCu, 4u);
        func_08A37D94(game, object);
        put(game, 0x08CF6750u, object);
    }
    return word(game, 0x08CF6750u);
}

} // namespace gt::game
