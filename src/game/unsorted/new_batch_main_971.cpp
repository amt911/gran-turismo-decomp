// New batch, main session 971: functions that had no decompiled body (or a draft that mismatched the original in the
// gate), written by hand as structured C from `tools.disasm`. Draft only: the differential gate (fast, sabotage,
// synthetic) is run by the verifier, not here.
//
// Conventions: every call writes the argument registers the original sets before the `jal` (a0-a3, t0-t3, f12-f15);
// the ones it leaves alone keep the caller's value (or the callee's, where the asm continues with it, read from the
// GuestResult). The delay slot of a `jal` runs BEFORE the call; a `bnel` / `beql` / `bc1tl` delay slot only runs when
// the branch is taken. `v0` is left as the original leaves it on every exit path. The dead stack is not reproduced;
// the frames callees read or write are (`GuestFrame`, size = the original's `addiu sp, sp, -N`).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_971 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call: v0 / v1 / f0 of the callee are what the next instruction sees.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order).
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}
inline GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments);
}
// `lw v1, 0(object); lw v0, off(v1); jalr v0`: v1 = the table, v0 = the slot, then the call.
inline u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    return call_keep(rt, ctx, function, arguments);
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline u32 sext16(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(value))); }
// `trunc.w.s`, exactly as the recompiled original converts (saturating, NaN -> INT_MAX).
inline u32 trunc_word(AllegrexContext &ctx, float value) { return ctx.fpu_float_to_word_ct<1u>(value); }

// `lw v1, 0x20(a0); bnez v1`: the reference count of a smart pointer's holder; dropping it to zero routes through
// 0x08B60804 / 0x08B8542C unless the holder is the 0x08D74FD0 sentinel (its `- 0xC` is the vtable).
inline void release_word(Runtime &rt, AllegrexContext &ctx, u32 head, u32 argument) {
    if (head - 0xCu != 0x08D74FD0u) {
        if (static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {head - 4u, 0xFFFFFFFFu})) <= 0)
            call_set(rt, ctx, 0x08B8542Cu, {head - 0xCu, argument});
    }
}

// s0-s7, fp and ra are callee-saved: the body sets them where the asm sets them (a callee may read them) and the
// caller's values come back.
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

// 0x08A3676C (a0 unused - the cursor is only released through 0x08A5B9EC, a1 = a name, a2 = a count, a3 = the holder
// pointer): 0x08A354EC(sp + 0xC, name) fills the smart pointer at sp + 0xC. With a positive count the holder's word is
// taken (0x08CACEB8 when it is null) and its virtual +0xC(sp + 0x10, holder) runs, then 0x08A354EC(sp + 8, name),
// 0x08A35160(word(sp + 8), word(sp + 0x10)), the release of sp + 8 and the release of word(sp + 0x10). With a count of
// zero 0x08A354EC(sp + 4, name), 0x08A35160(word(sp + 4), 0x08CAD024) and the release of sp + 4. sp + 0xC is released
// last; v0 is that release's answer.

// 0x08A8A034 (a0 unused, a1 = a name, a2 = a selector, a3 = the holder pointer): sp + 8 is pre-set to 0x08D74FDC (the
// sentinel + 0xC). With selector 1 the holder's word is taken (0x08CB1AD4 when null) and its virtual +0xC(sp + 4,
// holder) runs, 0x08B855E0(sp + 8, sp + 4) converts it, then the release of word(sp + 4); either way 0x08A89AA0(sp +
// 0xC, name) (0x08CB1B60 when it comes back null) and 0x08A89F54(word(sp + 0xC), sp + 8) run, the release of sp + 0xC
// and the release of word(sp + 8).

// 0x08ACECFC (a0 = this): the vtable 0x08CD6B28 goes in; 0x08B2EE10(this + 4, 2, 0x300) and 0x08B2EE10(this + 0x18, 2,
// 0x303) build two tables, 0x08B2EDD4(this + 0x2C, 0x08CB49D4) a third, 0x08B0CC04(this + 0x40) runs, the bytes at
// +0x160 and +0x162 are cleared, 0x08B28DCC(this + 0x164) runs, word(this + 0x244) = this + 0x240, the words at +0x300,
// +0x30C, +0x314, +0x31C, +0x328, +0x32C and +0x330 are cleared, 0x08B28D34 on +0x334, +0x360, +0x38C, +0x448 and
// +0x474, 0x08B28DCC on +0x3B8, +0x420 and +0x4A0, word(this + 0x510) = 4, +0x514 = -1, +0x518 = 0, 0x08B2EEB8 on +4,
// +0x18 and +0x2C, 0x08C7AD70() and word(this + 0x240) = 0. v0 is 0x08C7AD70's answer.

