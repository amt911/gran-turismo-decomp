// Structured rewrites of functions from 08A6C328 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A6C328 {

using namespace gt::game::structured;

namespace {

// Releases one use of the string whose text starts at `data` (header 0xC bytes before it, use count at data - 4); the shared empty
// string at 0x08D74FD0 is left alone. `flag` is the stack byte handed to the deallocator.
static void release_string_813(Runtime &rt, AllegrexContext &ctx, u32 data, u32 flag) {
    const u32 header = data - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, flag});
}

} // namespace

} // namespace st_08A6C328
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A6C328;

// Calls 0x08A6C258 with (0, 0xFFFF).
GT_FUNCTION(0x08A6C328u, hString_enlist_at_end, Void, (Game &game)) {
    hString_enlist_class(game, 0u, 0xFFFFu);
}

// Calls 0x08A6C258 with (1, 0xFFFF).
GT_FUNCTION(0x08A6C334u, hString_enlist_at_start, Void, (Game &game)) {
    hString_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x08A6F010 with the word at 0x08CFF360.
GT_FUNCTION(0x08A6F4CCu, hString_fill_class, Word, (Game &game)) {
    return hString_register_members(game, g_hstring_class);
}

// (target): 0x08A6C410 makes a holder, 0x08A6FA6C builds a second one from its value, and that one is stored in *target.
GT_FUNCTION(0x08A6FBD0u, adhoc_init_26B010_downcase, Word, (Game &game, u32 target, Ptr<u32> source_object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, source, 0u);
    GT_LOCAL(u32, built, 4u);
    convert_to_string(game, &source, source_object);
    const u32 value = source;
    if (value == 0u) gt_core_null_object_check(game);
    convert_to_lower_case(game, address_of(built), value);
    if (target != address_of(built)) gt_core_holder_reset(game, target, built);
    gt_core_holder_destroy(game, &built);
    return gt_core_holder_destroy(game, &source);
}

// Calls 0x08A701FC with (1, 0xFFFF).
GT_FUNCTION(0x08A7024Cu, hStreamWriter_enlist_at_start, Word, (Game &game)) {
    return hStreamWriter_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x08A70820 with the word at 0x08CFF37C.
GT_FUNCTION(0x08A70934u, hStreamWriter_fill_class, Word, (Game &game)) {
    return hStreamWriter_register_members(game, g_hstreamwriter_class);
}

// Calls 0x08A70C88 with (1, 0xFFFF).
GT_FUNCTION(0x08A70CD8u, hStreamReader_enlist_at_start, Word, (Game &game)) {
    return hStreamReader_enlist_class(game, 1u, 0xFFFFu);
}

// Calls 0x08A71844 with the word at 0x08CFF398.
GT_FUNCTION(0x08A719A0u, hStreamReader_fill_class, Word, (Game &game)) {
    return hStreamReader_register_members(game, g_hstreamreader_class);
}

// (reader): reads a UTF-8 style variable-length number with 0x08C24C50: the leading 1 bits of the first byte say how many
// bytes follow, each adds 8 bits, and the mask keeps the value bits.
GT_FUNCTION(0x08A71C1Cu, read_variable_length_number, Word, (Game &game, Ptr<Object_08A71B00> reader)) {
    GT_FRAME(0x20u);
    u32 mask = 0x7Fu;
    u32 value = get_queried_first_byte(game, reader);
    if ((value & 0x80u) != 0u) {
        u32 lead = value;
        do {
            const u32 next = get_queried_first_byte(game, reader);
            lead <<= 1;
            value = (value << 8) | next;
            mask = ((mask >> 1) << 8) | 0xFFu;
        } while ((lead & 0x80u) != 0u);
    }
    return mask & value;
}

// Calls 0x08A71C9C with (1, 0xFFFF).
GT_FUNCTION(0x08A71CECu, hStream_enlist_at_start, Word, (Game &game)) {
    return hStream_enlist_class(game, 1u, 0xFFFFu);
}

} // namespace gt::game

