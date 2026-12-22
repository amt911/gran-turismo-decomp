// Main-session batch 915 (draft-only): functions an earlier round drafted and the gate mismatched, or that two
// drafters skipped. Structured C from tools.disasm; v0 is set on every exit path as the asm leaves it.
// Before registering: run the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_915 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call: v0/v1/f0 come back from the callee as after a `jal`, and a1 too (a caller's next `jal` inherits it).
GuestResult invoke(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                   std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return invoke(rt, ctx, target, arguments).v0;
}
// `lw v0, slot(vtable); jalr v0`: the callee starts with v0 = its own address.
u32 indirect(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    return invoke(rt, ctx, target, arguments).v0;
}
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }

// The `ll / sc` retry loop around a decrement: answers the word the way the loop's `a0` sees it (before it).
u32 release(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    return old;
}

// `trunc.w.s` saturates to the 32-bit range (NaN -> the largest), as the PSP's FPU does; a host cast is undefined there.
s32 trunc_word(float value) {
    if (std::isnan(value)) return 0x7FFFFFFF;
    if (value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value < -2147483648.0f) return -2147483647 - 1;
    return static_cast<s32>(value);
}
// The GCC idiom for `(float)an_unsigned_int`: halves first when the sign bit is set.
float unsigned_to_float(u32 value) {
    if (static_cast<s32>(value) >= 0) return static_cast<float>(static_cast<s32>(value));
    const float half = static_cast<float>(static_cast<s32>((value >> 1) | (value & 1u)));
    return half + half;
}

// 0x08BA61DC (a0 = object, a1 = output): fills a 4-float block on the stack — from the records at +0xC / +0x10
// (three floats out of word(+0x30) and its +4) or, when the count at +0x7A of word(+0x8) is positive, zeroes plus
// a 1.0 after 0x088854DC(object, block, 0) — then passes it to 0x08B4A774(block, ...) and copies its three floats
// to a1. v0 = the last call's.

// 0x08BA8AA8 (a0 = object): teardown. Stores 0x08CC18E0 at +0, drops the reference at +0x1C (its +4, then its +8
// when the first drop emptied it), calling the control block's vtable +8 / +0xC on the last reference, passes
// word(+0x8) / word(+0xC) / sp to 0x08B8E5D8, frees word(+0x8) through 0x08B35254 and leaves 0x08CBF518 at +0.
void func_08BA8AA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 control = word(rt, self + 0x1Cu);
    put(rt, self, 0x08CC18E0u);
    if (control != 0u) {
        if (release(rt, control + 4u) == 1u) {
            indirect(rt, ctx, word(rt, word(rt, control) + 8u), {control});
            if (release(rt, control + 8u) == 1u) {
                indirect(rt, ctx, word(rt, word(rt, control) + 0xCu), {control});
            }
        }
    }
    call(rt, ctx, 0x08B8E5D8u, {word(rt, self + 8u), word(rt, self + 0xCu), frame.at(0u)});
    const u32 owned = word(rt, self + 8u);
    if (owned != 0u) call(rt, ctx, 0x08B35254u, {owned});
    put(rt, self, 0x08CBF518u);
    ctx.gpr[2] = 0x08CBF518u;
}

// 0x08BDFA4C (a0 = object, a1 = destination, a2 = source): moves (word(a0+4) - a2) >> 4 records of 0x10 bytes —
// the halfword at +0 and 0x08BDF848(dst + 4, src + 4, a2) — then hands the end to 0x08BDDC68(end, word(a0+4), sp),
// shrinks the count word at a0+4 by the 16-byte-aligned byte count and answers a1.

// The pointer-to-member pair (this = a0, output = a1, holder = a2): a0 carries {fn-or-offset at +0x14, encoded
// adjustment at +0x18} and a second pair at +0x1C / +0x20; the low bit of an encoded word says its partner is a
// vtable slot rather than the function itself. word(a2) is the object both calls take (adjusted by the encoded
// halfword), the second call's object is the first call's answer, and the result goes through `finish` with the
// stack temporary as its source, the object at a1 as its destination (unless they are the same).
void member_call_pair(Runtime &rt, AllegrexContext &ctx, u32 finish) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 holder = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    const u32 sp = ctx.gpr[29];
    const u32 object = word(rt, holder);
    const u32 first = word(rt, self + 0x14u);
    const u32 first_code = word(rt, self + 0x18u);
    const u32 first_adjust = static_cast<u32>(static_cast<s32>(first_code) >> 1);
    u32 target = first;
    if ((first_code & 1u) != 0u) target = word(rt, word(rt, object + first_adjust) + first);
    const u32 answer = indirect(rt, ctx, target, {object + first_adjust, first, object, first_code});
    const u32 second = word(rt, self + 0x1Cu);
    const u32 second_code = word(rt, self + 0x20u);
    const u32 base = answer + static_cast<u32>(static_cast<s32>(second_code) >> 1);
    u32 second_target = second;
    if ((second_code & 1u) != 0u) second_target = word(rt, word(rt, base) + second);
    const u32 picked = indirect(rt, ctx, second_target, {base, answer, object, first_code});
    call(rt, ctx, finish, {sp, picked, object, first_code});
    if (out != sp) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, sp)});
    call(rt, ctx, 0x08A5B9ECu, {sp});
}

