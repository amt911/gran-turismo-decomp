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
    return init_global_float(game, 1u, 0xFFFFu);
}

// Packs seven virtual answers of src into the bit fields of word *dest: slots 8, 14, 18, 1C, 20 one bit each into
// bits 0..4, then slots C and 10 eight bits each into bits 5..12 and 13..20. Returns the last answer.
GT_FUNCTION(0x088FA224u, pack_virtual_answers, Void, (Game &game, Ptr<u32> dest, u32 src)) {
    GT_FRAME(0x10u);
    const u32 answer = call_virtual(game, src, 0x8u, {src}).v0;
    *dest = with_bit_field(*dest, answer, 0u, 1u);
    const u32 answer_2 = call_virtual(game, src, 0x14u, {src}).v0;
    *dest = with_bit_field(*dest, answer_2, 1u, 1u);
    const u32 answer_3 = call_virtual(game, src, 0x18u, {src}).v0;
    *dest = with_bit_field(*dest, answer_3, 2u, 1u);
    const u32 answer_4 = call_virtual(game, src, 0x1Cu, {src}).v0;
    *dest = with_bit_field(*dest, answer_4, 3u, 1u);
    const u32 answer_5 = call_virtual(game, src, 0x20u, {src}).v0;
    *dest = with_bit_field(*dest, answer_5, 4u, 1u);
    const u32 answer_6 = call_virtual(game, src, 0xCu, {src}).v0;
    *dest = with_bit_field(*dest, answer_6, 5u, 8u);
    const u32 answer_7 = call_virtual(game, src, 0x10u, {src}).v0;
    *dest = with_bit_field(*dest, answer_7, 13u, 8u);
}

// Returns the word at +0x4C of the second object (this+4), else the halfword at +0x3A of the first (this+0), else 0.
GT_FUNCTION(0x088FAED4u, get_point_count, Word, (Game &game, Ptr<Object_08898918_1> self)) {
    const Ptr<Object_08900DE8> second = self->f4;
    if (second != 0u) {
        return second->point_count;
    }
    const Ptr<Object_08903350> first = self->f0;
    return first != 0u ? u32(first->point_count) : 0u;
}

// Returns &entry index (16 bytes each) of the second object's table at +0x50, else of the first's at +0x5C, else 0.
GT_FUNCTION(0x088FAF3Cu, get_point_address, Word, (Game &game, Ptr<Object_08898918_1> self, u32 index)) {
    const Ptr<Object_08900DE8> second = self->f4;
    const u32 offset = index << 4;
    if (second != 0u) {
        return second->point_address + offset;
    }
    const Ptr<Object_08903350> first = self->f0;
    return first != 0u ? first->point_data + offset : 0u;
}

// Returns the word at +0xAC of the second object (this+4), else the halfword at +0x52 of the first (this+0), else 0.
GT_FUNCTION(0x088FAF74u, get_second_table_count, Word, (Game &game, Ptr<Object_08898918_1> self)) {
    const Ptr<Object_08900DE8> second = self->f4;
    if (second != 0u) {
        return second->second_table_count;
    }
    const Ptr<Object_08903350> first = self->f0;
    return first != 0u ? u32(first->second_table_count) : 0u;
}

// Returns &entry index (16 bytes each) of the second object's table at +0xB0, else of the first's at +0x90, else 0x08C8A46C.
GT_FUNCTION(0x088FAF9Cu, get_second_table_entry, Word, (Game &game, Ptr<Object_08898918_1> self, u32 index)) {
    const Ptr<Object_08900DE8> second = self->f4;
    const u32 offset = index << 4;
    if (second != 0u) {
        return second->second_table_entries + offset;
    }
    const Ptr<Object_08903350> first = self->f0;
    return first != 0u ? first->second_table_data + offset : data_default_second_table_data.address;
}

// Returns the float at +0x18 of the second object (this+4), else of the first (this+0), else 0.0.
GT_FUNCTION(0x088FAFD8u, get_second_header_float, Float, (Game &game, Ptr<Object_08898918_1> self)) {
    const Ptr<Object_08900DE8> second = self->f4;
    if (second != 0u) {
        return second->second_header_value;
    }
    const Ptr<Object_08903350> first = self->f0;
    return first != 0u ? float(first->second_header_float) : 0.0f;
}

// Returns element (i, j) of the float matrix at this: row j (8 bytes each) from the table at this+0x14, when
// j < the u16 count at this+8; otherwise 0.0.
GT_FUNCTION(0x088FB218u, get_row_value, Float, (Game &game, Ptr<Object_088FB218> self, u32 i, u32 j)) {
    if (static_cast<s32>(j) >= static_cast<s32>(self->count)) {
        return 0.0f;
    }
    const Ptr<Object_088FB218_row> row = self->f14 + (j << 3);
    return row->f4[i];
}

} // namespace gt::game
