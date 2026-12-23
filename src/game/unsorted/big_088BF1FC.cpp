// 0x088BF1FC: from the equivalence fuzzer's draft, re-read against the asm and verified with synthetic cases (see the commit).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088BF1FC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u16 = std::uint16_t;
using s16 = std::int16_t;
using u8 = std::uint8_t;
using s8 = std::int8_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments).v0;
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline u32 sext8(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(value))); }
inline u32 sext16(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(value))); }
inline s32 signed_of(u32 value) { return static_cast<s32>(value); }
inline u32 address_high(u32 address) { return (address + 0x8000u) & 0xFFFF0000u; }
inline u32 call_virtual_at(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
// s0-s7 and fp are callee-saved: the body sets them where the original sets them and the caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_[8] = ctx.gpr[30];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_[8];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[9];
};

// --- a horizontal probe search (0x088BF1FC) -------------------------------------------------------------------------------
// func_088BF1FC(self = a0, mode = a1, untraced = a2, reference = a3, output = t0, f12 = a scale): at most ten probes (one
// when the scale is zero, ten from anything else - `bc1f`'s delay slot sets the count on both paths - with the scale
// clamped to 5 below that) of the object at self + 0x1C: its virtual slot 0x1C answers an object whose virtual slot 8
// fills the frame's position at sp + 0x28 (count 1 at sp, the mode, a2, self's word +0x18's byte +0x94 (1 for exactly 1)
// or 2 for mode 4, and the float func_088DF13C(self->+0xC, self->+0x10) points at). The horizontal distance from
// (reference[0], reference[1]) ends the loop at 25 (5 squared); the scale grows by 1 per probe that continues.
// output[0] = dx, output[1] = dy, f0 = the scale.
void func_088BF1FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 mode = ctx.gpr[5];
    const u32 reference = ctx.gpr[7];
    const u32 output = ctx.gpr[8];
    const float scale = ctx.fpr[12];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x90u);
    const float saved_f20 = ctx.fpr[20];
    const float saved_f21 = ctx.fpr[21];
    const float saved_f22 = ctx.fpr[22];
    ctx.gpr[9] = self;
    ctx.gpr[22] = output;
    ctx.gpr[19] = mode;
    ctx.gpr[18] = reference;
    ctx.fpr[20] = scale;
    u32 probes = 1u;
    if (scale != 0.0f) {
        probes = 0xAu;
        if (scale < 5.0f) ctx.fpr[20] = 5.0f;
    }
    const u32 holder = word(rt, self + 0xCu);
    const u32 argument = word(rt, self + 0x10u);
    put(rt, frame.at(0u), 1u);
    put(rt, frame.at(8u), mode);
    put(rt, frame.at(0xCu), ctx.gpr[6]);
    const u32 helper = word(rt, self + 0x18u);
    const u32 object = word(rt, self + 0x1Cu);
    const u32 found = call_set(rt, ctx, 0x088DF13Cu, {holder, argument});
    put_float(rt, frame.at(0x10u), float_at(rt, found));
    put_float(rt, frame.at(0x14u), ctx.fpr[20]);
    put_float(rt, frame.at(0x28u), float_at(rt, reference));
    put_float(rt, frame.at(0x2Cu), float_at(rt, reference + 4u));
    put_float(rt, frame.at(0x30u), float_at(rt, reference + 8u));
    if (mode == 4u) {
        put(rt, frame.at(4u), 2u);
    } else {
        put(rt, frame.at(4u), byte_u(rt, helper + 0x94u) == 1u ? 1u : 0u);  // `xori 1` + `movn`
    }
    float dx = 0.0f;
    float dy = 0.0f;
    ctx.fpr[21] = 25.0f;
    ctx.fpr[22] = 1.0f;
    if (signed_of(probes) > 0) {
        const u32 last = probes - 1u;
        for (u32 i = 0u;;) {
            const u32 probe = call_virtual_at(rt, ctx, object, 0x1Cu, {object});
            call_virtual_at(rt, ctx, probe, 8u, {probe, object, frame.at(0u)});
            dx = float_at(rt, frame.at(0x28u)) - float_at(rt, reference);
            dy = float_at(rt, frame.at(0x2Cu)) - float_at(rt, reference + 4u);
            const float squared = psp_mul(dx, dx) + psp_mul(dy, dy);
            const bool more = i < last;
            ++i;
            if (25.0f <= squared) break;
            if (more) {
                ctx.fpr[20] = ctx.fpr[20] + 1.0f;
                put_float(rt, frame.at(0x14u), ctx.fpr[20]);
            }
            if (probes == i) break;
        }
    }
    put_float(rt, output + 4u, dy);
    ctx.fpr[0] = ctx.fpr[20];
    put_float(rt, output, dx);
    ctx.fpr[20] = saved_f20;
    ctx.fpr[21] = saved_f21;
    ctx.fpr[22] = saved_f22;
}


} // namespace
} // namespace big_088BF1FC
} // namespace gt::game

#define BIG_088BF1FC(address, name, kind) GT_DECOMP(address, gt::game::big_088BF1FC::name, gt::ReturnKind::kind)
BIG_088BF1FC(0x088BF1FCu, func_088BF1FC, Float);
