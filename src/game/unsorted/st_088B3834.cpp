// Structured rewrites of functions from 088B3834 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088B3834 {

using namespace gt::game::structured;

// Pool allocator wrapper: initialises the pool once, hands out 2 units (growing the pool when no node fits), puts them back,
// then builds the 0x338-byte object at out+4 through 0x08B62344 / 0x08B301C(object, a1, a2). a0 = out, a1, a2 = constructor args.
void func_088B3834(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kState = 0x08D75F5Cu;
    constexpr u32 kOnce = 0x08D75F50u;
    constexpr u32 kSentinel = 0x08D75F68u;
    constexpr u32 kUnitBytes = 8u;
    const u32 out = argument(ctx, 0);
    const u32 argument1 = argument(ctx, 1);
    const u32 argument2 = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    Saved saved(rt, ctx, frame, {{22u, 0x28u}, {21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u},
                                  {31u, 0x2Cu}, {16u, 0x10u}});
    put(rt, out, 0x08CC30D0u);
    put(rt, out + 4u, 0u);
    auto initialize_pool = [&]() {
        if (s8_at(rt, kOnce) != 0) return;
        if (call(rt, ctx, 0x08B6441Cu, {kOnce}) == 0u) return;
        put(rt, kState + 0x18u, 0x1001u);
        put(rt, kState + 0x0Cu, kSentinel);
        put(rt, kState + 0x10u, 0u);
        put(rt, kState + 0x04u, 0u);
        put(rt, kState + 0x08u, 0u);
        put(rt, kState + 0x14u, kSentinel);
        put(rt, kState + 0x1Cu, 0u);
        put(rt, kState + 0x20u, 0u);
        put(rt, kState + 0x24u, 0u);
        put(rt, kState, 0u);
        call(rt, ctx, 0x08B64494u, {kOnce});
        call(rt, ctx, 0x08B77B1Cu, {0x088B276Cu});
    };
    initialize_pool();
    // Ask the free list for 2 units: a node with fewer units is skipped (the walk stops when it comes back to the head),
    // and a chunk is created and inserted when nothing fits; after an insert the walk restarts from the new head.
    u32 block = 0u;
    bool taken = false;
    for (;;) {
        u32 prev = word(rt, kState + 0x14u);
        u32 node = word(rt, prev);
        for (;;) {
            const u32 units = word(rt, node + 4u);
            if (units >= 2u) {
                if (units == 2u) {
                    put(rt, prev, word(rt, node));
                } else {
                    const u32 rest = units - 2u;
                    put(rt, node + 4u, rest);
                    node += rest * kUnitBytes;
                    put(rt, node + 4u, 2u);
                }
                put(rt, kState + 0x14u, prev);
                const u32 used = word(rt, kState + 0x20u) + 2u;
                if (word(rt, kState + 0x24u) < used) put(rt, kState + 0x24u, used);
                put(rt, kState + 0x20u, used);
                block = node + 8u;
                taken = true;
                break;
            }
            if (word(rt, kState + 0x14u) == node) {
                // The head node has fewer than 2 units and the walk came full circle: create a chunk of the current size.
                u32 chunk_units = word(rt, kState + 0x18u);
                u32 chunk_bytes = chunk_units * 8u;
                if (chunk_units < 3u) {
                    chunk_units = 2u;
                    chunk_bytes = 0x10u;
                }
                const u32 chunk = call(rt, ctx, 0x08B2B4D8u, {0x10u, chunk_bytes});
                if (chunk == 0u) {
                    taken = false;
                    break;
                }
                put(rt, frame.at(0u), chunk);
                const u32 chunk_size = word(rt, kState + 0x18u);
                put(rt, kState + 0x18u, chunk_size + (chunk_size >> 1));
                const u32 begin = word(rt, kState + 0x04u);
                if (begin == word(rt, kState + 0x08u)) {
                    call(rt, ctx, 0x08BB13D4u, {kState, begin, frame.at(0u)});
                } else {
                    if (begin != 0u) put(rt, begin, chunk);
                    put(rt, kState + 0x04u, begin + 4u);
                }
                put(rt, kState + 0x1Cu, word(rt, kState + 0x1Cu) + chunk_units);
                put(rt, chunk + 4u, chunk_units);
                put(rt, kState + 0x20u, word(rt, kState + 0x20u) + chunk_units);
                // Insert the new chunk into the address-ordered free list, merging with free neighbours.
                const u32 previous = word(rt, kState + 0x14u);
                u32 insert_prev = previous;
                for (;;) {
                    const u32 next = word(rt, insert_prev);
                    const bool sorted = insert_prev < chunk;
                    const bool before_next = chunk < next;
                    const bool forward = insert_prev < next;
                    if (sorted ? (before_next || !forward) : (!forward && before_next)) break;
                    insert_prev = next;
                }
                const u32 size = word(rt, chunk + 4u);
                put(rt, kState + 0x20u, word(rt, kState + 0x20u) - size);
                const u32 following = word(rt, insert_prev);
                if (chunk + size * kUnitBytes == following) {
                    put(rt, chunk + 4u, size + word(rt, following + 4u));
                    put(rt, chunk, word(rt, following));
                } else {
                    put(rt, chunk, following);
                }
                const u32 previous_size = word(rt, insert_prev + 4u);
                if (chunk == insert_prev + previous_size * kUnitBytes) {
                    put(rt, insert_prev + 4u, previous_size + word(rt, chunk + 4u));
                    put(rt, insert_prev, word(rt, chunk));
                } else {
                    put(rt, insert_prev, chunk);
                }
                put(rt, kState + 0x14u, insert_prev);
                if (word(rt, kState + 0x14u) == 0u) {
                    taken = false;
                    break;
                }
                break;
            }
            prev = node;
            node = word(rt, prev);
        }
        if (taken) break;
        if (word(rt, kState + 0x14u) == 0u) break;
    }
    initialize_pool();
    if (taken) {
        // Put the 2 units back: walk to the insertion point, drop them from the in-use count and merge with neighbours.
        const u32 released = block - 8u;
        const u32 previous = word(rt, kState + 0x14u);
        u32 insert_prev = previous;
        for (;;) {
            const u32 next = word(rt, insert_prev);
            const bool sorted = insert_prev < released;
            const bool before_next = released < next;
            const bool forward = insert_prev < next;
            if (sorted ? (before_next || !forward) : (!forward && before_next)) break;
            insert_prev = next;
        }
        const u32 size = word(rt, released + 4u);
        put(rt, kState + 0x20u, word(rt, kState + 0x20u) - size);
        const u32 following = word(rt, insert_prev);
        if (released + size * kUnitBytes == following) {
            put(rt, released + 4u, size + word(rt, following + 4u));
            put(rt, released, word(rt, following));
        } else {
            put(rt, released, following);
        }
        const u32 previous_size = word(rt, insert_prev + 4u);
        if (released == insert_prev + previous_size * kUnitBytes) {
            put(rt, insert_prev + 4u, previous_size + word(rt, released + 4u));
            put(rt, insert_prev, word(rt, released));
        } else {
            put(rt, insert_prev, released);
        }
        put(rt, kState + 0x14u, insert_prev);
    }
    const u32 object = call(rt, ctx, 0x08B62344u, {0x338u});
    call(rt, ctx, 0x088B301Cu, {object, argument1, argument2});
    put(rt, out + 4u, object);
}

