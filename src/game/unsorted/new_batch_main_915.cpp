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

// The `ll / sc` retry loop around a decrement: answers the word the way the loop's `a0` sees it (before it).
u32 release(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    return old;
}

// 0x08BA61DC (a0 = object, a1 = output): fills a 4-float block on the stack — from the records at +0xC / +0x10
// (three floats out of word(+0x30) and its +4) or, when the count at +0x7A of word(+0x8) is positive, zeroes plus
// a 1.0 after 0x088854DC(object, block, 0) — then passes it to 0x08B4A774(block, ...) and copies its three floats
// to a1. v0 = the last call's.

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

// 0x0885C8A8 (a0 = object): takes the guard at +0x8, walks the container at +0 (base at +0, count at +4) in
// 0x188-byte entries; every entry whose +0x1C is not -1 goes through 0x088A79AC(sp, 0), 0x08861C2C(word(+0x4),
// id, sp) and 0x088A7548(sp). Releases with 0x08B3457C(+0x8) and 0x0885C3C8(a0); v0 = the last call's.

// 0x08878D44 (a0 = object): builds a temporary at sp+4 through 0x08AB85F0, feeds 0x088755B4(a0, 0x08AB856C(temp)),
// looks 0x08CA008C up with 0x088756F0(a0, name, 0x08AB856C(temp)) and, when found, 0x0886A9A0(found, 2) then
// 0x08885288(owner, second value). Then drops the temporary at sp+4 unless it is the 0x08D75298 sentinel
// (0x08B60804(temp-4, -1), and 0x08B8542C(temp-0xC, sp) when that was not positive); v0 as the asm leaves it.

// 0x08A5B5C0 (a0 = answer, a1 = object (+0x38 = the source), a2 = its +0x18 / +0x1C pair, a3 = a scale):
// the object at a1+0x38 answers its vtable slot 0x120, that times a3 indexes into either word(a2+0x1C) or, when
// that is zero, word(a2+0x18) plus the offset at its +0xC. 0x08A57B54(sp, a1+0x38, a2+0x18, index) builds a
// temporary, 0x08A76ABC(a0, sp) takes it and 0x08A5B9EC(sp) releases it. v0 = a0.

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
