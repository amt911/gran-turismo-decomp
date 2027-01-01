// Functions that share the helpers of this file.
#include "gt/globals/08CBD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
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

void destroy_with_vtable(Game &game, u32 self, u32 vtable) {
    {
        GT_FRAME(0x10u);
        put(game, self, vtable);
        const u32 held = word(game, self + 0x18u);
        if (held != 0u) {
            call_pointer(game, word(game, word(game, held)), {held, word(game, self + 0x14u)});
            put(game, self + 0x18u, 0u);
            put(game, self + 0x14u, 0u);
        }
        SlotObject_destroy(game, self);
    }
    free_memory(game, self);
}

} // namespace

GT_FUNCTION(0x088390FCu, mRaceSpec_destroy_and_free, Void, (Game &game, Ptr<mRaceSpec> self)) {
    destroy_with_vtable(game, self, methods_of_mRaceSpec);
}

// copies the 0x70-byte blocks from `source` up to `limit` to `destination`; returns the end of the copy
GT_FUNCTION(0x08C4B3C0u, copy_112_byte_records_3, Word, (Game &game, u32 source, u32 limit, u32 destination)) {
    return copy_blocks_of_0x70_in_16_byte_chunks(game, source, limit, destination);
}

} // namespace gt::game
