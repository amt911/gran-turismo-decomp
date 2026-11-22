// New batch (main session 528): 116- and 120-byte functions re-drafted from `tools.disasm`, starting from the old drafts of
// batches 15 and 16 and corrected where they differ from the asm. Delay slots are read as "before the branch / call"; `v0`
// ends as the asm leaves it on every exit path; the callee-saved registers the original keeps values in are set where the
// asm sets them (a callee may read them) and put back at the end. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_528 {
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
// A guest call: v0 / v1 / f0 of the callee are what the next instruction sees, as after the original's `jal`.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, floats);
    take(ctx, result);
    return result;
}
// A guest call with the argument registers set like the original sets them before the `jal` (a0-a3, t0-t3 in order):
// what the callee does not take stays as the caller had it.
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments).v0;
}
inline GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> floats) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : floats) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, floats);
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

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

// f20-f31 are callee-saved in the EABI too (`swc1 f20` in the prologue).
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
    u32 saved_[12];
};

// 0x089D8474 (a0 = this, a1 = index, f12 = value): with the byte at +0x8C set, the index is reversed through the virtual
// at +0x1C8 (its answer minus index minus one); the virtual at +0x1D4(this, index) answers a record whose float at +0x1C
// becomes value. Both calls get the a1 the entry had.

// 0x089DA370 (a0 = this, a1 = index): the same reversal through the virtual at +0x1C8, then the virtual at +0x1D0
// (this, index) answers a record; with the byte at +0x8C set the answer is 1 when the record's word at +8 is zero,
// otherwise (byte clear) the word at +8 itself.

// 0x08A60E5C (a0 = this): 0x08A77FF8(this) first; a temporary at sp is built by 0x08A61BC0(&temporary, 0x08CF6ED8) and
// moved into this + 0x14 when it is not the temporary itself, released, and the list at +0x18 is emptied through
// 0x08C1F510(this + 0x18) and pointed at itself.

// The "apply a member of a holder" family (0x08A733AC, 0x08A96120, 0x08AA2508, 0x08AA257C, 0x08AB028C, 0x08AB1A10):
// a0 = destination, the holder is a1 or a2. The holder's object is asked through the virtual at `member_offset`, the
// answer wrapped by `constructor` into a temporary at sp, applied with 0x08A76ABC(destination, temporary) and the
// temporary released; the answer is destination.
void apply_member_from_holder(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 member_offset, u32 constructor,
                              u32 assert_message) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[17] = self;
    const u32 object = word(rt, holder);  // read before the assert, as the asm does
    ctx.gpr[16] = object;
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {assert_message});
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;
    const u32 value = call_indirect(rt, ctx, word(rt, table + member_offset), {object});
    call_set(rt, ctx, constructor, {frame.at(0u), value});
    call_set(rt, ctx, 0x08A76ABCu, {self, frame.at(0u)});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    ctx.gpr[2] = self;
}

// 0x08ABAB9C (a0 = this, a1 = node): under the lock at this + 0x14 (0x08B34888 / 0x08B28BE8), a node whose byte at +0x10
// is clear is flagged, appended to the list at +0x44 / +0x48 and announced; the lock is released and 0x08B34B24 finishes.

// 0x08ACB484 and 0x08ACC640 (a0 = this): under the lock at this + 0x60 (0x08B34888 / 0x08B34B24), waits out the byte at
// +0x8D through 0x08B34B2C, runs the virtual at +0x20(this) and answers the word at +0x90 read after that call.
void run_while_flag_and_take(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[16] = self;
    ctx.gpr[17] = self + 0x60u;
    call_set(rt, ctx, 0x08B34888u, {self + 0x60u});
    while (byte_u(rt, self + 0x8Du) != 0u) call_set(rt, ctx, 0x08B34B2Cu, {self + 0x60u});
    const u32 vtable = word(rt, self);
    const u32 function = word(rt, vtable + 0x20u);
    ctx.gpr[2] = vtable;  // the asm's v0 at the jalr
    ctx.gpr[3] = function;
    call_keep(rt, ctx, function, {self});
    const u32 answer = word(rt, self + 0x90u);
    ctx.gpr[16] = answer;
    call_set(rt, ctx, 0x08B34B24u, {self + 0x60u});
    ctx.gpr[2] = answer;
}

// 0x08B0A9F4 (a0 = object): locks object + 0x48 (0x08B344E0), walks the 16-slot ring at object + 8 from the index at
// object + 4 up to (not including) the one at object + 0, keeps every slot it reads (the load sits in the loop's branch
// delay slot, so the exit iteration loads too), unlocks (0x08B3457C) and answers the last slot read.

// 0x08C2C46C (a0 = first, a1 = end, a2 = output): copies 0x0C-byte records from a0 up to a1 into a2 (0x08A6972C prepares
// each destination from its source, the source's word +4 is copied and 0x08A76ABC copies +8). The output pointer is
// returned; a destination of zero skips the copy but still advances, and a0 == a1 returns the output untouched.

// 0x08C48FC4 (a0 = the end of a halfword array, a1 = an index, a2 = two pointers): inserts a1 into the sorted halfword
// run that ends at a0, comparing the floats at 0x98 of the records *(a2) (index scaled by 4) and *(a2 + 4) (index scaled
// by 0xF0). The run is walked backwards; the new index lands in the first slot whose float is not below the new one's.

// 0x0886DF90 (a0 = this, a1 = a value): 0x0886A9A0(this, 6) gates a preparatory 0x0886AAA4(this, *(this + 0x70) + 0x28);
// then 0x08874BE0(*(this + 0x70) + 0x28, value) answers 1, or answers 0 after 0x0886AA0C(this, 6). v0 = that 1 or 0.

