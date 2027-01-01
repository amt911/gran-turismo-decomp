// Functions that share the helpers of this file.
#include "gt/globals/08CAF.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/08A5.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/fonts.hpp"

namespace gt::game {

using namespace structured;

namespace {

void copy_blocks(Game &game, u32 source, u32 target) {
    for (u32 offset = 0u; offset < 0x20u; offset += 0x10u) {
        const u32 first = word(game, source + offset);
        const u32 second = word(game, source + offset + 4u);
        const u32 third = word(game, source + offset + 8u);
        const u32 fourth = word(game, source + offset + 0xCu);
        put(game, target + offset, first);
        put(game, target + offset + 4u, second);
        put(game, target + offset + 8u, third);
        put(game, target + offset + 0xCu, fourth);
    }
}

} // namespace

// Opens two resources named by templates on the stack, then builds the two objects that use them.
GT_FUNCTION(0x08A50400u, initialize_fonts, Void, (Game &game, Ptr<Object_08A50400> self)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, error, 0u);
    const u32 first_request = frame.at(0x04u);
    const u32 second_request = frame.at(0x30u);

    constexpr u32 kFirstTemplate = data_first_font_template;
    copy_blocks(game, kFirstTemplate, first_request);
    const u32 tail8 = word(game, kFirstTemplate + 0x28u);
    const u32 tail0 = word(game, kFirstTemplate + 0x20u);
    const u32 tail4 = word(game, kFirstTemplate + 0x24u);
    put(game, first_request + 0x28u, tail8);
    put(game, first_request + 0x20u, tail0);
    put(game, first_request + 0x24u, tail4);
    put(game, first_request, self);

    constexpr u32 kSecondTemplate = data_font_second_template;
    copy_blocks(game, kSecondTemplate, second_request);
    const u32 last0 = word(game, kSecondTemplate + 0x20u);
    const u32 last8 = word(game, kSecondTemplate + 0x28u);
    const u32 last4 = word(game, kSecondTemplate + 0x24u);
    put(game, second_request + 0x20u, last0);
    put(game, second_request + 0x28u, last8);
    put(game, second_request + 0x24u, last4);
    put(game, second_request, self);

    const u32 first_handle = platform::font_new_lib(game, first_request, address_of(error));
    u32 status = error;
    self->first_handle = first_handle;
    if (status != 0u) {
        return;
    }
    const u32 second_handle = platform::font_new_lib(game, second_request, address_of(error));
    status = error;
    self->second_handle = second_handle;
    if (status != 0u) {
        return;
    }
    compute_range_start_offsets(game);
    u32 object = static_cast<u32>(operator_new(game, 0x14u));
    construct_font_entry(game, object, text_08CAF384);
    self->second_font = pointer_cast<Object_08A4FC60>(Ptr<Object_08A4F76C>(object));
    if (object != 0u) {
        if (load_font_metrics(game, object, self->first_handle, 0u) != 0u) {
            const Ptr<Object_08A4F76C> target = pointer_cast<Object_08A4F76C>(self->second_font);
            const u32 handle = self->first_handle;
            build_glyph_cache(game, target, handle, 0u);
        }
    }
    object = static_cast<u32>(operator_new(game, 0x60u));
    reset_font_object_state(game, object);
    self->first_font = object;
    if (object != 0u) open_font_and_start_worker(game, object, self->second_handle);
}

} // namespace gt::game
