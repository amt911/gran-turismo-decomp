// Functions that share the helpers of this file.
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

constexpr u32 kEmptyRep = 0x08D74FD0u;

u32 stream_of(Game &game, u32 self) {
    const u32 stream = word(game, self + 4u);
    if (stream == 0u) gt_core_null_object_check(game);
    return stream;
}

void release_string(Game &game, u32 chars, u32 allocator) {
    const u32 rep = chars - 0xCu;
    if (rep == kEmptyRep) return;
    if (static_cast<s32>(func_08B60804(game, chars - 4u, 0xFFFFFFFFu)) <= 0)
        func_08B8542C(game, rep);
}

} // namespace

// Serializes the script at `self` to its stream, passing a reference value `ref`; also pads and fixes up the script's string vector.
GT_FUNCTION(0x08AAADC8u, func_08AAADC8, Void, (Game &game, u32 self, u32 ref)) {
    Frame frame(game, 0x40u);
    func_08AAA2C0(game, self);

    u32 stream = stream_of(game, self);
    func_08A71B00(game, stream, word(game, 0x08CDF808u));

    stream = stream_of(game, self);
    const u32 start = call_virtual(game, stream, 0x118u, {stream}).v0;
    stream = stream_of(game, self);
    func_08C312E4(game, stream, 0u);
    func_08A76ABC(game, frame.at(0xCu), ref);
    func_08C34248(game, self, frame.at(0xCu));
    gt_core_holder_destroy(game, frame.at(0xCu));

    stream = stream_of(game, self);
    const u32 end_position = call_virtual(game, stream, 0x118u, {stream}).v0;

    const u32 vector = self + 0x38u;
    const u32 begin = word(game, vector);
    const u32 count = word(game, self + 0x34u);
    const s32 size = static_cast<s32>(word(game, self + 0x3Cu) - begin) >> 2;
    put(game, frame.at(4u), kEmptyRep + 0xCu);
    if (count < static_cast<u32>(size)) {
        func_08C311E0(game, vector, begin + count * 4u, word(game, self + 0x3Cu));
    } else {
        func_08C30F28(game, vector, word(game, self + 0x3Cu), count - static_cast<u32>(size), frame.at(4u));
    }
    release_string(game, word(game, frame.at(4u)), frame.at(1u));

    const u32 header = self + 0x24u;
    for (u32 node = word(game, self + 0x2Cu); node != header;) {
        func_08B855E0(game, word(game, self + 0x38u) + (word(game, node + 0x14u) << 2), node + 0x10u);
        node = func_08B5F100(game, node);
    }

    stream = stream_of(game, self);
    func_08A71B00(game, stream, count);
    if (count != 0u) {
        stream = word(game, self + 4u);
        for (u32 i = 0u; i != count; ++i) {
            if (stream == 0u) gt_core_null_object_check(game);
            func_08B88F44(game, frame.at(8u), word(game, self + 0x38u) + i * 4u);
            func_08C312EC(game, stream, frame.at(8u));
            release_string(game, word(game, frame.at(8u)), frame.at(0u));
            stream = word(game, self + 4u);
        }
    } else {
        stream = word(game, self + 4u);
    }

    if (stream == 0u) gt_core_null_object_check(game);
    call_virtual(game, stream, 0x114u, {stream, start});
    stream = stream_of(game, self);
    func_08C312E4(game, stream, end_position);
    func_08AA97D4(game, self);
}

} // namespace gt::game
