// Structured rewrites of functions from 08B840F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D74.hpp"
#include "gt/types/0882.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/sound.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B840F8 {

using namespace gt::game::structured;

namespace {

// Copy-constructs the 16-bit vector {begin, end, capacity end} at `vector` from `source`; returns its capacity end.
static u32 copy_vector_r309(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 source, u32 pad) {
    const u32 first_end = word(rt, source + 4u);
    const u32 bytes = (first_end - word(rt, source)) & ~1u;
    put(rt, vector, 0u);
    put(rt, vector + 4u, 0u);
    put(rt, vector + 8u, 0u);
    const u32 storage = call(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    const u32 capacity_end = storage + bytes;
    put(rt, vector, storage);
    put(rt, vector + 4u, storage);
    const u32 begin = word(rt, source);
    const u32 end = word(rt, source + 4u);
    put(rt, vector + 8u, capacity_end);
    const u32 filled_end = call(rt, ctx, 0x08B8A654u, {begin, end, storage, pad});
    put(rt, vector + 4u, filled_end);
    return capacity_end;
}

// Destroys the elements of the 16-bit vector at `vector` and frees its storage.
static void drop_vector_r309(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 pad) {
    call(rt, ctx, 0x08B8A644u, {word(rt, vector), word(rt, vector + 4u), pad});
    const u32 storage = word(rt, vector);
    const u32 bytes = static_cast<u32>(signed_of(word(rt, vector + 8u) - storage) >> 1) * 2u;
    give(ctx, storage);
    if (storage != 0u) call(rt, ctx, 0x08A5BC54u, {storage, bytes, 4u});
}

} // namespace

} // namespace st_08B840F8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B840F8;

// Forwards to platform::sas_set_adsr(0x08D74100, a0, a1, a2, a3, t0, t1, 0x80420000) when the module at 0x08D740F8 is up, else returns 0x80420100.
GT_FUNCTION(0x08B840F8u, func_08B840F8, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)) {
    const u32 arg0 = a0;
    const u32 arg1 = a1;
    const u32 arg2 = a2;
    const u32 arg3 = a3;
    const u32 arg4 = a4;
    const u32 arg5 = a5;
    GT_FRAME(0x10u);
    if (g_08D740F8 == 0u) {
        return 0x80420100u;
    }
    return platform::sas_set_adsr(game, data_08D74100, arg0, arg1, arg2, arg3, arg4, arg5);
}

// Partial sort of 24-byte records: makes a heap of [first, middle), swaps into it every record of [middle, last) that
// sorts before its top, and heap-sorts it.
GT_FUNCTION(0x08B8BC08u, func_08B8BC08, Void, (Game &game, Ptr<Object_08B8B33C_1> first, Ptr<Object_08B8B4A4_1> middle, Ptr<Object_08B8B4A4_1> last)) {
    GT_FRAME(0x90u);
    GT_LOCAL(u32, local_60, 0x60u);
    // Exact division by 24 (shift, then the inverse of 3): a span that is no multiple wraps, it does not round.
    const s32 count = signed_of(static_cast<u32>(signed_of(middle - first) >> 3) * 0xAAAAAAABu);
    // The third argument of the final call: the capacity end of the last temporary made. With no temporary it is still
    // the caller's s0, read back from the slot where the prologue saves it.
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x60u}});
    u32 last_capacity = local_60;
    put(game, frame.at(0x50u), middle);
    put(game, frame.at(0x54u), last);
    if (count >= 2) {
        const s32 parent = (count - 2) / 2;
        for (s32 index = parent;; --index) {
            const Ptr<Object_08B8B33C_1> record = first + static_cast<u32>(index) * 24u;
            const u32 high = record->f4;
            const u32 low = record->f0;
            put(game, frame.at(0x24u), high);
            put(game, frame.at(0x20u), low);
            last_capacity = copy_vector_r309(game.rt, game.ctx, frame.at(0x28u), record + 8u, frame.at(5u));
            func_08B8B7B4(game, pointer_cast<Object_08B8B630>(first), static_cast<u32>(index), static_cast<u32>(count), frame.at(0x20u));
            drop_vector_r309(game.rt, game.ctx, frame.at(0x28u), frame.at(4u));
            if (index == 0) break;
        }
    }
    // The bounds are read back from their frame slots, as the original does after every call.
    for (Ptr<Object_08B8BC08_record> record = word(game, frame.at(0x50u)); record < word(game, frame.at(0x54u)); ++record) {
        if (func_08B8A72C(game, pointer_cast<u16>(record->f8.f0), record->f8.f4, pointer_cast<u16>(first->f8.f0), first->f8.f4) == 0u) {
            continue;
        }
        // Keep the record, move the top of the heap into its place and sift the kept one in from the top.
        const u32 high = record->f4;
        const u32 low = record->f0;
        put(game, frame.at(0x3Cu), high);
        put(game, frame.at(0x38u), low);
        copy_vector_r309(game.rt, game.ctx, frame.at(0x40u), record + 8u, frame.at(3u));
        const u32 top_low = first->f0;
        const u32 top_high = first->f4;
        record->f0 = top_low;
        record->f4 = top_high;
        if (record != first) func_08B8AD88(game, address_of(record->f8), address_of(first->f8));
        const u32 kept_high = word(game, frame.at(0x3Cu));
        const u32 kept_low = word(game, frame.at(0x38u));
        put(game, frame.at(0xCu), kept_high);
        put(game, frame.at(8u), kept_low);
        last_capacity = copy_vector_r309(game.rt, game.ctx, frame.at(0x10u), frame.at(0x40u), frame.at(2u));
        func_08B8B7B4(game, pointer_cast<Object_08B8B630>(first), 0u, static_cast<u32>(count), frame.at(8u));
        drop_vector_r309(game.rt, game.ctx, frame.at(0x10u), frame.at(1u));
        drop_vector_r309(game.rt, game.ctx, frame.at(0x40u), frame.at(0u));
    }
      // the failed `record < last` test
    func_08B8B9E8(game, first, word(game, frame.at(0x50u)));
}

} // namespace gt::game
