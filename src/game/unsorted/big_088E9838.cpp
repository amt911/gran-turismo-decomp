// 0x088E9838 (a0 = state object, a1 = from, a2 = to): the progress ratio the object stores for the pair (from, to).
// The two records are fetched through 0x088DA788(a0, entry): sp[8] = word at record + 0x14 and sp[0xC] = the float at
// record + 0 for `from`, sp[0x10] / sp[0x14] the same for `to`; when 0x088D4C9C(a0 + 4) is not 0 the words at +0x18 replace
// sp[8] / sp[0x10]. 0x088D0F98(sp + 8, sp + 0x10; f12 = 0x088FB028(0x088DB5C4(a0))) answers (v0, v1) = a whole count and a
// float in v1, stored at sp[0] / sp[0x20] / sp[0x24] and sp[4]. The magnitude is |float(sp[4])|, the sign flag is 1 when the
// count is negative or that float is below 0 (count negated then): when the count is positive, or when
// 0x088D4F64(a0 + 4, sign) <= the magnitude, the value is 0x088D4E84(a0 + 4, sign) + 1.0f; when the magnitude is not above
// 0x088D4F00(a0 + 4, sign) it is 1.0f; otherwise (magnitude - A) / (B - C) * D + 1.0f with A / C = 0x088D4F00, B = 0x088D4F64
// and D = 0x088D4E84, all called with (a0 + 4, sign). From == to gives 1.0f. The value is stored at float(a0, to) + 0x50
// and handed to the virtual at slot 0x74 of the word at a0 + 0x148 (a1 = to, f12 = the value); v0 = its result.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088E9838 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;


// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments, std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The same with float arguments (f12-f15).
GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments, std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments, float_arguments);
}
// A `lw v0, slot(vtable); jalr v0` call: the callee starts with v0 = its own address (hot_common's rule).
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments,
                         std::initializer_list<float> float_arguments) {
    return call_indirect(rt, ctx, word(rt, word(rt, object) + offset), arguments, float_arguments);
}

inline s32 signed_of(u32 value) { return static_cast<s32>(value); }

} // namespace

void func_088E9838(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 from = ctx.gpr[5];
    const u32 to = ctx.gpr[6];
    GuestFrame frame(ctx, 0x60u);
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x14u), 0u);
    float value;
    if (from == to) {
        value = 1.0f;
    } else {
        const u32 first = call(rt, ctx, 0x088DA788u, {self, from});
        put(rt, frame.at(8u), word(rt, first + 0x14u));
        const u32 second = call(rt, ctx, 0x088DA788u, {self, from});
        put_float(rt, frame.at(0xCu), float_at(rt, second));
        const u32 third = call(rt, ctx, 0x088DA788u, {self, to});
        put(rt, frame.at(0x10u), word(rt, third + 0x14u));
        const u32 fourth = call(rt, ctx, 0x088DA788u, {self, to});
        put_float(rt, frame.at(0x14u), float_at(rt, fourth));
        if (call(rt, ctx, 0x088D4C9Cu, {self + 4u}) != 0u) {
            const u32 from_record = call(rt, ctx, 0x088DA788u, {self, from});
            put(rt, frame.at(8u), word(rt, from_record + 0x18u));
            const u32 to_record = call(rt, ctx, 0x088DA788u, {self, to});
            put(rt, frame.at(0x10u), word(rt, to_record + 0x18u));
        }
        const GuestResult pair = call_setf(rt, ctx, 0x088D0F98u, {frame.at(8u), frame.at(0x10u)},
                                           {call_keep(rt, ctx, 0x088FB028u, {call(rt, ctx, 0x088DB5C4u, {self})}, {}).f0});
        put(rt, frame.at(4u), pair.v1);
        put(rt, frame.at(0x20u), pair.v0);
        put(rt, frame.at(0x24u), pair.v1);
        put(rt, frame.at(0u), pair.v0);
        float magnitude = float_at(rt, frame.at(4u));
        u32 count = pair.v0;
        u32 sign;
        if (signed_of(count) < 0) {
            magnitude = -magnitude;
            count = 0u - count;
            sign = 1u;
        } else if (magnitude < 0.0f) {
            magnitude = -magnitude;
            count = 0u - count;
            sign = 1u;
        } else {
            sign = 0u;
        }
        if (signed_of(count) > 0) {
            value = call_keep(rt, ctx, 0x088D4E84u, {self + 4u, sign}, {}).f0 + 1.0f;
        } else {
            const float limit = call_keep(rt, ctx, 0x088D4F64u, {self + 4u, sign}, {}).f0;
            if (limit <= magnitude) {
                value = call_keep(rt, ctx, 0x088D4E84u, {self + 4u, sign}, {}).f0 + 1.0f;
            } else {
                const float second_limit = call_keep(rt, ctx, 0x088D4F00u, {self + 4u, sign}, {}).f0;
                if (second_limit < magnitude) {
                    const float a = call_keep(rt, ctx, 0x088D4F00u, {self + 4u, sign}, {}).f0;
                    const float b = call_keep(rt, ctx, 0x088D4F64u, {self + 4u, sign}, {}).f0;
                    const float c = call_keep(rt, ctx, 0x088D4F00u, {self + 4u, sign}, {}).f0;
                    const float d = call_keep(rt, ctx, 0x088D4E84u, {self + 4u, sign}, {}).f0;
                    value = ((magnitude - a) / (b - c)) * d + 1.0f;
                } else {
                    value = 1.0f;
                }
            }
        }
    }
    const u32 record = call(rt, ctx, 0x088DA788u, {self, to});
    put_float(rt, record + 0x50u, value);
    ctx.fpr[12] = value;
    const GuestResult result = call_virtual(rt, ctx, word(rt, self + 0x148u), 0x74u, {word(rt, self + 0x148u), to}, {value});
    ctx.gpr[2] = result.v0;
}

} // namespace big_088E9838
} // namespace gt::game

#define BIG1(address, name, kind) GT_DECOMP(address, gt::game::big_088E9838::name, gt::ReturnKind::kind)
BIG1(0x088E9838u, func_088E9838, Word);