// 0x08B34748 (a0 = this, a1 = a flag byte): 0x08B2E6DC() answers an id (s3) and, with the flag, 0x08B2E0B0() a second
// one (s4, -1 otherwise). The loop reads 0x08C7A888(), then word(this + 0x20): zero stores the id at +0x18 and 1 at
// +0x20; equal to the id bumps +0x20; anything else builds a five-word node at sp {0, id, -1, 0, -1}, hooks word(this
// + 4) and this to it and sets s2 = 1. Without the flag, a zero s2 and a negative word(this + 0x24) store word(this +
// 0x20) and s4 there. 0x08C7A8A8() runs next; a zero s2 ends the loop with its answer, else 0x08B2E0A4(s4) (flag only)
// and 0x08C7AA98() run and the loop retries.

// 0x08B6C020 (f12 = the value): integer square root. |x| above the largest finite float goes through x + x * x; zero
// returns x; a negative one is (x - x) / (x - x), which the PSP answers as the negative quiet NaN 0xFFC00000. The
// normal / subnormal paths normalise the mantissa, halve the exponent and run 25 restoring-division steps, then build
// the result from the mantissa (rounded by its lowest bit when the remainder is non-zero) and half the exponent.
void func_08B6C020(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const u32 bits = std::bit_cast<u32>(ctx.fpr[12]);
    const float value = ctx.fpr[12];
    const u32 magnitude = bits & ~(1u << 31u);
    if (magnitude > 0x7F7FFFFFu) {
        ctx.fpr[12] = value + psp_mul(value, value);
        ctx.fpr[0] = ctx.fpr[12];
        return;
    }
    if (magnitude == 0u) {
        ctx.fpr[0] = value;
        return;
    }
    if (static_cast<s32>(bits) < 0) {
        ctx.fpr[12] = std::bit_cast<float>(0xFFC00000u);
        ctx.fpr[0] = ctx.fpr[12];
        return;
    }
    u32 exponent = bits >> 23;
    u32 mantissa = bits;
    if (magnitude <= 0x007FFFFFu) {
        u32 shifts = 0u;
        if ((bits & 0x00800000u) == 0u) {
            do {
                mantissa = mantissa << 1;
                ++shifts;
            } while ((mantissa & 0x00800000u) == 0u);
        }
        exponent = (exponent - shifts) + 1u;
    }
    mantissa &= 0x007FFFFFu;
    u32 root = (mantissa | 0x00800000u);
    const u32 biased = exponent - 0x7Fu;
    if ((biased & 1u) != 0u) root = root << 1;
    u32 remainder = root << 1;
    const u32 half = static_cast<u32>(static_cast<s32>(biased) >> 1);
    u32 trial = 0u;
    u32 answer = 0u;
    u32 bit = 0x01000000u;
    for (u32 steps = 0x19u; steps != 0u; steps = steps - 1u) {
        const u32 next = trial + bit;
        if (!(static_cast<s32>(remainder) < static_cast<s32>(next))) {
            remainder = remainder - next;
            answer = answer + bit;
            trial = next + bit;
        }
        remainder = remainder << 1;
        bit = bit >> 1;
    }
    if (remainder != 0u) answer = answer + (answer & 1u);
    const u32 result = (static_cast<u32>(static_cast<s32>(answer) >> 1) + 0x3F000000u) + (half << 23);
    ctx.fpr[12] = std::bit_cast<float>(result);
    ctx.fpr[0] = ctx.fpr[12];
}

