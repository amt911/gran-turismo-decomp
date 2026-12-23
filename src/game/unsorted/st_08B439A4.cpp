// Structured rewrites of functions from 08B439A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B439A4 {

using namespace gt::game::structured;

namespace {

// Copy-constructs the 16-bit vector {begin, end, capacity end} at `vector` from `source`; returns its capacity end.
static u32 copy_vector_r12(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 source, u32 pad) {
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
static void drop_vector_r12(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 pad) {
    call(rt, ctx, 0x08B8A644u, {word(rt, vector), word(rt, vector + 4u), pad});
    const u32 storage = word(rt, vector);
    const u32 bytes = static_cast<u32>(signed_of(word(rt, vector + 8u) - storage) >> 1) * 2u;
    give(ctx, storage);
    if (storage != 0u) call(rt, ctx, 0x08A5BC54u, {storage, bytes, 4u});
}

} // namespace

// Finds the id with the largest key in the list of the object's +0x8DC block; when virtual +0x90 returns that id, goes on to 0x08B437C0.
void func_08B439A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        u32 best_id = 0u;
        u32 answer = 0u;
        u32 node = call(rt, ctx, 0x08B3F3C8u, {object + 0x8DCu});
        if (node == 0u) {
            answer = call_virtual(rt, ctx, object, 0x90u, {object});
        } else {
            u32 best_key = 0u;
            u32 candidate = 0u;
            u32 item = 0u;
            do {
                item = word(rt, node);
                const u32 key = u16_at(rt, item + 2u);
                node = word(rt, node + 8u);
                if (best_key < key) {
                    candidate = u16_at(rt, item);
                    best_key = key;
                }
            } while (node != 0u);
            best_id = candidate;
            // The scan's registers are still the second to fourth arguments of the virtual.
            answer = call_virtual(rt, ctx, object, 0x90u, {object, item, best_key, candidate});
        }
        if (answer != best_id) return;
    }
    tail_call(ctx, 0x08B437C0u, {object});
}

// Builds a request on the stack from a1-a3 and hands it, with a local address, to the virtual +0xB0 of the object a0.
void func_08B48258(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    GuestFrame frame(ctx, 0x570u);
    const u32 address = frame.at(0u);
    const u32 request = frame.at(0x18u);
    call(rt, ctx, 0x08B47AB8u, {request});
    put(rt, frame.at(0x2Cu), first);
    call(rt, ctx, 0x08B47AE8u, {request, second, third});
    call(rt, ctx, 0x08B3FA98u, {address});
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0xB0u);
    give(ctx, table);
    const u32 data = call(rt, ctx, 0x08B47BC0u, {request, 0u});
    const u32 size = call(rt, ctx, 0x08B47BB4u, {request});
    // v0 is still the size when the virtual starts, which an empty one gives back.
    call(rt, ctx, method, {object, address, data, size});
    call(rt, ctx, 0x08B47ACCu, {request});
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
    // The third argument of the final call: the capacity end of the last temporary made.
    u32 last_capacity = 0u;
    if (count >= 2) {
        const s32 parent = (count - 2) / 2;
        for (s32 index = parent;; --index) {
            const u32 record = first + static_cast<u32>(index) * 24u;
            const u32 high = word(rt, record + 4u), low = word(rt, record);
            put(rt, frame.at(0x24u), high);
            put(rt, frame.at(0x20u), low);
            last_capacity = copy_vector_r12(rt, ctx, frame.at(0x28u), record + 8u, frame.at(5u));
            call(rt, ctx, 0x08B8B7B4u,
                 {first, static_cast<u32>(index), static_cast<u32>(count), frame.at(0x20u), last_capacity});
            drop_vector_r12(rt, ctx, frame.at(0x28u), frame.at(4u));
            if (index == 0) break;
        }
    }
    for (u32 record = middle; record < last; record += 0x18u) {
        if (call(rt, ctx, 0x08B8A72Cu,
                 {word(rt, record + 8u), word(rt, record + 0xCu), word(rt, first + 8u), word(rt, first + 0xCu)}) == 0u) {
            continue;
        }
        // Keep the record, move the top of the heap into its place and sift the kept one in from the top.
        const u32 high = word(rt, record + 4u), low = word(rt, record);
        put(rt, frame.at(0x3Cu), high);
        put(rt, frame.at(0x38u), low);
        copy_vector_r12(rt, ctx, frame.at(0x40u), record + 8u, frame.at(3u));
        const u32 top_low = word(rt, first), top_high = word(rt, first + 4u);
        put(rt, record, top_low);
        put(rt, record + 4u, top_high);
        if (record != first) call(rt, ctx, 0x08B8AD88u, {record + 8u, first + 8u, top_low, top_high});
        const u32 kept_high = word(rt, frame.at(0x3Cu)), kept_low = word(rt, frame.at(0x38u));
        put(rt, frame.at(0xCu), kept_high);
        put(rt, frame.at(8u), kept_low);
        last_capacity = copy_vector_r12(rt, ctx, frame.at(0x10u), frame.at(0x40u), frame.at(2u));
        call(rt, ctx, 0x08B8B7B4u, {first, 0u, static_cast<u32>(count), frame.at(8u), last_capacity});
        drop_vector_r12(rt, ctx, frame.at(0x10u), frame.at(1u));
        drop_vector_r12(rt, ctx, frame.at(0x40u), frame.at(0u));
    }
    give(ctx, 0u);  // the failed `record < last` test
    call(rt, ctx, 0x08B8B9E8u, {first, middle, last_capacity});
}

} // namespace st_08B439A4
} // namespace gt::game

GT_DECOMP(0x08B439A4u, gt::game::st_08B439A4::func_08B439A4, gt::ReturnKind::Word);
GT_DECOMP(0x08B48258u, gt::game::st_08B439A4::func_08B48258, gt::ReturnKind::Word);
GT_DECOMP(0x08B8BC08u, gt::game::st_08B439A4::func_08B8BC08, gt::ReturnKind::Word);
