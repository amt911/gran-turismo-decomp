// CarParameter: the engine side of MCarParameter, the description of one car the Adhoc scripts pass
// around (layout and evidence: include/gt/game/car_parameter.hpp; design:
// docs/superpowers/specs/2026-10-13-named-subsystem-race-parameter-design.md).
//
// Every function takes the CarParameterHandle (the engine object the script wraps) in a0 and works on
// the CarParameterData its first word points to. Names are GT's: the script attribute or method whose
// handler calls the function (config/symbol_addrs.txt lists each address with that evidence). The ones
// that two or more handlers share, or whose role is only clear from the code, say so in their comment.
// Functions without a script name keep func_XXXXXXXX.
//
// Registered functions replace the recompiled originals in the game; the ones listed as not registered at
// the end aren't called by the pad routes, so the gate can't verify them, and they don't run.
//
// Modding: this is where a car's parameters are read and written; a mod that wants, say, every car to
// report another PP or weight can change the getters. Keep the original behaviour for the differential
// gate and make such changes opt-in.
#include "gt/types/088A.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/car_parameter.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

using ::gt::guest::View;

// The CarParameterData of the handle at `handle`.
static View<CarParameterData> data_of(Game &game, u32 handle) {
    return *View<CarParameterHandle>(game.rt.memory(), handle).data();
}

// The block the data selects with unk_08 (+0x08) (a signed byte: a negative index goes below the data).
static View<CarBlock> selected_block(const View<CarParameterData> &car) {
    return car.blocks(static_cast<u32>(static_cast<s32>(car.unk_08().value())));
}

static u32 sign_extended(std::int8_t value) { return static_cast<u32>(static_cast<s32>(value)); }

// setCarCode (0x08855990) calls both users of this after setting the code: each runs a function on block 0 and,
// when it answers non-zero, copy_record_bytes on blocks 1 and 2 with block 0. They differ only in the first
// function (dispatch_by_lookup_key / find_key_and_dispatch); what they do isn't established, so they keep their addresses.
template <class Test>
static u32 copy_to_other_blocks(Game &game, u32 handle, Test test) {
    GT_FRAME(0x20u);
    const u32 count = test(data_of(game, handle).blocks(0).address());
    if (count != 0u) {
        for (u32 i = 1u; i != CarParameterData::blocks_count; ++i) {
            const View<CarParameterData> car = data_of(game, handle);
            copy_record_bytes(game, car.blocks(i).address(), car.blocks(0).address());
        }
    }
    return count;
}

} // namespace

// Script attribute target (setter). Returns the data pointer.
GT_FUNCTION(0x088A5938u, CarParameter_set_target, Word, (Game &game, Ptr<Object_0881AFA0_1> handle, u32 target)) {
    const View<CarParameterData> car = data_of(game, handle);
    car.target() = static_cast<std::int8_t>(target);
    return car.address();
}

// target: the original's getter answers whether the byte is non-zero.
GT_FUNCTION(0x088A5928u, CarParameter_target, Word, (Game &game, Ptr<Object_088A5928> handle)) {
    return data_of(game, handle).target().value() != 0 ? 1u : 0u;
}

// Script attribute race_class_id (signed byte getter).
GT_FUNCTION(0x088A595Cu, CarParameter_race_class_id, Word, (Game &game, u32 handle)) {
    return sign_extended(data_of(game, handle).race_class_id().value());
}

// Script attribute quality_flag (big-endian setter). Returns the data pointer.
GT_FUNCTION(0x088A5974u, CarParameter_set_quality_flag, Word, (Game &game, u32 handle, u32 flag)) {
    const View<CarParameterData> car = data_of(game, handle);
    car.quality_flag() = flag;
    return car.address();
}

// color: hands the colour to set_color_index for each of the three blocks; returns what the last call gives.
GT_FUNCTION(0x088A599Cu, CarParameter_set_color, Word, (Game &game, u32 handle, u32 color)) {
    GT_FRAME(0x20u);
    u32 result = 0u;
    for (u32 i = 0u; i != CarParameterData::blocks_count; ++i) {
        result = set_color_index(game, data_of(game, handle).blocks(i).address(), color);
    }
    return result;
}

// color: read back from the selected block through func_08932790 (tail call).
GT_FUNCTION(0x088A6164u, CarParameter_color, Word, (Game &game, u32 handle)) {
    return func_08932790(game, selected_block(data_of(game, handle)).address());
}

// quicktune_tcs is kept as 11 - level (0 stays 0).
GT_FUNCTION(0x088A6F7Cu, CarParameter_set_quicktune_tcs, Void, (Game &game, u32 handle, u32 level)) {
    const View<CarBlock> block = selected_block(data_of(game, handle));
    block.quicktune_tcs() = static_cast<std::uint8_t>(level == 0u ? 0u : (11u - level) & 255u);
}

// quicktune_tcs of the selected block: the level is 11 - stored (0 stays 0).
GT_FUNCTION(0x088A63A0u, CarParameter_quicktune_tcs, Word, (Game &game, u32 handle)) {
    const u32 stored = selected_block(data_of(game, handle)).quicktune_tcs();
    return stored == 0u ? 0u : 11u - stored;
}

