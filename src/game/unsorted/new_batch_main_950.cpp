// New batch main-session 950: 30 functions drafted by hand as structured C from `tools/disasm`. Draft, unverified: the
// writer does not run the gate (docs/agents/decomp-workflow.md). All 30 had an older draft (commit e242d117, batch 15) that
// either mismatched or never got a comparable synthetic case; each body here was re-read against its own instructions.
//
// Four families (each member verified instruction by instruction against the family body, every member's own call target
// and frame passed in):
//   * `tagged_int` / `tagged_float` / `tagged_prepare` (14): a pointer-to-member-function invoker. a0 holds the tag/base pair
//     at +0x18/+0x14 for the first dispatch and +0x28/+0x24 for the second; a1 points at the index; a2 is the value. Both
//     dispatches read the tag's bit 0: clear means `base` is the plain function address, set means `base` is the offset of the
//     slot in the table the adjusted pointer addresses. Fixed against the old draft: the first callee also sees a1 = index,
//     a2 = base and a3 = tag, which the asm leaves there (`lw a1, 0(a1)`, `lw a2, 0x14(a0)`, `lw a3, 0x18(a0)`).
//   * `divide_through_quotient` (2): a field of a0 divided (`divu`, mflo) by a virtual getter's answer, built on the stack and
//     released.
//   * `copy_pair` (2) and `exception_pair` (2).
//   * ten single bodies.
//
// Rules followed here: a `jal` / `jr` delay slot runs BEFORE the jump (stores and argument loads it performs happen first);
// v0 is what the asm leaves on every exit path; s-registers are only touched by the frames the asm builds; every argument
// register a callee reads is passed; signed/unsigned loads, shifts and compares stay what the instruction is (`slt` is signed,
// `lb` / `lhu` / `lbu` differ, `sra` is arithmetic); a frame's size is the prologue's `addiu sp`.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_950 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using GuestResult = gt::GuestResult;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; v0 afterwards is the callee's, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same with float arguments and the callee's v0 / v1 / f0 left in the context.
GuestResult callf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                  std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// `lw v1, 0(object); lw v0, offset(v1); jalr v0`: v1 holds the vtable and v0 the slot's address when the callee starts.
GuestResult call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;
    ctx.gpr[2] = word(rt, table + offset);
    return callf(rt, ctx, ctx.gpr[2], arguments);
}