// 0x08ACB910 (a1 = the record): memset(0x44), then word(+4) is a 13-entry table lookup of the global 0x08D69524 (0
// above 12). 0x08B2ED74(9, record + 8) failing leaves v1 = 0; otherwise word(record) = 0x44 and 0x08B2E314(1, 1), (1,
// 3), (1, 2) and (1, 0) fill +0xC, +0x10, +0x14 and +0x18, the words at +0x20, +0x24, +0x28, +0x2C, +0x38 and +0x40
// are cleared and v1 = 1. v0 = v1.
void func_08ACB910(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    static const u32 kIds[13] = {0u, 1u, 1u, 2u, 3u, 4u, 5u, 6u, 7u, 8u, 9u, 10u, 11u};
    const u32 record = ctx.gpr[5];
    call_set(rt, ctx, 0x08B36018u, {record, 0u, 0x44u});
    const u32 state = word(rt, 0x08D69524u);
    put(rt, record + 4u, state < 13u ? kIds[state] : 0u);
    if (call_set(rt, ctx, 0x08B2ED74u, {9u, record + 8u}) != 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    put(rt, record, 0x44u);
    put(rt, record + 0xCu, call_set(rt, ctx, 0x08B2E314u, {1u, 1u}));
    put(rt, record + 0x10u, call_set(rt, ctx, 0x08B2E314u, {1u, 3u}));
    put(rt, record + 0x14u, call_set(rt, ctx, 0x08B2E314u, {1u, 2u}));
    put(rt, record + 0x18u, call_set(rt, ctx, 0x08B2E314u, {1u, 0u}));
    put(rt, record + 0x40u, 0u);
    put(rt, record + 0x20u, 0u);
    put(rt, record + 0x24u, 0u);
    put(rt, record + 0x28u, 0u);
    put(rt, record + 0x2Cu, 0u);
    put(rt, record + 0x38u, 0u);
    ctx.gpr[2] = 1u;
}

// 0x08C2E3D8 (a0 = this, a1 = the output handle, a2 = the container, t0 = the argument of 0x08AA27A4): the tagged word
// at +0x18 is halved and added to word(a2) as the receiver; an even tag calls word(+0x14) directly with a1 = word(+0x14),
// an odd one word(word(receiver) + word(+0x14)). The same with +0x20 / +0x1C gives the second target (even: word(+0x1C)
// itself), called with (sp + 4, receiver, sp + 0xC). 0x08C2DC0C(sp + 8, sp + 4) runs, the output is copied from sp + 8
// when it is not already (0x08A5BAD8), sp + 8 and sp + 4 are released, and word(sp + 0xC) through release_word.

// 0x08836FD4 (a0 = the output, a2 = a count, a3 = the holder pointer, t0 = the word written): with a positive count the
// holder's word (0x08C9B798 when null) has its virtual +0xC(sp + 0xC) run and 0x08B20A54(0x08CE2BCC, word(sp + 0xC), -1)
// is stored through t0. Otherwise 0x08B20968(0x08CE2BCC, word(t0)) is 0x08B85EB8(sp + 4, answer, sp + 2) then
// 0x08A6D2D4(sp + 8, sp + 4), the output is copied from sp + 8 when it is not already (0x08A5BAD8) and sp + 8 released.
// Both paths end with the release of word(sp + 0xC) or word(sp + 4).

// 0x088EC42C (a0 = this): a 0x40-byte block at sp + 0x28 is cleared; the virtual +0x18(this, 0) answer and its v1 go to
// sp + 0x48 / sp + 0x4C, sp + 0x32 becomes 0xFF, 0x08B0979C, 0x08B09974, 0x08B7C830(sp + 0x33, answer, 0x11),
// 0x08B09F98(sp), 0x08B09528(answer, sp) and 0x08B09530(sp) (stored at sp + 0x60) run, the render device at this + 0x538
// answers three virtuals (+0x68 with (device, the signed half at +0x584, 0x08CA0AC0, 0, sp + 0x28, 0), +0x90 and +0x70
// with (device, the first answer)), 0x08B344E0(this + 0xEC), word(this + (answer2 << 2) + 0x5A8) = the third answer,
// 0x08B3457C(this + 0xEC) with word(+0x598) = the first answer, then 0x08B09290(sp).

// 0x089B4614 (a0 = the output handle, a1 = the source, a2 = the second source): 0x08A7BDB0(source) is
// 0x08B85EB8(sp + 8, answer, sp + 3), 0x08B88F44(sp + 0xC, sp + 8), 0x08BEED1C(sp + 0xC, 0x08CA573C, 2),
// 0x089BD5D4(second) + 0x130 is 0x08B88F44(sp + 4, that), 0x08B89124(output, sp + 0xC, sp + 4) runs, then sp + 4, sp
// + 0xC and sp + 8 are released. v0 = the output handle.

// 0x08A44E1C / 0x08A44F5C / 0x08A95378 (a0 = this, a1 = the output handle, a3 = the other holder): the virtual +0xD8 of
// this and of the other holder are compared. Equal: the virtual +0xDC(this, 0) and +0xDC(other, 0) answers and the
// virtual +0xD8(this) answer go through 0x08B36170, whose answer becomes 0x08A97A6C(sp + 4, flag); otherwise
// 0x08A97A6C(sp, mismatch_argument). The output is copied from the stack block when it is not already (0x08A5BAD8) and
// the block released. The three differ in the panic message, in the flag (zero / non-zero) and in mismatch_argument.
u32 compare_holders(Runtime &rt, AllegrexContext &ctx, u32 message, bool flag_on_zero, u32 mismatch_argument) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 output = ctx.gpr[5];
    const u32 holder = ctx.gpr[7];
    ctx.gpr[20] = ctx.gpr[5];
    ctx.gpr[19] = ctx.gpr[7];
    const u32 first = call_virtual(rt, ctx, self, 0xD8u, {self});
    const u32 object = word(rt, holder);
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {message});
    const u32 second = call_virtual(rt, ctx, object, 0xD8u, {object});
    if (first != second) {
        call_set(rt, ctx, 0x08A97A6Cu, {frame.at(0u), mismatch_argument});
        if (output != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {output, word(rt, frame.at(0u))});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
        return ctx.gpr[2];
    }
    const u32 table = word(rt, self);
    const u32 dropper = word(rt, table + 0xDCu);
    ctx.gpr[2] = dropper;
    ctx.gpr[3] = table;
    const GuestResult third = call_setf(rt, ctx, dropper, {self, 0u}, {});
    ctx.gpr[21] = third.v0;
    const u32 again = word(rt, holder);
    if (again == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {message});
    const u32 again_table = word(rt, again);
    const u32 again_dropper = word(rt, again_table + 0xDCu);
    ctx.gpr[2] = again_dropper;
    ctx.gpr[3] = again_table;
    const GuestResult fourth = call_setf(rt, ctx, again_dropper, {again, 0u}, {});
    ctx.gpr[16] = fourth.v0;
    const u32 self_table = word(rt, self);
    const u32 self_slot = word(rt, self_table + 0xD8u);
    ctx.gpr[2] = self_slot;
    ctx.gpr[3] = self_table;
    const GuestResult fifth = call_setf(rt, ctx, self_slot, {self, fourth.a1}, {});
    ctx.gpr[17] = frame.at(4u);
    const u32 comparison = call_set(rt, ctx, 0x08B36170u,
                                   {third.v0, fourth.v0, fifth.v0, ctx.gpr[7], ctx.gpr[8], ctx.gpr[9],
                                    ctx.gpr[10], ctx.gpr[11]});
    const u32 flag = flag_on_zero ? (comparison == 0u ? 1u : 0u) : (comparison != 0u ? 1u : 0u);
    call_set(rt, ctx, 0x08A97A6Cu, {frame.at(4u), flag});
    if (output != frame.at(4u)) call_set(rt, ctx, 0x08A5BAD8u, {output, word(rt, frame.at(4u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    return ctx.gpr[2];
}


// 0x08B062BC (a0 = this, a1 = the source object, a2 = the array): 0x08C45E40(float at word(source + 0xD8) + 0x60) is
// 0x08C46718(this + 0x30, sp + 0xC, its v1), 0x08C4AC84(this + 0xC, source + 0x5C) is 0x08C4B5C8(this + 0x3C, its v0,
// its v1); 0x08BBBEC4(this + 0x30, this) and (this + 0x3C, this + 0xC) are added and 1 / that is 0x08C4ACD0(this + 0x30,
// sp) then (this + 0x3C, sp). The float at this + 0x64 is scaled by it, and 0x08B057F0(array + 24 * ((word(this + 0x6C)
// >> 12) & 0x3FF), this, float at this + 0x60) finishes.
void func_08B062BC(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x60u);
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 array = ctx.gpr[6];
    ctx.gpr[21] = array;
    ctx.gpr[20] = self + 0xCu;
    ctx.gpr[19] = source;
    ctx.gpr[18] = self + 0x30u;
    ctx.gpr[16] = self;
    ctx.gpr[17] = self + 0x3Cu;
    const GuestResult converted =
        call_setf(rt, ctx, 0x08C45E40u, {self}, {float_at(rt, word(rt, source + 0xD8u) + 0x60u)});
    put(rt, frame.at(0xCu), converted.v0);
    put(rt, frame.at(0x10u), converted.v1);
    put(rt, frame.at(0x20u), converted.v0);
    put(rt, frame.at(0x24u), converted.v1);
    call_set(rt, ctx, 0x08C46718u, {self + 0x30u, frame.at(0xCu), converted.v1});
    const GuestResult packed = call_setf(rt, ctx, 0x08C4AC84u, {self + 0xCu, source + 0x5Cu}, {});
    put(rt, frame.at(0x20u), packed.v0);
    put(rt, frame.at(0x24u), packed.v1);
    put(rt, frame.at(4u), packed.v0);
    put(rt, frame.at(8u), packed.v1);
    call_set(rt, ctx, 0x08C4B5C8u, {self + 0x3Cu, packed.v0, packed.v1});
    float total = call_keep(rt, ctx, 0x08BBBEC4u, {self + 0x30u, self}, {}).f0;
    total = total + call_keep(rt, ctx, 0x08BBBEC4u, {self + 0x3Cu, self + 0xCu}, {}).f0;
    float scale = 1.0f / total;
    put_float(rt, frame.at(0u), scale);
    call_set(rt, ctx, 0x08C4ACD0u, {self + 0x30u, frame.at(0u)});
    put_float(rt, frame.at(0u), scale);
    call_set(rt, ctx, 0x08C4ACD0u, {self + 0x3Cu, frame.at(0u)});
    scale = psp_mul(scale, float_at(rt, self + 0x64u));
    const u32 index = (word(rt, self + 0x6Cu) >> 12) & 0x3FFu;
    put_float(rt, self + 0x64u, scale);
    call_setf(rt, ctx, 0x08B057F0u, {array + index * 24u, self}, {float_at(rt, self + 0x60u)});
}

// 0x08B7527C (a0 = a callback, a1 = kept at sp + 0xEB8): 0x08B7470C(sp, sp + 0xF20, ra) sets the 0xF20-byte block up.
// 0x08B7394C(sp, sp + 0x4E8) is stored at sp + 0xEB0; 0 adds nothing and 5 keeps it, anything else makes it 3. The
// callback at sp + 0xEB4 is called with sp: a non-zero answer makes it 3, otherwise 5 stays and any other code runs
// 0x08B75204 and asks 0x08B7394C again. v0 = word(sp + 0xEB0).

// 0x088E9258 (a0 / a2 = the two records, a1 = the selector 0..5): the two are compared field by field - 0: the flag
// pair (word(+0xC) != 0 and word(+4) == 1 and 0x088E85E8) of each, signed; 1: word(+0x48), signed; 2: float(+0x30);
// 3: word(+0xAC), unsigned; 4: 0x088D09CC(+0x30) of each, unsigned; 5: 0x088A595C(word(+0xC) + 8) of each, signed.
// Selectors above 5 answer 0.
void func_088E9258(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[6];
    u32 answer = 0u;
    switch (ctx.gpr[5]) {
    case 0u: {
        u32 left = 0u;
        if (word(rt, first + 0xCu) != 0u && word(rt, first + 4u) == 1u)
            left = call_set(rt, ctx, 0x088E85E8u, {first}) != 0u ? 1u : 0u;
        const u32 masked = left & 0xFFu;
        u32 right = 0u;
        if (word(rt, second + 0xCu) != 0u && word(rt, second + 4u) == 1u)
            right = call_set(rt, ctx, 0x088E85E8u, {second}) != 0u ? 1u : 0u;
        answer = static_cast<s32>(right) < static_cast<s32>(masked) ? 1u : 0u;
        break;
    }
    case 1u:
        answer = static_cast<s32>(word(rt, second + 0x48u)) < static_cast<s32>(word(rt, first + 0x48u)) ? 1u : 0u;
        break;
    case 2u:
        answer = float_at(rt, second + 0x30u) < float_at(rt, first + 0x30u) ? 1u : 0u;
        break;
    case 3u:
        answer = word(rt, first + 0xACu) < word(rt, second + 0xACu) ? 1u : 0u;
        break;
    case 4u: {
        const u32 left = call_set(rt, ctx, 0x088D09CCu, {first + 0x30u});
        const u32 right = call_set(rt, ctx, 0x088D09CCu, {second + 0x30u});
        answer = left < right ? 1u : 0u;
        break;
    }
    case 5u: {
        const u32 left = word(rt, first + 0xCu);
        if (left != 0u) {
            const u32 right = word(rt, second + 0xCu);
            if (right != 0u) {
                const u32 left_key = call_set(rt, ctx, 0x088A595Cu, {left + 8u});
                const u32 right_key = call_set(rt, ctx, 0x088A595Cu, {right + 8u});
                answer = static_cast<s32>(left_key) < static_cast<s32>(right_key) ? 1u : 0u;
            }
        }
        break;
    }
    default:
        break;
    }
    ctx.gpr[2] = answer;
}

// 0x08B2A0EC (a0 / a1 / a2 = three output floats, f12 = the phase, f13 = the amount, f14 = the scale): with f13 zero
// all three get f14. The phase is wrapped into [0, 1), 3 * phase picks one of six rotations (trunc(3 * phase) mod 6,
// its fraction the rise) and the three channels are the scale times (1 - amount * fraction), (1 - amount * (1 -
// fraction)) and (1 - amount) * scale, rotated. v0 is 0x08C93A40 + 4 * the rotation (0 when it is out of range) and is
// left alone by the f13 == 0 return.

// 0x08937918 (a0 = this, a2 / a3 = the two sources, t0 = the word written): 0x0893656C(this) answering 0 lets
// 0x08936578(this, its a1, a2, a3) run, then 0x08939920(this + 0x1F4); -1 ends it with 0. 0x08938EF0(this + 0x1F4) is
// the record, 0x08B0CC04(sp + 0x108), 0x08B7BB6C(sp + 8, this + 0xC), 0x08B7B9AC(sp + 8, 0x08CA2220) and
// 0x08B0C99C(sp + 0x108, sp + 8, 0, 0) run, and when that is not negative 0x08B0C5C0(sp + 0x108, 0, word(record + 4), 0),
// 0x08937AF4(word(record + 8)) (the answer) is 0x08B0C650(sp + 0x108, {answer, word(record + 8)}), 0x08B0C778(sp +
// 0x108) and *t0 = word(record + 8). 0x08B0C808(sp + 0x108) always finishes; v0 = the answer (0 when nothing ran).
void func_08937918(Runtime &rt, AllegrexContext &ctx) {
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x240u);
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[6];
    const u32 third = ctx.gpr[7];
    const u32 slot = ctx.gpr[8];
    ctx.gpr[19] = self;
    ctx.gpr[17] = third;
    ctx.gpr[16] = second;
    ctx.gpr[21] = slot;
    ctx.gpr[20] = self + 0x1F4u;
    const GuestResult first = call_setf(rt, ctx, 0x0893656Cu, {self}, {});
    const GuestResult preparer = call_setf(rt, ctx, 0x08936578u, {self, first.a1, second, third}, {});
    if (first.v0 != 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const GuestResult gate = call_setf(rt, ctx, 0x08939920u, {self + 0x1F4u, preparer.v0}, {});
    if (gate.v0 == 0xFFFFFFFFu) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 record = call_set(rt, ctx, 0x08938EF0u, {self + 0x1F4u, gate.v0});
    call_set(rt, ctx, 0x08B0CC04u, {frame.at(0x108u)});
    call_set(rt, ctx, 0x08B7BB6Cu, {frame.at(8u), self + 0xCu});
    call_set(rt, ctx, 0x08B7B9ACu, {frame.at(8u), 0x08CA2220u});
    const u32 opened = call_set(rt, ctx, 0x08B0C99Cu, {frame.at(0x108u), frame.at(8u), 0u, 0u});
    u32 answer = 0u;
    if (static_cast<s32>(opened) >= 0) {
        call_set(rt, ctx, 0x08B0C5C0u, {frame.at(0x108u), 0u, word(rt, record + 4u), 0u});
        answer = call_set(rt, ctx, 0x08937AF4u, {word(rt, record + 8u)});
        // The pair 0x08B0C650 reads: {buffer, size} at sp + 0 / sp + 4 (the buffer is stored in the jal's delay slot).
        put(rt, frame.at(4u), word(rt, record + 8u));
        put(rt, frame.at(0u), answer);
        call_set(rt, ctx, 0x08B0C650u, {frame.at(0x108u), frame.at(0u)});
        call_set(rt, ctx, 0x08B0C778u, {frame.at(0x108u)});
        put(rt, slot, word(rt, record + 8u));
    }
    call_set(rt, ctx, 0x08B0C808u, {frame.at(0x108u)});
    ctx.gpr[2] = answer;
}

} // namespace
} // namespace new_batch_main_971
} // namespace gt::game

#define NEW971(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_971::name, gt::ReturnKind::kind)
NEW971(0x08B6C020u, func_08B6C020, Float);
NEW971(0x08ACB910u, func_08ACB910, Word);
NEW971(0x08B062BCu, func_08B062BC, Word);
NEW971(0x088E9258u, func_088E9258, Word);
NEW971(0x08937918u, func_08937918, Word);
