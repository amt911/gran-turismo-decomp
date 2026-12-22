// New batch 12: 80 small functions (52-64 bytes) written by hand from `tools.disasm`, smallest first, for a draft that the
// differential gate has not seen yet (the caller verifies). Most are one of four shapes: the Adhoc "as class" forwarder
// (copy the shared empty holder into `out`, then jump to the class's checked cast: 24 of them), a destructor (store a vtable
// word, release one or two member holders, then jump to the base's destructor), a virtual/indirect one-line forwarder, or a
// small setter/getter with a branch or a loop.
// Delay slots are read as "before the branch / call". The callee-saved registers the original keeps values in (only s0 and s1
// appear) are set where the asm sets them, because a callee may read them, and put back at the end; `v0` (or `f0` for the
// float ones, `v1` for the one 64-bit result) ends as the asm leaves it on every exit path. Calls go through `call_set` /
// `call_keep`, which write the argument registers like the original sets them before the `jal` (so `tools.arg_reads` can check
// them). The `GuestFrame` sits on the signature line on purpose: `tools.frame_audit` reads a body's declared frame only from
// there, and a frame on its own line would make the audit skip the function silently. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_12_p9 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The registers a callee's results stay in after a call, as the original's `jal` leaves them.
void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

// A guest call with a0-a3 / t0-t3 set like the original sets them before the `jal`; v0 / v1 / f0 afterwards are the
// callee's, and a callee that sets no v0 hands the caller's previous one on (call_guest starts it with the caller's).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    take(ctx, result);
    return result;
}
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    u32 reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments).v0;
}
// `lw v0, something; jalr target`: the callee starts with the v0 the caller already held (not the target).
u32 call_keeping_v0(Runtime &rt, AllegrexContext &ctx, u32 v0_before, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = v0_before;
    return call_set(rt, ctx, target, arguments);
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
s32 signed_byte_at(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
// The Allegrex `wsbh`: the bytes of each halfword swapped.
u32 bswap16(u32 value) { return ((value & 0xFFu) << 8) | ((value >> 8) & 0xFFu); }
u32 sign_extend_byte(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(value))); }
u32 sign_extend_half(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(value))); }
// A constant record size (index * 384) built by the original as `(i << 9) - (i << 7)`.
u32 record_offset(Runtime &rt, u32 holder) { return static_cast<u32>(signed_byte_at(rt, holder + 8u)) * 384u; }

// s0-s1 are callee-saved: the body sets them like the original and the caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx), s0_(ctx.gpr[16]), s1_(ctx.gpr[17]) {}
    ~SavedRegisters() {
        ctx_.gpr[16] = s0_;
        ctx_.gpr[17] = s1_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 s0_;
    u32 s1_;
};

// --- 52 bytes ---

// 0x08C6FEA8 (a0 = this, a1 = a method): calls a1 with `this + vtable[-3]` (a pointer adjustment for a multiple-inheritance
// base) and answers `this`. v0 holds the vtable when a1 never writes it.
void func_08C6FEA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(ctx);
    const u32 self = ctx.gpr[4];
    const u32 method = ctx.gpr[5];
    ctx.gpr[16] = self;
    const u32 vtable = word(rt, self);
    call_keeping_v0(rt, ctx, vtable, method, {self + word(rt, vtable - 0xCu)});
    ctx.gpr[2] = self;
}

// 0x08C766B4 (a0 = an output word, a1-a3 = arguments): calls 0x08C765E8 and stores its result at *a0.

// --- 56 bytes ---

// 0x088910E4 (a0 = this): 0x088DAD00(this->0x8C, 0), then the object at this->0x94's virtual +0x20 (a tail call).

// 0x08899E50 (a0 = an output float, a1 = a holder): the object at holder->0xB04's virtual +0x64 (this + 0) into the output.

// 0x0889A01C: as 0x08899E50 with the virtual +0x6C.

// 0x088DC1B8 (a0 = this, a1 = a byte value): stores the value at this + 0x30 (unchanged when it is the same) and its low
// byte at this->0x130 + 1; when this->0x640 holds something, 0x088E649C(that, the byte at this + 0x30) finishes. v0 = the
// pointer at this + 0x130 on both paths.

// 0x08927A88 (a0 = this, a1 = source): 0x08927A0C(a1, this) copies the source in, then 0x08B507B8(this, ...) finishes. That
// second call sets no a1-a3 of its own: it runs with the a1 the first callee left and the caller's a2/a3 (0x08B507B8 is a
// jump into a matrix copy that writes a2/a3 before reading them). v0 = this.

