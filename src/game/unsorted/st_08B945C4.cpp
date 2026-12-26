// Structured rewrites of functions from 08B945C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B945C4 {

using namespace gt::game::structured;

// Loop test of a byte fill of [a0, a1): while not at the end, loads the word at a2 into v0 and goes on at 0x08BB88F4,
// which stores it; when at the end v0 is left alone.
void func_08BB88FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 begin = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    if (begin != end) {
        give(ctx, word(rt, source));
        tail_call(ctx, 0x08BB88F4u, {begin, end, source});
    }
}

} // namespace st_08B945C4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B945C4;

// Allocates a 0x400-byte object (0x08B62344) with vtable 0x08CBFF58 and copies the 0x3FC bytes at `source` (a2) to
// its +4; stores it at *slot (a1) and, when an old object was there, tail-calls its vtable +4 with it.
GT_FUNCTION(0x08B9C078u, func_08B9C078, Word, (Game &game, u32, u32 slot, u32 source)) {
    u32 old = 0u;
    u32 method = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 block = static_cast<u32>(func_08B62344(game, 0x400u));
        put(game, block, 0x08CBFF58u);
        const u32 copy = block + 4u;
        for (u32 offset = 0u; offset < 0x3F0u; offset += 16u) {
            // Four words are read before any is written: the two ranges may overlap.
            const u32 first = word(game, source + offset);
            const u32 second = word(game, source + offset + 4u);
            const u32 third = word(game, source + offset + 8u);
            const u32 fourth = word(game, source + offset + 0xCu);
            put(game, copy + offset, first);
            put(game, copy + offset + 4u, second);
            put(game, copy + offset + 8u, third);
            put(game, copy + offset + 0xCu, fourth);
        }
        const u32 middle = word(game, source + 0x3F4u);
        const u32 last = word(game, source + 0x3F8u);
        const u32 head = word(game, source + 0x3F0u);
        put(game, copy + 0x3F4u, middle);
        put(game, copy + 0x3F8u, last);
        put(game, copy + 0x3F0u, head);
        old = word(game, slot);
        put(game, slot, block);
        if (old == 0u) {
            return last;
        }
        const u32 table = word(game, old);
        low_word_before(game, table);
        method = word(game, table + 4u);
    }
    return call_address(game, method, {old}).v0;
}

} // namespace gt::game

GT_DECOMP(0x08BB88FCu, gt::game::st_08B945C4::func_08BB88FC, gt::ReturnKind::Word);
