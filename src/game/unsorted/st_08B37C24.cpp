// Structured rewrites of functions from 08B37C24 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D69.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08BC.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Depth-first walk of a graph: marks node `index` (argument 2) in the bit set (argument 1) and recurses into each unmarked
// target of its edge list (table at argument 0 + 4) whose type is, or converts to, the one at 0x08D694D8.
GT_FUNCTION(0x08B37C24u, mark_reachable_nodes, Void, (Game &game, Ptr<Object_08B37B34> graph, Ptr<Object_08B37C24_1> visited, s32 index)) {
    GT_FRAME(0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{20u, 0x10u}, {19u, 0xCu}, {31u, 0x14u}, {18u, 8u}, {17u, 4u}, {16u, 0u}});
    const Ptr<u8> mark = visited->f0 + static_cast<u32>(index / 8);
    *mark = (1u << (static_cast<u32>(index % 8) & 31u)) | *mark;
    const Ptr<Object_08B37C24_table> table = graph->entries;
    Ptr<Object_08B37C24_edge> edge = pointer_cast<Object_08B37C24_edge>(table[index].head);
    for (; edge != 0u; edge = edge->fC) {
        const u32 type = edge->type;
        const u32 wanted = g_08D694D8;
        if (type != wanted) {
            if (type == 0u || wanted == 0u) {
                continue;
            }
            const u32 type_id = call_virtual(game, type, 8u, {type}).v0;
            const u32 wanted_type = g_08D694D8;
            if (type_id != call_virtual(game, wanted_type, 8u, {wanted_type}).v0) continue;
            const u32 source = edge->type;
            if (call_virtual(game, source, 0xCu, {source, g_08D694D8}).v0 == 0u) continue;
        }
        const s32 target = edge->f8;
        const u32 byte = u8_at(game, visited->f0 + static_cast<u32>(target / 8));
        const s32 bit = target % 8;
        if (((byte >> (static_cast<u32>(bit) & 31u)) & 1u) == 0u) {
            mark_reachable_nodes(game, graph, visited, static_cast<u32>(target));
        }
    }
}

// out (a0), angles a = f12 and b = f13: takes the sine and cosine of half of each (0x08B498AC) and stores
// (sin a cos b, cos a sin b, sin a sin b, cos a cos b) at out+0/+4/+8/+0xC.
GT_FUNCTION(0x08B4C1F0u, set_from_angles_xy, Void, (Game &game, Ptr<Vector4> out, float angle_a, float angle_b)) {
    const float half = 0.5f;
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    compute_sine_cosine(game, address_of(local_0), &local_4, angle_a * half);
    compute_sine_cosine(game, address_of(local_8), &local_C, angle_b * half);
    const float sine_a = local_0;
    const float cosine_b = local_C;
    const float cosine_a = local_4;
    const float sine_b = local_8;
    out->x = psp_mul(sine_a, cosine_b);
    out->w = psp_mul(cosine_b, cosine_a);
    out->y = psp_mul(cosine_a, sine_b);
    out->z = psp_mul(sine_a, sine_b);
}

// out (a0), angles a = f12 and b = f13: takes the sine and cosine of half of each (0x08B498AC) and stores
// (sin a sin b, sin a cos b, sin b cos a, cos b cos a) at out+0/+4/+8/+0xC.
GT_FUNCTION(0x08B4C3DCu, set_from_angles_yz, Void, (Game &game, Ptr<Vector4> out, float angle_a, float angle_b)) {
    const float half = 0.5f;
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    compute_sine_cosine(game, address_of(local_0), &local_4, angle_a * half);
    compute_sine_cosine(game, address_of(local_8), &local_C, angle_b * half);
    const float sine_a = local_0;
    const float sine_b = local_8;
    const float cosine_b = local_C;
    const float cosine_a = local_4;
    out->x = psp_mul(sine_a, sine_b);
    out->w = psp_mul(cosine_b, cosine_a);
    out->y = psp_mul(sine_a, cosine_b);
    out->z = psp_mul(sine_b, cosine_a);
}

// out (a0), angles a = f12 and b = f13: takes the sine and cosine of half of each (0x08B498AC) and stores
// (sin a cos b, sin a sin b, sin b cos a, cos b cos a) at out+0/+4/+8/+0xC.
GT_FUNCTION(0x08B4C5C8u, set_from_angles_zx, Void, (Game &game, Ptr<Vector4> out, float angle_a, float angle_b)) {
    const float half = 0.5f;
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    compute_sine_cosine(game, address_of(local_0), &local_4, angle_a * half);
    compute_sine_cosine(game, address_of(local_8), &local_C, angle_b * half);
    const float sine_a = local_0;
    const float cosine_b = local_C;
    const float sine_b = local_8;
    const float cosine_a = local_4;
    out->x = psp_mul(sine_a, cosine_b);
    out->w = psp_mul(cosine_b, cosine_a);
    out->y = psp_mul(sine_a, sine_b);
    out->z = psp_mul(sine_b, cosine_a);
}

// Fires the callback of the object at a0 while holding a reference; unless its flags (or a1's +0xA8 state) say to keep it,
// releases the object at +8.
GT_FUNCTION(0x08BCFFF8u, fire_callback_and_release_child, Void, (Game &game, Ptr<Object_088AFBA4> self, Ptr<Object_08BCFFF8_1> state)) {
    u32 block;
    {
        GT_FRAME(0x10u);
        block = self->block;
        retain_block(game, block);
        const u32 selector = self->selector;
        self->shutdown_flag = 1u;
        self->voice_active = 0u;
        const u32 base = self->base;
        const Ptr<Object_08BCFFF8_target> target = base + static_cast<u32>(signed_of(selector) >> 1);
        u32 function;
        if ((selector & 1u) != 0u) {
            function = word(game, target->method_table + self->method_offset);
        } else {
            function = self->method_offset;
        }
        call_pointer(game, function, {target, selector, base});

        u32 keep;
        if (state->fA8 != 0u) {
            keep = self->voice_active;
        } else {
            keep = self->fD;
            if (keep == 0u) keep = self->voice_active;
        }
        if (keep == 0u) {
            const Ptr<Object_08AC0248_1> object = self->child;
            call_virtual(game, object, 0xCu, {object, 0u});
            clear_child_four_words(game, self);
            self->child = 0u;
        }
        if (block == 0u || !count_down(game, block + 4u)) return;
        call_virtual(game, block, 8u, {block});
        if (!count_down(game, block + 8u)) return;
    }
    const Ptr<Object_08BC0190_vtable> table = Ptr<Object_08BAF064_block>(block)->f0;
    call_address(game, table->fC, {block});
}

} // namespace gt::game
