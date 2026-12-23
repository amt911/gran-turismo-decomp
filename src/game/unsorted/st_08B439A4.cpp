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

} // namespace st_08B439A4
} // namespace gt::game

GT_DECOMP(0x08B439A4u, gt::game::st_08B439A4::func_08B439A4, gt::ReturnKind::Word);
GT_DECOMP(0x08B48258u, gt::game::st_08B439A4::func_08B48258, gt::ReturnKind::Word);
