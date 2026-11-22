// New batch main 529: functions the gate could not run with useful inputs before, written by hand from `tools.disasm`
// (the ones with a previous draft start from it, with what differs from the asm corrected). Delay slots are read as
// "before the branch / call"; s-registers are set where the asm sets them and put back at the end; v0 (v1 for the 64-bit
// counter) ends as the asm leaves it on every exit path. Input shapes for the synthetic generator: shapes_main529.txt.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_529 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// v0 / v1 / f0 of the callee are what the next instruction sees.
inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    take(ctx, result);
    return result;
}
// A call with float arguments ($f12, $f13, ...).
inline u32 call_keep_f(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                       std::initializer_list<float> float_arguments) {
    take(ctx, call_guest(rt, ctx, address, arguments, float_arguments));
    return ctx.gpr[2];
}
inline u32 call(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    return call_keep(rt, ctx, address, arguments).v0;
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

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

// 0x08804028: one-time start-up. The byte at 0x08CE6300 gates it (a set byte is answered unchanged); otherwise the
// destructor list whose running pointer lives at 0x08CDC508 is walked — every entry's function called with the next
// pointer already stored back — then 0x08B74004... the chain ends, the always-live 0x08B76A84(0x08C7C430) runs and
// the gate byte is set. v0 = 1 on the start-up path, the existing byte on the other.

// 0x0885BF5C (a0 = object): 0x088627F4(*(a0 + 4)), 0x08B2E2B8(0x493E0), the word at *(a0) + 0x10 = -1, then for every
// index below 0x0885EC1C(*(a0 + 4)) the body 0x0885E4DC(*(a0 + 4), index) runs — a non-zero answer stores the index at
// *(a0) + 0x10 and leaves; v0 = 1.

// 0x088A2A64 (a0 = object, a1 = source): 0x08B344E0(*(a0 + 4) + 4), the 0x34 bytes at a1 copied to a0 + 0x44, the byte
// at a0 + 0x78 set to 1, and the tail call 0x08B3457C(*(a0 + 4) + 4); v0 = 1.

// 0x088A5E5C (a0 = object, a1 = holder): 0x088A5D50(*(a0)), 0x0892BF7C(a1, 9), then nine rounds of
// 0x0892C4B8(a1, *(*(a0) + 0x4C0), round, round + 0x64, -1) and the tail call 0x088A5748(*(a0)).

// 0x089A3FEC (a0 = destination): 0x089A354C fills the object at sp + 4; the bit 9 of its word +0x138 is reported
// through the holder at sp by 0x08A85B1C(sp, bit), copied into the destination by 0x08A5BAD8(a0, *(sp)) unless it is
// already sp, and both temporaries are released (0x08A5B9EC).

// 0x089A4070 (a0 = object): 0x08BF5ADC(object + 0x13C), the sub-object at +0x13C relinked, its vtable slot 0x134 run
// with (object, the stack record 0x08CCE7C0 / object); when 0x089A3130(object) answers zero, 0x089A3868(object, 1)
// runs with $f12 = $f13 = 0.

// 0x089D57EC (a0 = destination): 0x089D57AC fills the object at sp; whether its byte +0x3C is set is reported through
// the holder at sp + 4 by 0x08A85B1C(sp + 4, byte != 0), copied into the destination (0x08A5BAD8) unless it is already
// sp + 4, and both temporaries are released (0x08A5B9EC).

// 0x089D6070 (a0 = destination): the same report as 0x089D57EC, from 0x089D5DF4(sp) and the low nibble of its word
// +0x2C (0x08CA6E2C is the message the null check reports).

// 0x08C201AC (a1 = holder): 0x08A6158C(holder) twice (the second answer's word 0 is the object, null-checked), the
// object's vtable slot 0xC4 run with (object, answer) and the tail call 0x08A61584(holder, answer).

// 0x08C79ED8 (a0 = object): vtables 0x08CDC374 (at 0) and 0x08CDC388 (at 0xA8), 0x08C786B4(object + 4), then the two
// words at 0x08CDC35C / 0x08CDC360 fix the object's own table (word 0 = first, word at first - 0xC = second), vtable
// 0x08CDB088 at 0xA8 and 0x08B6543C(object + 0xA8) finishes.

// 0x088056F8 (a0 / a1 passed on): the teardown chain 0x088057CC(a0), 0x08805B1C(a0, a1), 0x08805774, 0x08805B88,
// 0x08805B90, 0x08AC2BD8, 0x088057A8, 0x08805578, 0x088057F8, 0x08ABCE2C and 0x08AC4398 finishes (a0 / a1 as the
// chain left them, modelled with the entry values).

// 0x08860500 (a0 = object, a1 / a2 / a3 = 0xFF-masked codes): sets the byte at *a0 + 0x3FDB, 0x08860080(*a0, a3) and
// 0x088D7DFC(*(*a0 + 0x5AC), a1, a2, *a0 + 0x3E7C), then clears the byte again.

// 0x0887B060 (a0 = object): 0x08B9AB4C(&pair) and 0x08B9A958(object + 0x10, &pair), 0x08B8ED98(&other), then
// 0x08B8FE44(pair[0], pair[1], sp) and a non-zero pair[0] is released (0x08B35254); 0x0896275C(object) runs and the
// words at +0x30 / +0x2C are cleared.

// 0x088E43D0 (a0 = object, a1 / a2 passed on): the virtual slot 0x1C of *a0 runs with (a0, a1); when the helper at
// a0 + 4 exists, its own slot 0x1C runs with (helper, a1, a2) as a tail call ($t9 holds the target). A missing helper
// answers 0.

// 0x088FE99C (a0 = object): under the lock at +0x10 (0x08B344E0 / 0x08B3457C): the byte at +0xB is cleared,
// 0x088FE6BC(object) and 0x088FE308(object) run and 0x08B28DC4(object + 0x10) finishes; then the helper at +4 is
// released through its first virtual (with *object) and both words cleared.

// 0x08927A0C (a0 = object, a1 = value): 0x08927120(object) answers an object whose slot 0x24 answers a number, which
// 0x08B4E734(value, number) receives; $f12 becomes pi / 2 and, when the byte at object + 0x2107 is set, 0x08B4F47C
// (value) finishes. The flag byte is what v0 holds on exit.

// 0x08986058 (a0 = object): stores vtable 0x08CCE1A8, releases the string at +0x30 unless it is the shared empty
// representation 0x08D74FD0 (0x08B60804(data - 4, -1); at zero or below also 0x08B8542C(data - 0xC, sp)), then
// 0x089ECC78(object) and 0x08B64654(object).

// 0x08A4D308 (a0 = object): releases the pointer at +0x98 (0x08B61FC0) and the one at +0x78 — its member at +0x14
// through 0x08C1CC2C(+0x14, word(+0x1C)) and the object itself through 0x08B64654 — clears +0x78, 0x08B2EE2C(0x08CF68F0)
// and the tail call 0x08A50AB0(object).

// 0x08ACC070 (a0 = object): 0x08B319A4(0x08D69170) or failing that 0x08B327AC(0x08D69170, 1) must answer non-zero,
// then 0x08ACB910(object, sp) must too; a zero answers 0, otherwise the block at sp + 0x30 is cleared and
// 0x08ACBC78(object, sp) finishes.

// 0x08AF1124 (a0 = a begin / end pair): the element count ((end - begin) >> 3) is halved to one, counting only the
// halvings that leave something other than one; twice that count goes to 0x08C3EEE0(begin, end, twice), which
// 0x08C3E9B0(begin, end, twice) finishes. An empty range returns at once with v0 = 0.

// 0x08B0A13C (a0 = object): under the lock at +0x48, packs the bytes of the 16-slot ring at object + 8 from the
// index at +4 up to the one at +0 (byte n << 8 * n) to a word, unlocks and returns it.

// 0x08B10B38 (a0 = this, a1 = other): locks this + 0x14 and other + 4 (0x08B34888), 0x08B1FCD4(this + 0x4C,
// other + 0x3C) moves the pair, other + 0xA4 is cleared, the second lock is released (0x08B34B24), 0x08B10A7C(this,
// other) runs and 0x08B34B24(this + 0x14) finishes.

// 0x08B1728C (a0 = object): 0x08B0CC04(sp) primes a 0x130-byte block, then the object's state words are set (-1 at
// +0x19F8, sp at +0x19E0, bytes / words +0x19DC / +0x19EC / +0x19F0 / +0x19FC zero) and the six members at +0x18D4 ..
// +0x19B0 are primed (0x08B28C74); 0x08B0C808(sp) finishes.
void func_08B1728C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x130u);
    SavedRegisters saved(ctx);
    ctx.gpr[16] = self;
    call(rt, ctx, 0x08B0CC04u, {frame.at(0u)});
    put(rt, self + 0x19F8u, 0xFFFFFFFFu);
    put(rt, self + 0x19E0u, frame.at(0u));
    put8(rt, self + 0x19DCu, 0u);
    put(rt, self + 0x19FCu, 0u);
    put(rt, self + 0x19F0u, 0u);
    put(rt, self + 0x19ECu, 0u);
    call(rt, ctx, 0x08B28C74u, {self + 0x18D4u});
    call(rt, ctx, 0x08B28C74u, {self + 0x1900u});
    call(rt, ctx, 0x08B28C74u, {self + 0x192Cu});
    call(rt, ctx, 0x08B28C74u, {self + 0x1958u});
    call(rt, ctx, 0x08B28C74u, {self + 0x1984u});
    call(rt, ctx, 0x08B28C74u, {self + 0x19B0u});
    call(rt, ctx, 0x08B0C808u, {frame.at(0u)});
}

