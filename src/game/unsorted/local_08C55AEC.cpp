// Functions that share the helpers of this file.
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/stream_failure.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Takes a stream object and requests a record of `size` bytes through its virtual method at slot 0x10.
// On a sentinel record it marks the stream's flags with bit 4; returns the stream.
u32 stream_sentry(Game &game, u32 stream, u32 size, u32 third, u32 fourth, u32 fifth) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(u32, local_24, 0x24u);
    GT_LOCAL(u32, local_28, 0x28u);
    GT_LOCAL(u32, local_2C, 0x2Cu);
    GT_LOCAL(u32, local_30, 0x30u);
    GT_LOCAL(u32, local_34, 0x34u);
    GT_LOCAL(u32, local_38, 0x38u);
    GT_LOCAL(u32, local_3C, 0x3Cu);
    const u32 table = word(game, stream);
    const u32 base = stream + word(game, table - 0xCu);
    if ((word(game, base + 0x14u) & 5u) != 0u) return stream;
    catching(game, [&] {
        const u32 buffer = word(game, base + 0x78u);
        call_virtual(game, buffer, 0x10u, {frame.at(0x40u), buffer, third, fourth, fifth, size});
        const u32 first = word(game, frame.at(0x40u));
        const u32 second = word(game, frame.at(0x44u));
        const u32 third_word = word(game, frame.at(0x48u));
        const u32 fourth_word = word(game, frame.at(0x4Cu));
        const u32 fifth_word = word(game, frame.at(0x50u));
        const u32 sixth_word = word(game, frame.at(0x54u));
        const u32 seventh_word = word(game, frame.at(0x58u));
        const u32 eighth_word = word(game, frame.at(0x5Cu));
        local_0 = first;
        local_4 = second;
        local_8 = third_word;
        local_C = fourth_word;
        local_10 = fifth_word;
        local_14 = sixth_word;
        local_18 = seventh_word;
        local_1C = eighth_word;
        local_20 = first;
        local_24 = second;
        local_28 = third_word;
        local_2C = fourth_word;
        local_30 = fifth_word;
        local_34 = sixth_word;
        local_38 = seventh_word;
        local_3C = eighth_word;
        if (first == 0xFFFFFFFFu && second == first) {
            const u32 flags_base = stream + word(game, word(game, stream) - 0xCu);
            Ios_clear(game, flags_base, word(game, flags_base + 0x14u) | 4u);
        }
    }, [&](u32 exception) { mark_stream(game, stream, exception); });
    return stream;
}

} // namespace

// Requests an 8-byte record from the stream and returns the stream.
GT_FUNCTION(0x08C55AECu, read_eight_byte_record, Word, (Game &game, u32 stream, u32, u32 third, u32 fourth, u32 fifth)) {
    return stream_sentry(game, stream, 8u, third, fourth, fifth);
}

// Requests a 16-byte record from the stream and returns the stream.
GT_FUNCTION(0x08C70764u, request_stream_record, Word, (Game &game, u32 stream, u32, u32 third, u32 fourth, u32 fifth)) {
    return stream_sentry(game, stream, 0x10u, third, fourth, fifth);
}

} // namespace gt::game
