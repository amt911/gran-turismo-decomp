// Functions that share the helpers of this file.
#include "gt/types/0889.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

bool length_fits(Game &game, u32 a2, u32 limit) {
    const bool fits = gt_libc_strlen(game, a2) < limit;
    return fits;
}

void construct_with_extra_word(Game &game, u32 dest, u32 count, u32 source) {
    u32 answer = 0u;
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (dest != 0u) {
            func_0896418C(game, dest, source);
            answer = word(game, source + 0x10u);
            put(game, dest + 0x10u, answer);
        }
        dest += 0x20u;
    } while (count != done);
}

} // namespace

GT_FUNCTION(0x08892F74u, func_08892F74, Void, (Game &game, Ptr<Object_08892F74> base, u32 index, Ptr<u8> text)) {
    bool fits;
    {
        Frame frame(game, 0x10u);
        fits = length_fits(game, text, 0x7Fu);
    }
    if (fits) func_08B7BB6C(game, address_of(base->f230C[index].f0), text);
}

GT_FUNCTION(0x08892FE4u, func_08892FE4, Void, (Game &game, Ptr<Object_08892F74> base, u32 index, Ptr<u8> text)) {
    bool fits;
    {
        Frame frame(game, 0x10u);
        fits = length_fits(game, text, 7u);
    }
    if (fits) func_08B7BB6C(game, address_of(base->f260C[index].f0), text);
}

GT_FUNCTION(0x08C0D8F8u, func_08C0D8F8, Void, (Game &game, Ptr<Object_08C0D8F8> a0, u32 a1, Ptr<Object_08C0D8F8_2> a2)) {
    Frame frame(game, 0x20u);
    construct_with_extra_word(game, a0, a1, a2);
}

} // namespace gt::game
