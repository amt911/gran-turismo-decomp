// Structured rewrites of functions from 08B840F8 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Forwards to 0x08C7B020(0x08D74100, a0, a1, a2, a3, t0, t1, 0x80420000) when the module at 0x08D740F8 is up, else returns 0x80420100.
void func_08B840F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 arg0 = argument(ctx, 0), arg1 = argument(ctx, 1), arg2 = argument(ctx, 2), arg3 = argument(ctx, 3);
    const u32 arg4 = argument(ctx, 4), arg5 = argument(ctx, 5);
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, 0x08D740F8u) == 0u) {
        give(ctx, 0x80420100u);
        return;
    }
    call(rt, ctx, 0x08C7B020u, {0x08D74100u, arg0, arg1, arg2, arg3, arg4, arg5, 0x80420000u});
}

// Partial sort of 24-byte records: makes a heap of [first, middle), swaps into it every record of [middle, last) that
// sorts before its top, and heap-sorts it.
void func_08B8BC08(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 middle = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    GuestFrame frame(ctx, 0x90u);
    // Exact division by 24 (shift, then the inverse of 3): a span that is no multiple wraps, it does not round.
    const s32 count = signed_of(static_cast<u32>(signed_of(middle - first) >> 3) * 0xAAAAAAABu);
    // The third argument of the final call: the capacity end of the last temporary made. With no temporary it is still
    // the caller's s0, read back from the slot where the prologue saves it.
    const Saved saved(rt, ctx, frame, {{16u, 0x60u}});
    u32 last_capacity = word(rt, frame.at(0x60u));
    put(rt, frame.at(0x50u), middle);
    put(rt, frame.at(0x54u), last);
    if (count >= 2) {
        const s32 parent = (count - 2) / 2;
        for (s32 index = parent;; --index) {
            const u32 record = first + static_cast<u32>(index) * 24u;
            const u32 high = word(rt, record + 4u), low = word(rt, record);
            put(rt, frame.at(0x24u), high);
            put(rt, frame.at(0x20u), low);
            last_capacity = copy_vector_r309(rt, ctx, frame.at(0x28u), record + 8u, frame.at(5u));
            call(rt, ctx, 0x08B8B7B4u,
                 {first, static_cast<u32>(index), static_cast<u32>(count), frame.at(0x20u), last_capacity});
            drop_vector_r309(rt, ctx, frame.at(0x28u), frame.at(4u));
            if (index == 0) break;
        }
    }
    // The bounds are read back from their frame slots, as the original does after every call.
    for (u32 record = word(rt, frame.at(0x50u)); record < word(rt, frame.at(0x54u)); record += 0x18u) {
        if (call(rt, ctx, 0x08B8A72Cu,
                 {word(rt, record + 8u), word(rt, record + 0xCu), word(rt, first + 8u), word(rt, first + 0xCu)}) == 0u) {
            continue;
        }
        // Keep the record, move the top of the heap into its place and sift the kept one in from the top.
        const u32 high = word(rt, record + 4u), low = word(rt, record);
        put(rt, frame.at(0x3Cu), high);
        put(rt, frame.at(0x38u), low);
        copy_vector_r309(rt, ctx, frame.at(0x40u), record + 8u, frame.at(3u));
        const u32 top_low = word(rt, first), top_high = word(rt, first + 4u);
        put(rt, record, top_low);
        put(rt, record + 4u, top_high);
        if (record != first) call(rt, ctx, 0x08B8AD88u, {record + 8u, first + 8u, top_low, top_high});
        const u32 kept_high = word(rt, frame.at(0x3Cu)), kept_low = word(rt, frame.at(0x38u));
        put(rt, frame.at(0xCu), kept_high);
        put(rt, frame.at(8u), kept_low);
        last_capacity = copy_vector_r309(rt, ctx, frame.at(0x10u), frame.at(0x40u), frame.at(2u));
        call(rt, ctx, 0x08B8B7B4u, {first, 0u, static_cast<u32>(count), frame.at(8u), last_capacity});
        drop_vector_r309(rt, ctx, frame.at(0x10u), frame.at(1u));
        drop_vector_r309(rt, ctx, frame.at(0x40u), frame.at(0u));
    }
    give(ctx, 0u);  // the failed `record < last` test
    call(rt, ctx, 0x08B8B9E8u, {first, word(rt, frame.at(0x50u)), last_capacity});
}

} // namespace st_08B840F8
} // namespace gt::game

GT_DECOMP(0x08B840F8u, gt::game::st_08B840F8::func_08B840F8, gt::ReturnKind::Word);
GT_DECOMP(0x08B8BC08u, gt::game::st_08B840F8::func_08B8BC08, gt::ReturnKind::Word);
