// Functions that share the helpers of this file.
#include "gt/types/088B.hpp"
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
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 object = word(game, list);
    const u32 field = is_signed ? static_cast<u32>(s8_at(game, field_address)) : u8_at(game, field_address);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, object, slot, {object}).v0;
    adhoc_new_integer_object(game, address_of(local_0), field + value);
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

// owner: block = owner[0x24], object = owner[0x1C]. For each of block+0x58 / +0x5C above 5.0 calls the object's virtual slots
// 0x28 / 0x2C twice (with `argument`, then with the answer), keeping the second answer when not negative. Picks one by block
// byte 0x13 (1: slot 0x28, 2: slot 0x2C, else the first valid one, filtered by bytes 0x96 and 0x12), or -1.
GT_FUNCTION(0x088BBA00u, select_slot_by_thresholds, Word, (Game &game, u32 argument, Ptr<Object_088BBA00_1> owner)) {
    const Ptr<Object_088BB57C> block = owner->state;
    const Ptr<Object_088BBED4> object = owner->f1C;
    GT_FRAME(0x20u);
    s32 first = -1;
    if (5.0f < block->margin_a) {
        first = signed_of(call_virtual(game, object, 0x28u, {object, argument}).v0);
        const s32 again = signed_of(call_virtual(game, object, 0x28u, {object, static_cast<u32>(first)}).v0);
        if (again >= 0) first = again;
    }
    s32 second = -1;
    if (5.0f < block->margin_b) {
        second = signed_of(call_virtual(game, object, 0x2Cu, {object, argument}).v0);
        const s32 again = signed_of(call_virtual(game, object, 0x2Cu, {object, static_cast<u32>(second)}).v0);
        if (again >= 0) second = again;
    }
    const u32 kind = block->kind;
    if (kind == 1u) {
        if (first >= 0) return static_cast<u32>(first);
    } else {
        if (kind == 2u && second >= 0) return static_cast<u32>(second);
        if (first >= 0 && block->state_kind != 3 && block->action != 2u) return static_cast<u32>(first);
    }
    if (second < 0) return static_cast<u32>(-1);
    if (block->state_kind == 4) return static_cast<u32>(-1);
    if (block->action != 1u) return static_cast<u32>(second);
    return static_cast<u32>(-1);
}

// Stores in `destination` the signed byte at self+0x14 plus the result of virtual slot 0x34 of the first object in `list`.
GT_FUNCTION(0x08A9631Cu, add_argument, Word, (Game &game, Ptr<Object_08A9631C> self, u32 destination, u32, u32 list)) {
    return add_to_member(game, destination, list, 0x34u, self + 0x14u, true);
}

// Stores in `destination` the unsigned byte at self+0x14 plus the result of virtual slot 0x44 of the first object in `list`.
GT_FUNCTION(0x08AB1C0Cu, add_byte_field_to_list, Word, (Game &game, Ptr<Object_08AB1C0C> self, u32 destination, u32, u32 list)) {
    return add_to_member(game, destination, list, 0x44u, self + 0x14u, false);
}

} // namespace gt::game
