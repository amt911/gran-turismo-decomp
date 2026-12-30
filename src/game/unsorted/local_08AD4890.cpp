// Functions that share the helpers of this file.
#include "gt/types/08AD.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"


namespace gt::game {

using namespace structured;

namespace {

namespace vfpu = gt::vfpu;

// vfad.t destination, source: the sum of three lanes, written as the dot product the unit makes of it (a target prefix of constant ones).
void sum_lanes(Game &game, u32 destination, u32 source) {
    vfpu::prefix(game.ctx, 1u, 0xF055u);
    vfpu::dot(game.ctx, destination, source, source, 3u);
    vfpu::prefix(game.ctx, 1u, 0xE4u);
}

// One normal's two light terms, added into the pair of accumulators `into0` and `into1`.
void light_terms(Game &game, u32 first, u32 second, u32 into0, u32 into1) {
    vfpu::scale(game.ctx, 8u, 3u, first, 3u);
    vfpu::scale(game.ctx, 12u, 3u, second, 3u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, into0, 9u, 8u, 1u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, into1, 13u, 12u, 1u);
}

} // namespace

// Lights added/4 groups of four packed normals at `data` in place against the two directions and colours kept at `self`, growing
// the bounds there; flushes past 0x2274.
GT_FUNCTION(0x08AD4890u, filter_samples_biquad_and_meter, DoubleWord, (Game &game, Ptr<Object_08AD47E4> self, u32 data, u32 added)) {
    u32 total = self->sample_count;
    const s32 groups = static_cast<s32>(added) >> 2;
    vfpu::load_quad(game.rt, game.ctx, 0u, self + 0x40u);
    total += added;
    vfpu::load_quad(game.rt, game.ctx, 1u, self + 0x50u);
    self->sample_count = total;
    vfpu::vector_init(game.ctx, 5u, 4u, false);
    vfpu::unary(game.ctx, 0u, 9u, 0u, 4u);
    vfpu::unary(game.ctx, 0u, 13u, 1u, 4u);
    vfpu::load_quad(game.rt, game.ctx, 4u, self + 0x60u);
    vfpu::load_quad(game.rt, game.ctx, 3u, self + 0x70u);
    if (groups > 0) {
        u32 cursor = data;
        s32 done = 0;
        do {
            vfpu::load_quad(game.rt, game.ctx, 2u, cursor);
            ++done;
            vfpu::unpack_ints(game.ctx, 3u, 1u, 2u, 2u);
            vfpu::unpack_ints(game.ctx, 3u, 2u, 66u, 2u);
            vfpu::int_to_float(game.ctx, 1u, 1u, 31u, 4u);
            light_terms(game, 1u, 33u, 0u, 32u);
            vfpu::scale(game.ctx, 78u, 4u, 32u, 3u);
            vfpu::scale(game.ctx, 74u, 4u, 0u, 3u);
            sum_lanes(game, 13u, 45u);
            sum_lanes(game, 9u, 41u);
            vfpu::binary(game.ctx, vfpu::Binary::Add, 45u, 76u, 78u, 1u);
            vfpu::binary(game.ctx, vfpu::Binary::Add, 41u, 72u, 74u, 1u);
            vfpu::scale(game.ctx, 12u, 3u, 97u, 3u);
            vfpu::scale(game.ctx, 8u, 3u, 65u, 3u);
            vfpu::binary(game.ctx, vfpu::Binary::Add, 64u, 9u, 8u, 1u);
            vfpu::binary(game.ctx, vfpu::Binary::Add, 96u, 13u, 12u, 1u);
            vfpu::float_to_int(game.ctx, 17u, 1u, 0u, 31u, 4u);
            vfpu::scale(game.ctx, 74u, 4u, 64u, 3u);
            vfpu::int_to_float(game.ctx, 2u, 2u, 31u, 4u);
            vfpu::scale(game.ctx, 78u, 4u, 96u, 3u);
            sum_lanes(game, 9u, 41u);
            sum_lanes(game, 13u, 45u);
            vfpu::binary(game.ctx, vfpu::Binary::Add, 41u, 72u, 74u, 1u);
            vfpu::binary(game.ctx, vfpu::Binary::Add, 45u, 76u, 78u, 1u);
            light_terms(game, 2u, 34u, 0u, 32u);
            vfpu::scale(game.ctx, 78u, 4u, 32u, 3u);
            vfpu::scale(game.ctx, 74u, 4u, 0u, 3u);
            sum_lanes(game, 13u, 45u);
            sum_lanes(game, 9u, 41u);
            vfpu::binary(game.ctx, vfpu::Binary::Add, 45u, 76u, 78u, 1u);
            vfpu::binary(game.ctx, vfpu::Binary::Add, 41u, 72u, 74u, 1u);
            vfpu::scale(game.ctx, 12u, 3u, 98u, 3u);
            vfpu::scale(game.ctx, 8u, 3u, 66u, 3u);
            vfpu::binary(game.ctx, vfpu::Binary::Add, 64u, 9u, 8u, 1u);
            vfpu::binary(game.ctx, vfpu::Binary::Add, 96u, 13u, 12u, 1u);
            vfpu::float_to_int(game.ctx, 17u, 2u, 0u, 31u, 4u);
            vfpu::scale(game.ctx, 74u, 4u, 64u, 3u);
            vfpu::pack_ints(game.ctx, 3u, 1u, 1u, 4u);
            vfpu::scale(game.ctx, 78u, 4u, 96u, 3u);
            sum_lanes(game, 9u, 41u);
            vfpu::pack_ints(game.ctx, 3u, 65u, 2u, 4u);
            sum_lanes(game, 13u, 45u);
            vfpu::binary(game.ctx, vfpu::Binary::Add, 41u, 72u, 74u, 1u);
            vfpu::store_quad(game.rt, game.ctx, 1u, cursor);
            vfpu::binary(game.ctx, vfpu::Binary::Add, 45u, 76u, 78u, 1u);
            cursor += 0x10u;
        } while (groups != done);
        total = self->sample_count;
    }
    vfpu::load_quad(game.rt, game.ctx, 2u, self + 0x20u);
    vfpu::load_quad(game.rt, game.ctx, 4u, self + 0x10u);
    const u32 full = static_cast<s32>(total) < 0x2274 ? 0u : 1u;
    vfpu::unary(game.ctx, 0u, 3u, 2u, 4u);
    vfpu::unary(game.ctx, 0u, 0u, 4u, 4u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 3u, 2u, 5u, 2u);
    vfpu::unary(game.ctx, 0u, 1u, 9u, 4u);
    vfpu::min_max(game.ctx, 0u, 4u, 5u, 2u, true);
    vfpu::unary(game.ctx, 0u, 2u, 13u, 4u);
    vfpu::store_quad(game.rt, game.ctx, 1u, self + 0x40u);
    vfpu::store_quad(game.rt, game.ctx, 0u, self + 0x10u);
    vfpu::store_quad(game.rt, game.ctx, 2u, self + 0x50u);
    vfpu::store_quad(game.rt, game.ctx, 3u, self + 0x20u);
    if (full != 0u) return compute_rms_and_peak_flags(game, self);
    return pair(full, static_cast<u32>(groups));
}

} // namespace gt::game
