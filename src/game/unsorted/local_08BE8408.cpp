// Functions that share the helpers of this file.
#include "gt/globals/08CCF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Copies the 0x40-byte entries in [source, end) to destination, returning the destination after the last one.
u32 copy_entry_range(Game &game, u32 source, u32 end, u32 destination) {
    GT_FRAME(0x20u);
    if (source != end) {
        do {
            if (destination != 0u) {
                const u32 first = word(game, source + 4u);
                const u32 second = word(game, source + 8u);
                float values[5];
                for (unsigned i = 0; i < 5u; ++i) values[i] = float_at(game, source + 0xCu + 4u * i);
                put(game, destination + 4u, first);
                put(game, destination + 8u, second);
                for (unsigned i = 0; i < 5u; ++i) put_float(game, destination + 0xCu + 4u * i, values[i]);
                put(game, destination, methods_08CCFC90);
                copy_color_array_storage(game, destination + 0x20u, source + 0x20u);
                copy_color_array_storage(game, destination + 0x30u, source + 0x30u);
            }
            source += 0x40u;
            destination += 0x40u;
        } while (source != end);
    }
    return destination;
}

} // namespace

// Copies the 0x40-byte entries [source, end) to destination (see copy_entry_range).
GT_FUNCTION(0x08BE8408u, copy_entry_range_2, Void, (Game &game, Ptr<Object_08BE7828> source, Ptr<Object_08BE7828_1> end, Ptr<Object_08BE7828_1> destination)) {
    copy_entry_range(game, source, end, destination);
}

// The same copy of 0x40-byte entries as 0x08BE8408, returning the destination after the last one.
GT_FUNCTION(0x08BE8588u, copy_entry_range_3, Word, (Game &game, Ptr<Object_08BE7828> source, u32 end, Ptr<Object_08BE5988> destination)) {
    return copy_entry_range(game, source, end, destination);
}

// Copies the 0x40-byte entries [source, end) to destination (see copy_entry_range above).
GT_FUNCTION(0x08C0CE08u, copy_entry_range_4, Void, (Game &game, Ptr<Object_08C0CE08> source, Ptr<Object_089F7908> end, Ptr<Object_08C0CE08_2> destination)) {
    copy_entry_range(game, source, end, destination);
}

} // namespace gt::game
