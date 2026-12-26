// Functions that share the helpers of this file.
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Takes a stream object and requests a record of `size` bytes through its virtual method at slot 0x10.
// On a sentinel record it marks the stream's flags with bit 4; returns the stream.
u32 stream_sentry(Game &game, u32 stream, u32 size, u32 third, u32 fourth, u32 fifth) {
    Frame frame(game, 0x70u);
    const u32 table = word(game, stream);
    const u32 base = stream + word(game, table - 0xCu);
    if ((word(game, base + 0x14u) & 5u) != 0u) return stream;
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
    put(game, frame.at(0x00u), first);
    put(game, frame.at(0x04u), second);
    put(game, frame.at(0x08u), third_word);
    put(game, frame.at(0x0Cu), fourth_word);
    put(game, frame.at(0x10u), fifth_word);
    put(game, frame.at(0x14u), sixth_word);
    put(game, frame.at(0x18u), seventh_word);
    put(game, frame.at(0x1Cu), eighth_word);
    put(game, frame.at(0x20u), first);
    put(game, frame.at(0x24u), second);
    put(game, frame.at(0x28u), third_word);
    put(game, frame.at(0x2Cu), fourth_word);
    put(game, frame.at(0x30u), fifth_word);
    put(game, frame.at(0x34u), sixth_word);
    put(game, frame.at(0x38u), seventh_word);
    put(game, frame.at(0x3Cu), eighth_word);
    if (first == 0xFFFFFFFFu && second == first) {
        const u32 flags_base = stream + word(game, word(game, stream) - 0xCu);
        func_08C54CFC(game, flags_base, word(game, flags_base + 0x14u) | 4u);
    }
    return stream;
}

} // namespace

// Requests an 8-byte record from the stream and returns the stream.
GT_FUNCTION(0x08C55AECu, func_08C55AEC, Word, (Game &game, u32 stream, u32, u32 third, u32 fourth, u32 fifth)) {
    return stream_sentry(game, stream, 8u, third, fourth, fifth);
}

// Requests a 16-byte record from the stream and returns the stream.
GT_FUNCTION(0x08C70764u, func_08C70764, Word, (Game &game, u32 stream, u32, u32 third, u32 fourth, u32 fifth)) {
    return stream_sentry(game, stream, 0x10u, third, fourth, fifth);
}

} // namespace gt::game
