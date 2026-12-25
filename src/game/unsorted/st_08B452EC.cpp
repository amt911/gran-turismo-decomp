// Structured rewrites of functions from 08B452EC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B452EC {

using namespace gt::game::structured;

// Final insertion sort of the 24-byte elements {word, word, vector of halfwords} in [first, last): insertion sort of up to 16,
// then a linear insert of each later one through a copy on the stack. Leaves the last allocation result in v0.
void func_08B8B33C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const u32 count = static_cast<u32>(signed_of(last - first) >> 3) * 0xAAAAAAABu;
    if (signed_of(count) < 17) {
        give(ctx, 1u);
        call(rt, ctx, 0x08B8B0BCu, {first, last});
        return;
    }
    const u32 threshold = first + 0x180u;
    give(ctx, 0u);
    call(rt, ctx, 0x08B8B0BCu, {first, threshold});
    if (threshold == last) return;

    const u32 copy = frame.at(8u);
    const u32 vector = frame.at(0x10u);
    for (u32 element = threshold; element != last; element += 0x18u) {
        put(rt, copy + 4u, word(rt, element + 4u));
        const u32 first_word = word(rt, element);
        put(rt, copy, first_word);
        const u32 source_begin = word(rt, element + 8u);
        const u32 bytes = (word(rt, element + 0xCu) - source_begin) & ~1u;
        put(rt, vector, 0u);
        put(rt, vector + 4u, 0u);
        put(rt, vector + 8u, 0u);
        give(ctx, first_word);
        const u32 storage = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
        const u32 capacity = storage + bytes;
        put(rt, vector, storage);
        put(rt, vector + 4u, storage);
        const u32 begin_again = word(rt, element + 8u);
        const u32 end_again = word(rt, element + 0xCu);
        put(rt, vector + 8u, capacity);
        const u32 end = call(rt, ctx, 0x08B8A654u, {begin_again, end_again, storage, frame.at(1u)});
        put(rt, vector + 4u, end);
        call(rt, ctx, 0x08B8AFE8u, {element, copy, capacity});
        call(rt, ctx, 0x08B8A644u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});

        const u32 copied = word(rt, vector);
        const u32 copied_bytes = static_cast<u32>(signed_of(word(rt, vector + 8u) - copied) >> 1) << 1;
        give(ctx, copied);
        if (copied != 0u) call(rt, ctx, 0x08A5BC54u, {copied, copied_bytes, 4u});
    }
}

} // namespace st_08B452EC
} // namespace gt::game

GT_DECOMP(0x08B8B33Cu, gt::game::st_08B452EC::func_08B8B33C, gt::ReturnKind::Word);
