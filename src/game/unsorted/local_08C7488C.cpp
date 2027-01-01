// Functions that share the helpers of this file.
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Builds the representation of a string from the characters in [first, last) and returns its data pointer.
// An empty range gives the shared empty representation; a null first with a different last is reported as an error.
u32 string_from_range(Game &game, u32 first, u32 last) {
    GT_FRAME(0x20u);
    if (first == last) return table_shared_empty_string;
    if (first == 0u && last != 0u) {
        throw_logic_error(game, text_08CB5874);
        return 0u;
    }
    const u32 length = last - first;
    const u32 representation = func_08C74398(game, length, 0u);
    const u32 data = representation + 0xCu;
    if (length == 1u) {
        put8(game, data, u8_at(game, first));
    } else {
        gt_libc_memcpy(game, data, first, length);
    }
    const u32 terminator = g_text_terminator;
    put(game, representation, length);
    put(game, representation + 8u, 0u);
    put8(game, data + length, terminator);
    return data;
}

} // namespace

// Data pointer of a new string holding the characters in [first, last).
GT_FUNCTION(0x08C7488Cu, create_string_from_buffer_range, Word, (Game &game, Ptr<u8> first, u32 last)) {
    return string_from_range(game, first, last);
}

// Data pointer of a new string holding the characters in [first, last).
GT_FUNCTION(0x08C76750u, func_08C76750, Word, (Game &game, Ptr<u8> first, u32 last)) {
    return string_from_range(game, first, last);
}

} // namespace gt::game