// If all required member pointers of self (+4..+0x30) are set, tail-calls the handler's virtual +0x24(handler, self + 4);
// otherwise returns 0.0.
void func_088B51AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    for (const u32 offset : {0x4u, 0x8u, 0xCu, 0x10u, 0x18u, 0x1Cu, 0x20u, 0x28u, 0x2Cu, 0x30u}) {
        if (word(rt, self + offset) == 0u) {
            give_float(ctx, 0.0f);
            return;
        }
    }
    const u32 handler = word(rt, self + 0x38u);
    const u32 vtable = word(rt, handler);
    tail_call(ctx, word(rt, vtable + 0x24u), {handler, self + 4u});
}

// If all required member pointers of self (+4..+0x30) are set, tail-calls the handler's virtual +0x2C(handler, self + 4, a1);
// otherwise returns 0.0.
void func_088B52DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 argument1 = argument(ctx, 1);
    for (const u32 offset : {0x4u, 0x8u, 0xCu, 0x10u, 0x18u, 0x1Cu, 0x20u, 0x28u, 0x2Cu, 0x30u}) {
        if (word(rt, self + offset) == 0u) {
            give_float(ctx, 0.0f);
            return;
        }
    }
    const u32 handler = word(rt, self + 0x38u);
    const u32 vtable = word(rt, handler);
    tail_call(ctx, word(rt, vtable + 0x2Cu), {handler, self + 4u, argument1});
}

