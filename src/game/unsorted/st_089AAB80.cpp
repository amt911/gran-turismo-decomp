// Structured rewrites of functions from 089AAB80 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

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

// Updates the two floats of `object` (a0) at +0xE4 / +0xE8 from a 4-float record at +0xA0 (the record 0x089AA48C or 0x089A3130(a1) returns,
// filled by 0x08969B98 when that is non-zero), moved halfway to the previous record; passes the new pair through 0x089A8A78 under
// the lock at 0x08CF4A2C.
void func_089AAB80(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 aux = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    KeptRegisters_r2064 kept(ctx);
    kept.saved(0u, aux);
    kept.saved(1u, object);
    u32 result = call(rt, ctx, 0x089AA48Cu, {object});
    if (aux != 0u) result = call(rt, ctx, 0x089A3130u, {aux});
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x14u), 0u);
    put(rt, frame.at(0x18u), 0u);
    put(rt, frame.at(0x1Cu), 0u);
    const u32 record = object + 0xA0u;
    if (result != 0u) {
        call(rt, ctx, 0x08969B98u, {result, frame.at(0x10u), frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu)});
    } else if (frame.at(0x10u) != record) {
        put_float(rt, frame.at(0x1Cu), float_at(rt, record + 0xCu));
        put_float(rt, frame.at(0x10u), float_at(rt, record));
        put_float(rt, frame.at(0x14u), float_at(rt, record + 4u));
        put_float(rt, frame.at(0x18u), float_at(rt, record + 8u));
    }
    const float half = float_of(0x3F000000u);
    const float y_new = add_r2064(float_at(rt, frame.at(0x14u)), mul_r2064(float_at(rt, frame.at(0x1Cu)), half));
    const float x_new = add_r2064(float_at(rt, frame.at(0x10u)), mul_r2064(float_at(rt, frame.at(0x18u)), half));
    put_float(rt, frame.at(4u), y_new);
    put_float(rt, frame.at(0u), x_new);
    kept.saved(0u, 0x00020000u);
    call(rt, ctx, 0x089A8A78u, {object, frame.at(0u), frame.at(4u)});
    call(rt, ctx, 0x08B344E0u, {0x08CF4A2Cu});
    const float fy = float_at(rt, frame.at(4u));
    const float fx = float_at(rt, frame.at(0u));
    put_float(rt, object + 0xE8u, fy);
    put_float(rt, object + 0xE4u, fx);
    call(rt, ctx, 0x08B3457Cu, {0x08CF4A2Cu});
}

// Builds a transform (0x089A8B20(self, a1, count)), dropping its offset path unless it is the identity. Fills a block of count 0x1C-byte
// records from the pairs at t0 and a3 (a3's moved by the transform), submits it and returns 0x08B55588(a1, count).
void func_089C5148(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 argument1 = argument(ctx, 1);
    const u32 count_in = argument(ctx, 2);
    const u32 first_pairs = argument(ctx, 3);
    const u32 second_pairs = argument(ctx, 4);
    GuestFrame frame(ctx, 0x70u);
    put(rt, frame.at(0x1Cu), argument1);
    put(rt, frame.at(0x20u), count_in);
    const u32 transform = call(rt, ctx, 0x089A8B20u, {self, argument1, count_in});
    put(rt, frame.at(0x14u), transform);
    put(rt, frame.at(0x18u), transform);
    const float one = 1.0f;
    if (!(float_at(rt, transform) == one && float_at(rt, transform + 4u) == 0.0f
          && float_at(rt, transform + 8u) == 0.0f && float_at(rt, transform + 0xCu) == 0.0f
          && float_at(rt, transform + 0x10u) == one && float_at(rt, transform + 0x14u) == 0.0f
          && float_at(rt, transform + 0x20u) == one)) {
        put(rt, frame.at(0x18u), 0u);
    }
    call(rt, ctx, 0x089A8BF4u, {self});
    const u32 records = call(rt, ctx, 0x08B550E0u, {word(rt, frame.at(0x20u)) * 0x1Cu});
    u32 block = records;
    if (s32_at(rt, frame.at(0x20u)) > 0) {
        put(rt, frame.at(0x10u), 0u);
        for (u32 index = 0u;; ++index) {
            const u32 input = second_pairs + 8u * index;
            const u32 record = records + 0x1Cu * index;
            put_float(rt, record, float_at(rt, input));
            put_float(rt, record + 4u, float_at(rt, input + 4u));
            put(rt, record + 8u, 0xFFFFFFFFu);
            put8(rt, record + 0xCu, 0u);
            put8(rt, record + 0xDu, 0u);
            put8(rt, record + 0xEu, 0x7Fu);
            put8(rt, record + 0xFu, 0u);
            const u32 offset_source = word(rt, frame.at(0x18u));
            if (offset_source != 0u) {
                put_float(rt, frame.at(0u), add_r2064(float_at(rt, first_pairs + 8u * index), float_at(rt, offset_source + 0x18u)));
                put_float(rt, frame.at(4u), add_r2064(float_at(rt, first_pairs + 8u * index + 4u), float_at(rt, offset_source + 0x1Cu)));
            } else {
                put(rt, frame.at(0x30u), block);
                call(rt, ctx, 0x08B4AD64u, {frame.at(0u), word(rt, frame.at(0x14u)), first_pairs + 8u * index});
                block = word(rt, frame.at(0x30u));
            }
            const u32 next = word(rt, frame.at(0x10u)) + 1u;
            put(rt, frame.at(0x10u), next);
            put_float(rt, record + 0x10u, float_at(rt, frame.at(0u)));
            put_float(rt, record + 0x14u, float_at(rt, frame.at(4u)));
            put(rt, record + 0x18u, 0u);
            if (word(rt, frame.at(0x20u)) == next) break;
        }
    }
    call(rt, ctx, 0x08B555F8u, {block});
    call(rt, ctx, 0x08B556A0u, {0u, 0u, 0x103u, 0x101u, 3u, 0x103u});
    call(rt, ctx, 0x08B55588u, {word(rt, frame.at(0x1Cu)), word(rt, frame.at(0x20u))});
}

// Eases from f13 towards f12: when bit 0x20 at object+0x14C is set and the gap is within |f14|, by |f14| * f15, snapping to f12 once
// that close. Otherwise by the gap times f15, returning f12 when that step is under 0x3C23D70A.
void func_089CD7EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const float target = float_argument(ctx, 0);
    const float previous = float_argument(ctx, 1);
    const float limit = std::fabs(float_argument(ctx, 2));
    const float factor = float_argument(ctx, 3);
    const u32 flag = word(rt, object + 0x14Cu) & 0x20u;
    give(ctx, flag);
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
    give_float(ctx, value);
}

} // namespace st_089AAB80
} // namespace gt::game

GT_DECOMP(0x089AAB80u, gt::game::st_089AAB80::func_089AAB80, gt::ReturnKind::Word);
GT_DECOMP(0x089C5148u, gt::game::st_089AAB80::func_089C5148, gt::ReturnKind::Word);
GT_DECOMP(0x089CD7ECu, gt::game::st_089AAB80::func_089CD7EC, gt::ReturnKind::Float);
