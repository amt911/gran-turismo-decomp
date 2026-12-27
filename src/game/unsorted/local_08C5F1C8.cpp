// Functions that share the helpers of this file.
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Writes the field formatted by `target_element` into `buffer` to the sink; format holds the format string and the state.
u64 write_field(Game &game, u32 format, u32 sink, u32 target_element, u32 buffer) {
    const u32 new_modifier = word(game, format + 0x11Cu);
    const u32 new_letter = word(game, format + 0x118u);
    if (new_modifier != 0u) {
        put8(game, format + 3u, 0u);
        put8(game, format + 1u, new_modifier);
        put8(game, format + 2u, new_letter);
    } else {
        put8(game, format + 2u, 0u);
        put8(game, format + 1u, new_letter);
    }
    func_08B61010(game, target_element, buffer, 0x80u, format, word(game, format + 0x114u));
    const u32 length = gt_libc_strlen(game, buffer);
    u32 failed = word(game, format + 0x110u);
    if (failed == 0u) {
        const u32 written = call_virtual(game, sink, 0x30u, {sink, buffer, length}).v0;
        if (length != written) failed = 1u;
    }
    put8(game, format + 8u, failed);
    return pair(sink, word(game, format + 8u));
}

} // namespace

// Formats one field (output = {sink, failed byte}, holder = locale holder, value, format letter and modifier) into a scratch buffer and
// writes it to the sink. Returns the sink in v0 and, in v1, the word holding the failed flag.
GT_FUNCTION(0x08C5F1C8u, func_08C5F1C8, DoubleWord, (Game &game, u32, u32 output, u32 holder, u32, u32 value, u32 letter, u32 modifier)) {
    Frame frame(game, 0x160u);
    // The caller's s3 and s7, as the prologue stores them: used only when the missing-element call comes back, which leaves them unset.
    const SavedAndReloaded saved(game, frame, {{16u, 0x130u}, {17u, 0x134u}, {18u, 0x138u}, {19u, 0x13Cu}, {20u, 0x140u},
                                   {21u, 0x144u}, {22u, 0x148u}, {23u, 0x14Cu}, {30u, 0x150u}, {31u, 0x154u}});
    const u32 entry_s3 = word(game, frame.at(0x13Cu));
    const u32 entry_s7 = word(game, frame.at(0x14Cu));
    const u32 format = frame.at(0u);
    const u32 sink = word(game, output);
    const u32 failed_before = u8_at(game, output + 4u);
    put(game, format + 0x114u, value);
    put(game, format + 0x118u, static_cast<u32>(static_cast<s8>(letter)));
    put(game, format + 0x11Cu, static_cast<u32>(static_cast<s8>(modifier)));
    put(game, format + 0x110u, failed_before);
    const u32 facet = func_08B64C80(game, holder + 0x6Cu);
    const u32 index = func_08B5C2B0(game, 0x08D77478u);
    const u32 container = word(game, holder + 0x6Cu);
    const u32 count = word(game, container + 8u);
    const u32 items = word(game, container + 4u);
    const u32 element = index < count ? word(game, items + index * 4u) : 0u;
    // The buffer of an element that exists lies below the frame.
    if (element == 0u) {
        const u32 table = static_cast<u32>(func_08B5A9FC(game) >> 32);  // throws: no such element
        put8(game, facet + 0x1Cu, 2u);
        put8(game, format, call_pointer(game, word(game, table + 0x18u), {facet, 0x25u}).v0);
        return write_field(game, format, sink, index < count ? element : entry_s7, entry_s3);
    }
    Frame scratch(game, 0x90u);
    if (s8_at(game, facet + 0x1Cu) != 0) {
        put8(game, format, u8_at(game, facet + 0x42u));
    } else {
        const u32 identity = format + 0xCu;
        for (u32 i = 0u; i < 0x100u; ++i) put8(game, identity + i, i);
        call_virtual(game, facet, 0x1Cu, {facet, identity, format + 0x10Cu, facet + 0x1Du});
        put8(game, facet + 0x1Cu, 1u);
        if (gt_libc_memcmp(game, identity, facet + 0x1Du, 0x100u) != 0u) put8(game, facet + 0x1Cu, 2u);
        put8(game, format, call_virtual(game, facet, 0x18u, {facet, 0x25u}).v0);
    }
    return write_field(game, format, sink, element, scratch.at(0u));
}

} // namespace gt::game
