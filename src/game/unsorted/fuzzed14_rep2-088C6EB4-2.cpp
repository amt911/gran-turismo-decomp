// New batch main 211 (draft): hand-written from `tools/disasm` as structured C. Not verified by the
// differential gate yet; the four audits and the gate run after the draft. Delay slots are read as "before the
// branch / call", v0 ends as the asm leaves it on every exit, and callee-saved registers are set where the asm
// sets them (a callee may read them) and put back at the end. No names: none of these has evidence.
//
// Skipped from the batch list: 0x08B758A4 (a setjmp-shaped body: it stores a0-a3, ra and sp into a record),
// 0x088EC7D8 (a dynamic `subu sp` alloca whose size comes from a global, plus a 0x40-byte parameter block),
// 0x089AFA10 (a lock guard and an inlined std::vector insert/grow over a temporary container) and 0x08A473D0
// (a copy-on-write std::string rewrite with three temporaries and their release paths). Those need a pass of
// their own; the five here are the ones read line by line against the asm.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_211_f14 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using u16 = std::uint16_t;
using s32 = std::int32_t;
using s16 = std::int16_t;

// A guest call whose result stays in v0/v1/f0 like the callee leaves them (the code after a `jal`/`jalr` sees them).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// A guest call with the argument registers set the way the original sets them before the `jal` (a0-a3, t0-t3 in
// order); v0 is its result.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments).v0;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0`: v0 holds the target at the call, so a virtual that never writes
// v0 answers its own address, and v1/f0 end as the callee left them.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot,
                         std::initializer_list<u32> arguments = {}, std::initializer_list<float> floats = {}) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    return call_keep(rt, ctx, target, arguments, floats);
}
u32 load_half(Runtime &rt, u32 address) { return rt.memory().load16(address); }
u32 load_byte(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<u16>(value)); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
// `lh` / `lb`: the sign-extended value, as the register holds it.
u32 signed_half(Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<s16>(rt.memory().load16(address))));
}
// `wsbh`: the low half of the result is the byte-swapped low half of the input (a `sh` stores only that).
u32 wsbh(u32 value) { return ((value & 0x00FF00FFu) << 8) | ((value >> 8) & 0x00FF00FFu); }
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (!(value >= -2147483648.0f && value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

// s0-s7 and $fp are callee-saved: the body sets them like the original and the caller's values come back.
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

// --- 0x088DC974: a selection sort of the object's entries ------------------------------------------------------
// The entry count is word(object + 0x59C) (0x088D9F80). The key of an entry starts at what 0x088DAA64 answers for it
// (the `s4 = v0` in the next call's delay slot holds that previous result), plus 1000 x the signed byte at
// word(object + 4) + entry + 0x58 (0x088D4D14) when that byte is positive, plus a category bias from 0x088DC90C
// (1,000,000 for 0, 2,000,000 for 3).
s32 entry_count(Runtime &rt, AllegrexContext &ctx, u32 object) {
    return static_cast<s32>(call_set(rt, ctx, 0x088D9F80u, {object}));
}
u32 entry_key(Runtime &rt, AllegrexContext &ctx, u32 object, u32 entry) {
    u32 key = call_set(rt, ctx, 0x088DAA64u, {object, entry});
    const u32 table = word(rt, object + 4u);
    const u32 value = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(table + entry + 0x58u))));
    if (static_cast<s32>(value) > 0) key += value * 1000u;
    const u32 category = call_set(rt, ctx, 0x088DC90Cu, {object, entry});
    if (category == 0u) key += 1000000u;
    else if (category == 3u) key += 2000000u;
    return key;
}

// (a0 = object, a1 = mode): mode 0 returns at once with v0 untouched. Otherwise the entries are ordered in an
// s16 array of indices at the frame's start and scattered into a second array at frame + 8 as byte-swapped
// halfwords, which 0x088D4D48(object + 4, it) receives. Mode 2 and 4 flip the comparison (the asm builds the
// flag as NOT(mode == 2 || mode == 4)); v0 is the last call's result.

// --- 0x08BB0860: the destructor of a class with five shared members --------------------------------------------
// An `ll`/`sc` decrement of a shared count (the runtime is single-threaded here): the old value comes back.
u32 decrement(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    return old;
}
// One member: the count at +4 goes down; when that was the last use the virtual at slot 8 runs, then the count
// at +8 goes down and slot 0xC runs when that was the last one (a0 = the member for both).
void release_member(Runtime &rt, AllegrexContext &ctx, u32 member) {
    if (member == 0u) return;
    if (decrement(rt, member + 4u) != 1u) return;
    call_virtual(rt, ctx, member, 8u, {member});
    if (decrement(rt, member + 8u) != 1u) return;
    call_virtual(rt, ctx, member, 0xCu, {member});
}

