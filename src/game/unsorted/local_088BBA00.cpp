// Functions that share the helpers of this file.
#include "gt/functions/088B.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Calls the virtual function at `slot` of the first object in `list`, adds its result to the field byte and stores the sum
// as a new integer object in `destination`. Returns what destroying the temporary holder returns.
u32 add_to_member(Game &game, u32 destination, u32 list, u32 slot, u32 field_address, bool is_signed) {
    Frame frame(game, 0x20u);
    const u32 object = word(game, list);
    const u32 field = is_signed ? static_cast<u32>(s8_at(game, field_address)) : u8_at(game, field_address);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, object, slot, {object}).v0;
    adhoc_new_integer_object(game, frame.at(0u), field + value);
    if (destination != frame.at(0u)) gt_core_holder_reset(game, destination, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

} // namespace

// owner: block = owner[0x24], object = owner[0x1C]. For each of block+0x58 / +0x5C above 5.0 calls the object's virtual slots
// 0x28 / 0x2C twice (with `argument`, then with the answer), keeping the second answer when not negative. Picks one by block
// byte 0x13 (1: slot 0x28, 2: slot 0x2C, else the first valid one, filtered by bytes 0x96 and 0x12), or -1.
GT_FUNCTION(0x088BBA00u, func_088BBA00, Word, (Game &game, u32 argument, u32 owner)) {
    const u32 block = word(game, owner + 0x24u);
    const u32 object = word(game, owner + 0x1Cu);
    Frame frame(game, 0x20u);
    s32 first = -1;
    if (5.0f < float_at(game, block + 0x58u)) {
        first = signed_of(call_virtual(game, object, 0x28u, {object, argument}).v0);
        const s32 again = signed_of(call_virtual(game, object, 0x28u, {object, static_cast<u32>(first)}).v0);
        if (again >= 0) first = again;
    }
    s32 second = -1;
    if (5.0f < float_at(game, block + 0x5Cu)) {
        second = signed_of(call_virtual(game, object, 0x2Cu, {object, argument}).v0);
        const s32 again = signed_of(call_virtual(game, object, 0x2Cu, {object, static_cast<u32>(second)}).v0);
        if (again >= 0) second = again;
    }
    const u32 kind = u8_at(game, block + 0x13u);
    if (kind == 1u) {
        if (first >= 0) return static_cast<u32>(first);
    } else {
        if (kind == 2u && second >= 0) return static_cast<u32>(second);
        if (first >= 0 && s8_at(game, block + 0x96u) != 3 && u8_at(game, block + 0x12u) != 2u) return static_cast<u32>(first);
    }
    if (second < 0) return static_cast<u32>(-1);
    if (s8_at(game, block + 0x96u) == 4) return static_cast<u32>(-1);
    if (u8_at(game, block + 0x12u) != 1u) return static_cast<u32>(second);
    return static_cast<u32>(-1);
}

// Stores in `destination` the signed byte at self+0x14 plus the result of virtual slot 0x34 of the first object in `list`.
GT_FUNCTION(0x08A9631Cu, func_08A9631C, Word, (Game &game, u32 self, u32 destination, u32, u32 list)) {
    return add_to_member(game, destination, list, 0x34u, self + 0x14u, true);
}

// Stores in `destination` the unsigned byte at self+0x14 plus the result of virtual slot 0x44 of the first object in `list`.
GT_FUNCTION(0x08AB1C0Cu, func_08AB1C0C, Word, (Game &game, u32 self, u32 destination, u32, u32 list)) {
    return add_to_member(game, destination, list, 0x44u, self + 0x14u, false);
}

} // namespace gt::game
