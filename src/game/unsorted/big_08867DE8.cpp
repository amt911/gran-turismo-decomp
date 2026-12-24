// 0x08867DE8: rebuilds one area's slot table for the session object at a0 (its part at +0x600) from the source
// object at a2. It asks the source and the object at a1 through their virtual slots for the counts, fills the record
// at a0 + *(a0+0x3E78)*7224 + 0x608 (counts, the per-slot tables, then every entry of the two collected tables),
// collects the distances of the entries into the two tables at a0+0x4270 / a0+0x427C, and finally walks the session
// objects from +0x600, building each instance record from that object's virtual accessors. Nothing here has a GT
// name with evidence; the locals name the roles the asm shows.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08867DE8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 load8(Runtime &rt, u32 a) { return rt.memory().load8(a); }
void store8(Runtime &rt, u32 a, u32 v) { rt.memory().store8(a, static_cast<std::uint8_t>(v)); }
void store16(Runtime &rt, u32 a, u32 v) { rt.memory().store16(a, static_cast<std::uint16_t>(v)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }

// One `jal`/`jalr` with the registers the original sets: a0-a3, t0-t3 from `arguments`; `v0_is_target` for a `jalr $v0`
// (the callee starts with v0 = its own address, as the recompiled baseline has it).
GuestResult invoke(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                   std::initializer_list<float> floats, bool v0_is_target, u32 vtable_in_v1 = 0u) {
    if (v0_is_target) ctx.gpr[2] = target;
    if (vtable_in_v1 != 0u) ctx.gpr[3] = vtable_in_v1;
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return invoke(rt, ctx, target, arguments, {}, false).v0;
}
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return invoke(rt, ctx, target, arguments, {}, false);
}
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return invoke(rt, ctx, target, arguments, {}, false).f0;
}
float call_float3(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<float> floats) {
    return invoke(rt, ctx, target, {}, floats, false).f0;
}
// `lw v1, 0(obj); lw v0, slot(v1); jalr v0` with a0 = obj and the rest as given.
u32 vcall(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments = {}) {
    const u32 vtable = word(rt, object);  // lw v1, 0(obj): v1 keeps the vtable into the callee
    const u32 target = word(rt, vtable + slot);
    return invoke(rt, ctx, target, arguments, {}, true, vtable).v0;
}
GuestResult vcall_full(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments = {}) {
    const u32 vtable = word(rt, object);
    const u32 target = word(rt, vtable + slot);
    return invoke(rt, ctx, target, arguments, {}, true, vtable);
}
float vfloat(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments = {}) {
    const u32 vtable = word(rt, object);
    const u32 target = word(rt, vtable + slot);
    return invoke(rt, ctx, target, arguments, {}, true, vtable).f0;
}

// Allegrex `trunc.w.s`: toward zero, NaN and out of range saturate.
u32 trunc_to_word(float value) {
    if (std::isnan(value)) return 0x7FFFFFFFu;
    const double t = std::trunc(static_cast<double>(value));
    if (t >= 2147483647.0) return 0x7FFFFFFFu;
    if (t <= -2147483648.0) return 0x80000000u;
    return static_cast<u32>(static_cast<s32>(t));
}
// `div.s` with the PSP's default NaN instead of the host's signed one.
float psp_div(float a, float b) {
    const float r = a / b;
    if (std::isnan(r)) return std::bit_cast<float>(0x7FC00000u);
    return r;
}
// `ins value, source, position, 1`.
u32 bit_insert(u32 value, u32 source, unsigned position) {
    return (value & ~(1u << position)) | ((source & 1u) << position);
}
// `ins value, source, position, width`.
u32 field_insert(u32 value, u32 source, unsigned position, unsigned width) {
    const u32 mask = ((1u << width) - 1u) << position;
    return (value & ~mask) | ((source << position) & mask);
}

// The callee-saved registers the prologue stores (s0-s7, fp, ra at 0x80..0xA4, f20-f23 at 0xB0..0xBC), put back when
// the body returns.
class Saved {
public:
    Saved(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0; i < 8u; ++i) {
            gpr_[i] = ctx.gpr[16u + i];
        }
        fp_ = ctx.gpr[30];
        ra_ = ctx.gpr[31];
        for (unsigned i = 0; i < 4u; ++i) {
            fpr_[i] = ctx.fpr[20u + i];
        }
    }
    ~Saved() {
        for (unsigned i = 0; i < 8u; ++i) ctx_.gpr[16u + i] = gpr_[i];
        ctx_.gpr[30] = fp_;
        ctx_.gpr[31] = ra_;
        for (unsigned i = 0; i < 4u; ++i) ctx_.fpr[20u + i] = fpr_[i];
    }
    Saved(const Saved &) = delete;
    Saved &operator=(const Saved &) = delete;

private:
    AllegrexContext &ctx_;
    u32 gpr_[8];
    u32 fp_;
    u32 ra_;
    float fpr_[4];
};

} // namespace
} // namespace big_08867DE8
} // namespace gt::game

