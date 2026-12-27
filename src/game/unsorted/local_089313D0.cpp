// Functions that share the helpers of this file.
#include "gt/functions/0893.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Builds the stream reader descriptor: its type, the static empty name, no limit, and where the value goes.
void make_reader_r2258(Game &game, u32 reader, u32 type, u32 destination) {
    put(game, reader + 4u, 0x08D74FDCu);
    put(game, reader + 8u, 0xFFFFFFFFu);
    put(game, reader + 0xCu, destination);
    put(game, reader, type);
}
// Destroys a reader descriptor: drops its reference to the name unless it is the static empty string.
void destroy_reader_r2258(Game &game, u32 reader) {
    const u32 name = word(game, reader + 4u);
    const u32 header = name - 0xCu;
    put(game, reader, 0x08CCD990u);
    if (header == 0x08D74FD0u) return;
    const s32 uses = signed_of(func_08B60804(game, name - 4u, 0xFFFFFFFFu));
    if (uses <= 0) func_08B8542C(game, header);
}

} // namespace

// Looks the record up (id 0x29), copies its five floats and six fields through out, and answers 1 on success, 0 otherwise.
GT_FUNCTION(0x089313D0u, func_089313D0, Word, (Game &game, u32 id, u32 out)) {
    Frame frame(game, 0x50u);
    const GuestResult opened = call_address(game, 0x08930074u, {0x29u, id});
    u32 result = 0u;
    if (opened.v0 != 0xFFFFFFFFu || opened.v1 != 0xFFFFFFFFu) {
        const u32 context = func_089363FC(game);
        const u32 found = func_08936584(game, context, opened.a1, opened.v0, opened.v1, frame.at(0u));
        if (found != 0u) {
            const u32 record = word(game, frame.at(0u));
            put_float(game, out + 4u, float_at(game, frame.at(4u)));
            put_float(game, out + 8u, float_at(game, frame.at(8u)));
            put_float(game, out + 0xCu, float_at(game, frame.at(0xCu)));
            put_float(game, out + 0x10u, float_at(game, frame.at(0x10u)));
            put_float(game, out + 0x14u, float_at(game, frame.at(0x14u)));
            put(game, out, record);
            for (u32 i = 0u; i < 6u; ++i) {
                const u32 current = func_089363FC(game);
                const u32 converted = func_08937D90(game, word(game, current + 0x1ECu), word(game, frame.at(0x18u + 4u * i)));
                func_08B7BB6C(game, out + 0x18u + 8u * i, converted);
            }
            const u32 half = u16_at(game, frame.at(0x34u));
            const u32 byte36 = u8_at(game, frame.at(0x36u));
            const u32 byte37 = u8_at(game, frame.at(0x37u));
            const u32 byte38 = u8_at(game, frame.at(0x38u));
            const u32 byte39 = u8_at(game, frame.at(0x39u));
            const u32 byte3A = u8_at(game, frame.at(0x3Au));
            put16(game, out + 0x4Eu, half);
            put8(game, out + 0x48u, byte36);
            put8(game, out + 0x49u, byte37);
            put8(game, out + 0x4Au, byte38);
            put8(game, out + 0x4Bu, byte39);
            put8(game, out + 0x4Cu, byte3A);
            result = 1u;
        }
    }
    return result;
}

// Reads one value from the stream (a1) through its virtual +8 into a frame slot with a temporary reader, then drops the reader.
GT_FUNCTION(0x08970938u, func_08970938, Void, (Game &game, u32, u32 stream)) {
    const Frame frame(game, 0x30u);
    const SavedAndReloaded saved(game, frame, {{16u, 0x20u}, {17u, 0x24u}, {31u, 0x28u}});
    const u32 reader = frame.at(8u);
    const u32 table = word(game, stream);
    make_reader_r2258(game, reader, 0x08CCD978u, frame.at(4u));
    call_pointer(game, word(game, table + 8u), {stream, reader, table});
    destroy_reader_r2258(game, reader);
}

// Reads a word from the stream (a1) through its virtual +8 and passes it to 0x08965DF8(object, 2, value); marks flag 0x20 of
// object+0xE4, and the first time sets bits 4-7 of object+0xE0. Returns the flags word.
GT_FUNCTION(0x08970B80u, func_08970B80, Word, (Game &game, u32 object, u32 stream)) {
    const Frame frame(game, 0x30u);
    const SavedAndReloaded saved(game, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {31u, 0x2Cu}});
    if ((word(game, object + 0xE4u) & 0x20u) == 0u) {
        put(game, object + 0xE0u, with_bit_field(word(game, object + 0xE0u), 0xFu, 4u, 4u));
    }
    const u32 reader = frame.at(8u);
    const u32 table = word(game, stream);
    make_reader_r2258(game, reader, 0x08CCD978u, frame.at(4u));
    call_pointer(game, word(game, table + 8u), {stream, reader, table});
    destroy_reader_r2258(game, reader);
    func_08965DF8(game, object, 2u, word(game, frame.at(4u)));
    const u32 flags = word(game, object + 0xE4u) | 0x20u;
    put(game, object + 0xE4u, flags);
    return flags;
}

} // namespace gt::game
