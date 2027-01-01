// Structured rewrites of functions from 089AAB80 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0896.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/drawing.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089AAB80 {

using namespace gt::game::structured;

namespace {

// add.s / mul.s: the first NaN operand comes back quieted. The quiet bit is set by hand: the host compiler swaps the operands of + and *,
// and folds `nan + 0.0f` to the unquieted operand.
static float quiet_r2064(float value) { return float_of(bits_of(value) | 0x00400000u); }
static float add_r2064(float a, float b) { return std::isnan(a) ? quiet_r2064(a) : std::isnan(b) ? quiet_r2064(b) : a + b; }
static float mul_r2064(float a, float b) { return std::isnan(a) ? quiet_r2064(a) : std::isnan(b) ? quiet_r2064(b) : psp_mul(a, b); }

// The s0-s6 the callees see during the function, given back to the caller's values on return.
struct KeptRegisters_r2064 {
    AllegrexContext &ctx;
    u32 before[7];
    explicit KeptRegisters_r2064(AllegrexContext &context) : ctx(context) {
        for (unsigned i = 0u; i < 7u; ++i) before[i] = ctx.gpr[16u + i];
    }
    ~KeptRegisters_r2064() {
        for (unsigned i = 0u; i < 7u; ++i) ctx.gpr[16u + i] = before[i];
    }
    KeptRegisters_r2064(const KeptRegisters_r2064 &) = delete;
    KeptRegisters_r2064 &operator=(const KeptRegisters_r2064 &) = delete;
    void saved(unsigned n, u32 value) { ctx.gpr[16u + n] = value; }  // $s0 + n
};

} // namespace

} // namespace st_089AAB80
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089AAB80;

// Builds a transform (0x089A8B20(self, a1, count)), dropping its offset path unless it is the identity. Fills a block of count 0x1C-byte
// records from the pairs at t0 and a3 (a3's moved by the transform), submits it and returns 0x08B55588(a1, count).
GT_FUNCTION(0x089C5148u, draw_transformed_textured_vertices, Void, (Game &game, Ptr<Object_08809BB0_1> self, u32 argument1, u32 count_in, Ptr<Object_089C5148_3> first_pairs, Ptr<Object_089C5148_4> second_pairs)) {
    GT_FRAME(0x70u);
    put(game, frame.at(0x1Cu), argument1);
    put(game, frame.at(0x20u), count_in);
    const Ptr<Object_089C5148_transform> transform = func_089A8B20(game, self);
    put(game, frame.at(0x14u), transform);
    put(game, frame.at(0x18u), transform);
    const float one = 1.0f;
    if (!(transform->matrix_00 == one && transform->f4 == 0.0f
          && transform->f8 == 0.0f && transform->fC == 0.0f
          && transform->matrix_11 == one && transform->matrix_12 == 0.0f
          && transform->matrix_22 == one)) {
        put(game, frame.at(0x18u), 0u);
    }
    mRenderContext_get_opacity(game, self);
    const Ptr<Object_089C5148_block> records = render::take_vertices(game, word(game, frame.at(0x20u)) * 0x1Cu);
    Ptr<Object_089C5148_block> block = records;
    if (s32_at(game, frame.at(0x20u)) > 0) {
        put(game, frame.at(0x10u), 0u);
        for (u32 index = 0u;; ++index) {
            const Ptr<Object_089C5148_4> input = second_pairs + 8u * index;
            const Ptr<Object_089C5148_block> record = records + 0x1Cu * index;
            record->f0 = input->f0;
            record->f4 = input->f4;
            record->f8 = 0xFFFFFFFFu;
            record->fC = 0u;
            record->fD = 0u;
            record->fE = 0x7Fu;
            record->fF = 0u;
            const Ptr<Object_089C5148_offset_source> offset_source = word(game, frame.at(0x18u));
            if (offset_source != 0u) {
                put_float(game, frame.at(0u), add_r2064(first_pairs[index].x, offset_source->offset_x));
                put_float(game, frame.at(4u), add_r2064(first_pairs[index].y, offset_source->f1C));
            } else {
                put(game, frame.at(0x30u), block);
                transform_point2_copy(game, frame.at(0u), word(game, frame.at(0x14u)), first_pairs + 8u * index);
                block = word(game, frame.at(0x30u));
            }
            const u32 next = word(game, frame.at(0x10u)) + 1u;
            put(game, frame.at(0x10u), next);
            record->f10 = float_at(game, frame.at(0u));
            record->f14 = float_at(game, frame.at(4u));
            record->f18 = 0u;
            if (word(game, frame.at(0x20u)) == next) break;
        }
    }
    render::set_vertices(game, block);
    render::set_vertex_format(game, 0u, 0u, 0x103u, 0x101u, 3u, 0x103u);
    render::draw_vertices(game, word(game, frame.at(0x1Cu)), word(game, frame.at(0x20u)));
}

// Eases from f13 towards f12: when bit 0x20 at object+0x14C is set and the gap is within |f14|, by |f14| * f15, snapping to f12 once
// that close. Otherwise by the gap times f15, returning f12 when that step is under 0x3C23D70A.
GT_FUNCTION(0x089CD7ECu, ease_toward_target, Float, (Game &game, Ptr<Object_0896E9F4_1> object, float target, float previous, float ease_range, float factor)) {
    const float limit = std::fabs(ease_range);
    const u32 flag = object->style.f5C & 0x20u;
    const float gap = target - previous;
    float value;
    if (flag != 0u && !(limit < std::fabs(gap))) {
        const float rate = mul_r2064(limit, factor);
        value = 0.0f < gap ? add_r2064(previous, rate) : previous - rate;
        if (std::fabs(target - value) <= rate) value = target;
    } else {
        const float step = mul_r2064(gap, factor);
        value = std::fabs(step) < float_of(0x3C23D70Au) ? target : add_r2064(previous, step);
    }
    return value;
}

} // namespace gt::game

