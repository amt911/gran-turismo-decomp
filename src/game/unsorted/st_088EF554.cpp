// Structured rewrites of functions from 088EF554 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C89.hpp"
#include "gt/globals/08C8A.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/drawing.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088EF554 {

using namespace gt::game::structured;

namespace {

// Stores `value` at `address` as a byte-swapped (big-endian) halfword and returns the swapped register, as `wsbh` + `sh`.
static void put_swapped_327(Runtime &rt, AllegrexContext &ctx, u32 address, u32 value) {
    const u32 swapped = ((value & 0x00FF00FFu) << 8) | ((value >> 8) & 0x00FF00FFu);
    put16(rt, address, swapped);
    give(ctx, swapped);
}

// The teardown two destructors share: frees the buffers at +0xDC and +0xD4, hands +0xCC back to the owner at +0xD0
// (its virtual slot 0), finishes the member at +0xBC and leaves the base vtable.
static void release_members_327(Runtime &rt, AllegrexContext &ctx, u32 object) {
    const u32 first = word(rt, object + 0xDCu);
    put(rt, object, methods_08CC3A50);
    if (first != 0u) call(rt, ctx, 0x08B61FC0u, {first});
    put(rt, object + 0xE0u, 0u);
    const u32 second = word(rt, object + 0xD4u);
    put(rt, object + 0xDCu, 0u);
    if (second != 0u) call(rt, ctx, 0x08B61FC0u, {second});
    put(rt, object + 0xD8u, 0u);
    put(rt, object + 0xD4u, 0u);
    const u32 owner = word(rt, object + 0xD0u);
    if (owner != 0u) {
        call_virtual(rt, ctx, owner, 0u, {owner, word(rt, object + 0xCCu)});
        put(rt, object + 0xD0u, 0u);
        put(rt, object + 0xCCu, 0u);
    }
    call(rt, ctx, 0x088AFB14u, {object + 0xBCu});
    put(rt, object, methods_08CC3AA8);
}

} // namespace

} // namespace st_088EF554
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088EF554;

// Sets the byte at object+0x92, then for field `index` (below 0x33) and a non-negative `value`: clamps the value to the
// limits at 0x08C89F6C[index] and stores it in that field, as a byte or a big-endian halfword (jump table 0x08C8A120).
GT_FUNCTION(0x088EF554u, set_clamped_field, Void, (Game &game, Ptr<Object_088EF554> object, u32 index, s32 value)) {
    object->f92 = 1u;
    if (index >= 0x33u) {
        return;
    }
    if (value < 0) {
          // the upper half of the limits' address, loaded in the delay slot
        return;
    }
    const Ptr<Object_088EF554_limits> limits = data_clamped_field_limits + index * 8u;
    const s32 low = limits->f0;
    const s32 high = limits->upper_limit;
    const s32 raised = value > low ? value : low;
    const u32 clamped = static_cast<u32>(high < raised ? high : raised);
    const u32 handler = methods_08C8A120[index];
    switch (handler) {
    case 0x088EF5A8u: object->fA = clamped; break;
    case 0x088EF5B0u: object->fB = clamped; break;
    case 0x088EF5B8u: put_swapped_327(game.rt, game.ctx, object + 0xCu, clamped); break;
    case 0x088EF5C8u: put_swapped_327(game.rt, game.ctx, object + 0xEu, clamped); break;
    case 0x088EF5D8u: object->f10 = clamped; break;
    case 0x088EF5E0u: object->f11 = clamped; break;
    case 0x088EF5E8u: put_swapped_327(game.rt, game.ctx, object + 0x12u, clamped); break;
    case 0x088EF5F8u: put_swapped_327(game.rt, game.ctx, object + 0x14u, clamped); break;
    case 0x088EF608u: object->f16 = clamped; break;
    case 0x088EF610u: object->f17 = clamped; break;
    case 0x088EF618u: put_swapped_327(game.rt, game.ctx, object + 0x18u, clamped); break;
    case 0x088EF628u: put_swapped_327(game.rt, game.ctx, object + 0x1Au, clamped); break;
    case 0x088EF638u: object->f6C = clamped; break;
    case 0x088EF640u: object->f6D = clamped; break;
    case 0x088EF648u: put_swapped_327(game.rt, game.ctx, object + 0x6Eu, clamped); break;
    case 0x088EF658u: put_swapped_327(game.rt, game.ctx, object + 0x70u, clamped); break;
    case 0x088EF668u: object->f1C = clamped; break;
    case 0x088EF670u: object->f1D = clamped; break;
    case 0x088EF678u: object->f9 = clamped; break;
    case 0x088EF680u: object->f8 = clamped; break;
    case 0x088EF688u: object->f4 = clamped; break;
    case 0x088EF690u: object->f5 = clamped; break;
    case 0x088EF698u: put_swapped_327(game.rt, game.ctx, object + 0x6u, clamped); break;
    case 0x088EF6A8u: object->f1 = clamped; break;
    case 0x088EF6B0u: put_swapped_327(game.rt, game.ctx, object + 0x2u, clamped); break;
    case 0x088EF6C0u: object->f7A = clamped; break;
    case 0x088EF6C8u: object->f7B = clamped; break;
    case 0x088EF6D0u: object->f1E = clamped; break;
    case 0x088EF6D8u: object->f1F = clamped; break;
    case 0x088EF6E0u: object->f20 = clamped; break;
    case 0x088EF6E8u: put_swapped_327(game.rt, game.ctx, object + 0x66u, clamped); break;
    case 0x088EF6F8u: object->f68 = clamped; break;
    case 0x088EF700u: object->f6B = clamped; break;
    case 0x088EF708u: object->f69 = clamped; break;
    case 0x088EF710u: object->f6A = clamped; break;
    case 0x088EF718u: object->f73 = clamped; break;
    case 0x088EF720u: object->f72 = clamped; break;
    case 0x088EF728u: put_swapped_327(game.rt, game.ctx, object + 0x74u, clamped); break;
    case 0x088EF738u: put_swapped_327(game.rt, game.ctx, object + 0x76u, clamped); break;
    case 0x088EF748u: put_swapped_327(game.rt, game.ctx, object + 0x7Cu, clamped); break;
    case 0x088EF758u: object->f78 = clamped; break;
    case 0x088EF760u: object->f21 = clamped; break;
    case 0x088EF768u: object->f64 = clamped; break;
    case 0x088EF770u: object->f65 = clamped; break;
    case 0x088EF778u: object->f22 = clamped; break;
    case 0x088EF780u: object->f23 = clamped; break;
    case 0x088EF788u: object->f79 = clamped; break;
    case 0x088EF790u: object->f7E = clamped; break;
    case 0x088EF798u: object->f7F = clamped; break;
    case 0x088EF7A0u: object->f80 = clamped; break;
    case 0x088EF7A8u: object->f81 = clamped; break;
    default: break;  // the shared exit: nothing stored
    }
}

