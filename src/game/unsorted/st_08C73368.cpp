// Structured rewrites of functions from 08C73368 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D77.hpp"
#include "gt/types/08C7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Runs 0x08B5C450(out, object + 0x1C), then the object's virtual +8 and 0x08B5D1E0(object + 0x1C, argument) on the same argument.
// Returns `out` (a0); a1 is the object, a2 the argument.
GT_FUNCTION(0x08C73368u, imbue_locale_2, Word, (Game &game, u32 out, Ptr<Object_08C73368_1> object, u32 value)) {
    GT_FRAME(0x20u);
    copy_shared_reference(game, out, address_of(object->f1C));
    call_virtual(game, object, 8u, {object, value});
    assign_retain_release_reference(game, address_of(object->f1C), value);
    return out;
}

// First index from `start` on whose byte differs from the character `skipped` in the string `string` points to (length at -0xC), or -1.
GT_FUNCTION(0x08C73830u, find_first_other_character, Word, (Game &game, Ptr<Object_08C73830> string, u32 skipped, u32 start)) {
    const u32 text = string->text;
    const u32 length = word(game, text - 0xCu);
    const s32 character = static_cast<s8>(skipped);
    for (u32 index = start; index < length; ++index) {
        if (s8_at(game, text + index) != character) {
            return index;
        }
    }
    return 0xFFFFFFFFu;
}

// Returns a0 + 0xC; unless a0 is the block at 0x08D77498, first runs 0x08B6085C(a0 + 8, 1).
GT_FUNCTION(0x08C73F80u, add_data_reference, Word, (Game &game, Ptr<Object_08C73F80> block)) {
    GT_FRAME(0x10u);
    if (block != &g_empty_string_rep) func_08B6085C(game, address_of(block->reference_count), 1u);
    return block + 0xCu;
}

// Stores in `*out` the result of 0x08C746F0(count, `value` as a signed byte).
GT_FUNCTION(0x08C747B4u, construct_filled_string, Word, (Game &game, Ptr<u32> out, u32 count, u32 value, u32)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    const u32 byte = static_cast<u32>(static_cast<s32>(static_cast<s8>(value)));
    *out = (result = create_filled_string_2(game, count, byte));
    return result;
}

// Stores in `*out` the result of 0x08C746F0(count, `value` as a signed byte).
GT_FUNCTION(0x08C747E8u, construct_filled_string_2, Word, (Game &game, Ptr<u32> out, u32 count, u32 value, u32)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    const u32 byte = static_cast<u32>(static_cast<s32>(static_cast<s8>(value)));
    *out = (result = create_filled_string_2(game, count, byte));
    return result;
}

// Stores in *a0 the result of 0x08C746F0(0, 0, a1).
GT_FUNCTION(0x08C7481Cu, construct_empty_string, Word, (Game &game, Ptr<u32> out, u32)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    *out = (result = create_filled_string_2(game, 0u, 0u));
    return result;
}

// Stores in *a0 the result of 0x08C746F0(0, 0, a1).
GT_FUNCTION(0x08C74850u, construct_empty_string_2, Word, (Game &game, Ptr<u32> out, u32)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    *out = (result = create_filled_string_2(game, 0u, 0u));
    return result;
}

// Stores in *a0 the result of 0x08C7488C(begin, end, a3).
GT_FUNCTION(0x08C74968u, construct_string_for_collation, Word, (Game &game, Ptr<u32> out, Ptr<u8> begin, u32 end, u32)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    *out = (result = create_string_from_buffer_range(game, begin, end));
    return result;
}

// Stores in *a0 the result of 0x08C7488C(a1, a1 + length, a3): a1 is a start, length a length.
GT_FUNCTION(0x08C7499Cu, construct_string_from_buffer, Word, (Game &game, Ptr<u32> out, Ptr<u8> first, u32 length, u32)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    *out = (result = create_string_from_buffer_range(game, first, length + first));
    return result;
}

// Stores in *a0 the result of 0x08C7488C(a1, a1 + length, a3): a1 is a start, length a length.
GT_FUNCTION(0x08C749D0u, construct_string_from_buffer_2, Word, (Game &game, Ptr<u32> out, Ptr<u8> first, u32 length, u32)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    *out = (result = create_string_from_buffer_range(game, first, length + first));
    return result;
}

// Stores in *a0 the result of 0x08C7488C(a1, end of the C string a1, a2, a1); the end is -1 when a1 is null.
GT_FUNCTION(0x08C74A04u, construct_string_from_c_string, Word, (Game &game, Ptr<u32> out, Ptr<u8> text, u32 extra)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    u32 end = 0xFFFFFFFFu;
    if (text != 0u) end = text + gt_libc_strlen(game, text);
    *out = (result = create_string_from_buffer_range(game, text, end));
    return result;
}

} // namespace gt::game