// 0x08882928 (a0 = object): stores vtable 0x08CC1460, 0x08882854(*(object + 0xC), *(object + 8)) prepares the member
// at +0xC, the helper at +0x10 is released through its first virtual (with *(object + 0xC)) and both words cleared,
// vtable 0x08CBF428 is stored and 0x08B64654(object) finishes.

// 0x088CFA9C (a0 = this, f12 / f13 = two floats): 0x088D390C(*(this + 0x61C), &first, &second, 6) reads a pair of
// floats, then 0x088D2DE0(*(this + 0x61C), f12 = the first argument minus the pair's word at sp + 0x10) answers one, and
// f0 is its absolute value (c.lt.s against zero, so a NaN is left alone).

// 0x088E798C (a0 = this, a1 = a value, f13 = a float): 0x088D390C(*(this + 0x61C), &first, &second, 6) primes a pair
// with f12, then 0x088E7894(this, value, &first, &second) runs with f12 = the float argument.

// 0x089CFD28 (a0 = this, a1 = a value, a2 = another): 0x08969188(&local, &word) prepares a stack pair (the word is the
// third argument), 0x089CDDF8(this, value, &local) runs, the local is released (0x08A5B9EC(&local)) and
// 0x089CFCCC(this, *(this + 0x198)) answers the state word stored at +0x1A0 (with +0x1C0 = 2).

// 0x08A3DBDC (a0 = object): stores vtable 0x08CD13B0, 0x08A3D718(*(object + 0x14)) runs and the helper at +0x18 is
// released through its first virtual (with *(object + 0x14)), both words cleared; 0x08A780B0(object) runs and
// 0x08A5BC54(object, 0x1C, 4) finishes.

// 0x08A41414 (a0 unused, a1 / a3 = two values): 0x08A40E90(&local, a3) and 0x08A40CF8(&object, a1) prepare a pair, an
// empty object is reported (0x08A5BB7C(0x08CADBCC)), 0x08A413B0(object, &local) runs and both locals are released.

// 0x08A56F08 (a0 = this, a1 = a holder, a2 = a value): the helper at *holder (reported when null through
// 0x08A5BB7C(0x08CAF778)) answers through slot 0x5C into a stack word; 0x08A565C0(this, &word, value) then
// 0x08A69D68(&word) release it.

// 0x08A5DF58 (a0 = out, a1 = -, a2 = a holder): the helper at *holder (reported when null through
// 0x08A5BB7C(0x08CB0080)) answers through slot 0x50 as a 64-bit value (v0:v1); 0x08A5DEE8(&word, a1, low, high)
// builds a stack word, 0x08A76ABC(out, &word) copies it and 0x08A5B9EC(&word) releases it. v0 = out.

// 0x08A78F54 (a0 = this, a1 = a holder): the helper at *holder (reported when null through 0x08A5BB7C(0x08CB0E38))
// answers through slot 0x40 as a 64-bit value (v0:v1); 0x08A83160(&word, a1, low, high) builds a stack word, and unless
// this is the stack itself 0x08A5BAD8(this, word) copies it; 0x08A5B9EC(&word) releases it.

// 0x08A8B108 (a0 = out, a1 = -, a2 = a holder): the helper at *holder (reported when null through
// 0x08A5BB7C(0x08CB1BE8)) answers through slot 0x58, reached through a1, as a 64-bit value; 0x08A8B098(&word, a1, low,
// high) builds a stack word, 0x08A76ABC(out, &word) copies it and 0x08A5B9EC(&word) releases it. v0 = out.
void func_08A8B108(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[17] = out;
    const u32 helper = word(rt, ctx.gpr[6]);
    ctx.gpr[16] = helper;
    if (helper == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB1BE8u});
    const u32 table = word(rt, helper);  // v0 at the jalr, not the target (that one is in a1)
    const u32 function = word(rt, table + 0x58u);
    ctx.gpr[2] = table;
    ctx.gpr[5] = function;
    const u32 low = call_keep(rt, ctx, function, {helper}).v0;
    call_set(rt, ctx, 0x08A8B098u, {frame.at(0u), other, low, ctx.gpr[3]});
    call_set(rt, ctx, 0x08A76ABCu, {out, frame.at(0u)});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    ctx.gpr[2] = out;
}

// 0x08A9BED4 (a0 = this, a1 / a2 = two values): under the lock at this + 0x4C, the object at *(this + 0x38) (reported
// when null through 0x08A5BB7C(0x08CB2570)) runs 0x08A7CBA8(object, a1, a2); v0 = the unlock's answer.

// 0x08AC7F94 (a0 = this): under the lock at this + 8 (0x08B34888 / 0x08B34B24), the byte at +0x566 becomes 1 and a
// one-time record is built through 0x08B2E314(6, 1), 0x08B2E134(answer) and 0x08AC79B0(&block, answer) with the block
// {0x08AC8484, this}; the answer is kept at +0x56C.

// 0x08B1297C (a0 = this, a1 = a holder): the state record at *(a1 + 0x10); a non-negative first word is released
// (0x08B33A24), a positive word +0x10 adds this[0x254] to word +4, and 0x08B11F8C(this, this + 0xAC,
// word + 4 + word + 8) answers: word +0x10 becomes -1 and word 0 the answer.

// 0x08B628BC (a0 = this, a1 / a2 / a3 = three values): 0x08B62884(this, a1, a2, a3) first; when it answers zero the
// object at *(this + 8) runs its slot 0x18 with itself and the three values. v0 / v1 = 1, or the slot's answer in v1.

} // namespace
} // namespace new_batch_main_528
} // namespace gt::game

#define NEWMAIN528(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_528::name, gt::ReturnKind::kind)
NEWMAIN528(0x08A8B108u, func_08A8B108, Word);