// 0x089C6B58 (a0 = this): stores the vtable word 0x08CCD190, releases the member holder at this + 0x188 (0x08AFB0F8) and
// 0x089AE074(this) finishes.

// 0x08ABCE2C (an initializer): 0x08ABC650(), 0x08ABC318(0x08CB438C, 1), the result stored at 0x08CFFAA8, 0x08ABBC10(...)
// and 0x08ABCDE0(...) finishes. The second and third calls set no a0: they run with what the previous callee left there (this
// passes the caller's a0, the only value the decompiled context keeps).

// 0x08AC1028 (a0-a3, t0 = a two-word source, t1 = a flag): builds a 16-byte block at sp (the source's two words at +8 and
// +0xC, zeros at +0 and +4), passes it in t0 with t1 masked to a byte, and calls 0x08AC0F08.
void func_08AC1028(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u);
    const u32 source = ctx.gpr[8];
    const u32 block = frame.at(0u);
    put(rt, block + 0xCu, word(rt, source + 4u));
    put(rt, block + 8u, word(rt, source));
    put(rt, block, 0u);
    put(rt, block + 4u, 0u);
    call_set(rt, ctx, 0x08AC0F08u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], block, ctx.gpr[9] & 0xFFu});
}

// 0x08AC4658 (an initializer): 0x08C7ACD8(), 0x08B2EE2C(0x08CFFCB8), 0x08B2B6F4(0x08CFFCF4) and 0x08B35254(its result).

// 0x08AD22D4 (a0 = this, a1 = a value): 0x08AD2060(this), then 0x08C3DDB8(this + 0x2A4, value) finishes.

// 0x08B0DD50 (a0 = this, a1, a2): the object at this + 0x38's virtual +0x74, called with (object, this, a1, a2).

// 0x08B1213C: 0x08B343D0() answers a 64-bit value; a negative high word is replaced by the pair (0, 0).
void func_08B1213C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u);
    const GuestResult result = call_keep(rt, ctx, 0x08B343D0u, {});
    if (static_cast<s32>(result.v1) < 0) {
        ctx.gpr[2] = 0u;
        ctx.gpr[3] = 0u;
    }
}

// 0x08B13358 (a0 = this): 0x08B2EEB8(this + 0x4D8), 0x08B1D7F0(0x08CB4B88, 0) and 0x08C7B220(its result) finishes.

// 0x08B19FF4 (a0 = this): when the handler word at this + 0x18 is set it runs with this->0x1C; then 0x08B19FEC(this + 0x10)
// finishes. v0 = this + 0x18 when no handler ran, else the handler's v0.

// 0x08B49688 (a0 = a category): 2 for 14 and above, 0 for the categories 0, 10, 11 and 12 (the mask 0x1C01), 1 otherwise.

// 0x08B61B90 (a0 = an output word, a1 = a name): *a0 = 0 and 0x08B35FD8(a1, 0x08CB5B14) looks the name up; when it answers
// something, 0x08B5AFDC(0x08CB5B1C) runs. The original has no epilogue after that call: the bytes that follow are the
// separate eight-byte function 0x08B61BC8 (`*a0 = 0; return`), so raw execution would fall into it. The recompiled original
// ends at the call, and so does this body.

// 0x08B93AE8 (a0 = a tree header, a1 = a pointer to the key): the lower-bound walk of a binary tree (the key at node + 0x10,
// children at +8 and +0xC) and the address of the first node not below the key (a0 + 4 when the tree is empty). v0 = that.

// 0x08BF97A4 (a0 = this): stores the vtable word 0x08CCED68, releases the member holder at this + 0x1C and 0x089FD82C(this)
// finishes.

// --- 60 bytes ---

// 0x0880BEF8 (a0 = this): releases the holders at this + 0x208, + 0x30 and + 0x28, then 0x08B28DC4(this) finishes.

// 0x088757B0 (a0 = an object, a1 = a value): examines 0x088756F0(a0, 0x08C9FF90, a1); a nonzero answer goes to
// 0x0886A9A0(answer, 2) as a tail call, zero is returned.

// 0x0887BC90 (a0 = this, a1 = a value): 0x0887BB3C(this->4), then 0x0887B768(this->4, value) finishes with the member
// re-read after the first call.

// 0x0887E978 (a0 = this, f12 = a scale): 0x0887C5A4(this + 0x64), then 0x0888119C(this->0x70) with f12 = the scale finishes.

// 0x0889968C (a0 = an output float, a1 = a holder): the object at holder->0xB04's virtual +0x74 with 1 into the output.

// 0x0889A054: as 0x0889968C with the virtual +0x74 called with 0.