// (a0 = this): the vtable at +0 becomes 0x08CC2FC0 and the member at +0x58 goes through a guard call first
// (0x08B60804 on it - 4; when that answers <= 0, 0x08B93554 gets it - 0xC and the frame). Then the shared
// members at +0x54, +0x4C, +0x3C are released, the vtable becomes 0x08CC2FE0, +0x2C is released, the second
// count of +0x24 is released (only its slot 0xC), the vtable becomes 0x08CC3000 and 0x08B64654(this) runs:
// v0 is its result.

// --- 0x08B6AB30: expf(x) (x in $f12, the result in $f0) -------------------------------------------------------
// Sony's libm: NaN/inf/range guards, range reduction by ln2 (a ±1 step for |x| <= 1.0397208, trunc(x/ln2 ± 0.5)
// above it), the odd polynomial P(x^2) and the `1 + 2x/(2-x-x^2P)` form, then the exponent rebuilt in the
// result's bits (+k as an exponent-field add, or (k+100) and a multiply by 2^-100 when k < -125). The constants
// are the .rodata floats the asm loads. Multiplies go through psp_mul (inf*0 is the PSP's NaN, not the host's).

// --- 0x08C4E448: which of the variant's types holds a non-zero payload, into a bool ---------------------------------
// (a0 = the variant, a1 = where the byte goes): word(a0) is compared with the type id each of the twelve
// 0x08B9.../0x08BC... leaves answers; the matching one reads the payload at word(a0 + 4) and stores a byte into
// a1. Returns 1 when a type matched, 0 otherwise (the last check alone returns 0 when its payload is missing).
enum class PayloadCheck { Byte, Half, Word, WordPair, FloatAgainstZero, CompareWords, RawByte };
struct TypeCheck {
    u32 type_function;
    PayloadCheck payload;
};
// The order is the asm's; the signed and unsigned byte/half loads all end in "the loaded value != 0" (the asm's
// `sltu v0, zero, v0`), so they share a row.
constexpr TypeCheck kTypeChecks[] = {
    {0x08B9DDB0u, PayloadCheck::FloatAgainstZero},
    {0x08C4D18Cu, PayloadCheck::CompareWords},
    {0x08BC473Cu, PayloadCheck::Byte},
    {0x08BC48B4u, PayloadCheck::Byte},
    {0x08BC45C4u, PayloadCheck::Half},
    {0x08BC444Cu, PayloadCheck::Half},
    {0x08BC42D4u, PayloadCheck::Word},
    {0x08B9E8D4u, PayloadCheck::Word},
    {0x08BC415Cu, PayloadCheck::WordPair},
    {0x08BC3FE4u, PayloadCheck::WordPair},
    {0x08B9CEBCu, PayloadCheck::RawByte},
};
constexpr u32 kLastTypeCheck = 0x08BC4A2Cu;


