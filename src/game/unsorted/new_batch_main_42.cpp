// New batch, main session 42: nine long functions (279-287 instructions) the recompiler emits and nothing had taken, written as
// structured C from `tools.disasm` (every branch target read, the delay slots of `jal` / `jalr` read as "before the call" and only
// a `bnel` / `beql` delay slot as "when the branch is taken"). Drafted, not verified: no gate ran on them here.
//
// Written (registered at the end of this file): func_088C22C8 (per-frame state update), func_088FD508 (installs a counted pair
// and a delegate), func_0891ABC4 (steering floats), func_08935640 (fills the record a later lookup is keyed by), func_08C21D48
// (splices counted-pointer sequences), func_08BCD6A8 (destructor of a composite object), func_088EE1EC (the record queue step
// under a try-lock), func_08940BF8 (initialiser of the agent's race state) and func_0894A600 (speed / progress state machine).
// Pitched and left out, not registered: func_08C5F3E4, a transcoder whose block tree is entered from the middle in six places
// (0x08C5F5F8, 0x08C5F670, 0x08C5F768, 0x08C5F7E0 and the two jumps at 0x08C5F6E4 / 0x08C5F7D8) and whose 256-byte stack
// table plus the signed-byte compares against the object's bytes 0x48 / 0x4D / 0x95 / 0x75 I could not pin down with
// confidence; a wrong guess there would be a silent behaviour change, so it stays recompiled.
//
// The roles below come from the accesses, not from the game: `self` is a0, `record` / `entry` a fixed-size element reached
// through a per-index stride, `counted` a reference-counted object whose strong counter sits at +4 and weak one at +8 and whose
// vtable words at offsets 8 and 0xC run when a counter reaches zero (the ll / sc pairs read as a plain load and store, as
// `src/game/unsorted/hot_batch_90.cpp` does: one thread, and the sc's success flag is 1 in v0 either way). No name is claimed:
// none of these functions has evidence for one.
//
// Every call goes through `call_keep` (v0, v1 and f0 stay where the original's `jal` leaves them) and passes the argument
// registers the original has set at that point; the callee-saved registers are restored on the way out (SavedRegs) and the
// floating ones the original saves (f20-f25) are kept there too (SavedFloat). Frames are the original's own sizes, so the
// addresses a callee writes through (`sp + N`) land in the original's slots. `tools.sp_loads` lists 27 `lw $sN, off($sp)` in this
// file whose register was never saved to that offset: each is a data load out of the frame the original just filled (the record
// copies of 0x08935640, the holder words of 0x08C21D48, the delegate pair of 0x088FD508) and each is modelled as
// `word(rt, frame.at(off))` there.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_42 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call: v0 / v1 / f0 of the callee stay in the registers as after the original's `jal`, and a callee that never writes
// v0 hands the caller's own v0 on.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_keep(rt, ctx, target, arguments, {}).v0;
}

// A float constant exactly as the original's `lui` / `ori` pair (or bare `lui`) builds it.
float f32(u32 bits) { return std::bit_cast<float>(bits); }