// 0x08B2DFB4: 0x08B2DEE4() answers a 64-bit value in v0 / v1 and 0x08B2DF58() another; the loop repeats until the
// 64-bit difference is the same twice in a row, then returns the low word in v0 and the high one in v1. The previous
// difference starts at -1 / -1.

// 0x08B323E4 (a0 = out): 0x08B2E0B0(), the lock 0x08B35214(), under it 0x08B344E0(lock) and 0x08C7AF08(), then
// 0x08B318E4(0x2C00) answers a block kept at *out, the lock is released (0x08B3457C) and 0x08B2E0A4(lock) finishes.
// v0 = the 0x08C7AF08 answer.

// 0x08B85948 (a0 = object, a1 = holder of the inner object, a2 = value): the inner object (word at a1) is answered
// through its vtable slot 0x4C and the tail call *(*(a0) + 0x88)(a0, answer, value); the null inner object reports
// 0x08C97BA4.

// 0x08B89BB0: the same as 0x08B85948 with the report message 0x08C98D34.

// 0x08BE4008 (a0 = object): under the lock at +0xC, the chain from +4 and then the one at +8 are each walked (the
// node's word +8 is the next, read before 0x08B64654(node) runs) and both heads cleared; 0x08B3457C(+0xC) finishes.

// 0x08C20AD0 (a0 = object, a1 = holder): with the signed count at +8 positive, passes it to 0x08A6159C(holder, count),
// re-reads it (a positive one spins v0 one past it) and reports it through a temporary at sp: 0x08A85B1C(sp, count),
// 0x08A61584(holder, sp), 0x08A5B9EC(sp).

// 0x08C79828 (a0 = object): vtables 0x08CDC314 (at 0) and 0x08CDC328 (at 0xAC), 0x08C786B4(object + 8), then the pair
// at 0x08CDC2FC / 0x08CDC300 fixes the object's own table (word 0 = base, word at base - 0xC = second), +4 is cleared,
// vtable 0x08CDB088 at 0xAC and 0x08B6543C(object + 0xAC) finishes.

} // namespace
} // namespace new_batch_main_529
} // namespace gt::game

#define NEW529(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_529::name, gt::ReturnKind::kind)
NEW529(0x08B1728Cu, func_08B1728C, Word);