// --- 0x088C6EB4: a geometric helper over an interval provider ---------------------------------------------------
// a0 is not read. a1's virtual at slot 0x14 answers the interval's length (f0); a2 is the parameter block: word
// +0 flags, +8 and +0xC arguments, floats +0x10/+0x14 (the position), +0x28 an argument and +0x18..+0x24,
// +0x34..+0x3C results. The position is wrapped into [0, length), 0x088C50B8 builds a temporary at the frame's
// +0x14 from it, 0x088C6B34 (or 0x088C6CB8 with flag 0x40) picks an interval and writes two indices/objects to
// the frame (+0 and +4), 0x088C50C4 turns each into an object (s4, s1) and the rest interpolates between them.
// A mismatch of the pick (not 1, 2 or 3) with flags & 5 set ends the function with v0 = -1; otherwise v0 is the
// word the pick left at frame + 4.
// The body follows the asm's own control flow one branch at a time (0x088C6EB4): the flags word is re-read only
// where the asm re-reads it (0x088C6EE0, 0x088C6F6C, 0x088C6FCC, 0x088C7058, 0x088C7084, 0x088C70AC), the interval
// is classified in the asm's order (2, 3, "not 1", 1) and the two `movz` argument registers are masks (a branch
// there would be a test the asm does not make).
void func_088C6EB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x50u);
    SavedRegisters saved(ctx);
    const u32 provider = ctx.gpr[5];
    const u32 params = ctx.gpr[6];
    ctx.gpr[19] = provider;
    ctx.gpr[16] = params;
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    u32 flags = word(rt, params);
    if ((flags & 2u) != 0u) {
        put(rt, params + 0x20u, 0xFFFFFFFFu);
        put(rt, params + 0x24u, 0xFFFFFFFFu);
        put(rt, params + 0x18u, 0xFFFFFFFFu);
        put(rt, params + 0x1Cu, 0xFFFFFFFFu);
    }
    const float length = call_virtual(rt, ctx, provider, 0x14u, {provider}).f0;
    float position = float_at(rt, params + 0x10u) + float_at(rt, params + 0x14u);
    if (position < 0.0f) position = position + length;
    else if (length <= position) position = position - length;
    call_set(rt, ctx, 0x088C50B8u, {frame.at(0x14u), provider, word(rt, params + 8u)});
    flags = word(rt, params);
    u32 interval;
    if ((flags & 0x40u) != 0u) {
        interval = call_keep(rt, ctx, 0x088C6CB8u,
                             {frame.at(0x14u), word(rt, params + 0xCu), frame.at(0u), frame.at(4u)}, {position})
                       .v0;
    } else {
        interval = call_keep(rt, ctx, 0x088C6B34u,
                             {frame.at(0x14u), word(rt, params + 0xCu), frame.at(0u), frame.at(4u)}, {position})
                       .v0;
    }
    ctx.gpr[18] = interval;
    const u32 first = call_set(rt, ctx, 0x088C50C4u, {frame.at(0x14u), word(rt, frame.at(4u))});
    ctx.gpr[20] = first;
    const u32 second = call_set(rt, ctx, 0x088C50C4u, {frame.at(0x14u), word(rt, frame.at(0u))});
    ctx.gpr[17] = second;
    flags = word(rt, params);
    if ((flags & 5u) != 0u) {
        float numerator;
        float denominator;
        if (interval == 2u) {                       // position inside the interval: no half-length shift
            const float first_value = float_at(rt, first + 0x14u);
            const float second_value = float_at(rt, second + 0x14u);
            numerator = position - first_value;
            denominator = (length + second_value) - first_value;
        } else if (interval == 3u) {                // the far interval: the plain ratio
            const float first_value = float_at(rt, first + 0x14u);
            const float second_value = float_at(rt, second + 0x14u);
            numerator = position - first_value;
            denominator = second_value - first_value;
        } else if (interval != 1u) {                // the asm's `bne s2, 1`: v1 = -1, returned as v0
            ctx.gpr[2] = 0xFFFFFFFFu;
            ctx.gpr[3] = 0xFFFFFFFFu;
            return;
        } else {                                    // the first interval: a whole length ahead
            const float first_value = float_at(rt, first + 0x14u);
            const float second_value = float_at(rt, second + 0x14u);
            numerator = (position + length) - first_value;
            denominator = (length + second_value) - first_value;
        }
        const float interpolated = call_keep(rt, ctx, 0x088C66E4u, {provider, first, second},
                                             {position, numerator / denominator})
                                       .f0;
        flags = word(rt, params);
        // `movz a2, zero, flags & 1` and `movz a3, zero, flags & 4`: the pointer, or zero, with no branch.
        const u32 parameter = (params + 0x28u) & (0u - (flags & 1u));
        const u32 extra = frame.at(8u) & (0u - ((flags >> 2) & 1u));
        call_keep(rt, ctx, 0x088C64ACu, {first, second, parameter, extra}, {interpolated});
        flags = word(rt, params);
        if ((flags & 4u) != 0u) {
            call_keep(rt, ctx, 0x08B498ACu, {frame.at(0xCu), frame.at(0x10u)}, {float_at(rt, frame.at(8u))});
            const float along = float_at(rt, frame.at(0xCu));
            const float across = float_at(rt, frame.at(0x10u));
            flags = word(rt, params);
            put_float(rt, params + 0x38u, across);
            put_float(rt, params + 0x34u, -along);
            put(rt, params + 0x3Cu, 0u);
        }
    }
    // Outside the flags & 5 block: bit 1 is tested at 0x088C70C4 with the flags word this path last loaded.
    if ((flags & 2u) != 0u) {
        put(rt, params + 0x18u, word(rt, first + 0x38u));
        put(rt, params + 0x1Cu, word(rt, first + 0x3Cu));
        put(rt, params + 0x20u, word(rt, second + 0x38u));
        put(rt, params + 0x24u, word(rt, second + 0x3Cu));
    }
    ctx.gpr[2] = word(rt, frame.at(4u));
    ctx.gpr[3] = ctx.gpr[2];  // the asm's v1 = lw 0x4(sp) then v0 = v1: both leave with that word
}

} // namespace
} // namespace new_batch_main_211_f14
} // namespace gt::game

#define NEW211(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_211_f14::name, gt::ReturnKind::kind)
NEW211(0x088C6EB4u, func_088C6EB4, Word);
