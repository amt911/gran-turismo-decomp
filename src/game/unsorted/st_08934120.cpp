// Structured rewrites of functions from 08934120 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0893.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Reads the record selected by the key at object+0x40 / +0x44 into a frame via 0x08936584 and checks its byte +0x23:
// 0 or 2 answers 1, any other value 0.
GT_FUNCTION(0x08934480u, is_record_flag_zero_or_two, Word, (Game &game, Ptr<Object_08934480> self)) {
    GT_FRAME(0x40u);
    const Ptr<Object_089364AC> reader = SpecDB_instance(game);
    load_record_by_key(game, reader, 0u, self->key_low, self->key_high, frame.at(0u));
    const u32 flag = u8_at(game, frame.at(0x23u));
    return (flag == 0u || flag == 2u) ? 1u : 0u;
}

// Loads the record selected by (a2, a3) through 0x08936584 into self (a0), copies the frame record into self, runs
// 0x08934238(self), clears self+0x10 and answers 1 when 0x0892ED70(self) answers nonzero, else 0.
GT_FUNCTION(0x08935098u, load_setup_from_table_key, Word, (Game &game, Ptr<Object_0892C9F0> self, u32 context, u32 first, u32 second)) {
    GT_FRAME(0x150u);
    put(game, frame.at(0xF0u), first);
    put(game, frame.at(0xF4u), second);
    const Ptr<Object_089364AC> reader = SpecDB_instance(game);
    if (has_key_for_ids(game, reader, context, word(game, frame.at(0xF0u)), word(game, frame.at(0xF4u))) == 0u) {
        return 0u;
    }
    const Ptr<Object_089364AC> header_reader = SpecDB_instance(game);
    load_record_by_key(game, header_reader, context, word(game, frame.at(0xF0u)), word(game, frame.at(0xF4u)), frame.at(0u));
    if (word(game, frame.at(0u)) == 0xFFFFFFFFu && word(game, frame.at(4u)) == 0xFFFFFFFFu) {
        return 0u;
    }
    const Ptr<Object_089364AC> record_reader = SpecDB_instance(game);
    if (has_key_for_ids(game, record_reader, 0u, word(game, frame.at(0u)), word(game, frame.at(4u))) == 0u) {
        return 0u;
    }
    const Ptr<Object_089364AC> loader = SpecDB_instance(game);
    load_record_by_key(game, loader, 0u, word(game, frame.at(0u)), word(game, frame.at(4u)), frame.at(0x20u));
    reset_car_setup(game, self);

    const u32 w20 = word(game, frame.at(0x20u));
    const u32 w24 = word(game, frame.at(0x24u));
    const u32 w28 = word(game, frame.at(0x28u));
    put(game, frame.at(0x110u), w20);
    put(game, frame.at(0x114u), w24);
    const u32 w50 = word(game, frame.at(0x50u));
    const u32 w54 = word(game, frame.at(0x54u));
    const u32 w2c = word(game, frame.at(0x2Cu));
    put(game, frame.at(0xF8u), w50);
    put(game, frame.at(0xFCu), w54);
    const u32 w90 = word(game, frame.at(0x90u));
    const u32 w94 = word(game, frame.at(0x94u));
    const u32 w48 = word(game, frame.at(0x48u));
    const u32 w4c = word(game, frame.at(0x4Cu));
    const u32 w78 = word(game, frame.at(0x78u));
    const u32 w7c = word(game, frame.at(0x7Cu));
    const u32 w68 = word(game, frame.at(0x68u));
    const u32 w6c = word(game, frame.at(0x6Cu));
    const u32 w70 = word(game, frame.at(0x70u));
    const u32 w74 = word(game, frame.at(0x74u));
    const u32 w30 = word(game, frame.at(0x30u));
    const u32 w34 = word(game, frame.at(0x34u));
    const u32 wd8 = word(game, frame.at(0xD8u));
    const u32 wdc = word(game, frame.at(0xDCu));
    const u32 we0 = word(game, frame.at(0xE0u));
    const u32 we4 = word(game, frame.at(0xE4u));
    const u32 we8 = word(game, frame.at(0xE8u));
    const u32 wec = word(game, frame.at(0xECu));
    const u32 w60 = word(game, frame.at(0x60u));
    const u32 w64 = word(game, frame.at(0x64u));
    const u32 w58 = word(game, frame.at(0x58u));
    const u32 w5c = word(game, frame.at(0x5Cu));
    put(game, frame.at(0x100u), w90);
    put(game, frame.at(0x104u), w94);
    const u32 w98 = word(game, frame.at(0x98u));
    const u32 w9c = word(game, frame.at(0x9Cu));
    put(game, frame.at(0x108u), w98);
    put(game, frame.at(0x10Cu), w9c);
    const u32 wa0 = word(game, frame.at(0xA0u));
    const u32 wa4 = word(game, frame.at(0xA4u));
    put(game, self + 0x90u, wa0);
    put(game, self + 0x94u, wa4);
    self->primary_record[0u].f0 = word(game, frame.at(0xF0u));
    put(game, self + 4u, word(game, frame.at(0xF4u)));
    self->primary_record[0u].f8[6u] = w28;
    self->primary_record[0u].f8[4u] = word(game, frame.at(0x110u));
    self->primary_record[0u].f8[5u] = word(game, frame.at(0x114u));
    self->primary_record[0u].f8[7u] = w2c;
    put(game, self + 0x28u, w48);
    put(game, self + 0x2Cu, w4c);
    put(game, self + 0x30u, w78);
    put(game, self + 0x34u, w7c);
    put(game, self + 0x38u, w68);
    put(game, self + 0x3Cu, w6c);
    put(game, self + 0x40u, w70);
    put(game, self + 0x44u, w74);
    put(game, self + 0x48u, w30);
    put(game, self + 0x4Cu, w34);
    put(game, self + 0x50u, wd8);
    put(game, self + 0x54u, wdc);
    put(game, self + 0x58u, we0);
    put(game, self + 0x5Cu, we4);
    put(game, self + 0x60u, we8);
    put(game, self + 0x64u, wec);
    put(game, self + 0x68u, w60);
    put(game, self + 0x6Cu, w64);
    put(game, self + 0x70u, w58);
    put(game, self + 0x74u, w5c);
    put(game, self + 0x78u, word(game, frame.at(0xF8u)));
    put(game, self + 0x7Cu, word(game, frame.at(0xFCu)));
    put(game, self + 0x80u, word(game, frame.at(0x100u)));
    put(game, self + 0x84u, word(game, frame.at(0x104u)));
    put(game, self + 0x88u, word(game, frame.at(0x108u)));
    put(game, self + 0x8Cu, word(game, frame.at(0x10Cu)));
    self->primary_record[0u].f8[0u] = 0xFFFFFFFFu;
    self->primary_record[0u].f8[1u] = 0xFFFFFFFFu;
    put(game, self + 0x98u, word(game, frame.at(0xA8u)));
    put(game, self + 0x9Cu, word(game, frame.at(0xACu)));
    put(game, self + 0xE8u, 0xFFFFFFFFu);
    put(game, self + 0xA0u, word(game, frame.at(0x80u)));
    put(game, self + 0xA4u, word(game, frame.at(0x84u)));
    put(game, self + 0xA8u, word(game, frame.at(0x88u)));
    put(game, self + 0xACu, word(game, frame.at(0x8Cu)));
    put(game, self + 0xB0u, word(game, frame.at(0xC8u)));
    put(game, self + 0xB4u, word(game, frame.at(0xCCu)));
    put(game, self + 0xB8u, word(game, frame.at(0xC0u)));
    put(game, self + 0xBCu, word(game, frame.at(0xC4u)));
    put(game, self + 0xC0u, word(game, frame.at(0xD0u)));
    put(game, self + 0xC4u, word(game, frame.at(0xD4u)));
    put(game, self + 0xC8u, word(game, frame.at(0xB8u)));
    put(game, self + 0xCCu, word(game, frame.at(0xBCu)));
    put(game, self + 0xD0u, word(game, frame.at(0xB0u)));
    put(game, self + 0xD4u, word(game, frame.at(0xB4u)));
    put(game, self + 0xD8u, word(game, frame.at(0x38u)));
    put(game, self + 0xDCu, word(game, frame.at(0x3Cu)));
    put(game, self + 0xE0u, word(game, frame.at(0x40u)));
    put(game, self + 0xE4u, word(game, frame.at(0x44u)));
    put(game, self + 0xECu, 0xFFFFFFFFu);
    for (u32 offset = 0x18u; offset <= 0x60u; offset += 8u) {
        if (word(game, self + offset) == 0xFFFFFFFFu && word(game, self + offset + 4u) == 0xFFFFFFFFu) {
            return 0u;
        }
    }
    run_twelve_object_checks(game, self);
    put8(game, self + 0x10u, 0u);
    const u32 answer = load_gear_ratios(game, self) != 0u ? 1u : 0u;
    return answer;
}

