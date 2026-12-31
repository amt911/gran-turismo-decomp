// Functions that share the helpers of this file.
#include "gt/globals/08D77.hpp"
#include "gt/types/08B6.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/shared.hpp"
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
    format_time_in_locale(game, target_element, buffer, 0x80u, format, word(game, format + 0x114u));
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
GT_FUNCTION(0x08C5F1C8u, TimePut_do_put, DoubleWord, (Game &game, u32, Ptr<Object_08C5F1C8_1> output, Ptr<Object_08C5F1C8_2> holder, u32, u32 value, u32 letter, u32 modifier)) {
    GT_FRAME(0x160u);
    GT_LOCAL(u32, local_13C, 0x13Cu);
    GT_LOCAL(u32, local_14C, 0x14Cu);
    // The caller's s3 and s7, as the prologue stores them: used only when the missing-element call comes back, which leaves them unset.
    const SavedAndReloaded saved(game, frame, {{16u, 0x130u}, {17u, 0x134u}, {18u, 0x138u}, {19u, 0x13Cu}, {20u, 0x140u},
                                   {21u, 0x144u}, {22u, 0x148u}, {23u, 0x14Cu}, {30u, 0x150u}, {31u, 0x154u}});
    const u32 fallback_buffer = local_13C;
    const u32 fallback_element = local_14C;
    const u32 format = frame.at(0u);
    const u32 sink = output->sink;
    const u32 failed_before = output->failed;
    put(game, format + 0x114u, value);
    put(game, format + 0x118u, static_cast<u32>(static_cast<s8>(letter)));
    put(game, format + 0x11Cu, static_cast<u32>(static_cast<s8>(modifier)));
    put(game, format + 0x110u, failed_before);
    const Ptr<Object_08C5F1C8_facet> facet = get_entry_for_locale_id(game, address_of(holder->locale));
    const u32 index = LocaleId_index_of(game, &g_time_format_facet);
    const Ptr<Object_08C5F1C8_container> container = pointer_cast<Object_08C5F1C8_container>(holder->locale.descriptor);
    const u32 count = container->count;
    const Ptr<u32> items = container->items;
    const Ptr<Object_08B61010> element = index < count ? u32(items[index]) : 0u;
    // The buffer of an element that exists lies below the frame.
    if (element == 0u) {
        const Ptr<Object_08C5F1C8_table> table = static_cast<u32>(func_08B5A9FC(game) >> 32);  // throws: no such element
        facet->f1C = 2u;
        put8(game, format, call_pointer(game, table->callback, {facet, 0x25u}).v0);
        return write_field(game, format, sink, index < count ? element.address : fallback_element, fallback_buffer);
    }
    Frame scratch(game, 0x90u);
    if (facet->f1C != 0) {
        put8(game, format, facet->f42);
    } else {
        const Ptr<Object_08C5F1C8_identity> identity = format + 0xCu;
        for (u32 i = 0u; i < 0x100u; ++i) put8(game, identity + i, i);
        call_virtual(game, facet, 0x1Cu, {facet, identity, format + 0x10Cu, facet + 0x1Du});
        facet->f1C = 1u;
        if (gt_libc_memcmp(game, identity, facet + 0x1Du, 0x100u) != 0u) facet->f1C = 2u;
        put8(game, format, call_virtual(game, facet, 0x18u, {facet, 0x25u}).v0);
    }
    return write_field(game, format, sink, element, scratch.at(0u));
}

} // namespace gt::game
