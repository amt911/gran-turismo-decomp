// Structured rewrites of functions from 088B3834 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088B.hpp"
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
GT_FUNCTION(0x088B3834u, Class_08CC30D0_construct_2, Void, (Game &game, Ptr<Object_088984E4> out, u32 argument1, Ptr<Object_08865F04_2> argument2)) {
    constexpr u32 kState = &g_pool_state;
    constexpr u32 kOnce = &g_pool_state_is_ready;
    constexpr u32 kSentinel = &g_pool_list_sentinel;
    constexpr u32 kUnitBytes = 8u;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08BB13D4_2, local_0, 0u);
    Saved saved(game.rt, game.ctx, frame, {{22u, 0x28u}, {21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u},
                                  {31u, 0x2Cu}, {16u, 0x10u}});
    out->method_table = pointer_cast<Object_08898570_vtable>(methods_08CC30D0);
    out->member = 0u;
    auto initialize_pool = [&]() {
        if (s8_at(game, kOnce) != 0) return;
        if (static_cast<u32>(cxa_guard_acquire(game, kOnce)) == 0u) return;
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
        cxa_guard_release(game, kOnce);
        libc_atexit(game, 0x088B276Cu);
    };
    initialize_pool();
    // Ask the free list for 2 units: a node with fewer units is skipped (the walk stops when it comes back to the head),
    // and a chunk is created and inserted when nothing fits; after an insert the walk restarts from the new head.
    u32 block = 0u;
    bool taken = false;
    for (;;) {
        Ptr<Object_088B3834_prev> prev = word(game, kState + 0x14u);
        u32 node = prev->node;
        for (;;) {
            const u32 units = word(game, node + 4u);
            if (units >= 2u) {
                if (units == 2u) {
                    prev->node = word(game, node);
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
                const Ptr<Object_088B3834_chunk> chunk = allocate_aligned_with_retry(game, 0x10u, chunk_bytes);
                if (chunk == 0u) {
                    taken = false;
                    break;
                }
                local_0.f0 = chunk;
                const u32 chunk_size = word(game, kState + 0x18u);
                put(game, kState + 0x18u, chunk_size + (chunk_size >> 1));
                const Ptr<Object_088B3834_begin> begin = word(game, kState + 0x04u);
                if (begin == word(game, kState + 0x08u)) {
                    insert_word_with_malloc_growth(game, kState, pointer_cast<Object_08BB13D4_1>(begin), &local_0);
                } else {
                    if (begin != 0u) begin->chunk = chunk;
                    put(game, kState + 0x04u, begin + 4u);
                }
                put(game, kState + 0x1Cu, word(game, kState + 0x1Cu) + chunk_units);
                chunk->units = chunk_units;
                put(game, kState + 0x20u, word(game, kState + 0x20u) + chunk_units);
                // Insert the new chunk into the address-ordered free list, merging with free neighbours.
                const Ptr<Object_088B3834_chunk> previous = word(game, kState + 0x14u);
                Ptr<Object_088B3834_chunk> insert_prev = previous;
                for (;;) {
                    const Ptr<Object_088B3834_chunk> next = insert_prev->next;
                    const bool sorted = insert_prev < chunk;
                    const bool before_next = chunk < next;
                    const bool forward = insert_prev < next;
                    if (sorted ? (before_next || !forward) : (!forward && before_next)) break;
                    insert_prev = next;
                }
                const u32 size = chunk->units;
                put(game, kState + 0x20u, word(game, kState + 0x20u) - size);
                const Ptr<Object_088B3834_chunk> following = insert_prev->next;
                if (chunk + size * kUnitBytes == following) {
                    chunk->units = size + following->units;
                    chunk->next = following->next;
                } else {
                    chunk->next = following;
                }
                const u32 previous_size = insert_prev->units;
                if (chunk == insert_prev + previous_size * kUnitBytes) {
                    insert_prev->units = previous_size + chunk->units;
                    insert_prev->next = chunk->next;
                } else {
                    insert_prev->next = chunk;
                }
                put(game, kState + 0x14u, insert_prev);
                if (word(game, kState + 0x14u) == 0u) {
                    taken = false;
                    break;
                }
                break;
            }
            prev = node;
            node = prev->node;
        }
        if (taken) break;
        if (word(game, kState + 0x14u) == 0u) break;
    }
    initialize_pool();
    if (taken) {
        // Put the 2 units back: walk to the insertion point, drop them from the in-use count and merge with neighbours.
        const Ptr<Object_088B3834_following> released = block - 8u;
        const Ptr<Object_088B3834_following> previous = word(game, kState + 0x14u);
        Ptr<Object_088B3834_following> insert_prev = previous;
        for (;;) {
            const Ptr<Object_088B3834_following> next = insert_prev->next;
            const bool sorted = insert_prev < released;
            const bool before_next = released < next;
            const bool forward = insert_prev < next;
            if (sorted ? (before_next || !forward) : (!forward && before_next)) break;
            insert_prev = next;
        }
        const u32 size = released->size;
        put(game, kState + 0x20u, word(game, kState + 0x20u) - size);
        const Ptr<Object_088B3834_following> following = insert_prev->next;
        if (released + size * kUnitBytes == following) {
            released->size = size + following->size;
            released->next = following->next;
        } else {
            released->next = following;
        }
        const u32 previous_size = insert_prev->size;
        if (released == insert_prev + previous_size * kUnitBytes) {
            insert_prev->size = previous_size + released->size;
            insert_prev->next = released->next;
        } else {
            insert_prev->next = released;
        }
        put(game, kState + 0x14u, insert_prev);
    }
    const Ptr<Object_088B16E0> object = static_cast<u32>(operator_new(game, 0x338u));
    construct_embedded_pool_object(game, object, argument1, argument2);
    out->member = object;
}

