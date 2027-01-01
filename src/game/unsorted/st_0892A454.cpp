// Structured rewrites of functions from 0892A454 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0893.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// When self+0xB0 and self+0xB4 are both -1 returns -1; otherwise fills a stack record from that pair through
// 0x089363FC and 0x08936584 and returns the record's byte at +2.
GT_FUNCTION(0x089333A0u, get_record_third_byte, Word, (Game &game, Ptr<Object_089333A0> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_0880D054_2, local_0, 0u);
    const u32 field_b0 = self->key_low;
    if (field_b0 == 0xFFFFFFFFu && self->key_high == field_b0) {
        return 0xFFFFFFFFu;
    }
    const Ptr<Object_089364AC> handle = SpecDB_instance(game);
    const u32 low = self->key_low;  // both read again after the call
    const u32 high = self->key_high;
    load_record_by_key(game, handle, 0u, low, high, &local_0);
    return local_0.buffer[2];
}

// Fills the object a0 from the records of the 64-bit id (a2, a3) and of the id that first record names. Answers 0 when a
// lookup fails or one of the pairs at +0x18..+0x60 is all ones, else whether 0x0892ED70 accepts the object.
GT_FUNCTION(0x08935640u, load_setup_from_car_id, Word, (Game &game, Ptr<Object_0892C9F0> object, u32, u32 id_low, u32 id_high)) {
    // {offset in the object, offset in the second record}, in the order they are stored.
    static constexpr u32 kFields[][2] = {
        {0x1Cu, 0x04u}, {0x20u, 0x08u}, {0x24u, 0x0Cu}, {0x28u, 0x28u}, {0x2Cu, 0x2Cu}, {0x30u, 0x58u},
        {0x34u, 0x5Cu}, {0x38u, 0x48u}, {0x3Cu, 0x4Cu}, {0x40u, 0x50u}, {0x44u, 0x54u}, {0x48u, 0x10u},
        {0x4Cu, 0x14u}, {0x50u, 0xB8u}, {0x54u, 0xBCu}, {0x58u, 0xC0u}, {0x5Cu, 0xC4u}, {0x60u, 0xC8u},
        {0x64u, 0xCCu}, {0x68u, 0x40u}, {0x6Cu, 0x44u}, {0x70u, 0x38u}, {0x74u, 0x3Cu}, {0x78u, 0x30u},
        {0x7Cu, 0x34u}, {0x80u, 0x70u}, {0x84u, 0x74u}, {0x88u, 0x78u}, {0x8Cu, 0x7Cu}, {0x90u, 0x80u},
        {0x94u, 0x84u}, {0x98u, 0x88u}, {0x9Cu, 0x8Cu}, {0xA0u, 0x60u}, {0xA4u, 0x64u}, {0xA8u, 0x68u},
        {0xACu, 0x6Cu}, {0xB0u, 0xA8u}, {0xB4u, 0xACu}, {0xB8u, 0xA0u}, {0xBCu, 0xA4u}, {0xC0u, 0xB0u},
        {0xC4u, 0xB4u}, {0xC8u, 0x98u}, {0xCCu, 0x9Cu}, {0xD0u, 0x90u}, {0xD4u, 0x94u}, {0xD8u, 0x18u},
        {0xDCu, 0x1Cu}, {0xE0u, 0x20u}, {0xE4u, 0x24u},
    };
    GT_FRAME(0x150u);
    const u32 first_record = frame.at(0u);
    const u32 second_record = frame.at(0x18u);
    // The id lives in the frame and is read back from there after each call.
    const u32 saved_low = frame.at(0xF0u);
    const u32 saved_high = frame.at(0xF4u);
    put(game, saved_low, id_low);
    put(game, saved_high, id_high);

    const Ptr<Object_089364AC> holder = SpecDB_instance(game);
    if (has_key_for_ids(game, holder, 0u, word(game, saved_low), word(game, saved_high)) == 0u) {
        return 0u;
    }
    const Ptr<Object_089364AC> second_holder = SpecDB_instance(game);
    load_record_by_key(game, second_holder, 0u, word(game, saved_low), word(game, saved_high), first_record);
    if (word(game, first_record + 8u) == 0xFFFFFFFFu && word(game, first_record + 0xCu) == 0xFFFFFFFFu) {
        return 0u;
    }
    const Ptr<Object_089364AC> third_holder = SpecDB_instance(game);
    if (has_key_for_ids(game, third_holder, 0u, word(game, first_record + 8u), word(game, first_record + 0xCu)) == 0u) {
        return 0u;
    }
    const Ptr<Object_089364AC> fourth_holder = SpecDB_instance(game);
    load_record_by_key(game, fourth_holder, 0u, word(game, first_record + 8u), word(game, first_record + 0xCu), second_record);
    reset_car_setup(game, object);

    // The original stages these pairs of the second record in its frame, where the later calls still see them.
    static constexpr u32 kStaged[] = {0x38u, 0x30u, 0x70u, 0x78u, 0x80u};
    u32 staged = 0xF8u;
    for (const u32 field : kStaged) {
        put(game, frame.at(staged), word(game, second_record + field));
        put(game, frame.at(staged + 4u), word(game, second_record + field + 4u));
        staged += 8u;
    }
    object->primary_record[0u].f0 = word(game, first_record);
    put(game, object + 4u, word(game, first_record + 4u));
    object->primary_record[0u].f8[4u] = word(game, second_record);
    object->primary_record[0u].f8[0u] = word(game, saved_low);
    object->primary_record[0u].f8[1u] = word(game, saved_high);
    for (const auto &field : kFields) put(game, object + field[0], word(game, second_record + field[1]));
    put(game, object + 0xE8u, 0xFFFFFFFFu);
    put(game, object + 0xECu, 0xFFFFFFFFu);

    for (u32 offset = 0x18u; offset <= 0x60u; offset += 8u) {
        if (word(game, object + offset) == 0xFFFFFFFFu && word(game, object + offset + 4u) == 0xFFFFFFFFu) {
            return 0u;
        }
    }
    // The pairs +0x64 and +0xA0..+0xAC of the second record are still in the argument registers here.
    run_twelve_object_checks(game, object);
    const u32 extra_low = word(game, first_record + 0x10u);
    const u32 extra_high = word(game, first_record + 0x14u);
    put8(game, object + 0x10u, 0u);
    u32 accepted;
    if (extra_low != 0xFFFFFFFFu || extra_high != 0xFFFFFFFFu) {
        load_record_into_settings(game, object, 0u, extra_low, extra_high);
        accepted = load_gear_ratios(game, object);
    } else {
        accepted = load_gear_ratios(game, object);
    }
    return accepted != 0u ? 1u : 0u;
}

} // namespace gt::game
