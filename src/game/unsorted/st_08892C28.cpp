// Structured rewrites of functions from 08892C28 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08892C28 {

using namespace gt::game::structured;

namespace {

// add.s / mul.s keep the first operand's NaN (quieted) when both are NaN, so the host compiler must not commute them.
static float add_ordered_r2007(float a, float b) { return std::isnan(a) ? float_of(bits_of(a) | 0x00400000u) : a + b; }
static float mul_ordered_r2007(float a, float b) { return std::isnan(a) ? float_of(bits_of(a) | 0x00400000u) : psp_mul(a, b); }

// Puts values into the saved registers (and the frame pointer) that the callees store on their stacks; restores them at the end.
struct HeldRegisters_r2007 {
    AllegrexContext &context;
    u32 saved[8];
    u32 frame_pointer;
    explicit HeldRegisters_r2007(AllegrexContext &ctx) : context(ctx), saved{}, frame_pointer(ctx.gpr[30]) {
        for (unsigned i = 0u; i < 8u; ++i) saved[i] = ctx.gpr[16u + i];
    }
    ~HeldRegisters_r2007() {
        for (unsigned i = 0u; i < 8u; ++i) context.gpr[16u + i] = saved[i];
        context.gpr[30] = frame_pointer;
    }
    void s(unsigned n, u32 value) { context.gpr[16u + n] = value; }
    void fp(u32 value) { context.gpr[30] = value; }
};

} // namespace

// Builds a frame from an origin and two points: first axis = normalize(first - origin), third = normalize(cross of it with
// second - origin) through 088996D8, middle = cross(third, first); translation = origin, w = 1.
void func_0889B0B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 origin = argument(ctx, 1);
    const u32 first_point = argument(ctx, 2);
    const u32 second_point = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    put_float(rt, frame.at(0x20u), float_argument(ctx, 8u));  // the caller's f20, saved by the prologue
    const float one = 1.0f;
    const float ox = float_at(rt, origin), oy = float_at(rt, origin + 4u), oz = float_at(rt, origin + 8u);
    const float ax = float_at(rt, first_point) - ox;
    const float ay = float_at(rt, first_point + 4u) - oy;
    const float az = float_at(rt, first_point + 8u) - oz;
    const float bx = float_at(rt, second_point) - ox;
    const float by = float_at(rt, second_point + 4u) - oy;
    const float bz = float_at(rt, second_point + 8u) - oz;
    put_float(rt, frame.at(8u), bz);
    put_float(rt, frame.at(0u), bx);
    put_float(rt, frame.at(4u), by);
    const float length = add_ordered_r2007(add_ordered_r2007(psp_mul(ax, ax), psp_mul(ay, ay)), psp_mul(az, az));
    const float scale = one / std::sqrt(length);
    put_float(rt, self + 8u, mul_ordered_r2007(az, scale));
    put_float(rt, self, mul_ordered_r2007(ax, scale));
    put_float(rt, self + 4u, mul_ordered_r2007(ay, scale));
    const u32 third = self + 0x20u;
    call(rt, ctx, 0x088996D8u, {third, self, frame.at(0u)});
    const float tx = float_at(rt, third), ty = float_at(rt, third + 4u), tz = float_at(rt, third + 8u);
    const float third_length = add_ordered_r2007(add_ordered_r2007(psp_mul(tx, tx), psp_mul(ty, ty)), psp_mul(tz, tz));
    const float third_scale = one / std::sqrt(third_length);
    put_float(rt, third + 8u, mul_ordered_r2007(third_scale, tz));
    put_float(rt, third + 4u, mul_ordered_r2007(third_scale, ty));
    put_float(rt, third, mul_ordered_r2007(third_scale, tx));
    call(rt, ctx, 0x088996D8u, {self + 0x10u, third, self});
    put(rt, self + 0xCu, 0u);
    put(rt, self + 0x1Cu, 0u);
    put(rt, self + 0x2Cu, 0u);
    put_float(rt, self + 0x30u, float_at(rt, origin));
    put_float(rt, self + 0x34u, float_at(rt, origin + 4u));
    const float origin_z = float_at(rt, origin + 8u);
    put_float(rt, self + 0x3Cu, one);
    put_float(rt, self + 0x38u, origin_z);
}

