// Functions that share the helpers of this file.
#include "gt/globals/08CDD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void copy_block(Game &game, u32 source, u32 destination) {
    for (u32 offset = 0u; offset != 0x30u; offset += 0x10u) {
        for (u32 inner = 0u; inner != 0x10u; inner += 4u)
            put(game, destination + offset + inner, word(game, source + offset + inner));
    }
    for (u32 offset = 0u; offset != 0xCu; offset += 4u)
        put(game, destination + 0x30u + offset, word(game, source + 0x30u + offset));
}

} // namespace

GT_FUNCTION(0x089372C8u, find_largest_file_size, Word, (Game &game, Ptr<Object_089364AC>, u32 name, u32 second)) {
    GT_FRAME(0x1F0u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_180, 0x180u);
    GT_LOCAL(u8, scratch, 0x80u);
    u32 best = 0u;
    for (Ptr<u32> entry = table_mode_names; entry != data_mode_names_end; ++entry) {
        libc_strcpy(game, address_of(scratch), name);
        append_c_string_at_end(game, &scratch, *entry);
        append_c_string_at_end(game, &scratch, second);
        reset_fields_and_records(game, frame.at(0x40u));
        get_file_status(game, address_of(local_180), address_of(scratch));
        copy_block(game, address_of(local_180), address_of(local_0));
        copy_block(game, address_of(local_0), frame.at(0x40u));
        const u32 high = word(game, frame.at(0x54u));
        const u32 low = word(game, frame.at(0x50u));
        if (high > 0u || (high == 0u && best < low)) best = low;
    }
    return best;
}

} // namespace gt::game