// Copies a transformed set of floats from the source at a1's +4 into self: +0x28/+0x2C/+0x30 = (+0x10, +0x18, -+0x14),
// +0x34/+0x38/+0x3C = (-+0x28, -+0x30, +0x2C), +0x40/+0x44/+0x48 = (+0x1C, +0x24, -+0x20), +0x64..+0x6C = (+0x6CC, +0x6D4,
// -+0x6D0). Returns the source pointer.
void func_088B5534(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source_slot = argument(ctx, 1);
    const u32 source = word(rt, source_slot + 4u);
    put_float(rt, self + 0x28u, float_at(rt, source + 0x10u));
    put_float(rt, self + 0x2Cu, float_at(rt, source + 0x18u));
    put_float(rt, self + 0x30u, -float_at(rt, source + 0x14u));
    put_float(rt, self + 0x34u, -float_at(rt, source + 0x28u));
    put_float(rt, self + 0x38u, -float_at(rt, source + 0x30u));
    put_float(rt, self + 0x3Cu, float_at(rt, source + 0x2Cu));
    put_float(rt, self + 0x40u, float_at(rt, source + 0x1Cu));
    put_float(rt, self + 0x44u, float_at(rt, source + 0x24u));
    put_float(rt, self + 0x48u, -float_at(rt, source + 0x20u));
    put_float(rt, self + 0x64u, float_at(rt, source + 0x6CCu));
    put_float(rt, self + 0x68u, float_at(rt, source + 0x6D4u));
    const float last = -float_at(rt, source + 0x6D0u);
    put_float(rt, self + 0x6Cu, last);
    give_float(ctx, last);
    give(ctx, source);
}

// Scales the source vector at word(a1) into self: +0x4C = 0.5 * (+8), +0x50 = 0.9 * (+0xC), +0x54 = (+0),
// +0x58 = 0.5 * (+8), +0x5C = 0.1 * (+0xC), +0x60 = (+4). Then tail-calls 0x088B5534(self, a1).
void func_088B55EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source_slot = argument(ctx, 1);
    const u32 source = word(rt, source_slot);
    put_float(rt, self + 0x4Cu, float_at(rt, source + 0x8u) * 0.5f);
    put_float(rt, self + 0x50u, float_at(rt, source + 0xCu) * 0.9f);
    put_float(rt, self + 0x54u, float_at(rt, source + 0x0u));
    put_float(rt, self + 0x58u, float_at(rt, source + 0x8u) * 0.5f);
    put_float(rt, self + 0x5Cu, float_at(rt, source + 0xCu) * 0.1f);
    put_float(rt, self + 0x60u, float_at(rt, source + 0x4u));
    tail_call(ctx, 0x088B5534u, {self, source_slot});
}