// Size of a block: the two sizes from 0x088F0FF8 and 0x088F0ED8 plus 0x18, rounded down to 16.
GT_FUNCTION(0x088EF8C4u, compute_block_size, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 first = func_088F0FF8(game);
    const u32 second = func_088F0ED8(game);
    return (first + second + 0x18u) & ~0xFu;
}

// Destructor of `object`: releases its members and continues in 0x08B64654.
GT_FUNCTION(0x088EF93Cu, Class_08CC3A50_destroy_and_free, Void, (Game &game, Ptr<Object_088DB5CC_1> object)) {
    {
        GT_FRAME(0x10u);
        release_members_327(game.rt, game.ctx, object);
    }
    operator_delete(game, object);
}

// Removes entry `index` of the list at object+0xDC: 0x08BB8A64 erases it, the freed last slot gets -1, the flag byte
// of the index is cleared and 0x088EFC00 is told. An index outside the list does nothing.
GT_FUNCTION(0x088EFC74u, Class_08CC3A50_remove_list_entry, Void, (Game &game, Ptr<Object_088DB5CC_1> object, u32 index)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08BB8A38_3, index_slot, 0u);
    index_slot.index = index;
    if (signed_of(index) < 0) return;
    if (signed_of(index) >= signed_of(object->count)) {
        return;
    }
    const Ptr<u16> last = remove_halfwords_equal_to(game, object->begin, object->end, &index_slot);
    object->end = last;
    const u32 length = object->count;
    const Ptr<u16> end = address_of(object->begin[length]);
    if (last != end) *last = 0xFFFFFFFFu;
    const Ptr<u8> flag = word(game, object + 0xD4u) + index_slot.index;
    *flag = 0u;
    update_flag_bit(game, object, index_slot.index);
}

// Destructor of `object` without the base step: releases its members.
GT_FUNCTION(0x088F0AD8u, Class_08CC3A50_destroy, Word, (Game &game, Ptr<Object_088DB5CC_1> object)) {
    GT_FRAME(0x10u);
    release_members_327(game.rt, game.ctx, object);
    return methods_08CC3AA8;
}

// Asks the holder at source+8 (virtual +0x20, argument a2) for a child and returns the child's virtual +0x20 with a3;
// no child gives 0.
GT_FUNCTION(0x088F1110u, get_child_float_value, Float, (Game &game, u32, Ptr<Object_088F1110_1> source, u32 key, u32 extra)) {
    u32 child = 0u;
    {
        GT_FRAME(0x10u);
        const u32 holder = source->f8;
        child = call_virtual(game, holder, 0x20u, {holder, key}).v0;
    }
    if (child != 0u) {
        return call_slot(game, child, 0x20u, {child, extra}).f0;
    }
    return 0.0f;
}

