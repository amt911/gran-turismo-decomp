// Structured rewrites of functions from 08B904D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC0.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/08BB.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B904D8_r548 {

using namespace gt::game::structured;

namespace {

// A move of `bytes` bytes: a single byte inline, else through 0x08B79A88.
static void move_bytes_r548(Runtime &rt, AllegrexContext &ctx, u32 to, u32 from, u32 bytes) {
    if (bytes == 1u) put8(rt, to, u8_at(rt, from));
    else call(rt, ctx, 0x08B79A88u, {to, from, bytes});
}

} // namespace

} // namespace st_08B904D8_r548
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B904D8_r548;

// Clones the 0x20-byte object at `source` into a new block from 0x08B62344(0x20) with vtable 0x08CC0308; fields +4..+0x1C
// are copied and the new block is returned in v0.
GT_FUNCTION(0x08B9ED9Cu, Class_08CC0308_clone_object, Word, (Game &game, Ptr<Object_08B9C2C0> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B9C2C0> copy = static_cast<u32>(operator_new(game, 0x20u));
    copy->method_table = pointer_cast<Object_08B9F370_table>(methods_08CC0308);
    // All fields are read before the first is written: the two objects may overlap.
    const u32 field_1C = source->f1C;
    const u32 field_4 = source->f4;
    const u32 field_8 = source->f8;
    const u32 field_C = source->fC;
    const u32 field_10 = source->f10;
    const u32 field_14 = source->f14;
    const u32 field_18 = source->f18;
    copy->f1C = field_1C;
    copy->f4 = field_4;
    copy->f8 = field_8;
    copy->fC = field_C;
    copy->f10 = field_10;
    copy->f14 = field_14;
    copy->f18 = field_18;
    return copy;
}

// Allocates a 0x14-byte holder (0x08B62344) with vtable 0x08CC3D88 and the four words of source, swaps it into *slot and
// destroys the old holder through its virtual at +4 (tail call). Returns the new holder when the old one was null.
GT_FUNCTION(0x08BB9B04u, Class_08CC3D58_set_boxed_four_words, Word, (Game &game, u32, Ptr<Object_08BB9B04_1> slot, Ptr<Object_08BB9B04_2> source)) {
    u32 old;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08BB9A54> object = static_cast<u32>(operator_new(game, 0x14u));
        object->method_table = pointer_cast<Object_08BB9B04_table>(methods_08CC3D88);
        // All words are read before the first is written: the two may overlap.
        const u32 first = source->f0;
        const u32 second = source->f4;
        const u32 fourth = source->fC;
        const u32 third = source->f8;
        object->f8 = second;
        object->f4 = first;
        object->fC = third;
        object->f10 = fourth;
        old = slot->f0;
        slot->f0 = object;
        if (old == 0u) return object;
    }
    const Ptr<Object_08BB9B04_table> table = Ptr<Object_08BB9A54>(old)->method_table;
    low_word_before(game, table);
    return call_address(game, table->f4, {old}).v0;
}

} // namespace gt::game