// getPowerScratch.
GT_FUNCTION(0x088A7608u, CarParameter_power_scratch, Word, (Game &game, u32 handle)) {
    return data_of(game, handle).power_scratch();
}

// getPower(handle, &value, &half): writes the float and the half of the selected spec.
GT_FUNCTION(0x088A5A48u, CarParameter_power, Void, (Game &game, u32 handle, Ptr<u32> value_out, Ptr<u32> half_out)) {
    *value_out = std::bit_cast<u32>(data_of(game, handle).spec()->power().value());
    *half_out = data_of(game, handle).spec()->unk_1B38();
}

// getPP and getGTPerformanceIndex (and getPP1000 through the script): the spec's PP.
GT_FUNCTION(0x088A5AE4u, CarParameter_pp, Float, (Game &game, u32 handle)) {
    return data_of(game, handle).spec()->pp();
}

// getColorMax.
GT_FUNCTION(0x088A6144u, CarParameter_color_max, Word, (Game &game, u32 handle)) {
    return func_0893273C(game, selected_block(data_of(game, handle)).address());
}

// getCarCode: the selected block's 64-bit car code (func_08932558, tail call). The other getters that
// show the car (getCarLabel) read it through here too.
GT_FUNCTION(0x088A5EE0u, CarParameter_car_code, DoubleWord, (Game &game, u32 handle)) {
    return func_08932558(game, selected_block(data_of(game, handle)).address());
}

// getTireCategories(handle, &front, &rear).
GT_FUNCTION(0x088A6414u, CarParameter_tire_categories, Void, (Game &game, u32 handle, Ptr<Object_088A6414_1> front_out, Ptr<Object_088A6414_2> rear_out)) {
    GT_FRAME(0x10u);
    front_out->front_tire_category = get_front_tire_category(game, selected_block(data_of(game, handle)).address());
    rear_out->rear_tire_category = get_rear_tire_category(game, selected_block(data_of(game, handle)).address());
}

// endPartsChange: forwards the data to release_and_clear_held_object (tail call).
GT_FUNCTION(0x088A5CD0u, CarParameter_end_parts_change, Void, (Game &game, u32 handle)) {
    release_and_clear_held_object(game, data_of(game, handle).address());
}

// endInfo: releases the spec (operator_delete) unless unk_4CC is set, and clears the member. Returns the flag on
// the early exit, the data pointer otherwise: a decompiled caller passes it on as its own result.
GT_FUNCTION(0x088A5A0Cu, CarParameter_end_info, Word, (Game &game, u32 handle)) {
    if (const u32 done = data_of(game, handle).unk_4CC(); done != 0u) return done;
    GT_FRAME(0x10u);
    operator_delete(game, static_cast<u32>(data_of(game, handle).spec()));
    const View<CarParameterData> car = data_of(game, handle);
    car.spec() = 0u;
    return car.address();
}

// deepCopy(handle, other): copy_from_3 on the two data pointers.
GT_FUNCTION(0x088A6C18u, CarParameter_deep_copy, Void, (Game &game, Ptr<Object_0881AFA0_1> handle, Ptr<Object_0881AFA0_1> other)) {
    GT_FRAME(0x10u);
    copy_from_3(game, handle->car_parameter[0u].f0, other->car_parameter[0u].f0);
}

// setChangeableParams(a, b): copy_record_returning_word(*a, *b) (tail call).
GT_FUNCTION(0x088A6C48u, CarParameter_set_changeable_params, Word, (Game &game, Ptr<Object_0881AFA0_1> first, Ptr<Object_0881AFA0_1> second)) {
    return copy_record_returning_word(game, first->car_parameter[0u].f0, second->car_parameter[0u].f0);
}

// set_changeable_params with another target: copy_game_information(*a, *b) (tail call).
GT_FUNCTION(0x08B08D48u, func_08B08D48, Void, (Game &game, Ptr<Object_08B08D48> first, Ptr<Object_08B08D48_1> second)) {
    copy_game_information(game, first->game_information, second->game_information);
}

// The selected block's address (what isCVT and isATOnly inspect through is_cvt / is_automatic_only).
GT_FUNCTION(0x088A6608u, CarParameter_selected_block_address, Word, (Game &game, u32 handle)) {
    return selected_block(data_of(game, handle)).address();
}

// setCarCode helper: dispatch_by_lookup_key on block 0 and, when non-zero, copies block 0 to blocks 1 and 2.
GT_FUNCTION(0x088A58A4u, set_car_code, Word, (Game &game, u32 handle, u32 extra, u32 first, u32 second)) {
    return copy_to_other_blocks(game, handle, [&](u32 block) { return dispatch_by_lookup_key(game, block, extra, first, second); });
}

// setCarCode helper: find_key_and_dispatch on block 0 and, when non-zero, copies block 0 to blocks 1 and 2.
GT_FUNCTION(0x088A5820u, set_car_code_2, Word, (Game &game, u32 handle, Ptr<Object_08838DA8_1> argument)) {
    return copy_to_other_blocks(game, handle, [&](u32 block) { return find_key_and_dispatch(game, block, argument); });
}

} // namespace gt::game
