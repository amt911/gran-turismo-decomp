// 0x08BC9A34 (a0 = out pair, a1 = a word kept at +0x38, a2 / a3 = the arguments of the name lookup 0x089312DC,
// t0 = a pointer to the holder): builds a 0xA4-byte object (vtable 0x08CC5200, the table 0x08BC7ED8 at +0x30, two 0x20-byte
// name buffers at +0x3C / +0x5C printed by 0x08B3767C from the names 0x089312DC(a2, a3) under the formats 0x08CA0F38 /
// 0x08CA0F40), wraps it in a 0x14-byte counter object (vtable 0x08CC5240, two counts of 1, the object at +0xC, the
// holder at +0x10) and stores the pair at out+0 / out+4. Written against the asm (tools.disasm).
//
// The holder (*t0) is a reference-counted shared object: its count at +0x2C is bumped four times (each under the lock
// pair 0x08B34888 / 0x08B34B24), then released three times. A release drops the count under the lock; when it reaches
// zero the pair at +0x34 / +0x38 is taken out (the flag byte +0x30 runs 0x08B34C1C) and, after the unlock, destroyed
// through its vtables (slot 8 of the first, slot 0 of the second); a count that was already zero when the lock was
// taken goes to the destroy path instead: the pair's second member is destroyed through its vtable slot 0 and
// 0x08B28BE0 / 0x08B64654 run on the holder. When the counter allocation left out+4 empty the object's vtable slot 4
// runs between the first and the second release. 0x08BBD79C(out+4, object+0x20, object) links them. v0 = out.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08BC9A34 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set as the original's `jal` leaves them (a0-a3, t0-t3 in order) and the
// floats in $f12..; afterwards v0 / v1 / f0 are the callee's (a callee that never writes v0 hands the previous one back).
GuestResult call_args(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_args(rt, ctx, target, arguments).v0;
}
float call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                  std::initializer_list<float> floats) {
    return call_args(rt, ctx, target, arguments, floats).f0;
}

// Allegrex `trunc.w.s` (toward zero): NaN and +infinity or anything at or above 2^31 give 0x7FFFFFFF, anything at or
// below -2^31 (and -infinity) gives 0x80000000. The earlier draft answered 0x7FFFFFFF for both signs; the recompiled
// original (fpu_float_to_word_ct) saturates to the sign, which a synthetic case with a huge negative count showed.
s32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

// s0-s7, fp and ra are callee-saved: the body sets them where the asm sets them and the caller's values come back.
// f20-f31 are callee-saved too (SavedFpr below).
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        fp_ = ctx.gpr[30];
        ra_ = ctx.gpr[31];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
        ctx_.gpr[31] = ra_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 fp_;
    u32 ra_;
};

class SavedFpr {
public:
    explicit SavedFpr(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 12u; ++i) saved_[i] = ctx.fpr[20u + i];
    }
    ~SavedFpr() {
        for (unsigned i = 0u; i < 12u; ++i) ctx_.fpr[20u + i] = saved_[i];
    }
    SavedFpr(const SavedFpr &) = delete;
    SavedFpr &operator=(const SavedFpr &) = delete;

private:
    AllegrexContext &ctx_;
    float saved_[12];
};
constexpr u32 kLock = 0x08B34888u;
constexpr u32 kUnlock = 0x08B34B24u;

// The bump the original makes while it holds the lock: the holder's use count at +0x2C goes up by one.
void bump(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    call(rt, ctx, kLock, {holder});
    put(rt, holder + 0x2Cu, word(rt, holder + 0x2Cu) + 1u);
    call(rt, ctx, kUnlock, {holder});
}