// If all required member pointers of self (+4..+0x30) are set, tail-calls the handler's virtual +0x24(handler, self + 4);
// otherwise returns 0.0.
GT_FUNCTION(0x088B51ACu, Class_08CC31B8_get_member_value_if_complete, Float, (Game &game, Ptr<Object_088B4398> self)) {
    for (const u32 offset : {0x4u, 0x8u, 0xCu, 0x10u, 0x18u, 0x1Cu, 0x20u, 0x28u, 0x2Cu, 0x30u}) {
        if (word(game, self + offset) == 0u) {
            return 0.0f;
        }
    }
    const Ptr<Object_088B43A8_member> handler = self->member;
    const Ptr<Object_088B43A8_table> vtable = handler->method_table;
    return call_pointer(game, vtable->member_value_method, {handler, self + 4u}).f0;
}

// If all required member pointers of self (+4..+0x30) are set, tail-calls the handler's virtual +0x2C(handler, self + 4, a1);
// otherwise returns 0.0.
GT_FUNCTION(0x088B52DCu, Class_08CC31B8_call_handler_if_loaded, Float, (Game &game, Ptr<Object_088B4398> self, u32 argument1)) {
    for (const u32 offset : {0x4u, 0x8u, 0xCu, 0x10u, 0x18u, 0x1Cu, 0x20u, 0x28u, 0x2Cu, 0x30u}) {
        if (word(game, self + offset) == 0u) {
            return 0.0f;
        }
    }
    const Ptr<Object_088B43A8_member> handler = self->member;
    const Ptr<Object_088B43A8_table> vtable = handler->method_table;
    return call_pointer(game, vtable->handler_method, {handler, self + 4u, argument1}).f0;
}

// Sets up self's rotation/translation matrices from the source: 0x08B498AC(frame, frame + 4) with f12 = source +0x10 gives the
// sine/cosine pair, the 3x4 matrix at +0 and its translation at +0x30 are built, a copy at +0x40 is inverted in place
// (translation negated, rotation transposed, the 1.0 at +0x4C), +0x80/+0x84 copy source +0x20/+0x24, +0x188 is zeroed, and
// 0x088B6758(self, frame + 8) is called with the negated source +0x64/+0x68/+0x6C.
GT_FUNCTION(0x088B73D0u, set_up_transform_matrices, Void, (Game &game, Ptr<Object_088B6758> self, Ptr<Object_088B73D0_1> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(Vector3, local_8, 8u);
    Saved saved(game.rt, game.ctx, frame, {{17u, 0x24u}, {16u, 0x20u}, {31u, 0x28u}});

    compute_sine_cosine(game, address_of(local_0), &local_4, source->angle);
    const float sine = local_0;
    const float cosine = local_4;
    self->matrix_00 = -cosine;
    self->matrix_01 = 0.0f;
    self->matrix_02 = sine;
    self->matrix_03 = 0.0f;
    self->matrix_10 = 0.0f;
    self->matrix_11 = 1.0f;
    self->matrix_12 = 0.0f;
    self->matrix_13 = 0.0f;
    self->matrix_20 = -sine;
    self->matrix_21 = 0.0f;
    self->matrix_22 = -cosine;
    self->matrix_23 = 0.0f;
    self->translation_x = source->f4;
    self->translation_y = source->f8;
    self->translation_z = source->fC;
    self->matrix_33 = 1.0f;
    const Ptr<Object_088B6758_m> matrix = address_of(self->matrix);
    for (u32 offset = 0u; offset < 0x40u; offset += 4u) put(game, matrix + offset, word(game, self + offset));
    auto at = [&](u32 offset) { return float_at(game, matrix + offset); };
    const float t_x = at(0x30u), t_y = at(0x34u), t_z = at(0x38u);
    const float x = -(psp_mul(at(0x0u), t_x) + psp_mul(at(0x4u), t_y) + psp_mul(at(0x8u), t_z));
    const float y = -(psp_mul(at(0x10u), t_x) + psp_mul(at(0x14u), t_y) + psp_mul(at(0x18u), t_z));
    const float z = -(psp_mul(at(0x20u), t_x) + psp_mul(at(0x24u), t_y) + psp_mul(at(0x28u), t_z));
    matrix->translation_x = x;
    matrix->translation_y = y;
    matrix->translation_z = z;
    matrix->matrix_33 = 1.0f;
    const float m10 = at(0x10u), m20 = at(0x20u), m24 = at(0x24u), m4 = at(0x4u), m8 = at(0x8u), m18 = at(0x18u);
    matrix->matrix_01 = m10;
    matrix->matrix_02 = m20;
    matrix->matrix_10 = m4;
    matrix->matrix_12 = m24;
    matrix->matrix_20 = m8;
    matrix->matrix_21 = m18;
    matrix->matrix_03 = 0u;
    matrix->matrix_13 = 0u;
    matrix->matrix_23 = 0u;
    self->f80 = source->f20;
    self->f84 = source->f24;
    self->f188 = 0u;
    local_8.x = -source->f64;
    local_8.y = -source->f68;
    local_8.z = -source->f6C;
    transform_vector_by_matrix(game, self, &local_8);
}

} // namespace gt::game