// 0x088A6364 (a0 = a pointer to a holder, a1 = a byte): records the byte in the holder's current record (holder->8 signed
// byte index * 384) at +0x15A, then 0x0892ED70(record + 0x38) finishes. v0 = the index << 7 the original leaves.

// 0x088D5A34 (a0 = a pointer to a holder, a1 = a value): stores the value's halfword bytes swapped at holder + 0xC and, at
// holder + 8, 0x0200 when the value is zero and 0 otherwise (`wsbh` of the halfword 2 is 0x0200). v0 = the holder.

// 0x088DC784 (a0 = this, a1 = a bit count): sets bits 0..count-1 of the byte at this->0x130 + 0xE (an `sllv`, so only the low
// five bits of the count index a bit). v0 = the byte it wrote last.

// 0x0891352C (a0 = this): 0x08B344E0(this), 0x08912F40(this), 0x08AB93B4(this + 0xB0), the byte at this + 0x29 cleared and
// 0x08B3457C(this) finishing.
void func_0891352C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    {
        SavedRegisters saved(ctx);
        ctx.gpr[16] = self;
        call_set(rt, ctx, 0x08B344E0u, {self});
        call_set(rt, ctx, 0x08912F40u, {self});
        call_set(rt, ctx, 0x08AB93B4u, {self + 0xB0u});
        put_byte(rt, self + 0x29u, 0u);
    }
    tail_call(ctx, 0x08B3457Cu, {self});
}

// 0x08918B48 (a0 = this): this's virtual +0x44, then the byte at this + 0x3FC set to 1 and the words at +0x404 and +0x40C
// cleared. v0 = 1.

// 0x0891C724 (a0 = this): 0x08926C2C(this), then this + 0x224 = -1, +0x22C (byte) = 0 and +0x218, +0x21C, +0x228 = 0.

// 0x08A7CB20 (a0 = this): fills a 0x20-byte local (0x08A91A38), hands it to 0x08A7C5C8(this, &local) and releases it
// (0x08A5B9EC).

// 0x08AA6298 (a0 = this, a1 = an output pair): 0x08AA623C(this) answers a 64-bit value that is stored at *a1 and +4; v0 =
// this.
void func_08AA6298(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(ctx);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    ctx.gpr[17] = self;
    ctx.gpr[16] = out;
    const GuestResult result = call_keep(rt, ctx, 0x08AA623Cu, {self});
    put(rt, out, result.v0);
    put(rt, out + 4u, result.v1);
    ctx.gpr[2] = self;
}

// 0x08AC0124 (a0 = this): stores the vtable word 0x08CD6450, 0x08AC00D8(this), 0x08B28BE0(this + 4) and 0x08B64654(this)
// finishing.
void func_08AC0124(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    {
        SavedRegisters saved(ctx);
        ctx.gpr[16] = self;
        put(rt, self, 0x08CD6450u);
        call_set(rt, ctx, 0x08AC00D8u, {self, ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
        call_set(rt, ctx, 0x08B28BE0u, {self + 4u});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// 0x08AD083C: 0x08B32228(0x08D69170, 0), 0x08ABDC6C(...) and 0x08B319B8(0x08D69170, its result) finishing. The `lui s0, 0x9`
// that both 0x08D69170 arguments come from holds the .data base (0x08D69170 + 0x3390); the middle call sets no a0, so it runs
// with the caller's.

// 0x08AEEEB8 (a0-a3, t0, t1): calls 0x08AEED10(a0, 2, a1, a2, a3, t0, t1, t0) — the original shuffles its eight arguments
// up by one with 2 in a1.
void func_08AEEEB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u);
    call_set(rt, ctx, 0x08AEED10u,
             {ctx.gpr[4], 2u, ctx.gpr[5], ctx.gpr[6], ctx.gpr[7], ctx.gpr[8], ctx.gpr[9], ctx.gpr[8]});
}

// 0x08B0E31C (a0 = this): 0x08B34888(this + 4), the byte at this + 0xE8 cleared, 0x08B34B24(this + 4) finishing.
void func_08B0E31C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 member = self + 4u;
    {
        SavedRegisters saved(ctx);
        ctx.gpr[16] = self;
        ctx.gpr[17] = member;
        call_set(rt, ctx, 0x08B34888u, {member});
        put_byte(rt, self + 0xE8u, 0u);
    }
    tail_call(ctx, 0x08B34B24u, {member});
}

// 0x08B0EBF0: five no-argument initializers in order, then 0x08B0E9DC(...) finishing. None of the calls sets a0 after the
// first, so they all run with the caller's a0 (the original's is whatever the previous callee left).

// 0x08B0EC2C: as 0x08B0EBF0 with four initializers (0x08B17F10, 0x08B17F00, 0x08B10FE8, 0x08B17F08) and 0x08B17F18 finishing.

// 0x08B10474 (a0 = this): the byte at this + 0x9C set to 1, 0x08B28C74(this + 0x64), 0x08B2E224(this->0x90) and
// 0x08B103EC(this) finishing.

// 0x08B19FB0 (a0 = this): 0x08B34888(this), the byte at this + 0x2C set to 1, 0x08B34CA0(this) and 0x08B34B24(this)
// finishing.
void func_08B19FB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    {
        SavedRegisters saved(ctx);
        ctx.gpr[16] = self;
        call_set(rt, ctx, 0x08B34888u, {self});
        put_byte(rt, self + 0x2Cu, 1u);
        call_set(rt, ctx, 0x08B34CA0u, {self});
    }
    tail_call(ctx, 0x08B34B24u, {self});
}
// func_08B19FB0 with other constants:
void func_08B1A130(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    {
        SavedRegisters saved(ctx);
        ctx.gpr[16] = self;
        call_set(rt, ctx, 0x08B34888u, {self});
        put_byte(rt, self + 0x2Du, 1u);
        call_set(rt, ctx, 0x08B34CA0u, {self});
    }
    tail_call(ctx, 0x08B34B24u, {self});
}