// Constructor of `object`: vtables, two 0x408-byte slots from +0x30, the marker at +0x840, the part at +0x844 and the
// cleared state at +0x9B8. Returns -1.
GT_FUNCTION(0x088F1BB8u, func_088F1BB8, Void, (Game &game, Ptr<Object_088F1B60> object)) {
    GT_FRAME(0x10u);
    object->method_table = methods_08CC3B30;
    LightMutex_create(game, address_of(object->mutex));
    object->mutex.channel.waiters = 0u;
    for (u32 i = 0u; i < 2u; ++i) {
        const Ptr<Object_08BB8EAC> slot = object + 0x30u + i * 0x408u;
        slot->method_table = methods_08CC3BA8;
        slot->entry_count = 0u;
    }
    object->f840 = 0x12345678u;
    Class_08CC3E50_construct(game, address_of(object->part_array));
    object->f9C8 = 0xFFFFFFFFu;
    object->f9CC = 0u;
    object->f9B8 = 0u;
    object->f9BC = 0u;
    object->f9C4 = 0u;
}

// Destructor of `object`: frees the buffer at +4, runs 0x08AF20E8 and continues in 0x08B64654.
GT_FUNCTION(0x088F2BA8u, Class_08CC3C58_destroy, Void, (Game &game, Ptr<Object_088F2BA8> object)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088F2BA8_buffer> buffer = object->buffer;
        object->method_table = methods_08CC3C58;
        gt_libc_free(game, buffer);
        func_08AF20E8(game, address_of(object->method_table));
    }
    operator_delete(game, object);
}

// Initialises `object`: vtable, flags, cleared 0x164 bytes at +0x2C, a 0x40-byte block aligned to 0x4000 (as the
// arguments of 0x08B2B4D8 suggest) at +4, two floats; continues in 0x088F2BE8.
GT_FUNCTION(0x088F2C60u, Class_08CC3C58_construct, Void, (Game &game, Ptr<Object_088F2BA8> object)) {
    {
        GT_FRAME(0x10u);
        object->method_table = methods_08CC3C58;
        object->f196 = 1u;
        object->magic = 0x12345678u;
        object->done = 0u;
        object->f195 = 0u;
        object->f197 = 0u;
        gt_libc_memset(game, object + 0x2Cu, 0u, 0x164u);
        const Ptr<Object_088F2BA8_buffer> block = allocate_aligned_with_retry(game, 0x40u, 0x4000u);
        object->buffer = block;
        object->global = 4.0f;
        object->blend_scale = 1.0f;
        object->head = 0u;
    }
    reset_particle_pool(game, object);
}

// Builds `count` (t1) vertices of 24 bytes in a new block from the pairs at a2 and the vectors at a1, coloured a3 for
// the first two and t0 for the rest, submits the block and ends in 0x08B55588(4, count).
GT_FUNCTION(0x088F2F90u, draw_colored_vertices, Void, (Game &game, Ptr<Object_088F2BA8>, u32 vector, Ptr<Object_088F2F90_2> pair, u32 early_colour, u32 late_colour, s32 count)) {
    {
        GT_FRAME(0x20u);
        const Ptr<Object_088F2F90_block> block = render::take_vertices(game, static_cast<u32>(count) * 24u);
        if (count > 0) {
            Ptr<Object_088F2F90_block> vertex = block;
            for (s32 index = 0; index != count; ++index) {
                vertex->f0 = pair->f0;
                const u32 second = pair->f4;
                vertex->colour = index < 2 ? early_colour : late_colour;
                vertex->f4 = second;
                vertex->fC = word(game, vector);
                vertex->f10 = word(game, vector + 4u);
                vertex->f14 = word(game, vector + 8u);
                ++pair;
                vector += 12u;
                ++vertex;
            }
        }
        render::set_vertices(game, block);
        render::set_vertex_format(game, 0u, 0u, 0x103u, 0u, 3u, 0x103u);
    }
    render::draw_vertices(game, 4u, static_cast<u32>(count));
}

// Colour of the particle described by a1 in the system a0: the record's RGB word with an alpha computed from its size,
// its type's factor, the depth at a1+8 and the system's fade settings, saturated to 0xFF.
GT_FUNCTION(0x088F3084u, compute_particle_colour, Word, (Game &game, Ptr<Object_088F2BA8> system, Ptr<Object_088F3084_1> particle)) {
    const Ptr<Object_088F2D38_row> record = address_of(system->buffer->rows[particle->record_index]);
    const float depth = particle->depth;
    const u32 kind = u8_at(game, record + 3u);
    const float height = record->height;
    const float width = record->width;
    const u32 entry = system + kind * 56u;
    const float area = psp_mul(width, height);
    const float factor = float_at(game, entry + 0x4Cu);
    const float range = system->range;
    const bool fading = system->fading != 0u;
    float ratio = range / -depth;
    const float strength = psp_mul(area, factor);
    float alpha;
    if (fading) {
        if (!(ratio < 1.0f)) ratio = 1.0f;
        const float scale = system->colour_scale;
        const float bias = system->bias;
        alpha = psp_mul(strength, psp_mul(ratio, scale) + bias);
    } else {
        alpha = psp_mul(strength, 255.0f);
    }
    const float global = system->global;
    const u32 colour = record->colour;
    const s32 level = gt::trunc_word(psp_mul(alpha, global));
    const u32 top = level < 0x100 ? static_cast<u32>(level) << 24 : 0xFF000000u;
    return colour | top;
}

} // namespace gt::game
