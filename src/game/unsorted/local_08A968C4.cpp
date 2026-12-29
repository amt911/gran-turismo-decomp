// Functions that share the helpers of this file.
#include "gt/globals/08D6C.hpp"
#include "gt/globals/08D6E.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08B7.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"


namespace gt::game {

using namespace structured;

// Stores into `destination` a new bool object: the signed byte at self+0x14 is less than what virtual slot 0x34 of the first
// object in `list` returns.
GT_FUNCTION(0x08A968C4u, func_08A968C4, Word, (Game &game, Ptr<Object_08A968C4> self, u32 destination, u32, Ptr<Object_08A968C4_3> list)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 object = list->f0;
    const s32 field = self->f14;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, object, 0x34u, {object}).v0;
    adhoc_new_bool_object(game, address_of(local_0), field < signed_of(value) ? 1u : 0u);
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Tests `count` points (3 floats each) against the view volume of the matrix at 0x08D6E090: the per-plane flags are folded with
// vmax / vmin. Returns 1 as soon as condition bit 4 is clear, else 0 (the meaning is inferred).
GT_FUNCTION(0x08B542ACu, func_08B542AC, Word, (Game &game, u32 count, u32 points)) {
    const auto frustum_step = [&] {
        vfpu::prefix(game.ctx, 1u, 0xFFu);
        vfpu::compare3(game.ctx, 0x07u, 0x08u, 0x08u, 4u, 7u);
        vfpu::prefix(game.ctx, 1u, 0x700FFu);
        vfpu::compare3(game.ctx, 0x06u, 0x08u, 0x08u, 4u, 6u);
        vfpu::min_max(game.ctx, 0x05u, 0x05u, 0x07u, 3u, true);
    };
    const auto load_point = [&](u32 point) {
        vfpu::load_scalar(game.rt, game.ctx, 0x09u, point);
        vfpu::load_scalar(game.rt, game.ctx, 0x29u, point + 4u);
        vfpu::load_scalar(game.rt, game.ctx, 0x49u, point + 8u);
    };
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, column, address_of(render_state->seen.column[column]));
    load_point(points);
    vfpu::compare(game.ctx, 0x05u, 0x05u, 1u, 4u);              // vcmp.s tr, S110, S110
    vfpu::vector_init(game.ctx, 0x05u, 4u, false);              // vzero.q C110
    vfpu::transform(game.ctx, 0x08u, 0x20u, 0x09u, 4u, 3u);     // vhtfm4.q C200, E000, C210
    u32 left = count - 2u;
    vfpu::vector_init(game.ctx, 0x04u, 4u, false);              // vzero.q C100
    if (signed_of(left) >= 0) {
        bool more = true;
        while (more) {
            if (!vfpu::condition(game.ctx, 4u)) return 1u;
            frustum_step();
            vfpu::load_scalar(game.rt, game.ctx, 0x09u, points + 0xCu);
            vfpu::min_max(game.ctx, 0x04u, 0x04u, 0x06u, 3u, true);   // vmax.t C100, C100, C120
            vfpu::load_scalar(game.rt, game.ctx, 0x29u, points + 0x10u);
            vfpu::load_scalar(game.rt, game.ctx, 0x49u, points + 0x14u);
            vfpu::min_max(game.ctx, 0x08u, 0x05u, 0x04u, 3u, false);  // vmin.t C200, C110, C100
            points += 0xCu;
            vfpu::compare(game.ctx, 0x08u, 0x08u, 3u, 8u);            // vcmp.t ez, C200, C200
            vfpu::transform(game.ctx, 0x08u, 0x20u, 0x09u, 4u, 3u);   // vhtfm4.q C200, E000, C210
            more = left != 0u;
            left -= 1u;
        }
        if (!vfpu::condition(game.ctx, 4u)) return 1u;
    }
    frustum_step();
    vfpu::min_max(game.ctx, 0x04u, 0x04u, 0x06u, 3u, true);     // vmax.t C100, C100, C120
    vfpu::min_max(game.ctx, 0x08u, 0x05u, 0x04u, 3u, false);    // vmin.t C200, C110, C100
    vfpu::compare(game.ctx, 0x08u, 0x08u, 3u, 8u);              // vcmp.t ez, C200, C200
    return vfpu::condition(game.ctx, 4u) ? 0u : 1u;
}

// Maps a graphics mode to one bit of the library's dirty set (func_08B58814 marks it). Modes 0x77 and 0x78 set a byte and a flag
// bit and return the state address; the other modes without a bit return 0 (0x8002 above 0x78, except 0x8002 itself).
GT_FUNCTION(0x08B58874u, func_08B58874, Word, (Game &game, u32 mode)) {
    const auto set_bit = [&](u32 shift, u32 result) {
        low_word_before(game, result);
        return func_08B58814(game, &render_state, 1u << (shift & 31u));
    };
    if (mode < 0x6Eu) {
        if (mode >= 0x6Cu) return set_bit(mode - 0x64u, 0u);
        if (mode == 2u) return set_bit(7u, 0u);
        const u32 shift = mode - 0x64u;
        if (mode >= 2u && shift < 7u) return set_bit(shift, 1u);
        return 0u;
    }
    if (mode == 0x77u) {
        const u32 flags = render_state->pending;
        render_state->scissor_on = 1u;
        render_state->pending = flags | render::Pending::Scissor;
        return &render_state;
    }
    if (mode < 0x78u) {
        if (mode - 0x6Fu < 7u) return set_bit(mode - 0x64u, 1u);
        return 0u;
    }
    if (mode == 0x78u) {
        const u32 flags = render_state->pending;
        render_state->material_from_vertex_on = 1u;
        render_state->pending = flags | render::Pending::Material;
        return &render_state;
    }
    if (mode == 0x8002u) return set_bit(10u, 0x8002u);
    return 0x8002u;
}

// Heap sort of the words at record+8 (their count at record+4); func_08B76150 sifts one entry down, `context` and `compare`
// being passed through to it.
GT_FUNCTION(0x08B76274u, func_08B76274, Word, (Game &game, Ptr<Object_08B76150> context, u32 compare, Ptr<Object_08B76274_2> record)) {
    GT_FRAME(0x20u);
    const u32 count = record->f4;
    const u32 half = count >> 1;
    const Ptr<Object_08B76150_2> items = address_of(record->f8);
    for (s32 root = signed_of(half - 1u); root >= 0; --root) {
        func_08B76150(game, context, compare, items, static_cast<u32>(root), signed_of(count));
    }
    const u32 remaining = count - 1u;
    u32 result = remaining * 4u;
    if (signed_of(remaining) <= 0) return result;
    u32 last = items + remaining * 4u;
    for (u32 done = 0u; done != remaining; ++done, last -= 4u) {
        const u32 bottom = Ptr<Object_08B76150_child_slot>(last)->f0[0u];
        const u32 top = items->f0[0u].f0[0u];
        items->f0[0u].f0[0u] = bottom;
        Ptr<Object_08B76150_child_slot>(last)->f0[0u] = top;
        low_word_before(game, bottom);
        result = func_08B76150(game, context, compare, items, 0u, signed_of(remaining - done));
    }
    return result;
}

} // namespace gt::game
