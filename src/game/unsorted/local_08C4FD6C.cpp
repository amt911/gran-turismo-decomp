// Functions that share the helpers of this file.
#include "gt/types/08C4.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

static u32 scaled_count(float scale, u32 count) {
    const float product = psp_mul(scale, static_cast<float>(count));
    if (2147483648.0f <= product) return static_cast<u32>(gt::trunc_word(product - 2147483648.0f)) | 0x80000000u;
    return static_cast<u32>(gt::trunc_word(product));
}

} // namespace

// Walks the ring (object, count, source, visitor, bounds {limit, span}): positions at or past `limit` are moved up
// by `span` for both the index and the value passed to visitor(object, position, target).
GT_FUNCTION(0x08C4FD6Cu, shuffle_ring_elements, Void, (Game &game, Ptr<u8> object, u32 count, Ptr<Object_08B1EDE8> source, u32 visitor, Ptr<Object_08C4FD6C_4> bounds)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    const SavedAndReloaded saved(game, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                   {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {31u, 0x34u}});
    const u32 span = bounds->span;
    const u32 limit = bounds->f0;
    const u32 linear_count = count < limit ? count : count - span;
    const u32 rounds = linear_count - 1u;
    local_0 = object;
    if (rounds == 0u) return;
    u32 index = rounds;
    u32 wrapped_index = rounds + span;
    for (u32 round = 0u; round != rounds; ++round) {
        const u32 position = index < limit ? index : wrapped_index;
        const float scale = get_random_unit_float(game, source);
        const u32 chosen = scaled_count(scale, index + 1u);
        wrapped_index -= 1u;
        index -= 1u;
        // a chosen value at or past `limit` moves up by `span` too
        const u32 target = chosen < limit ? chosen : chosen + span;
        call_pointer(game, visitor, {local_0, position, target});
    }
}

} // namespace gt::game
