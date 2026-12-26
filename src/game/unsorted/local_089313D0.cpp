// Functions that share the helpers of this file.
#include "gt/functions/0893.hpp"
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

} // namespace gt::game