u32 shr1(u32 value) { return static_cast<u32>(static_cast<s32>(value) >> 1); }
u32 load8(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 load16(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// `divu` as the recompiled original computes lo (a zero divisor keeps the MIPS fallback; the original's generated `break`
// guard stops its own run there, so such a case is not comparable).
u32 unsigned_quotient(u32 dividend, u32 divisor) {
    if (divisor == 0u) return 0xFFFFFFFFu;
    return dividend / divisor;
}

// -------------------------------------------------------------------------------------------------------------------------
// The delegate: both dispatches look the same. When bit 0 of the tag is set the target is the vtable slot `base` of the object
// the adjusted pointer addresses, otherwise `base` is the plain function address. The second one is a tail call (the original
// pops its frame first), so `function` and v0 / v1 as the original leaves them before the jump.
struct Dispatch {
    u32 function;   // the address the tail call / indirect call goes to
    u32 pointer;    // the adjusted pointer (the call's first argument)
    u32 v0;         // what the original holds in v0 when the second call starts
    u32 v1;         // and in v1
};
Dispatch second_dispatch(Runtime &rt, u32 invoker, u32 pointer) {
    const u32 tag = word(rt, invoker + 0x28u);
    const u32 half = shr1(tag);
    const u32 at = pointer + half;
    if ((tag & 1u) == 0u) return {word(rt, invoker + 0x24u), at, 0u, half};
    const u32 base = word(rt, invoker + 0x24u);
    const u32 sum = word(rt, at) + base;
    return {word(rt, sum), at, sum, base};
}
// `lw a3, 0x18(a0)`, `lw a1, 0(a1)`, `lw a2, 0x14(a0)`; the callee is entered with a0 = at, a1 = index, a2 = base, a3 = tag,
// v0 = the function address and v1 = tag & 1.
u32 first_dispatch(Runtime &rt, AllegrexContext &ctx, u32 invoker, u32 index) {
    const u32 tag = word(rt, invoker + 0x18u);
    const u32 base = word(rt, invoker + 0x14u);
    const u32 at = index + shr1(tag);
    ctx.gpr[5] = index;
    ctx.gpr[6] = base;
    ctx.gpr[7] = tag;
    if ((tag & 1u) == 0u) {
        ctx.gpr[3] = 0u;
        ctx.gpr[2] = base;
        return call(rt, ctx, base, {at});
    }
    const u32 sum = word(rt, at) + base;
    ctx.gpr[3] = 1u;
    ctx.gpr[2] = word(rt, sum);
    return call(rt, ctx, ctx.gpr[2], {at});
}
void tagged_int(Runtime &rt, AllegrexContext &ctx, u32 second_call) {
    GuestFrame frame(ctx, 0x10u);
    const u32 invoker = ctx.gpr[4];
    const u32 value_argument = ctx.gpr[6];
    const u32 result = first_dispatch(rt, ctx, invoker, word(rt, ctx.gpr[5]));
    const Dispatch target = second_dispatch(rt, invoker, result);
    ctx.gpr[2] = target.v0;
    ctx.gpr[3] = target.v1;
    const u32 value = call(rt, ctx, second_call, {value_argument});
    ctx.gpr[25] = target.function;
    tail_call(ctx, target.function, {target.pointer, value});
}
void tagged_float(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 invoker = ctx.gpr[4];
    const u32 value_argument = ctx.gpr[6];
    const u32 result = first_dispatch(rt, ctx, invoker, word(rt, ctx.gpr[5]));
    const Dispatch target = second_dispatch(rt, invoker, result);
    ctx.gpr[2] = target.v0;
    ctx.gpr[3] = target.v1;
    const GuestResult value = callf(rt, ctx, 0x08B8C5D4u, {value_argument});
    ctx.gpr[25] = target.function;
    ctx.fpr[12] = value.f0;
    tail_call(ctx, target.function, {target.pointer});
}
// The same dispatch, but the second step hands the stack temporary at sp+0 to a builder first and calls the target with
// (pointer, &temporary) from a real frame; v0 / v1 are the callee's.
void tagged_prepare(Runtime &rt, AllegrexContext &ctx, u32 builder, u32 frame_size) {
    GuestFrame frame(ctx, frame_size);
    const u32 invoker = ctx.gpr[4];
    const u32 value_argument = ctx.gpr[6];
    const u32 result = first_dispatch(rt, ctx, invoker, word(rt, ctx.gpr[5]));
    const Dispatch target = second_dispatch(rt, invoker, result);
    ctx.gpr[2] = target.v0;
    ctx.gpr[3] = target.v1;
    call(rt, ctx, builder, {frame.at(0u), value_argument});
    callf(rt, ctx, target.function, {target.pointer, frame.at(0u)});
}


// -------------------------------------------------------------------------------------------------------------------------
// a0's field at +0x14 divided by a virtual getter's answer (a3 -> word -> object, slot `vtable_offset`, queried twice and
// null-guarded), mflo on a `divu`, the quotient built into a stack temporary, copied to a1 unless a1 already is that slot, and
// released. v0 is the release's answer.
enum class Dividend { UnsignedHalf, UnsignedByte };
void divide_through_quotient(Runtime &rt, AllegrexContext &ctx, u32 vtable_offset, u32 guard_text, Dividend kind) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    u32 holder = word(rt, ctx.gpr[7]);
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {guard_text});
    call_slot(rt, ctx, holder, vtable_offset, {holder});
    holder = word(rt, ctx.gpr[7]);
    const u32 dividend = kind == Dividend::UnsignedHalf ? load16(rt, self + 0x14u) : load8(rt, self + 0x14u);
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {guard_text});
    const u32 divisor = call_slot(rt, ctx, holder, vtable_offset, {holder}).v0;
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0u), unsigned_quotient(dividend, divisor)});
    if (out != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// -------------------------------------------------------------------------------------------------------------------------
// 0x08ACBDF0 / 0x08ACBEB0 (a0 = the object, a1 = a name, a2 = unused): a standard-exception-shaped constructor - vtable
// 0x08CDB798, the flag as a bool at +4, 0x08B60DB8(this, 0), vtable 0x08CDB930, then the name is looked up twice
// (0x08B35FD8 with 0x08CB57E4 and 0x08CB57E8) and, when both hit, 0x08B61B90(&temporary, name, 0), 0x08B60DB8(this, temporary)
// and 0x08B61BC8(&temporary) - whose answer is v0.
void exception_constructor(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 name = ctx.gpr[5];
    put(rt, self + 4u, ctx.gpr[6] != 0u ? 1u : 0u);
    put(rt, self, 0x08CDB798u);
    put(rt, self + 8u, 0u);
    call(rt, ctx, 0x08B60DB8u, {self, 0u});
    put(rt, self, 0x08CDB930u);
    if (call(rt, ctx, 0x08B35FD8u, {name, 0x08CB57E4u}) == 0u) return;
    if (call(rt, ctx, 0x08B35FD8u, {name, 0x08CB57E8u}) == 0u) return;
    call(rt, ctx, 0x08B61B90u, {frame.at(0u), name, 0u});
    call(rt, ctx, 0x08B60DB8u, {self, word(rt, frame.at(0u))});
    ctx.gpr[2] = call(rt, ctx, 0x08B61BC8u, {frame.at(0u)});
}

// 0x08ACBDF0 / 0x08ACBEB0 (a0 = self, a1 = the request text): take a global lock (0x08D69170); when the lock refuses, the
// second attempt is 0x08B327AC(lock, 2) and a refusal answers 0. Then 0x08ACB910(self, &descriptor) - a refusal answers 0 -,
// build the stack request (+0xC = the mode, +0 = 0, +4 = 0, +8 = 0, +0x3C = the mode, +0x40 = the request) with 0x08B7C830
// for a non-null text, and answer 0x08ACBC78(self, &descriptor).
void copy_pair(Runtime &rt, AllegrexContext &ctx, u32 mode) {
    GuestFrame frame(ctx, 0x70u);
    const u32 self = ctx.gpr[4];
    const u32 text = ctx.gpr[5];
    const u32 descriptor = frame.at(0xCu);
    if (call(rt, ctx, 0x08B31990u, {0x08D69170u}) == 0u) {
        if (call(rt, ctx, 0x08B327ACu, {0x08D69170u, 2u}) == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
    }
    if (call(rt, ctx, 0x08ACB910u, {self, descriptor}) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    put(rt, frame.at(0x3Cu), mode);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), 0u);
    if (text != 0u) call(rt, ctx, 0x08B7C830u, {frame.at(0u), text, 8u});
    put(rt, frame.at(0x40u), frame.at(0u));
    ctx.gpr[2] = call(rt, ctx, 0x08ACBC78u, {self, descriptor});
}

// -------------------------------------------------------------------------------------------------------------------------
// 0x088756F0 (a0 = a pointer to the owner, a1 = a name, a2 = a qualifier): a name whose first byte is zero counts as empty; an
// empty or absent qualifier makes the caller pass 0 and takes the owner's default through 0x0886B2F4(owner). Then a present
// name is matched with 0x0886A950(found, name); on a hit (or without a name) the tail call 0x0886B9A4(owner, name, qualifier)
// does the work, and when nothing matched v0 is the found pointer.
void func_088756F0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    u32 name = ctx.gpr[5];
    u32 qualifier = ctx.gpr[6];
    if (name != 0u && load8(rt, name) == 0u) name = 0u;
    u32 found;
    if (qualifier == 0u || load8(rt, qualifier) == 0u) {
        if (qualifier != 0u) qualifier = 0u;
        found = call(rt, ctx, 0x0886B2F4u, {word(rt, ctx.gpr[4])});
    } else {
        found = 0u;
    }
    if (name != 0u) {
        if (found == 0u) {
            tail_call(ctx, 0x0886B9A4u, {word(rt, ctx.gpr[4]), name, qualifier});
            return;
        }
        if (call(rt, ctx, 0x0886A950u, {found, name}) == 0u) {
            tail_call(ctx, 0x0886B9A4u, {word(rt, ctx.gpr[4]), name, qualifier});
            return;
        }
    }
    if (found != 0u) {
        ctx.gpr[2] = found;
        return;
    }
    tail_call(ctx, 0x0886B9A4u, {word(rt, ctx.gpr[4]), name, qualifier});
}