// self, second, b (a2), c (a3), flag (t0): checks the virtual +0x20 on self, +0x60/+0x5C on c and +0x30 on b;
// unless the direct path is taken, builds an identity transform and calls 0x0889DEE4(b, ...); ends with 0x0889A968.
void func_0889E01C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 b = argument(ctx, 2);
    const u32 c = argument(ctx, 3);
    const u32 flag = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x60u);
    HeldRegisters_r2007 held(ctx);
    held.s(0u, c);
    held.s(1u, b);
    held.s(2u, flag);
    held.s(6u, self);
    held.s(7u, second);
    if (call_virtual(rt, ctx, self, 0x20u, {self}) == 0u) return;
    const u32 kind_code = call_virtual(rt, ctx, c, 0x60u, {c});
    held.fp(kind_code);
    const u32 flags = call_virtual(rt, ctx, c, 0x5Cu, {c});
    held.s(4u, flags);
    const u32 mode_word = call_virtual(rt, ctx, b, 0x30u, {b});
    held.s(3u, mode_word);
    if (mode_word != 0u && (flags & 0x800u) == 0u) {
        give(ctx, 0u);
        return;
    }
    u32 pass_flag = 1u;
    if (flag != 0u) pass_flag = flags & 1u;
    held.s(5u, pass_flag);
    u32 flag_out = 0u;
    if ((flags & 0x400u) != 0u && flag != 0u) {
        give(ctx, 1u);
        if (kind_code == 1u && call_virtual(rt, ctx, b, 0xFCu, {b}) != 0u) flag_out = 1u;
    } else {
        call_virtual(rt, ctx, c, 0x10u, {c, frame.at(0x18u)});
        bool bright = false;
        if (kind_code == 1u) bright = mode_word != 0u || call_virtual(rt, ctx, b, 0x34u, {b}) == 0u;
        float near_value, mid_value, low_value;
        if (bright) {
            near_value = float_of(0x40200000u);
            mid_value = float_of(0x3D4CCCCDu);
            low_value = 1.0f;
        } else {
            near_value = mid_value = low_value = float_of(0x3E4CCCCDu);
        }
        float floor_value = 0.0f;
        if (flag == 0u) floor_value = float_of(0x3DCCCCCDu);
        put(rt, frame.at(0xCu), word(rt, frame.at(0x18u)));
        put(rt, frame.at(0x14u), word(rt, frame.at(0x20u)));
        put(rt, frame.at(0x10u), word(rt, frame.at(0x1Cu)));
        const float x = low_value < floor_value ? floor_value : low_value;
        const float y = mid_value < floor_value ? floor_value : mid_value;
        if (!(near_value < floor_value)) floor_value = near_value;
        put_float(rt, frame.at(0u), x);
        put_float(rt, frame.at(4u), y);
        put_float(rt, frame.at(8u), floor_value);
        const u32 result = call(rt, ctx, 0x0889DEE4u, {b, frame.at(0xCu), frame.at(0u)});
        pass_flag = (result ^ 1u) & pass_flag;
        held.s(5u, pass_flag);
        give(ctx, flag != 0u ? 1u : result ^ 1u);
        if (flag != 0u && kind_code == 1u && call_virtual(rt, ctx, b, 0xFCu, {b}) != 0u) flag_out = 1u;
    }
    call(rt, ctx, 0x0889A968u, {self + 0x28u, second, b, flag_out, flag, (flags >> 4u) & 1u, pass_flag});
}

} // namespace st_08892C28
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08892C28;

// Writes the signed halfword a1 to the bit writer at a0+0x28 through 0x08B1CA60: a 3-bit size class, a 1-bit sign,
// then the magnitude in `width` bits. Returns what the final call returns.
GT_FUNCTION(0x08894CC8u, func_08894CC8, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 writer = a0 + 0x28u;
    s32 magnitude = static_cast<s16>(a1);
    u32 unused_argument = a1;  // what the first call receives in the register the value skips
    u32 width = 1u;
    {
        Frame frame(game, 0x20u);
        u32 negative = 0u;
        if (magnitude < 0) {
            magnitude = static_cast<s16>(0u - static_cast<u32>(magnitude));
            negative = 1u;
        }
        u32 size_class = 0u;
        if (magnitude >= 2) {
            s32 step = 2;
            for (;;) {
                magnitude = static_cast<s16>(static_cast<u32>(magnitude) - static_cast<u32>(step));
                width += 2u;
                step = static_cast<s32>(1u << width);
                if (magnitude < step) break;
            }
            unused_argument = static_cast<u32>(step);
            size_class = width >> 1;
        }
        func_08B1CA60(game, writer, unused_argument, size_class, 0u, 3u);
        func_08B1CA60(game, writer, 0u, negative, 0u, 1u);
    }
    func_08B1CA60(game, writer, 0u, static_cast<u32>(magnitude), static_cast<u32>(magnitude >> 31), width);
}

// Under the lock at this + 4, calls 0x088A1004 on each 0x7C-byte record of the table at *(this + 0x3C) (count at this + 0x38),
// then unlocks; v0 is the unlock's answer.
GT_FUNCTION(0x088A117Cu, func_088A117C, Word, (Game &game, u32 self)) {
    const u32 lock = self + 4u;
    {
        Frame frame(game, 0x20u);
        gt_libc_page_heap_heap_lock(game, lock);
        if (s32_at(game, self + 0x38u) > 0) {
            s32 index = 0;
            u32 offset = 0u;
            do {
                func_088A1004(game, word(game, self + 0x3Cu) + offset);
                ++index;
                offset += 0x7Cu;
            } while (index < s32_at(game, self + 0x38u));
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

} // namespace gt::game

GT_DECOMP(0x0889B0B0u, gt::game::st_08892C28::func_0889B0B0, gt::ReturnKind::Word);
GT_DECOMP(0x0889E01Cu, gt::game::st_08892C28::func_0889E01C, gt::ReturnKind::Word);
