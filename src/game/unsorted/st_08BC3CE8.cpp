// Structured rewrites of functions from 08BC3CE8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC5.hpp"
#include "gt/types/08BD.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Allocates 12 bytes (0x08AF1060). When that gives a block: word +0 = 0x08CC54C8, +4 = a0, +8 = the word at a1. Returns the block (0 if none).
GT_FUNCTION(0x08BD2EB4u, create_word_holder, Word, (Game &game, Ptr<Object_08BD2DF4> owner, Ptr<Object_08BD2EB4_1> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BD2F48> block = func_08AF1060(game, 0xCu);
    if (block != 0u) {
        const u32 value = source->index;
        block->method_table = methods_08CC54C8;
        block->f8 = value;
        block->owner = owner;
    }
    return block;
}

// Allocates 12 bytes (0x08AF1060). When that gives a block: word +0 = 0x08CC5500, +4 = a0, halfword +8 = the halfword at a1.
// Returns the block (0 if none).
GT_FUNCTION(0x08BD32A8u, create_halfword_holder, Word, (Game &game, Ptr<Object_08BD2DF4> owner, Ptr<u16> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BD2F04> block = func_08AF1060(game, 0xCu);
    if (block != 0u) {
        const u32 value = *source;
        block->method_table = methods_08CC5500;
        block->kind = value;
        block->owner = owner;
    }
    return block;
}

} // namespace gt::game
