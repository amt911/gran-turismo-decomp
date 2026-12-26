// Structured rewrites of functions from 088B3834 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088B.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Pool allocator wrapper: initialises the pool once, hands out 2 units (growing the pool when no node fits), puts them back,
// then builds the 0x338-byte object at out+4 through 0x08B62344 / 0x08B301C(object, a1, a2). a0 = out, a1, a2 = constructor args.
GT_FUNCTION(0x088B3834u, func_088B3834, Void, (Game &game, u32 out, u32 argument1, u32 argument2)) {
    constexpr u32 kState = 0x08D75F5Cu;
    constexpr u32 kOnce = 0x08D75F50u;
    constexpr u32 kSentinel = 0x08D75F68u;
    constexpr u32 kUnitBytes = 8u;
    Frame frame(game, 0x30u);
    Saved saved(game.rt, game.ctx, frame, {{22u, 0x28u}, {21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u},
                                  {31u, 0x2Cu}, {16u, 0x10u}});
    put(game, out, 0x08CC30D0u);
    put(game, out + 4u, 0u);
    auto initialize_pool = [&]() {
        if (s8_at(game, kOnce) != 0) return;
        if (static_cast<u32>(func_08B6441C(game, kOnce)) == 0u) return;
        put(game, kState + 0x18u, 0x1001u);
        put(game, kState + 0x0Cu, kSentinel);
        put(game, kState + 0x10u, 0u);
        put(game, kState + 0x04u, 0u);
        put(game, kState + 0x08u, 0u);
        put(game, kState + 0x14u, kSentinel);
        put(game, kState + 0x1Cu, 0u);
        put(game, kState + 0x20u, 0u);
        put(game, kState + 0x24u, 0u);
        put(game, kState, 0u);
        func_08B64494(game, kOnce);
        func_08B77B1C(game, 0x088B276Cu);
    };
    initialize_pool();
    // Ask the free list for 2 units: a node with fewer units is skipped (the walk stops when it comes back to the head),
    // and a chunk is created and inserted when nothing fits; after an insert the walk restarts from the new head.
    u32 block = 0u;
    bool taken = false;
    for (;;) {
        u32 prev = word(game, kState + 0x14u);
        u32 node = word(game, prev);
        for (;;) {
            const u32 units = word(game, node + 4u);
            if (units >= 2u) {
                if (units == 2u) {
                    put(game, prev, word(game, node));
                } else {
                    const u32 rest = units - 2u;
                    put(game, node + 4u, rest);
                    node += rest * kUnitBytes;
                    put(game, node + 4u, 2u);
                }
                put(game, kState + 0x14u, prev);
                const u32 used = word(game, kState + 0x20u) + 2u;
                if (word(game, kState + 0x24u) < used) put(game, kState + 0x24u, used);
                put(game, kState + 0x20u, used);
                block = node + 8u;
                taken = true;
                break;
            }
            if (word(game, kState + 0x14u) == node) {
                // The head node has fewer than 2 units and the walk came full circle: create a chunk of the current size.
                u32 chunk_units = word(game, kState + 0x18u);
                u32 chunk_bytes = chunk_units * 8u;
                if (chunk_units < 3u) {
                    chunk_units = 2u;
                    chunk_bytes = 0x10u;
                }
                const u32 chunk = func_08B2B4D8(game, 0x10u, chunk_bytes);
                if (chunk == 0u) {
                    taken = false;
                    break;
                }
                put(game, frame.at(0u), chunk);
                const u32 chunk_size = word(game, kState + 0x18u);
                put(game, kState + 0x18u, chunk_size + (chunk_size >> 1));
                const u32 begin = word(game, kState + 0x04u);
                if (begin == word(game, kState + 0x08u)) {
                    func_08BB13D4(game, kState, begin, frame.at(0u));
                } else {
                    if (begin != 0u) put(game, begin, chunk);
                    put(game, kState + 0x04u, begin + 4u);
                }
                put(game, kState + 0x1Cu, word(game, kState + 0x1Cu) + chunk_units);
                put(game, chunk + 4u, chunk_units);
                put(game, kState + 0x20u, word(game, kState + 0x20u) + chunk_units);
                // Insert the new chunk into the address-ordered free list, merging with free neighbours.
                const u32 previous = word(game, kState + 0x14u);
                u32 insert_prev = previous;
                for (;;) {
                    const u32 next = word(game, insert_prev);
                    const bool sorted = insert_prev < chunk;
                    const bool before_next = chunk < next;
                    const bool forward = insert_prev < next;
                    if (sorted ? (before_next || !forward) : (!forward && before_next)) break;
                    insert_prev = next;
                }
                const u32 size = word(game, chunk + 4u);
                put(game, kState + 0x20u, word(game, kState + 0x20u) - size);
                const u32 following = word(game, insert_prev);
                if (chunk + size * kUnitBytes == following) {
                    put(game, chunk + 4u, size + word(game, following + 4u));
                    put(game, chunk, word(game, following));
                } else {
                    put(game, chunk, following);
                }
                const u32 previous_size = word(game, insert_prev + 4u);
                if (chunk == insert_prev + previous_size * kUnitBytes) {
                    put(game, insert_prev + 4u, previous_size + word(game, chunk + 4u));
                    put(game, insert_prev, word(game, chunk));
                } else {
                    put(game, insert_prev, chunk);
                }
                put(game, kState + 0x14u, insert_prev);
                if (word(game, kState + 0x14u) == 0u) {
                    taken = false;
                    break;
                }
                break;
            }
            prev = node;
            node = word(game, prev);
        }
        if (taken) break;
        if (word(game, kState + 0x14u) == 0u) break;
    }
    initialize_pool();
    if (taken) {
        // Put the 2 units back: walk to the insertion point, drop them from the in-use count and merge with neighbours.
        const u32 released = block - 8u;
        const u32 previous = word(game, kState + 0x14u);
        u32 insert_prev = previous;
        for (;;) {
            const u32 next = word(game, insert_prev);
            const bool sorted = insert_prev < released;
            const bool before_next = released < next;
            const bool forward = insert_prev < next;
            if (sorted ? (before_next || !forward) : (!forward && before_next)) break;
            insert_prev = next;
        }
        const u32 size = word(game, released + 4u);
        put(game, kState + 0x20u, word(game, kState + 0x20u) - size);
        const u32 following = word(game, insert_prev);
        if (released + size * kUnitBytes == following) {
            put(game, released + 4u, size + word(game, following + 4u));
            put(game, released, word(game, following));
        } else {
            put(game, released, following);
        }
        const u32 previous_size = word(game, insert_prev + 4u);
        if (released == insert_prev + previous_size * kUnitBytes) {
            put(game, insert_prev + 4u, previous_size + word(game, released + 4u));
            put(game, insert_prev, word(game, released));
        } else {
            put(game, insert_prev, released);
        }
        put(game, kState + 0x14u, insert_prev);
    }
    const u32 object = static_cast<u32>(func_08B62344(game, 0x338u));
    func_088B301C(game, object, argument1, argument2);
    put(game, out + 4u, object);
}