// Loads a 0x28-byte record for (a0, a1, a2, a3) via 0x089363FC / 0x08936584 and copies its fields into the object at
// a0; then 0x089324B4(object) and, when it answers nonzero, stores the frame's first 16-bit word at object+0x156.
GT_FUNCTION(0x089354CCu, load_record_into_settings, Void, (Game &game, Ptr<Object_0892C9F0> object, u32 first, u32 second, u32 third)) {
    GT_FRAME(0x50u);
    const Ptr<Object_089364AC> reader = SpecDB_instance(game);
    if (load_record_by_key(game, reader, first, second, third, frame.at(0u)) != 0u) {
        put16(game, object + 0x120u, u16_at(game, frame.at(0x2u)));
        put8(game, object + 0x122u, u8_at(game, frame.at(0x14u)));
        put8(game, object + 0x148u, u8_at(game, frame.at(0xEu)));
        put8(game, object + 0x14Au, u8_at(game, frame.at(0xFu)));
        put8(game, object + 0x14Cu, u8_at(game, frame.at(0x10u)));
        put8(game, object + 0x149u, u8_at(game, frame.at(0x11u)));
        put8(game, object + 0x14Bu, u8_at(game, frame.at(0x12u)));
        put8(game, object + 0x14Du, u8_at(game, frame.at(0x13u)));
        put8(game, object + 0x129u, u8_at(game, frame.at(0xCu)));
        put8(game, object + 0x12Au, u8_at(game, frame.at(0xDu)));
        put8(game, object + 0x13Eu, u8_at(game, frame.at(0x19u)));
        put8(game, object + 0x13Fu, u8_at(game, frame.at(0x1Au)));
        put8(game, object + 0x140u, u8_at(game, frame.at(0x1Bu)));
        put8(game, object + 0x141u, u8_at(game, frame.at(0x1Cu)));
        put8(game, object + 0x142u, u8_at(game, frame.at(0x1Du)));
        put8(game, object + 0x143u, u8_at(game, frame.at(0x1Eu)));
        put8(game, object + 0x144u, u8_at(game, frame.at(0x1Fu)));
        put8(game, object + 0x131u, u8_at(game, frame.at(0x15u)));
        put8(game, object + 0x145u, u8_at(game, frame.at(0x20u)));
        put8(game, object + 0x132u, u8_at(game, frame.at(0x16u)));
        put8(game, object + 0x138u, u8_at(game, frame.at(0x17u)));
        put8(game, object + 0x139u, u8_at(game, frame.at(0x18u)));
        put8(game, object + 0x146u, u8_at(game, frame.at(0x21u)));
        put8(game, object + 0x147u, u8_at(game, frame.at(0x22u)));
        put16(game, object + 0x134u, u16_at(game, frame.at(0x4u)));
        put16(game, object + 0x136u, u16_at(game, frame.at(0x6u)));
        put8(game, object + 0x13Au, u16_at(game, frame.at(0x8u)));
        put8(game, object + 0x13Bu, u16_at(game, frame.at(0xAu)));
        put8(game, object + 0x14Eu, u8_at(game, frame.at(0x24u)));
        put8(game, object + 0x14Fu, u8_at(game, frame.at(0x23u)));
        if (has_primary_id(game, object) != 0u) put16(game, object + 0x156u, u16_at(game, frame.at(0u)));
    }
}

// Reads the record selected by the key at object+0x30 / +0x34 into a frame and passes its word +0xC to 0x08937D90
// along with [reader + 0x1EC].
GT_FUNCTION(0x08936370u, get_record_fourth_string, Word, (Game &game, Ptr<Object_08936370> self)) {
    GT_FRAME(0x90u);
    const Ptr<Object_089364AC> reader = SpecDB_instance(game);
    load_record_by_key(game, reader, 0u, self->key_low, self->key_high, frame.at(0u));
    const Ptr<Object_08936370_again> again = SpecDB_instance(game);
    const Ptr<Object_08937B28> target = again->string_table;
    return get_string_by_index(game, target, word(game, frame.at(0xCu)));
}

} // namespace gt::game
