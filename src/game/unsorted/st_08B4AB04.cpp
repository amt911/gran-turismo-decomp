// Structured rewrites of functions from 08B4AB04 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C95.hpp"
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Creates the object at self+8 when absent (0x44 bytes, vtable 0x08CDBAB8, fields zeroed); then sets bytes 0x2E / 0x2C at
// +0x11 / +0x12, the word at 0x08C95FF4 at +0x30 / +0x34, the pointer 0x08C95DF8 at +8 / +0x14 / +0x1C / +0x24, zeroes the
// rest and copies the 11 bytes of the table at 0x08CE0E18 to +0x38. v0 = table + 10.
GT_FUNCTION(0x08B60910u, initialize_money_punctuation, Word, (Game &game, Ptr<Object_08B60910> self)) {
    GT_FRAME(0x10u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    Ptr<Object_08C58EBC> object = self->money_punctuation;
    if (object == 0u) {
        object = static_cast<u32>(operator_new(game, 0x44u));
        object->f11 = 0u;
        object->f12 = 0u;
        object->f30 = 0u;
        object->f34 = 0u;
        object->method_table = methods_08CDBAB8;
        object->f4 = 0u;
        object->f8 = 0u;
        object->fC = 0u;
        object->f10 = 0u;
        object->f14 = 0u;
        object->f18 = 0u;
        object->f1C = 0u;
        object->f20 = 0u;
        object->f24 = 0u;
        object->f28 = 0u;
        object->f2C = 0u;
        object->f43 = 0u;
        self->money_punctuation = object;
    }
    object->f11 = 0x2Eu;
    const u32 text = unaligned_word(game, &g_money_punctuation_text);
    object->f12 = 0x2Cu;
    object->f30 = text;
    object->f24 = data_money_punctuation;
    object->f34 = text;
    object->f8 = data_money_punctuation;
    object->fC = 0u;
    object->f14 = data_money_punctuation;
    object->f18 = 0u;
    object->f1C = data_money_punctuation;
    object->f20 = 0u;
    object->f28 = 0u;
    object->f2C = 0u;
    Ptr<u8> last_entry = 0u;
    for (u32 index = 0u; index != 0xBu; ++index) {
        last_entry = g_money_punctuation + index;
        self->money_punctuation->f38.buffer[index] = *last_entry;
    }
    return last_entry;
}

// Same as 08B60910 with the vtable 0x08CDBAC8 for the new object (0x44 bytes, fields zeroed); copies 11 table bytes to +0x38.
GT_FUNCTION(0x08B60C98u, initialize_international_money_punctuation, Word, (Game &game, Ptr<Object_08B60C98> self)) {
    GT_FRAME(0x10u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    Ptr<Object_08C5905C> object = self->money_punctuation;
    if (object == 0u) {
        object = static_cast<u32>(operator_new(game, 0x44u));
        object->f11 = 0u;
        object->f12 = 0u;
        object->f30 = 0u;
        object->f34 = 0u;
        object->method_table = methods_08CDBAC8;
        object->f4 = 0u;
        object->f8 = 0u;
        object->fC = 0u;
        object->f10 = 0u;
        object->f14 = 0u;
        object->f18 = 0u;
        object->f1C = 0u;
        object->f20 = 0u;
        object->f24 = 0u;
        object->f28 = 0u;
        object->f2C = 0u;
        object->f43 = 0u;
        self->money_punctuation = object;
    }
    object->f11 = 0x2Eu;
    const u32 text = unaligned_word(game, &g_money_punctuation_text);
    object->f12 = 0x2Cu;
    object->f30 = text;
    object->f24 = data_money_punctuation;
    object->f34 = text;
    object->f8 = data_money_punctuation;
    object->fC = 0u;
    object->f14 = data_money_punctuation;
    object->f18 = 0u;
    object->f1C = data_money_punctuation;
    object->f20 = 0u;
    object->f28 = 0u;
    object->f2C = 0u;
    Ptr<u8> last_entry = 0u;
    for (u32 index = 0u; index != 0xBu; ++index) {
        last_entry = g_money_punctuation + index;
        self->money_punctuation->f38[index] = *last_entry;
    }
    return last_entry;
}

} // namespace gt::game