// If all required member pointers of self (+4..+0x30) are set, tail-calls the handler's virtual +0x24(handler, self + 4);
// otherwise returns 0.0.
GT_FUNCTION(0x088B51ACu, func_088B51AC, Float, (Game &game, u32 self)) {
    for (const u32 offset : {0x4u, 0x8u, 0xCu, 0x10u, 0x18u, 0x1Cu, 0x20u, 0x28u, 0x2Cu, 0x30u}) {
        if (word(game, self + offset) == 0u) {
            return 0.0f;
        }
    }
    const u32 handler = word(game, self + 0x38u);
    const u32 vtable = word(game, handler);
    return call_address(game, word(game, vtable + 0x24u), {handler, self + 4u}).f0;
}

// If all required member pointers of self (+4..+0x30) are set, tail-calls the handler's virtual +0x2C(handler, self + 4, a1);
// otherwise returns 0.0.
GT_FUNCTION(0x088B52DCu, func_088B52DC, Float, (Game &game, u32 self, u32 argument1)) {
    for (const u32 offset : {0x4u, 0x8u, 0xCu, 0x10u, 0x18u, 0x1Cu, 0x20u, 0x28u, 0x2Cu, 0x30u}) {
        if (word(game, self + offset) == 0u) {
            return 0.0f;
        }
    }
    const u32 handler = word(game, self + 0x38u);
    const u32 vtable = word(game, handler);
    return call_address(game, word(game, vtable + 0x2Cu), {handler, self + 4u, argument1}).f0;
}

