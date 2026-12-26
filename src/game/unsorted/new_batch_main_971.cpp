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


// 0x08B7527C (a0 = a callback, a1 = kept at sp + 0xEB8): 0x08B7470C(sp, sp + 0xF20, ra) sets the 0xF20-byte block up.
// 0x08B7394C(sp, sp + 0x4E8) is stored at sp + 0xEB0; 0 adds nothing and 5 keeps it, anything else makes it 3. The
// callback at sp + 0xEB4 is called with sp: a non-zero answer makes it 3, otherwise 5 stays and any other code runs
// 0x08B75204 and asks 0x08B7394C again. v0 = word(sp + 0xEB0).

// 0x08B2A0EC (a0 / a1 / a2 = three output floats, f12 = the phase, f13 = the amount, f14 = the scale): with f13 zero
// all three get f14. The phase is wrapped into [0, 1), 3 * phase picks one of six rotations (trunc(3 * phase) mod 6,
// its fraction the rise) and the three channels are the scale times (1 - amount * fraction), (1 - amount * (1 -
// fraction)) and (1 - amount) * scale, rotated. v0 is 0x08C93A40 + 4 * the rotation (0 when it is out of range) and is
// left alone by the f13 == 0 return.

} // namespace
} // namespace new_batch_main_971
} // namespace gt::game

#define NEW971(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_971::name, gt::ReturnKind::kind)