// Sets up self's rotation/translation matrices from the source: 0x08B498AC(frame, frame + 4) with f12 = source +0x10 gives the
// sine/cosine pair, the 3x4 matrix at +0 and its translation at +0x30 are built, a copy at +0x40 is inverted in place
// (translation negated, rotation transposed, the 1.0 at +0x4C), +0x80/+0x84 copy source +0x20/+0x24, +0x188 is zeroed, and
// 0x088B6758(self, frame + 8) is called with the negated source +0x64/+0x68/+0x6C.
void func_088B73D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    Saved saved(rt, ctx, frame, {{17u, 0x24u}, {16u, 0x20u}, {31u, 0x28u}});

    call_float(rt, ctx, 0x08B498ACu, {frame.at(0u), frame.at(0x4u)}, {float_at(rt, source + 0x10u)});
    const float sine = float_at(rt, frame.at(0x0u));
    const float cosine = float_at(rt, frame.at(0x4u));
    put_float(rt, self + 0x0u, -cosine);
    put_float(rt, self + 0x4u, 0.0f);
    put_float(rt, self + 0x8u, sine);
    put_float(rt, self + 0xCu, 0.0f);
    put_float(rt, self + 0x10u, 0.0f);
    put_float(rt, self + 0x14u, 1.0f);
    put_float(rt, self + 0x18u, 0.0f);
    put_float(rt, self + 0x1Cu, 0.0f);
    put_float(rt, self + 0x20u, -sine);
    put_float(rt, self + 0x24u, 0.0f);
    put_float(rt, self + 0x28u, -cosine);
    put_float(rt, self + 0x2Cu, 0.0f);
    put_float(rt, self + 0x30u, float_at(rt, source + 0x4u));
    put_float(rt, self + 0x34u, float_at(rt, source + 0x8u));
    put_float(rt, self + 0x38u, float_at(rt, source + 0xCu));
    put_float(rt, self + 0x3Cu, 1.0f);
    const u32 matrix = self + 0x40u;
    for (u32 offset = 0u; offset < 0x40u; offset += 4u) put(rt, matrix + offset, word(rt, self + offset));
    auto at = [&](u32 offset) { return float_at(rt, matrix + offset); };
    const float t_x = at(0x30u), t_y = at(0x34u), t_z = at(0x38u);
    const float x = -(psp_mul(at(0x0u), t_x) + psp_mul(at(0x4u), t_y) + psp_mul(at(0x8u), t_z));
    const float y = -(psp_mul(at(0x10u), t_x) + psp_mul(at(0x14u), t_y) + psp_mul(at(0x18u), t_z));
    const float z = -(psp_mul(at(0x20u), t_x) + psp_mul(at(0x24u), t_y) + psp_mul(at(0x28u), t_z));
    put_float(rt, matrix + 0x30u, x);
    put_float(rt, matrix + 0x34u, y);
    put_float(rt, matrix + 0x38u, z);
    put_float(rt, matrix + 0x3Cu, 1.0f);
    const float m10 = at(0x10u), m20 = at(0x20u), m24 = at(0x24u), m4 = at(0x4u), m8 = at(0x8u), m18 = at(0x18u);
    put_float(rt, matrix + 0x4u, m10);
    put_float(rt, matrix + 0x8u, m20);
    put_float(rt, matrix + 0x10u, m4);
    put_float(rt, matrix + 0x18u, m24);
    put_float(rt, matrix + 0x20u, m8);
    put_float(rt, matrix + 0x24u, m18);
    put(rt, matrix + 0xCu, 0u);
    put(rt, matrix + 0x1Cu, 0u);
    put(rt, matrix + 0x2Cu, 0u);
    put_float(rt, self + 0x80u, float_at(rt, source + 0x20u));
    put_float(rt, self + 0x84u, float_at(rt, source + 0x24u));
    put(rt, self + 0x188u, 0u);
    put_float(rt, frame.at(0x8u), -float_at(rt, source + 0x64u));
    put_float(rt, frame.at(0xCu), -float_at(rt, source + 0x68u));
    put_float(rt, frame.at(0x10u), -float_at(rt, source + 0x6Cu));
    call(rt, ctx, 0x088B6758u, {self, frame.at(0x8u)});
}

} // namespace st_088B3834
} // namespace gt::game

GT_DECOMP(0x088B3834u, gt::game::st_088B3834::func_088B3834, gt::ReturnKind::Word);
GT_DECOMP(0x088B51ACu, gt::game::st_088B3834::func_088B51AC, gt::ReturnKind::Float);
GT_DECOMP(0x088B52DCu, gt::game::st_088B3834::func_088B52DC, gt::ReturnKind::Float);
GT_DECOMP(0x088B5534u, gt::game::st_088B3834::func_088B5534, gt::ReturnKind::Word);
GT_DECOMP(0x088B55ECu, gt::game::st_088B3834::func_088B55EC, gt::ReturnKind::Word);
GT_DECOMP(0x088B73D0u, gt::game::st_088B3834::func_088B73D0, gt::ReturnKind::Word);