// Sets up self's rotation/translation matrices from the source: 0x08B498AC(frame, frame + 4) with f12 = source +0x10 gives the
// sine/cosine pair, the 3x4 matrix at +0 and its translation at +0x30 are built, a copy at +0x40 is inverted in place
// (translation negated, rotation transposed, the 1.0 at +0x4C), +0x80/+0x84 copy source +0x20/+0x24, +0x188 is zeroed, and
// 0x088B6758(self, frame + 8) is called with the negated source +0x64/+0x68/+0x6C.
GT_FUNCTION(0x088B73D0u, func_088B73D0, Void, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x30u);
    Saved saved(game.rt, game.ctx, frame, {{17u, 0x24u}, {16u, 0x20u}, {31u, 0x28u}});

    func_08B498AC(game, frame.at(0u), frame.at(0x4u), float_at(game, source + 0x10u));
    const float sine = float_at(game, frame.at(0x0u));
    const float cosine = float_at(game, frame.at(0x4u));
    put_float(game, self + 0x0u, -cosine);
    put_float(game, self + 0x4u, 0.0f);
    put_float(game, self + 0x8u, sine);
    put_float(game, self + 0xCu, 0.0f);
    put_float(game, self + 0x10u, 0.0f);
    put_float(game, self + 0x14u, 1.0f);
    put_float(game, self + 0x18u, 0.0f);
    put_float(game, self + 0x1Cu, 0.0f);
    put_float(game, self + 0x20u, -sine);
    put_float(game, self + 0x24u, 0.0f);
    put_float(game, self + 0x28u, -cosine);
    put_float(game, self + 0x2Cu, 0.0f);
    put_float(game, self + 0x30u, float_at(game, source + 0x4u));
    put_float(game, self + 0x34u, float_at(game, source + 0x8u));
    put_float(game, self + 0x38u, float_at(game, source + 0xCu));
    put_float(game, self + 0x3Cu, 1.0f);
    const u32 matrix = self + 0x40u;
    for (u32 offset = 0u; offset < 0x40u; offset += 4u) put(game, matrix + offset, word(game, self + offset));
    auto at = [&](u32 offset) { return float_at(game, matrix + offset); };
    const float t_x = at(0x30u), t_y = at(0x34u), t_z = at(0x38u);
    const float x = -(psp_mul(at(0x0u), t_x) + psp_mul(at(0x4u), t_y) + psp_mul(at(0x8u), t_z));
    const float y = -(psp_mul(at(0x10u), t_x) + psp_mul(at(0x14u), t_y) + psp_mul(at(0x18u), t_z));
    const float z = -(psp_mul(at(0x20u), t_x) + psp_mul(at(0x24u), t_y) + psp_mul(at(0x28u), t_z));
    put_float(game, matrix + 0x30u, x);
    put_float(game, matrix + 0x34u, y);
    put_float(game, matrix + 0x38u, z);
    put_float(game, matrix + 0x3Cu, 1.0f);
    const float m10 = at(0x10u), m20 = at(0x20u), m24 = at(0x24u), m4 = at(0x4u), m8 = at(0x8u), m18 = at(0x18u);
    put_float(game, matrix + 0x4u, m10);
    put_float(game, matrix + 0x8u, m20);
    put_float(game, matrix + 0x10u, m4);
    put_float(game, matrix + 0x18u, m24);
    put_float(game, matrix + 0x20u, m8);
    put_float(game, matrix + 0x24u, m18);
    put(game, matrix + 0xCu, 0u);
    put(game, matrix + 0x1Cu, 0u);
    put(game, matrix + 0x2Cu, 0u);
    put_float(game, self + 0x80u, float_at(game, source + 0x20u));
    put_float(game, self + 0x84u, float_at(game, source + 0x24u));
    put(game, self + 0x188u, 0u);
    put_float(game, frame.at(0x8u), -float_at(game, source + 0x64u));
    put_float(game, frame.at(0xCu), -float_at(game, source + 0x68u));
    put_float(game, frame.at(0x10u), -float_at(game, source + 0x6Cu));
    func_088B6758(game, self, frame.at(0x8u));
}

} // namespace gt::game
