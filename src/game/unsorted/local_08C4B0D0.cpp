// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 copy_blocks_of_0x70_in_16_byte_chunks(Game &game, u32 source, u32 limit, u32 destination) {
    if (source == limit) return destination;
    u32 source_cursor = source;
    u32 destination_cursor = destination;
    for (;;) {
        if (destination_cursor != 0u) {
            for (u32 offset = 0u; offset < 0x70u; offset += 0x10u) {
                u32 chunk[4];
                for (u32 word_index = 0u; word_index < 4u; ++word_index)
                    chunk[word_index] = word(game, source_cursor + offset + 4u * word_index);
                for (u32 word_index = 0u; word_index < 4u; ++word_index)
                    put(game, destination_cursor + offset + 4u * word_index, chunk[word_index]);
            }
        }
        source_cursor += 0x70u;
        const bool done = source_cursor == limit;
        destination_cursor += 0x70u;
        if (done) return destination_cursor;
    }
}

} // namespace

// copies the 0x70-byte blocks from `source` up to `end` into `destination`
GT_FUNCTION(0x08C4B0D0u, copy_112_byte_records_2, Void, (Game &game, Ptr<Object_08C4B078> source, u32 end, u32 destination)) {
    (void)(copy_blocks_of_0x70_in_16_byte_chunks(game, source, end, destination));
}

} // namespace gt::game
