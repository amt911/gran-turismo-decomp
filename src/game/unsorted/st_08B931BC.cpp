// Structured rewrites of functions from 08B931BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Takes one off the count at object + offset; when it drops below zero the object goes to 0x08B64654. v0 is the new count.
static void drop_reference_875(Game &game, u32 object, u32 offset) {
    const u32 count = word(game, object + offset) - 1u;
    put(game, object + offset, count);
    if (count == 0xFFFFFFFFu) operator_delete(game, object);
}

// Runs 0x0886A804 on the object (second argument) and hands it to 0x08B64654; does nothing for a null object.
GT_FUNCTION(0x08B939A8u, Class_08CBF690_destroy_and_delete, Void, (Game &game, Ptr<u32>, Ptr<Object_0886A804> object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        func_0886A804(game, object);
    }
    operator_delete(game, object);
}

// Copies the words (floats) of [first, last) to `to`, skipping the store while `to` is null. Returns the end of the destination.
GT_FUNCTION(0x08B9A594u, copy_words_skipping_null, Word, (Game &game, Ptr<u32> value, u32 last, Ptr<u32> to)) {
    for (Ptr<u32> from = value; from != last; ++from) {
        if (to != 0u) *to = *from;
        ++to;
    }
    return to;
}

// Destructor: sets the class table, destroys the member at +4 through 0x0887C8E8, sets the base table and passes itself to 0x08B64654.
GT_FUNCTION(0x08B9AE20u, Class_08CBFF08_destroy_and_free, Void, (Game &game, Ptr<Object_0887CA00> object)) {
    {
        GT_FRAME(0x10u);
        object->method_table = methods_08CBFF08;
        func_0887C8E8(game, address_of(object->block));
        object->method_table = methods_08CD7118;
    }
    operator_delete(game, object);
}

// Drops a reference of the object (second argument) counted at +0x3FC; the last one sends it to 0x08B64654.
GT_FUNCTION(0x08B9B03Cu, Class_08CBFF28_release_reference, Void, (Game &game, u32, u32 object)) {
    drop_reference_875(game, object, 0x3FCu);
}

// Drops a reference of the object (second argument) counted at +0x10; the last one sends it to 0x08B64654.
GT_FUNCTION(0x08B9B1FCu, Class_08CC0DC8_release_reference, Void, (Game &game, u32, u32 object)) {
    drop_reference_875(game, object, 0x10u);
}

// Drops a reference of the object (second argument) counted at +0x3EC; the last one sends it to 0x08B64654.
GT_FUNCTION(0x08B9B270u, Class_08CC01D0_release_reference, Void, (Game &game, u32, u32 object)) {
    drop_reference_875(game, object, 0x3ECu);
}

// Drops a reference of the object (second argument) counted at +0x10; the last one sends it to 0x08B64654.
GT_FUNCTION(0x08B9B2F8u, Class_08CC0BF8_release_reference, Void, (Game &game, u32, u32 object)) {
    drop_reference_875(game, object, 0x10u);
}

// Drops a reference of the object (second argument) counted at +0x74; the last one sends it to 0x08B64654.
GT_FUNCTION(0x08B9B354u, Class_08CC07C8_release_reference, Void, (Game &game, u32, u32 object)) {
    drop_reference_875(game, object, 0x74u);
}

// Drops a reference of the object (second argument) counted at +0x1C; the last one sends it to 0x08B64654.
GT_FUNCTION(0x08B9B3E4u, Class_08CC05C8_release_reference, Void, (Game &game, u32, u32 object)) {
    drop_reference_875(game, object, 0x1Cu);
}

// Drops a reference of the object (second argument) counted at +0x1C; the last one sends it to 0x08B64654.
GT_FUNCTION(0x08B9B458u, Class_08CC02D8_release_reference, Void, (Game &game, u32, u32 object)) {
    drop_reference_875(game, object, 0x1Cu);
}

// Drops a reference of the object (second argument) counted at +0x4; the last one sends it to 0x08B64654.
GT_FUNCTION(0x08B9B4CCu, Class_08CC0110_release_reference, Void, (Game &game, u32, u32 object)) {
    drop_reference_875(game, object, 0x4u);
}

} // namespace gt::game