// 0x08B2E250: a two-word local {0x08B2E230, 0} handed to 0x08B1B96C(&local, 0, 1); its result is stored at 0x08D68D84 and
// returned.

// 0x08B388FC (a0 = a pointer to a string block): steps the end pointer at +8 down over continuation bytes (a negative signed
// byte with its top two bits at 0, i.e. 0x80-0xBF) until it reaches the start at +4 or a non-continuation byte. v0 = that byte
// sign-extended, or the start when the loop ran out.

// 0x08B41F70 (a0 = this, a1 = a 16-bit value): 0x08B41E58(this, (s16)value), then 0x08B3F4D0(this + 0x8DC, value without
// sign extension) finishing.

// 0x08B56384 (a0 = this): ORs the pairs at +0xD18/+0xD20 and +0xD1C/+0xD24 back into +0xD18/+0xD1C, takes the record at
// this + 0xD00 + (this->0xD10) * 4 and hands it to 0x08B57F2C(record, record). v0 = the +0xD18 word.

// 0x08B5C018 (a0 = first, a1 = other, a2 = last): splices the (a0, a2) chain into the list next to a1 (the +0/+4 links),
// doing nothing when the chain is empty. v0 = the other node's next link on the splice path.

// 0x08B617A8 (a0-a2): 0x08B61664(a0, a1, a2), then 0x08B61484(its result, a1, a2) finishing.

// --- 64 bytes ---

// The Adhoc "as class" forwarder (a0 = the output holder, a1 = the source holder): the copy `holder_copy` resets the output
// to the shared empty holder 0x08CF6ED8, then the class's checked cast(out, source) fills it in as a tail call. The instances
// differ only in the copy and the cast (src/game/adhoc/as_class.cpp carries the same pairs in its table).

// 0x0880AD24: copy 0x08969190, cast 0x0880AC18.

// 0x088354AC: copy 0x08A0FD20, cast 0x08835334.

// 0x088418B4: copy 0x08A76AB4, cast 0x08841808.

// 0x08858830: copy 0x08A76AB4, cast 0x08858784.

// 0x08999AD4: copy 0x089FC5D0, cast 0x08999A28.

// 0x089C2238: copy 0x08A0FD20, cast 0x089C218C.

// 0x089D57AC: copy 0x089D5E8C, cast 0x089D55E4.

// 0x08A05104: copy 0x089D8A60, cast 0x08A05058.

// 0x08A12150: copy 0x08A76AB4, cast 0x08A120A4.

// 0x08A1C370: copy 0x08A76AB4, cast 0x08A1C264.

// 0x08A21818: copy 0x08A76AB4, cast 0x08A2176C.

// 0x08A23C8C: copy 0x08A76AB4, cast 0x08A23BE0.

// 0x08A2D338: copy 0x08A76AB4, cast 0x08A2D22C.

// 0x08A33604: copy 0x08A76AB4, cast 0x08A33558.

// 0x08A3D8B0: copy 0x08A76AB4, cast 0x08A3D804.

// 0x08A3F684: copy 0x08A76AB4, cast 0x08A3F1AC.

// 0x08A3F76C: copy 0x08A76AB4, cast 0x08A3F320.

// 0x08A5DCF8: copy 0x08A76AB4, cast 0x08A5DC48.