void func_08BEE6AC(Runtime &rt, AllegrexContext &ctx) { member_call_pair(rt, ctx, 0x08BE9040u); }
void func_08BFF2CC(Runtime &rt, AllegrexContext &ctx) { member_call_pair(rt, ctx, 0x08B8C564u); }

// 0x08C6D18C (a0, a1 / a2 = two 8-byte records, a3 = a state block whose +0xC is the flag word, t0 = the block
// whose word's bit 2 decides, t1 = the output word): raises bits 3 of the flags, copies both records to the stack,
// calls 0x08C6C56C(a0, sp+0x14, sp+0xC), restores the flags and stores the answer's word pair twice more; with bit
// 2 clear the answer's first word also lands at *t1. v0 / v1 = the call's.
void func_08C6D18C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 record_a = ctx.gpr[5];
    const u32 record_b = ctx.gpr[6];
    const u32 state = ctx.gpr[7];
    const u32 watcher = ctx.gpr[8];
    const u32 out = ctx.gpr[9];
    GuestFrame frame(ctx, 0x50u);
    const u32 sp = ctx.gpr[29];
    const u32 flags = word(rt, state + 0xCu);
    const u32 first = word(rt, record_a);
    const u32 first_high = word(rt, record_a + 4u);
    const u32 second = word(rt, record_b);
    const u32 second_high = word(rt, record_b + 4u);
    put(rt, state + 0xCu, (flags & 0xFFFFFFB5u) | 8u);
    put(rt, sp + 0xCu, second);
    put(rt, sp + 0x10u, second_high);
    put(rt, sp + 0x14u, first);
    put(rt, sp + 0x18u, first_high);
    const GuestResult answer = invoke(rt, ctx, 0x08C6C56Cu, {self, sp + 0x14u, sp + 0xCu});
    put(rt, state + 0xCu, flags);
    put(rt, sp + 0x14u, answer.v0);
    put(rt, sp + 0x18u, answer.v1);
    put(rt, sp + 0x20u, answer.v0);
    put(rt, sp + 0x24u, answer.v1);
    if ((word(rt, watcher) & 4u) == 0u) put(rt, out, word(rt, sp));
    ctx.gpr[2] = answer.v0;
    ctx.gpr[3] = answer.v1;
}

// 0x0885C8A8 (a0 = object): takes the guard at +0x8, walks the container at +0 (base at +0, count at +4) in
// 0x188-byte entries; every entry whose +0x1C is not -1 goes through 0x088A79AC(sp, 0), 0x08861C2C(word(+0x4),
// id, sp) and 0x088A7548(sp). Releases with 0x08B3457C(+0x8) and 0x0885C3C8(a0); v0 = the last call's.

// 0x0885FE4C (a0 = object, a1 = a byte): with the byte clear, drains the queue at word(word(a0) + 0x5AC):
// 0x088D6E58(queue), then per round 0x088D9E58(queue); a non-zero answer goes to 0x088D78EC(queue, queue+4, 0),
// and while 0x0885EBDC(a0) stays 0 the round is deferred with 0x08B2E2B8(0x3E80) (answer 1). A zero answer
// retries the round after 0x08B1A844(queue) / 0x08B2E2B8(queue). A set byte answers 0. Always 0x088DB974(queue),
// a zero byte at word(a0) + 0x3FDB, and v0 = the answer.
void func_0885FE4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    const u32 control = word(rt, word(rt, self) + 0x5ACu);
    const u32 queue = control + 4u;
    u32 result = 0u;
    if (flag == 0u) {
        call(rt, ctx, 0x088D6E58u, {control});
        for (;;) {
            if (call(rt, ctx, 0x088D9E58u, {control}) != 0u) {
                if (call(rt, ctx, 0x088D78ECu, {control, queue, 0u}) != 0u) {
                    for (;;) {
                        if (call(rt, ctx, 0x0885EBDCu, {self}) != 0u) {
                            result = 1u;
                            break;
                        }
                        call(rt, ctx, 0x08B2E2B8u, {0x3E80u});
                    }
                }
                break;
            }
            if (call(rt, ctx, 0x08B1A844u, {control}) != 0u) break;
            call(rt, ctx, 0x08B2E2B8u, {0x2710u}); // 10 ms, set in the branch's delay slot
        }
    }
    call(rt, ctx, 0x088DB974u, {control});
    rt.memory().store8(word(rt, self) + 0x3FDBu, 0);
    ctx.gpr[2] = result;
}