// One release of the holder: the lock is taken first. A count of zero destroys through the pair's second member's
// vtable slot 0 and 0x08B28BE0 / 0x08B64654; otherwise the count drops and, at zero, the pair is taken out for
// destruction after the unlock.
void release(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    call(rt, ctx, kLock, {holder});
    if (word(rt, holder + 0x2Cu) == 0u) {
        call(rt, ctx, kUnlock, {holder});
        const u32 second = word(rt, holder + 0x38u);
        if (second != 0u) {
            call(rt, ctx, word(rt, word(rt, second)), {second, word(rt, holder + 0x34u)});
            put(rt, holder + 0x38u, 0u);
            put(rt, holder + 0x34u, 0u);
        }
        call(rt, ctx, 0x08B28BE0u, {holder});
        call(rt, ctx, 0x08B64654u, {holder});
        return;
    }
    u32 first = 0u;
    u32 other = 0u;
    put(rt, holder + 0x2Cu, word(rt, holder + 0x2Cu) - 1u);
    if (word(rt, holder + 0x2Cu) == 0u) {
        const u32 held = word(rt, holder + 0x34u);
        if (held != 0u) {
            other = word(rt, holder + 0x38u);
            first = held;
            put(rt, holder + 0x34u, 0u);
            put(rt, holder + 0x38u, 0u);
        }
        if (rt.memory().load8(holder + 0x30u) != 0u) call(rt, ctx, 0x08B34C1Cu, {holder});
    }
    call(rt, ctx, kUnlock, {holder});
    if (first != 0u) call(rt, ctx, word(rt, word(rt, first) + 8u), {first});
    if (other != 0u) call(rt, ctx, word(rt, word(rt, other)), {other, first});
}

void func_08BC9A34(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    const u32 name_a = ctx.gpr[6];
    const u32 name_b = ctx.gpr[7];
    const u32 holder_ptr = ctx.gpr[8];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0xA4u});
    call(rt, ctx, 0x08AC0640u, {object});
    const u32 inner = object + 0x20u;
    put(rt, inner, 0u);
    put(rt, inner + 4u, 0u);
    put(rt, object, 0x08CC5200u);
    put(rt, object + 0x30u, 0x08BC7ED8u);
    put(rt, object + 0x38u, arg);
    put(rt, object + 0x28u, 0u);
    put(rt, object + 0x2Cu, 0u);
    put(rt, object + 0x34u, 0u);
    put(rt, object + 0x80u, 0u);
    put(rt, object + 0x84u, 0u);
    put(rt, object + 0x88u, 0u);
    put(rt, object + 0x8Cu, 0u);
    put(rt, object + 0x94u, 0u);
    put(rt, object + 0x98u, 0u);
    put(rt, object + 0x9Cu, 0u);
    put(rt, object + 0xA0u, 0u);
    u32 name = call(rt, ctx, 0x089312DCu, {name_a, name_b});
    call(rt, ctx, 0x08B3767Cu, {object + 0x3Cu, 0x20u, 0x08CA0F38u, name});
    name = call(rt, ctx, 0x089312DCu, {name_a, name_b});
    call(rt, ctx, 0x08B3767Cu, {object + 0x5Cu, 0x20u, 0x08CA0F40u, name});
    const u32 holder = word(rt, holder_ptr);
    bump(rt, ctx, holder);
    put(rt, out, object);
    bump(rt, ctx, holder);
    bump(rt, ctx, holder);
    const u32 counter = call(rt, ctx, 0x08B62344u, {0x14u});
    put(rt, counter + 4u, 1u);
    put(rt, counter + 8u, 1u);
    put(rt, counter, 0x08CC5240u);
    put(rt, counter + 0xCu, object);
    put(rt, counter + 0x10u, holder);
    bump(rt, ctx, holder);
    put(rt, out + 4u, counter);
    release(rt, ctx, holder);
    if (word(rt, out + 4u) == 0u) call(rt, ctx, word(rt, word(rt, object) + 4u), {object});
    release(rt, ctx, holder);
    call(rt, ctx, 0x08BBD79Cu, {out + 4u, inner, object});
    release(rt, ctx, holder);
    ctx.gpr[2] = out;
}

} // namespace
} // namespace big_08BC9A34
} // namespace gt::game

GT_DECOMP(0x08BC9A34u, gt::game::big_08BC9A34::func_08BC9A34, gt::ReturnKind::Word);