// 0x08A68F54: copy 0x08A7026C, cast 0x08A68EA8.

// 0x08A89AA0: copy 0x08A76AB4, cast 0x08A899F4.

// 0x08A8AE70: copy 0x08A76AB4, cast 0x08A8ADC0.

// 0x08AB2D80: copy 0x08A70EC8, cast 0x08AB2CD4.

// 0x08AB3FC0: copy 0x08A76AB4, cast 0x08AB3EB4.

// 0x08AB57A4: copy 0x08A7026C, cast 0x08AB56F8.

// 0x0883A45C: when the byte at 0x08CE2C20 is zero, 0x08930864(), 0x08930844() run and the byte is set to 1. v0 = the byte
// when it was already set, else the second call's result. The `lui s0, 0x0` the two 0x6720 accesses are relative to holds
// 0x08CDC500 (the .data base).
void func_0883A45C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u);
    constexpr u32 kFlag = 0x08CE2C20u;
    SavedRegisters saved(ctx);
    ctx.gpr[16] = kFlag - 0x6720u;
    const u32 state = byte_at(rt, kFlag);
    ctx.gpr[2] = state;
    if (state != 0u) return;
    call_set(rt, ctx, 0x08930864u, {});
    call_set(rt, ctx, 0x08930844u, {});
    put_byte(rt, kFlag, 1u);
}

// 0x08885B50 (a0 = this, f12 = a scale): 0x08885994(this->0xC, this->8), then 0x08884C80(this->0xC) with f12 = the scale
// finishing.

// 0x088A6028 (a0 = a pointer to a holder): 1 when the current record (index * 384, as 0x088A6364 reads it) holds two -1
// words at +8 and +0xC, else 0.

// 0x088BBE0C (a0 ignored, a1 = a key): 0x088BBC40(key); when it finds something, 0x088BBDB8(key) answers an object and f0 =
// its float at +0x14, otherwise f0 = 0.
void func_088BBE0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(ctx);
    const u32 key = ctx.gpr[5];
    ctx.gpr[16] = key;
    const u32 found = call_set(rt, ctx, 0x088BBC40u, {key});
    ctx.fpr[0] = 0.0f;
    if (found != 0u) {
        const u32 object = call_set(rt, ctx, 0x088BBDB8u, {key});
        ctx.fpr[0] = float_at(rt, object + 0x14u);
    }
}

// 0x089BF170 (a0 = this): 0x08B344E0(this + 0x2B0), 0x08B3457C(this + 0x2B0). v0 = this + 0x264.

// 0x08A61280 (a0 = this): stores the vtable word 0x08CD2468, 0x08C1F510(this + 0x18), releases the holder at this + 0x14 and
// 0x08A780B0(this) finishes.
void func_08A61280(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    {
        SavedRegisters saved(ctx);
        ctx.gpr[16] = self;
        put(rt, self, 0x08CD2468u);
        call_set(rt, ctx, 0x08C1F510u, {self + 0x18u});
        call_set(rt, ctx, 0x08A5B9ECu, {self + 0x14u});
    }
    tail_call(ctx, 0x08A780B0u, {self});
}

// 0x08A8A690 (a0 = this): stores the vtable word 0x08CD3438, releases the holders at this + 0x1C and + 0x18 and
// 0x08A5D354(this) finishes.

// 0x08A8DB4C (a0 = this): fills a 0x20-byte local (0x08A75BDC), 0x08A8DAB4(this, &local, 1), then releases the local
// (0x08A75A88).

} // namespace
} // namespace new_batch_12_p9
} // namespace gt::game

#define NEW12(address, name, kind) GT_DECOMP(address, gt::game::new_batch_12_p9::name, gt::ReturnKind::kind)
NEW12(0x08C6FEA8u, func_08C6FEA8, Word);
NEW12(0x08AC1028u, func_08AC1028, Word);
NEW12(0x08B1213Cu, func_08B1213C, DoubleWord);
NEW12(0x0891352Cu, func_0891352C, Word);
NEW12(0x08AA6298u, func_08AA6298, Word);
NEW12(0x08AC0124u, func_08AC0124, Word);
NEW12(0x08AEEEB8u, func_08AEEEB8, Word);
NEW12(0x08B0E31Cu, func_08B0E31C, Word);
NEW12(0x08B19FB0u, func_08B19FB0, Word);
NEW12(0x08B1A130u, func_08B1A130, Word);
NEW12(0x0883A45Cu, func_0883A45C, Word);
NEW12(0x088BBE0Cu, func_088BBE0C, Float);
NEW12(0x08A61280u, func_08A61280, Word);
