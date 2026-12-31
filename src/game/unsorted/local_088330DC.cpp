// Functions that share the helpers of this file.
#include "gt/types/0883.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/sound.hpp"


namespace gt::game {

using namespace structured;

namespace {

// The script context that `source` holds: a temporary holder at `holder` receives it and is destroyed afterwards.
u32 script_context_010(Game &game, u32 holder, u32 source) {
    mOrganizer_holder_from(game, holder, source);
    const u32 held = word(game, holder);
    if (held == 0u) gt_core_null_object_check(game);
    const u32 context = func_088294D0(game, held);
    gt_core_holder_destroy(game, holder);
    return context;
}

// Moves what `holder` holds to `destination` and destroys `holder`; gives the result of the destruction.
u32 move_holder_010(Game &game, u32 destination, u32 holder) {
    if (destination != holder) gt_core_holder_reset(game, destination, word(game, holder));
    return gt_core_holder_destroy(game, holder);
}

} // namespace

// Builds an array of integer objects from the signed halfwords at table+0x560 (their number at table+6), the table
// coming from the context of `source`, and assigns the array to `destination`.
GT_FUNCTION(0x088330DCu, MOrganizer_getCarBestOrderList, Word, (Game &game, u32 destination, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const u32 context = script_context_010(game, address_of(local_4), source);
    const Ptr<Object_088936D4> member = func_0885EE58(game, context);
    const Ptr<Object_088330DC_table> table = get_current_block_address(game, member);
    const s32 count = table->count;
    ArrayObject_make(game, &local_8, static_cast<u32>(count));
    for (s32 index = 0; index < count; ++index) {
        const Ptr<Object_088330DC_array> array = local_8;
        const u32 value = static_cast<u32>(table->best_order_list[index]);
        const u32 element = array->best_order_list + static_cast<u32>(index) * 4u;
        adhoc_new_integer_object(game, address_of(local_0), value);
        move_holder_010(game, element, address_of(local_0));
    }
    return move_holder_010(game, destination, address_of(local_8));
}

// Stores in `destination` an integer object with what 0x088D698C reads for the context of `source`.
GT_FUNCTION(0x08833FCCu, MOrganizer_getDriverDebugFlag, Word, (Game &game, u32 destination, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_0881B068> context = script_context_010(game, address_of(local_4), source);
    func_0885EDF8(game, context);
    const u32 value = func_088D698C(game);
    adhoc_new_integer_object(game, address_of(local_0), value);
    return move_holder_010(game, destination, address_of(local_0));
}

// Reads a range (offset, length, position) of `file` that must lie in [lower, lower + span] and copies it from `stream`
// (virtual slots 0x1C size, 0x14 seek, 0x10 read). `flag` (optional) is set to 1 on a short read.
// Gives the bytes read, 0 for nothing to read, -1 for a failure.
GT_FUNCTION(0x08AC4CB8u, feed_mp3_stream_data, Word, (Game &game, u32 file, u32 stream, u32 lower, u32 span, Ptr<u8> flag)) {
    constexpr u32 failure = 0xFFFFFFFFu;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    if (flag != 0u) *flag = 0u;
    local_0 = 0u;
    local_4 = 0u;
    put(game, frame.at(8u), 0u);
    if (platform::mp3_get_info_to_add_stream_data(game, file, address_of(local_0), address_of(local_4), frame.at(8u)) < 0) return failure;
    const u32 offset = local_0;
    const u32 length = local_4;
    const u32 upper = span + lower;
    if (offset == 0u || length == 0u) return 0u;
    if (offset < lower || offset >= upper || offset + length < lower || offset + length > upper) return failure;
    const GuestResult info = call_virtual(game, stream, 0x1Cu, {stream});
    const u32 position = word(game, frame.at(8u));
    const u32 size_low = word(game, info.v0 + 0xB8u);
    const u32 size_high = word(game, info.v0 + 0xBCu);
    if (static_cast<s32>(position) < 0) return failure;
    const u32 position_high = 0u;
    if (size_high == position_high && position >= size_low) return failure;
    if (s32_at(game, address_of(local_4)) <= 0) return 0u;
    const GuestResult sought = call_virtual(game, stream, 0x14u, {stream, 0u, position, position_high});
    if (static_cast<s32>(sought.v1) < 0) return failure;
    const u32 wanted_offset = local_0;
    const u32 wanted_length = local_4;
    const u32 got = call_virtual(game, stream, 0x10u, {stream, wanted_offset, wanted_length}).v0;
    const s32 count = static_cast<s32>(got);
    if (count < 0) return failure;
    if (flag != 0u && count < s32_at(game, address_of(local_4))) *flag = 1u;
    if (count > 0 && platform::mp3_notify_add_stream_data(game, file, got) < 0) return failure;
    return got;
}

} // namespace gt::game
