// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Reads the block whose 64-bit position is the pair of words at `position` into `into`. The second argument is the padding
// register before the 64-bit pair.
void load_block(Game &game, u32 position, u32 into) {
    const u32 reader = SpecDB_instance(game);
    load_record_by_key(game, reader, 0u, word(game, position), word(game, position + 4u), into);
}

// Loads three pairs of blocks listed in `buffer` and unpacks each pair to out+base (0xC0 apart), then loads the header
// block and stores its bytes (and a 4) at the four `targets` offsets of `out`.
void load_blocks(Game &game, u32 source, u32 out, u32 buffer, u32 base, const u32 (&targets)[4]) {
    GT_FRAME(0x100u);
    for (u32 index = 0u; index < 12u; ++index) put(game, frame.at(0x18u + index * 4u), word(game, buffer + 8u + index * 4u));
    for (u32 block = 0u; block < 3u; ++block) {
        load_block(game, frame.at(0x18u + block * 8u), frame.at(0x48u));
        load_block(game, frame.at(0x30u + block * 8u), frame.at(4u));
        convert_record_3(game, source, out + base + block * 0xC0u, frame.at(0x48u), frame.at(4u));
    }
    load_block(game, buffer, frame.at(0u));
    put8(game, out + targets[0], u8_at(game, frame.at(2u)));
    put8(game, out + targets[1], u8_at(game, frame.at(3u)));
    put8(game, out + targets[2], u16_at(game, frame.at(0u)));
    put8(game, out + targets[3], 4u);
}

} // namespace

// Loads the blocks of `buffer` for `source` into out+0x450.., the last bytes to out+0x1CB, +0x1C9, +0x1CD, +0x1CF.
GT_FUNCTION(0x0892E12Cu, load_upper_blocks, Void, (Game &game, Ptr<Object_0892C9F0> source, Ptr<Object_088A6068_1> out, u32 buffer)) {
    load_blocks(game, source, out, buffer, 0x450u, {0x1CBu, 0x1C9u, 0x1CDu, 0x1CFu});
}

// Loads the blocks of `buffer` for `source` into out+0x210.., the last bytes to out+0x1CA, +0x1C8, +0x1CC, +0x1CE.
GT_FUNCTION(0x0892E2A4u, load_lower_blocks, Void, (Game &game, Ptr<Object_0892C9F0> source, Ptr<Object_088A6068_1> out, u32 buffer)) {
    load_blocks(game, source, out, buffer, 0x210u, {0x1CAu, 0x1C8u, 0x1CCu, 0x1CEu});
}

} // namespace gt::game