// 0x08877724 / 0x088778A4 (a0 = a factory; a1 unused): build a temporary key from 0x08AB85F0 + 0x08AB856C, store it on the
// factory with 0x088755B4(factory, key), read the key again, ask 0x088757B0(factory, 0x08CA0074) and, when that exists, hand
// (found, key, found) to `install`; then release the temporary: 0x08B60804(holder - 4, -1) and, unless the block is the shared
// empty header or the count is positive, 0x08B93554(holder - 0xC, &temporary).
void key_lookup(Runtime &rt, AllegrexContext &ctx, u32 install) {
    GuestFrame frame(ctx, 0x30u);
    const u32 factory = ctx.gpr[4];
    const u32 slot = frame.at(4u);
    call(rt, ctx, 0x08AB85F0u, {slot});
    const u32 first_key = call(rt, ctx, 0x08AB856Cu, {slot});
    call(rt, ctx, 0x088755B4u, {factory, first_key});
    const u32 key = call(rt, ctx, 0x08AB856Cu, {slot});
    const u32 found = call(rt, ctx, 0x088757B0u, {factory, 0x08CA0074u});
    if (found != 0u) call(rt, ctx, install, {found, key, found});
    const u32 holder = word(rt, slot);
    const u32 block = holder - 0xCu;
    if (block != 0x08D75298u) {
        const u32 status = call(rt, ctx, 0x08B60804u, {holder - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(status) <= 0) call(rt, ctx, 0x08B93554u, {block, frame.at(0u)});
    }
}

// 0x08975F1C (a0 = self, a1 = an object): fill a request at sp+0xC..sp+0x18 (0x08D74FD0+0xC, -1, 0x08CCDA08, and the output
// slot at sp+4) and hand it to the object's virtual at +8; then release the first temporary (0x08B60804(holder - 4, -1) and,
// unless the block is 0x08D74FD0, 0x08B8542C(holder - 0xC, sp)), re-stamp the request and call 0x08974698(self, &output).

// 0x08A514DC (a0 = the object): mark +0x5C, 0x08B28C74(a0+0x30), 0x08B2E224 and 0x08B2E28C on the +0x2C owner, release the
// +0x28, +0xC and +0x10 blocks, take the global lock, release and clear the +0 and +4 blocks, and tail-call the unlock with
// 0x08CF6D34.

// 0x08C5518C (a0 = the destination, a1 = the source record, a2 = an argument): copy-constructor with vtable-relative offsets -
// the source's +0, +4 and +0xC objects hold their destination offsets at -0xC, +4 is zeroed, then the source's +0, +8, +0x10,
// +0x14 and +0x18 words are stored through those offsets (the source's +0x10 at the destination's +8), and
// 0x08C54A7C(destination + word(word(destination) - 0xC), argument) finishes.

// 0x088212F8 (a0 and a1 = two keys): build each key in its own stack slot (0x088547C4 then 0x08854678, released with
// 0x08A5B9EC), turn both into sortable values with 0x088A7608 and answer the signed "first before second" (`slt`).

// 0x0884B9D0 (a0 = a factory): 0x08847008(&temporary), 0x08846E50(temporary), release it, 0x088D47EC() as the size,
// 0x08B2B4D8(0x10, size) as the block, 0x088D51BC(first, block), 0x08A44D9C(&temporary, block, size, 1), then copy the
// temporary to the factory and release it.

// 0x088E58DC (a0 = a pair of object slots): 0x08B0979C, 0x08B09908 on its answer, then for each of the two objects (a0[0],
// a0[1]): when it exists and is not marked at +0x521 and its virtual at +8 answers non-zero, 0x088ED560(object),
// 0x088ED6F4(object, 0) and mark +0x521 = 1, +0x50C = 1. A marked object or a failing virtual goes to 0x088E57CC(self), which
// answers 0. v0 = 1 after both.
void func_088E58DC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08B0979Cu, {self});
    call(rt, ctx, 0x08B09908u, {ctx.gpr[2]});
    for (u32 index = 0; index != 2u; ++index) {
        const u32 object = word(rt, self + index * 4u);
        if (object == 0u) continue;
        if (load8(rt, object + 0x521u) != 0u) {
            call(rt, ctx, 0x088E57CCu, {self});
            ctx.gpr[2] = 0u;
            return;
        }
        if (call_slot(rt, ctx, object, 8u, {object}).v0 == 0u) {
            call(rt, ctx, 0x088E57CCu, {self});
            ctx.gpr[2] = 0u;
            return;
        }
        call(rt, ctx, 0x088ED560u, {object});
        call(rt, ctx, 0x088ED6F4u, {object, 0u});
        put8(rt, object + 0x521u, 1u);
        put(rt, object + 0x50Cu, 1u);
    }
    ctx.gpr[2] = 1u;
}

// 0x088EBBF8 (a0 = self, a1 = a flag byte): the virtual at +0x9C of self[0x538] must answer non-zero; then 0x08B08AC0(self[0xA8])
// whose vtable slot +0x2C is the function, 0x088D4808() as the fourth argument, the call with (device, argument, answer, fourth,
// flag) in a0-a3 and t0; a non-zero answer clears self's +0x574 and +0x560..+0x570 and makes v0 1, else 0.

} // namespace
} // namespace new_batch_main_950
} // namespace gt::game

#define NEW950(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_950::name, gt::ReturnKind::kind)
NEW950(0x088756F0u, func_088756F0, Word);
NEW950(0x088E58DCu, func_088E58DC, Word);
