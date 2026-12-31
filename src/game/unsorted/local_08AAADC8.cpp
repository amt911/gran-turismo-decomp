// Functions that share the helpers of this file.
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

constexpr u32 kEmptyRep = &g_empty_string_sentinel;

u32 stream_of(Game &game, u32 self) {
    const u32 stream = word(game, self + 4u);
    if (stream == 0u) gt_core_null_object_check(game);
    return stream;
}

void release_string(Game &game, u32 chars, u32 allocator) {
    const u32 rep = chars - 0xCu;
    if (rep == kEmptyRep) return;
    if (static_cast<s32>(exchange_and_add(game, chars - 4u, 0xFFFFFFFFu)) <= 0)
        String_free_block(game, rep);
}

} // namespace

// Serializes the script at `self` to its stream, passing a reference value `ref`; also pads and fixes up the script's string vector.
GT_FUNCTION(0x08AAADC8u, serialize_to_stream, Void, (Game &game, Ptr<Object_08AA8F38> self, Ptr<u32> ref)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    register_all_named_entries(game, self);

    u32 stream = stream_of(game, self);
    write_variable_length_integer(game, stream, g_08CDF808);

    stream = stream_of(game, self);
    const u32 start = call_virtual(game, stream, 0x118u, {stream}).v0;
    stream = stream_of(game, self);
    func_08C312E4(game, stream, 0u);
    Holder_copy_3(game, address_of(local_C), ref);
    dispatch_to_type_handler_2(game, self, &local_C);
    gt_core_holder_destroy(game, &local_C);

    stream = stream_of(game, self);
    const u32 end_position = call_virtual(game, stream, 0x118u, {stream}).v0;

    const Ptr<Object_08C30F28> vector = address_of(self->vector);
    const Ptr<Object_08AA6178_1> begin = vector->begin;
    const u32 count = word(game, self + 0x34u);
    const s32 size = static_cast<s32>(self->vector.end - begin) >> 2;
    local_4 = kEmptyRep + 0xCu;
    if (count < static_cast<u32>(size)) {
        erase_string_range(game, vector, begin + count * 4u, self->vector.end);
    } else {
        fill_insert_strings(game, vector, self->vector.end, count - static_cast<u32>(size), &local_4);
    }
    release_string(game, local_4, frame.at(1u));

    const Ptr<Object_08B5F174> header = self + 0x24u;
    for (Ptr<Object_08AAADC8_node> node = word(game, self + 0x2Cu); node != header;) {
        String_assign(game, self->vector.begin + (node->string_index << 2), address_of(node->string_value));
        node = tree_increment(game, pointer_cast<Object_08B5F100>(node));
    }

    stream = stream_of(game, self);
    write_variable_length_integer(game, stream, count);
    if (count != 0u) {
        stream = self->stream;
        for (u32 i = 0u; i != count; ++i) {
            if (stream == 0u) gt_core_null_object_check(game);
            String_copy(game, pointer_cast<Object_08B88F44>(&local_8), self->vector.begin + i * 4u);
            func_08C312EC(game, stream, &local_8);
            release_string(game, local_8, frame.at(0u));
            stream = self->stream;
        }
    } else {
        stream = self->stream;
    }

    if (stream == 0u) gt_core_null_object_check(game);
    call_virtual(game, stream, 0x114u, {stream, start});
    stream = stream_of(game, self);
    func_08C312E4(game, stream, end_position);
    clear_all_containers(game, self);
}

} // namespace gt::game
