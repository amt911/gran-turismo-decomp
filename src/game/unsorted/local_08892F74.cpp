// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

bool length_fits(Game &game, u32 string, u32 limit) {
    const bool fits = gt_libc_strlen(game, string) < limit;
    return fits;
}

void construct_with_extra_word(Game &game, u32 dest, u32 count, u32 source) {
    u32 answer = 0u;
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (dest != 0u) {
            copy_vec4_over_default_2(game, dest, source);
            answer = word(game, source + 0x10u);
            put(game, dest + 0x10u, answer);
        }
        dest += 0x20u;
    } while (count != done);
}

} // namespace

GT_FUNCTION(0x08892F74u, set_long_text, Void, (Game &game, Ptr<Object_08892F74> base, u32 index, u32 text)) {
    bool fits;
    {
        GT_FRAME(0x10u);
        fits = length_fits(game, text, 0x7Fu);
    }
    if (fits) libc_strcpy(game, base + (index << 7u) + 0x230Cu, text);
}

GT_FUNCTION(0x08892FE4u, set_short_text, Void, (Game &game, Ptr<Object_08892F74> base, u32 index, u32 text)) {
    bool fits;
    {
        GT_FRAME(0x10u);
        fits = length_fits(game, text, 7u);
    }
    if (fits) libc_strcpy(game, base + (index << 3u) + 0x260Cu, text);
}

// constructs `count` items of 0x20 bytes at `destination` from `source` (see construct_with_extra_word)
GT_FUNCTION(0x08C0D8F8u, construct_items_from_source, Void, (Game &game, Ptr<Object_08C0D8F8> destination, u32 count, Ptr<Object_08C0D8F8_2> source)) {
    GT_FRAME(0x20u);
    construct_with_extra_word(game, destination, count, source);
}

} // namespace gt::game
