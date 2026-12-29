// Structured rewrites of functions from 088F6A74 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8A.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Returns the word at +4 of element ((index * 2 + selector) * 4) of the table at base.
GT_FUNCTION(0x088F89FCu, func_088F89FC, Word, (Game &game, Ptr<Object_08865F04_2> base, u32 index, u32 selector)) {
    const u32 entry = base + ((index << 1) + selector) * 4u;
    return word(game, entry + 4u);
}

// Tail call to 0x088F9548 with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x088F9570u, func_088F9570, Word, (Game &game)) {
    return func_088F9548(game, 1u, 0xFFFFu);
}

// Packs seven virtual answers of src into the bit fields of word *dest: slots 8, 14, 18, 1C, 20 one bit each into
// bits 0..4, then slots C and 10 eight bits each into bits 5..12 and 13..20. Returns the last answer.
GT_FUNCTION(0x088FA224u, func_088FA224, Void, (Game &game, Ptr<u32> dest, u32 src)) {
    u32 answer_7 = 0u;
    u32 answer_6 = 0u;
    u32 answer_5 = 0u;
    u32 answer_4 = 0u;
    u32 answer_3 = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    GT_FRAME(0x10u);
    answer = call_virtual(game, src, 0x8u, {src}).v0;
    *dest = with_bit_field(*dest, answer, 0u, 1u);
    answer_2 = call_virtual(game, src, 0x14u, {src}).v0;
    *dest = with_bit_field(*dest, answer_2, 1u, 1u);
    answer_3 = call_virtual(game, src, 0x18u, {src}).v0;
    *dest = with_bit_field(*dest, answer_3, 2u, 1u);
    answer_4 = call_virtual(game, src, 0x1Cu, {src}).v0;
    *dest = with_bit_field(*dest, answer_4, 3u, 1u);
    answer_5 = call_virtual(game, src, 0x20u, {src}).v0;
    *dest = with_bit_field(*dest, answer_5, 4u, 1u);
    answer_6 = call_virtual(game, src, 0xCu, {src}).v0;
    *dest = with_bit_field(*dest, answer_6, 5u, 8u);
    answer_7 = call_virtual(game, src, 0x10u, {src}).v0;
    *dest = with_bit_field(*dest, answer_7, 13u, 8u);
}

// Returns the word at +0x4C of the second object (this+4), else the halfword at +0x3A of the first (this+0), else 0.
GT_FUNCTION(0x088FAED4u, func_088FAED4, Word, (Game &game, Ptr<Object_08898918_1> self)) {
    const Ptr<Object_08900DE8> second = self->f4;
    if (second != 0u) {
        return second->f4C;
    }
    const Ptr<Object_08903350> first = self->f0;
    return first != 0u ? u32(first->f3A) : 0u;
}

// Returns &entry index (16 bytes each) of the second object's table at +0x50, else of the first's at +0x5C, else 0.
GT_FUNCTION(0x088FAF3Cu, func_088FAF3C, Word, (Game &game, Ptr<Object_08898918_1> self, u32 a1)) {
    const Ptr<Object_08900DE8> second = self->f4;
    const u32 offset = a1 << 4;
    if (second != 0u) {
        return second->f50 + offset;
    }
    const Ptr<Object_08903350> first = self->f0;
    return first != 0u ? first->f5C + offset : 0u;
}

// Returns the word at +0xAC of the second object (this+4), else the halfword at +0x52 of the first (this+0), else 0.
GT_FUNCTION(0x088FAF74u, func_088FAF74, Word, (Game &game, Ptr<Object_08898918_1> self)) {
    const Ptr<Object_08900DE8> second = self->f4;
    if (second != 0u) {
        return second->fAC;
    }
    const Ptr<Object_08903350> first = self->f0;
    return first != 0u ? u32(first->f52) : 0u;
}

// Returns &entry index (16 bytes each) of the second object's table at +0xB0, else of the first's at +0x90, else 0x08C8A46C.
GT_FUNCTION(0x088FAF9Cu, func_088FAF9C, Word, (Game &game, Ptr<Object_08898918_1> self, u32 index)) {
    const Ptr<Object_08900DE8> second = self->f4;
    const u32 offset = index << 4;
    if (second != 0u) {
        return second->fB0 + offset;
    }
    const Ptr<Object_08903350> first = self->f0;
    return first != 0u ? first->f90 + offset : data_08C8A46C.address;
}

// Returns the float at +0x18 of the second object (this+4), else of the first (this+0), else 0.0.
GT_FUNCTION(0x088FAFD8u, func_088FAFD8, Float, (Game &game, Ptr<Object_08898918_1> self)) {
    const Ptr<Object_08900DE8> second = self->f4;
    if (second != 0u) {
        return second->f18;
    }
    const Ptr<Object_08903350> first = self->f0;
    return first != 0u ? float(first->f18) : 0.0f;
}

// Returns element (i, j) of the float matrix at this: row j (8 bytes each) from the table at this+0x14, when
// j < the u16 count at this+8; otherwise 0.0.
GT_FUNCTION(0x088FB218u, func_088FB218, Float, (Game &game, Ptr<Object_088FB218> self, u32 i, u32 j)) {
    if (static_cast<s32>(j) >= static_cast<s32>(self->f8)) {
        return 0.0f;
    }
    const Ptr<Object_088FB218_row> row = self->f14 + (j << 3);
    return row->f4[i];
}

} // namespace gt::game