// 0x08878D44 (a0 = object): builds a temporary at sp+4 through 0x08AB85F0, feeds 0x088755B4(a0, 0x08AB856C(temp)),
// looks 0x08CA008C up with 0x088756F0(a0, name, 0x08AB856C(temp)) and, when found, 0x0886A9A0(found, 2) then
// 0x08885288(owner, second value). Then drops the temporary at sp+4 unless it is the 0x08D75298 sentinel
// (0x08B60804(temp-4, -1), and 0x08B8542C(temp-0xC, sp) when that was not positive); v0 as the asm leaves it.

// 0x08A5B5C0 (a0 = answer, a1 = object (+0x38 = the source), a2 = its +0x18 / +0x1C pair, a3 = a scale):
// the object at a1+0x38 answers its vtable slot 0x120, that times a3 indexes into either word(a2+0x1C) or, when
// that is zero, word(a2+0x18) plus the offset at its +0xC. 0x08A57B54(sp, a1+0x38, a2+0x18, index) builds a
// temporary, 0x08A76ABC(a0, sp) takes it and 0x08A5B9EC(sp) releases it. v0 = a0.

// 0x08AB7190 (a0 = object, a1 = destination): two temporaries — 0x08AB7054(sp+8, a0) and 0x08AB7004(sp+4, a0) —
// then 0x08A767EC(a1, 0x08CB4280, word(sp+8), word(sp+4)), and both are dropped: 0x08B60804(temp-4, -1) and, when
// that was not positive, 0x08B8542C(temp-0xC, sp+1 / sp). v0 = word(sp+8) unless a drop overwrote it.
void func_08AB7190(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 sp = ctx.gpr[29];
    call(rt, ctx, 0x08AB7054u, {sp + 8u, self});
    const u32 first = word(rt, sp + 8u);
    call(rt, ctx, 0x08AB7004u, {sp + 4u, self});
    call(rt, ctx, 0x08A767ECu, {out, 0x08CB4280u, first, word(rt, sp + 4u)});
    const u32 lower = word(rt, sp + 4u);
    if (lower - 0xCu != 0x08D74FD0u) {
        if (static_cast<std::int32_t>(call(rt, ctx, 0x08B60804u, {lower - 4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B8542Cu, {lower - 0xCu, sp + 1u});
    }
    const u32 upper = word(rt, sp + 8u);
    ctx.gpr[2] = upper;
    if (upper - 0xCu != 0x08D74FD0u) {
        if (static_cast<std::int32_t>(call(rt, ctx, 0x08B60804u, {upper - 4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B8542Cu, {upper - 0xCu, sp});
    }
}

// 0x08ACBD20 (a0 = object, a1 = a buffer (may be null), a2 = a word handed on): 0x08B31990(0x08D69170, a1) and,
// when that answered zero, 0x08B327AC(0x08D69170, 2) must not; then 0x08ACB910(a0, sp+0xC). On success the request
// block at sp is filled (5 at +0x3C, a2 at +8, sp at +0x40) and 0x08ACBC78(a0, sp+0xC) runs. v0 = its answer, or 0.

// 0x08ACEF04 (a0 = object): destructor. Stores 0x08CD6B28 at +0, runs 0x08ACDD14(a0) and 0x08C7AD80(), drops the
// three members at +0x2C / +0x18 / +0x4 with 0x08B2EE2C, the two blocks at +0x420 (unless it is +0x510) with
// 0x08B28DC4 / 0x08B28BE0 and the block at +0x334 (unless it is +0x420) likewise, then 0x08B28DC4(+0x164) and
// tail-calls 0x08B0C808(a0 + 0x40).

// 0x08AD2204 (a0 = object): walks the 0x7C-byte records from a0+0x2A4, the first at the signed halfword count at
// +6, each next at the count at its +0xE. Per record: a zero at +0x4C stores a 1 at +0x5B; a non-zero counter at
// +0x5B is decremented, at zero the record's +0x1C gets two zero bytes and 0x08C3DD14(a0+0x2A4) supplies the next
// record (none ends the walk). v0 as the asm leaves it on each exit.

// 0x08A5FFE8 (a0 = object, a1 = destination, a3 = holder of the source object): converts word(a0+0x14) and the
// int the source's vtable slot 0x4C answers to floats and 0x08B67720(f12 = first, f13 = second) into the int at
// a1's temporary — the 2^31 split keeps the unsigned range. 0x08A5FA8C(sp, value) builds it, the object at a1
// takes it (unless it is sp) and 0x08A5B9EC(sp) releases it; v0 = the last call's.

// 0x08A26F3C (a0 = object, a1 = a byte): takes the guard at +0x8, then with the byte at +0x2C clear and a1 zero
// 0x08B0D678() * 100 * 10000 (capped at 999999) lands at +0x34; with +0x2C set the answer is -0x08B0D4B8(), or
// -2 when that was zero and the byte at +0x2D is clear. Then 0x08B3457C, and with word(+0x28) present either
// 0x08B0D828 / 0x08A26ED8(a1 nonzero) or 0x08A26ED8(a1 clear, +0x2C set). A zero answer answers word(+0x34).

// 0x08C27E30 (a0 = object): 0x08A98C1C(sp+0xC, 2) builds a temporary; its +0x14 and word(a0+0x24)+0x10 feed
// 0x08A5BC20(0x18, 4) / 0x08A76ACC, the answer gets 0x08CB6B88 at +0, 0x08A6972C(+0x14, that pointer) and
// 0x08A76AB4(sp+8, sp); the object at word(a0+0x24)'s +0x14 then answers 0x08A76AA0(sp+4) and its vtable 0x1C with
// (+0x14, +4, sp+4). After the temporary is released (and at a0+4 through 0x08A5BAD8 unless it is sp+0xC),
// 0x08B5F16C(word(a0+0x24)) replaces word(a0+0x24) and 0x08A5B9EC(sp+0xC) ends it; v0 = the last call's.

// 0x089A4DB8 (a0 = object): 0x08B49634(word(0x08D69524)) and 0x089BD608(a0) feed 0x08B3767C(sp+0x10, 0x80,
// 0x08CA4EE8, 0x089B3560(sp+0xC, ...), 0x08B49634 answer, 0x08B88F44(sp+8, a0+0x130)). Both temporaries are
// dropped (0x08B60804(temp-4, -1) / 0x08B8542C(temp-0xC, sp)), 0x089F0AA4(sp+4) builds the next one for
// 0x089F0AF4(word(a0+0x150), sp+0x10). v0 = the last call's.

// 0x08ABAA00 (a0 = object): takes the guard at a0+0x14, then over the bytes of 0x08CFFA54's data
// (word(+0x14) + word(+0x18) bytes at 0x08B6461C(...)): every zero byte has its index answered by
// 0x08C3C3C8(0x08CFFA54, index) and that answer given to the virtual at word(word(a0)) + 0x28 with a0. Then
// 0x08B61FC0(data), 0x08B34B24(a0+0x14) and, with word(a0+0x40) present (cleared first), 0x08B28C74(a0+0x14), a
// zero byte at a0+0x4C and a tail call of 0x08B1B99C(that object).

// 0x08C2DF68 (a1 / a2 = two holders of comparands, a0 / a3 handed on): both holders answer their vtable slot
// 0xC into sp+8 / sp+4; those two objects compare their counts at -0xC, the larger count plus its own address
// goes to 0x08B36170(first, second, count, address), a non-zero answer replaces the count difference, and v0 is
// the sign bit of that. Both temporaries are dropped (0x08B60804(temp-4, -1) / 0x08B8542C(temp-0xC, sp)).
} // namespace
} // namespace new_batch_main_915
} // namespace gt::game

#define NEW915(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_915::name, gt::ReturnKind::kind)
NEW915(0x0885FE4Cu, func_0885FE4C, Word);
NEW915(0x08AB7190u, func_08AB7190, Word);
NEW915(0x08BA8AA8u, func_08BA8AA8, Word);
NEW915(0x08BEE6ACu, func_08BEE6AC, Word);
NEW915(0x08BFF2CCu, func_08BFF2CC, Word);
NEW915(0x08C6D18Cu, func_08C6D18C, Word);
