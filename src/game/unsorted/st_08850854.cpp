// Structured rewrites of functions from 08850854 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C9D.hpp"
#include "gt/types/0885.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08850854 {

using namespace gt::game::structured;

namespace {

// The script value made from `source`: 0x088547C4 puts it in the holder at `slot`, 0x08854678 takes what the caller needs
// from it, and the holder is destroyed again.
static u32 converted_value_017(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 source) {
    call(rt, ctx, 0x088547C4u, {slot, source});
    const u32 holder = word(rt, slot);
    if (holder == 0u) call(rt, ctx, guest::null_object_check, {text_08C9D3BC});
    const u32 converted = call(rt, ctx, 0x08854678u, {holder});
    call(rt, ctx, guest::holder_destroy, {slot});
    return converted;
}

} // namespace

} // namespace st_08850854
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08850854;

// Script accessor of one integer field of a block, `field` bytes into it and 1 or 2 bytes wide. Arguments: the output
// holder, the source of the block, a flag (> 0 writes) and the holder of the new value.
static u32 block_attribute_017(Game &game, u32 output, u32 source, u32 count, u32 new_value_holder, u32 field, bool halfword) {
    u32 returned = 0u;
    const bool writing = signed_of(count) > 0;
    GT_FRAME(0x20u);
    if (writing) {
        const u32 converted = converted_value_017(game.rt, game.ctx, frame.at(8u), source);
        const u32 block = CarParameter_selected_block_address(game, converted);
        const u32 new_value = word(game, new_value_holder);
        if (new_value == 0u) gt_core_null_object_check(game);
        const u32 value = call_virtual(game, new_value, 0x3Cu, {new_value}).v0; returned = value;
        if (halfword) {
            put16(game, block + field, value);
        } else {
            put8(game, block + field, value);
        }
        return returned;
    }
    const u32 converted = converted_value_017(game.rt, game.ctx, frame.at(4u), source);
    const u32 block = get_selected_parameter_block(game, converted);
    const u32 value = halfword ? u16_at(game, block + field) : u8_at(game, block + field);
    GT_LOCAL(u32, result, 0u);
    adhoc_new_integer_object(game, address_of(result), value);
    const u32 object = result;
    if (output != address_of(result)) gt_core_holder_reset(game, output, object);
    return gt_core_holder_destroy(game, &result);
}

// When the third argument is positive, feeds the block made from a1 and two values of the object held at a3 (virtual
// +0xDC and +0xD8) to 0x088A6ABC, and stores the integer result in the holder at a0.
GT_FUNCTION(0x08850854u, adhoc_init_04B808_isApplicable, Void, (Game &game, u32 output, u32 source, s32 count, Ptr<Object_08850854_3> object_holder)) {
    GT_FRAME(0x30u);
    if (count <= 0) return;
    const Ptr<Object_088A6ABC> converted = converted_value_017(game.rt, game.ctx, frame.at(4u), source);
    const u32 first_object = object_holder->f0;
    if (first_object == 0u) gt_core_null_object_check(game);
    const Ptr<u32> first = call_virtual(game, first_object, 0xDCu, {first_object, 0u}).v0;
    const u32 second_object = object_holder->f0;
    if (second_object == 0u) gt_core_null_object_check(game);
    const u32 second = call_virtual(game, second_object, 0xD8u, {second_object}).v0;
    const u32 number = is_saved_data_applicable(game, converted, first, second);
    GT_LOCAL(u32, result, 0u);
    adhoc_new_integer_object(game, address_of(result), number);
    const u32 value = result;
    if (output != address_of(result)) gt_core_holder_reset(game, output, value);
    gt_core_holder_destroy(game, &result);
}

// Combines the blocks made from a1 and a3 with 0x088A78B4 and stores the integer result in the holder at a0.
GT_FUNCTION(0x08851670u, adhoc_init_04B808_equalSettings, Word, (Game &game, u32 output, u32 first_source, u32, u32 second_source)) {
    GT_FRAME(0x30u);
    const Ptr<Object_088A78B4> first = converted_value_017(game.rt, game.ctx, frame.at(8u), first_source);
    const Ptr<Object_088A78B4_1> second = converted_value_017(game.rt, game.ctx, frame.at(4u), second_source);
    const u32 combined = compare_settings_records(game, first, second);
    GT_LOCAL(u32, result, 0u);
    adhoc_new_integer_object(game, address_of(result), combined);
    if (output != address_of(result)) gt_core_holder_reset(game, output, result);
    return gt_core_holder_destroy(game, &result);
}

// Reads or writes the byte at +0x142 of a block: a0 output, a1 block source, count > 0 writes, a3 new value's holder.
GT_FUNCTION(0x08852188u, mCarParameter_RearDamperF1B, Word, (Game &game, u32 output, u32 source, u32 count, u32 new_value_holder)) {
    return block_attribute_017(game, output, source, count, new_value_holder, 0x142u, false);
}

// Reads or writes the byte at +0x12A of a block: a0 output, a1 block source, count > 0 writes, a3 new value's holder.
GT_FUNCTION(0x08852DB8u, mCarParameter_RearCl, Word, (Game &game, u32 output, u32 source, u32 count, u32 new_value_holder)) {
    return block_attribute_017(game, output, source, count, new_value_holder, 0x12Au, false);
}

// Reads or writes the halfword at +0x10E of a block: a0 output, a1 block source, count > 0 writes, a3 new value's holder.
GT_FUNCTION(0x088531C8u, mCarParameter_Gear3rd, Word, (Game &game, u32 output, u32 source, u32 count, u32 new_value_holder)) {
    return block_attribute_017(game, output, source, count, new_value_holder, 0x10Eu, true);
}

// Reads or writes the halfword at +0x110 of a block: a0 output, a1 block source, count > 0 writes, a3 new value's holder.
GT_FUNCTION(0x088532CCu, mCarParameter_Gear4th, Word, (Game &game, u32 output, u32 source, u32 count, u32 new_value_holder)) {
    return block_attribute_017(game, output, source, count, new_value_holder, 0x110u, true);
}

// Reads or writes the halfword at +0x112 of a block: a0 output, a1 block source, count > 0 writes, a3 new value's holder.
GT_FUNCTION(0x088533D0u, mCarParameter_Gear5th, Word, (Game &game, u32 output, u32 source, u32 count, u32 new_value_holder)) {
    return block_attribute_017(game, output, source, count, new_value_holder, 0x112u, true);
}

// Reads or writes the halfword at +0x11E of a block: a0 output, a1 block source, count > 0 writes, a3 new value's holder.
GT_FUNCTION(0x088539E8u, mCarParameter_Gear11th, Word, (Game &game, u32 output, u32 source, u32 count, u32 new_value_holder)) {
    return block_attribute_017(game, output, source, count, new_value_holder, 0x11Eu, true);
}

// Reads or writes the byte at +0x155 of a block: a0 output, a1 block source, count > 0 writes, a3 new value's holder.
GT_FUNCTION(0x08853BF0u, mCarParameter_steerLimit, Word, (Game &game, u32 output, u32 source, u32 count, u32 new_value_holder)) {
    return block_attribute_017(game, output, source, count, new_value_holder, 0x155u, false);
}

// Reads or writes the byte at +0x161 of a block: a0 output, a1 block source, count > 0 writes, a3 new value's holder.
GT_FUNCTION(0x08853CF4u, mCarParameter_FrontBrakeBalanceLevel, Word, (Game &game, u32 output, u32 source, u32 count, u32 new_value_holder)) {
    return block_attribute_017(game, output, source, count, new_value_holder, 0x161u, false);
}

} // namespace gt::game