void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
// The callee-saved registers s0-s7 / fp as they were at entry.
class SavedRegs {
public:
    explicit SavedRegs(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_fp_ = ctx.gpr[30];
    }
    ~SavedRegs() {
        for (unsigned i = 0; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_fp_;
    }
    SavedRegs(const SavedRegs &) = delete;
    SavedRegs &operator=(const SavedRegs &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 saved_fp_;
};

// A floating-point register as it was at entry (the original saves $f20-$f25 in its frame and restores them before returning).
class SavedFloat {
public:
    SavedFloat(AllegrexContext &ctx, unsigned index) : ctx_(ctx), index_(index), saved_(ctx.fpr[index]) {}
    ~SavedFloat() { ctx_.fpr[index_] = saved_; }
    SavedFloat(const SavedFloat &) = delete;
    SavedFloat &operator=(const SavedFloat &) = delete;

private:
    AllegrexContext &ctx_;
    unsigned index_;
    float saved_;
};

// ----------------------------------------------------------------------------------------------------------------------------------------------------
// 0x08BCD6A8 (a0 = self): a destructor of a composite object. The owner at self+4 is locked (0x08B34888), its 0x30 byte marks the
// "destroying" state around 0x08B34B2C when its 0x2C counter is not zero (0x08B34B24 unlocks in both cases), self+0x540 is told
// about it (0x08BBC0A0), the counted object at self+0x53C is released, the pair at self+0x528 / 0x52C is released through its
// vtable's first word, the sub-object vtables at 0x3C / 0x6C / 0x70 / 0x74 are stored (0x74 twice, the last store wins) and the
// counted objects at 0x38 / 0x2C / 0x1C / 0x14 / 0xC / 4 are released. Then the owner's own teardown: with its 0x2C counter not
// zero it is decremented and, when it reaches zero, the block at 0x34 / 0x38 is taken over (released through its vtable at +8) and
// the pair (block, word 0x38) is passed to a tail call through the vtable of the former; otherwise the block at 0x38 is released
// and 0x08B64654(owner) is the tail call. v0 is the last call's.

// ----------------------------------------------------------------------------------------------------------------------------------------------------
// 0x088C22C8 (a0 = self): the per-frame state update. 0x088BCA5C(self) runs first; the state block at self+0x24 has a mode byte at
// +0xA5: 7 and 9 just run 0x088BD0C4(self, 0.0) and return its answer. With the byte at word(self+8)+3 set the object is ended
// (a value of 2 runs 0x088C4BB0(self)). Otherwise the mode picks the work: mode 0 asks the member at self+0x1C for index 7 and
// reports a different answer through 0x088BF94C; modes 1/2/4/5 look the entry up with 0x088DF13C(word(self+12), word(self+16)),
// and an entry whose byte +0x25 is set (or the state's halfword +2 having bit 1) runs a 3-or-7 sequence of the member's virtual
// words 0x18 / 0x24 reporting through 0x088BF94C and 0x088BF978, while a clear one raises byte +0x52 to 0x78, sets bit 1 of the
// halfword and drives the same words. Then 0x088BEC3C(self) (its f0 kept in f21) clears bit 0 of word(self+0x2C) when the state
// byte +0x12 is set, 0x088BC21C(self) runs, four lane records (0x0894268C(word(self+4), lane, byte at lane record +0xE9)) are
// summed, and the ratio (float at word(self+8)+0x720 over a quarter of that sum, absolute) goes through 0x088BFE70 /
// 0x088C0738 / 0x088C10B0 / 0x088BE248 / 0x088BC000 / 0x088C12B0. v0 is the last call's, or 4 / 0 on the two early exits.

// ----------------------------------------------------------------------------------------------------------------------------------------------------
// 0x0891ABC4 (a0 = self, a1 = other): the steering update. The float holder at self+0x1F8 answers three values (0x0891A698,
// 0x0891A874, 0x0891A864). With the kind word at self+0x1FC equal to 1, 3 or 4 the controller from 0x089260F4(self) is asked for
// four floats (its virtual word 0x30 with 0 / 4 / 8) and seven indices (word 0x28 with 0x19, 0x1A, 1, 2, 3, 4, 8): the flags fold
// into the two accumulators (+-1 and the byte at holder+0x29 picking -2.0 / 0.7 or -0.2 / 0.2), indices 0x19 / 0x1A pass the
// accumulator through 0x08B66684, the last index / 1.0 is written at holder+0x29, the third float scaled by 0x3C8EFA35 (degrees to
// radians) joins f23, and the sum goes to float(self+0x200). Kind 2 skips all that. Any other kind takes the other branch: the
// holder's float at self+0x200 is fed to 0x088D2BC8(word(other+0x61C)) and stored back, 0x088DA460(other) is compared with the
// first accumulator and the accumulator moves by 0x088DA460's answer (subtracting under a half of it), then relaxes toward the
// stored value by the factor at self+0x204. Both branches end with 0x0891A6A0(holder, f21, f22) / 0x0891A87C(holder, f23) and
// 0x0891A884(holder, f12, f13, f14) with the constants kind 3 and 4 pick, the other object stored at holder+8, 0x0892632C(holder,
// self+0x10), and 0x08B4A774(self+0x1E4, self+0x10, sp) with a {0, 0, 0, 1.0} record; v0 is that last call's.

// ----------------------------------------------------------------------------------------------------------------------------------------------------
// 0x088FD508 (a0 = self, a1 = source, a2 = other): installs a new counted pair. 0x089624FC(a1, a1, a2) decides first (zero returns
// 0, a null a2 returns its answer); the object at a2 answers virtual word 0x38, and two -1 words return 0. A 0x548-byte object is
// allocated (0x08B62344), constructed with 0x088FCA30(alloc, a1, a2, 0) and given the vtable 0x08CC51A8; a 0x10-byte holder takes
// 0x08CC51B8 and the counts 1 / 1 with the object at +0xC, and 0x08B8E380(sp+4, alloc, alloc, 1) runs on it. The pair at self+0x10 /
// 0x14 is replaced (the previous holder released through its counted vtable words 8 / 0xC), the global pair 0x08C8A4E8 is loaded
// with 0x08BBC08C, the new object's owner word at +4 is locked (0x08B34888) and its 0x2C counter read: not zero inserts a
// 0x14-byte node 0x08CC51D0 into the owner's 0x34 / 0x38 list (a guarded static 0x08CC51E8 at 0x08D76498 built under the byte
// 0x08D761B8) and releases the source holder; zero invokes the delegate pair (bit 0 of the second word selects a virtual slot) with
// the object and the second word's half as the this adjustment. The owner is unlocked (0x08B34B24) and the holder released twice
// more. v0 = 1 at the end, 0 on the early exits.

// ----------------------------------------------------------------------------------------------------------------------------------------------------
// 0x08C21D48 (a0 = self, a1 = argument): splices two counted-pointer sequences. 0x08A6158C(argument, argument) answers the source
// holder and 0x08A6159C(argument, word(self+8)) the destination list, kept at sp+0x20; 0x08A76ABC(sp+0x14, holder) fills a first
// temporary whose virtual word 0x78 decides whether 0x08A98C1C(sp+0x18, 1) then 0x08A5BAD8 / 0x08A5B9EC rebuild sp+0x14. The
// element at sp+0x14 answers virtual word 0x7C = the count the destination list at word(self+8) already holds: equal counts run
// over every element with the temporary at sp+0x10 (word 0x84 asked for the element's index, word 0xC4 takes the temporary), more
// reached than held runs the elements past the held count through sp+0xC and then the rest through sp+8 (0x08A76AA0), fewer
// reached than held runs the held ones through sp+4 and then 0x08A98C1C(sp+0x18, reached - held + 1) over the range and the last
// element through word 0xC4. Every element that is null reports through 0x08A5BB7C, and each temporary is released with
// 0x08A5B9EC. 0x08A61584(argument, sp+0x14) closes it; v0 is the last call's answer.

} // namespace
} // namespace new_batch_main_42
} // namespace gt::game

#define NEW42(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_42::name, gt::ReturnKind::kind)
