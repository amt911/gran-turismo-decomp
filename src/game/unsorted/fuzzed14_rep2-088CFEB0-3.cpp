// Main-session batch 560: functions no gate could reach with useful inputs, drafted with tools.disasm and the input shapes in
// /tmp/claude-1000/shapes_main560.txt. Drafts only: the gate decides.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_560_f14 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
GuestResult callf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                  std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// s0-s7 (s8 = fp is gpr[30]) as the prologue stores them.
struct SavedS {
    AllegrexContext &ctx;
    u32 regs[8];
    explicit SavedS(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0; i < 8u; ++i) regs[i] = c.gpr[16u + i];
    }
    ~SavedS() {
        for (unsigned i = 0; i < 8u; ++i) ctx.gpr[16u + i] = regs[i];
    }
    SavedS(const SavedS &) = delete;
    SavedS &operator=(const SavedS &) = delete;
};

// $f20..$f22 as the prologue stores them through swc1.
struct SavedF {
    AllegrexContext &ctx;
    unsigned first;
    unsigned last;
    float values[4];
    SavedF(AllegrexContext &c, unsigned from, unsigned to) : ctx(c), first(from), last(to) {
        for (unsigned i = from; i <= to; ++i) values[i - from] = c.fpr[i];
    }
    ~SavedF() {
        for (unsigned i = first; i <= last; ++i) ctx.fpr[i] = values[i - first];
    }
    SavedF(const SavedF &) = delete;
    SavedF &operator=(const SavedF &) = delete;
};

// The asm's `ll`/`sc` decrement: the pair retries until the store lands, so the effect is one read-modify-write and the caller
// only keeps the value read first.
u32 decrement_word(Runtime &rt, u32 address) {
    const u32 before = word(rt, address);
    put(rt, address, before - 1u);
    return before;
}

// 0x088EC61C (self = a0, argument = a1, state = a2): claims the guard word at state + 0x4E8 (0 becomes 2 through the ll/sc pair;
// 4 is somebody else's claim, anything else sleeps 0x1F4 and looks again), asks the object at state + 0x538 through its virtual
// +0x74 with `argument`, and clears that answer's word +4 in the four 0x28-byte records starting at state + 0x4EC (the two words at
// +0x4EC / +0x4F0 bound the walk, which steps by one modulo 4). When the answer's first signed byte is 0..3, the callback at
// state + 0xB8 runs with (byte, word state + 0xBC), then under the lock state + 0xC4 (08B344E0 / 08B3457C) the halfword at
// state->+0x11C + byte * 2 becomes -1 and the byte at +0x1A of that table 0 (in the unlock's delay slot); 088EEE98(state->+0x118,
// byte) answers a pointer whose word is cleared. The guard returns to 0 when it held 2. v0 = 1 on every path.

// 0x08990D6C (self = a0, other = a1): 08990A1C(self) (its answer is the count kept in s4, moved there in 089AD4B8's delay slot),
// 089AD4B8(other), 08983F74(self + 0x130, other); then the signed bytes at self + 0x428 + cursor, cursor walking from self + 0x220
// to self + 0x224 through 0898D9E8(self, &cursor, 0x80, 1), are summed (each added before its call) into self + 0x4A8. The frame
// float that 0896A35C(self, 0, 0, 0, &frame) fills, divided by ((float 0x08CF68E8->+0x68) + 14) * (that float's +0x24), is
// truncated into self + 0x4AC (stored in the second 0896A35C's delay slot) and the same factor times that stored value (read back
// with cvt.s.w, i.e. as the integer its bit pattern is) is taken off a *fresh* frame float into self + 0x4B0. Mode self + 0x4B4: 0
// calls 0898DDB8(self); 1 adds (float)s4 to self + 0x4B8 (and s4 to self + 0x4BC unless the byte self + 0x4C0 is zero), refills the
// frame and passes its float in f12 to 0898DC1C(self). 08983440(self + 0x130) and 089A8EB0(other) finish.

// 0x08A819B4 (self = a0, list = a1): the node at *a1 is asked through its virtual 0xA8, its answer left at sp+8. 0898D9E8-style
// walk: while that answer is not null (08A5BB7C(0x08CB1604) when it is), its holder at +0x14 is asked through virtual 8; a null
// answer ends the walk, otherwise virtual 0xC runs, 08A76ABC builds sp+0xC from holder + 4, that object's virtual 0x84 fills sp+4
// (mode 0), 08A818A0(self, sp+4) fills sp+0x10 and, when sp+0x10 is not null, virtual 0x84 runs again (mode 1) and the self virtual
// 0xA0 does with (sp+0x10, sp). The temporaries sp, sp+4, sp+0x10 and sp+0xC are released with 08A5B9EC in that order. v0 = the
// release of sp+8.

// 0x08880BAC (self = a0): releases the objects at self + 4 and self + 8 through their virtual 0x2C (each field cleared), runs
// 08880874(self), releases the shared object at self + 0x34 (count at +4, then +8, each through the ll/sc decrement: the last one
// runs virtual 8 and then virtual 0xC), stores the vtable word 0x08CBF368 at self + 0x20 and does the same for the object at
// self + 0x18. The object at self + 0x10 then loses one use; on the last one its virtual 8 runs, its +8 count goes down and on the
// last one again the function ends in a jump to its virtual 0xC with a0 = the object. v0 is the vtable word 0x08CBF368 when the
// object at +0x18 was null, 1 where a decrement stopped the walk, and the last virtual's answer where it ran to the end.

// 0x08A386E8 (out = a0, source = a1, mode = a2, argument = a3): mode below 2 builds one value from 08A38038(sp, source) and
// interpolates (0.0, 1.0) through 08B1EFBC(object + 0x14, ...); 2 and up builds two through 08A87CD8(sp+0x14 / sp+0x10, argument /
// argument + 4), reads each object's virtual 0x54 (into f21 and f20) and interpolates those. 08A87EEC(sp+0xC or sp+4, f12 = the
// answer) makes the result, which 08A5BAD8 assigns to `out` unless it is the temporary itself; the temporaries are released with
// 08A5B9EC. v0 = the last release's.

// 0x089C9F24 (self = a0, holder = a1, second = a2, flag = a3's low byte): builds the temporaries at sp+4 (08B85EB8(sp+4,
// 0x08CA6680, sp+2)) and sp+8 (089C8818(sp+8, second, sp+4)), releases sp+4 early (a word at 0x08D74FD0 marks a shared header: skip
// 08B60804/08B8542C) and takes the lock 08B2E05C (no arguments set -> a0 as the previous call left it). 089C843C(self), then when
// 089C9CE4(sp+8, holder) accepts the pair: 08A7CE50(self->+0x3C, holder), 089B47EC(holder->[0], sp+8) and the holder target's
// virtuals 0x12C and 0x130 (0x150 with (self) when the flag is set). 089C83A4(self), the lock again, sp+8 released the same way with
// sp+0 as the flag's address. v0 = 1 when the pair was accepted, 0 otherwise, set before the last release so it survives it.

// 0x08830554 (out = a0, second = a1, count = a2, source = a3): 088297A8(sp+8, second) builds the temporary that 088294D0 turns
// into the container kept in s5 (08A5B9EC releases it); with a positive count the source's virtual 0x30 gives the stride in s7. The
// container is walked with 0885EC1C/0885EC28 and each non-null element appended: 08A98C1C(sp+0x10, 2), 08A85B1C(sp+4, index) into
// the element's +0x14 (assigned unless it is sp+4), 08857EE4(sp, element, stride) into its +0x18 (ditto), and the object at sp+0xC
// walks its +0x14 node's word +4 towards word +8 (08A76ABC, or 08B8A03C when they already meet), the temporaries released in
// between. The last temporary is assigned to `out` unless it is the temporary itself. v0 = the last release's.

// 0x088E4168 (self = a0, area = a1, a 0x200-byte block): the object at self->[0] is asked through its virtual 0x44 to fill sp; when
// it answers, 088EF438(self->[0]->+0xAC, 0x34, word sp, 0) and then, for the signed bytes at sp+4 .. sp+7, the parameters 0x35..0x38
// with (byte, byte >> 31) in (a2, a3). The block is cleared (08B36018(start, 0, 0x200)) and virtual 0x48(object, start, -1) gives a
// count; a positive one formats each 0x10-byte record's words 0 / +4 / +8 / +0xC into area, area + 0x100 and area + 0x200 like
// 08B37640(area + 08B35F60(area), 0x08CA0AB8, word, word). Each of the three strings is terminated in the next length call's delay
// slot and handed over as 0x2B / 0x2C / 0x2D through 088EF430. v0 = the last call's.

// 0x088CFEB0 (self = a0, source = a1): 088DA788(self->[0], self->+0x10) answers the vector kept in s4; 088FE518(self->+0x0C)
// answers the state 088FAB84 (then 088FAC80) turn the source's virtual 0x38 into a vector at sp+0x28 / sp+0 with f12 = s4's first
// float, 088D390C(task = self->[0]->+0x61C, sp+0x10, sp+0x1C, 6) with (that float, 0.0), and the last 088FAC80(sp+8, state,
// sp+0x10) lands in self + 0x14C (sp+8) and self + 0x148 (sp+0). self->[0]->+0x14C, when set, gives +0x40 a node whose virtual
// 0x1C(self->+0x10) answer's own virtual 0x1C leaves the float in self + 0x150. The source's virtual 0x3C gives an object whose
// +4 float minus its virtual 0x18's answer goes through 088D2DE0(task) into self + 0x140 as a magnitude, the virtual 0x18 answer
// itself into self + 0x144 (in the 088FE518 delay slot). 088FB100(state, 0) with (s4->+0x0C, self + 0x158) gives self + 0x154
// (floored at 0), and self + 0x158 takes s4->+0x0C. v0 = 088FB100's answer, f0 = s4->+0x0C.
void func_088CFEB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    SavedS saved(ctx);
    GuestFrame frame(ctx, 0x90u);
    SavedF saved_f(ctx, 20u, 22u);
    ctx.fpr[22] = 0.0f;
    // 0x088CFEB8: $v0 = -1, kept (not just stored) until the first call's answer replaces it, so a callee that leaves
    // $v0 alone hands -1 back to the caller; the word at sp+0x5C is that same $v0.
    ctx.gpr[2] = 0xFFFFFFFFu;
    put(rt, frame.at(0x5Cu), ctx.gpr[2]);
    put(rt, frame.at(0x58u), 0u);
    // Every `jal` leaves $v0, $v1 and $f0 as the callee left them, and a callee may leave any of the three alone (a
    // `jr $ra` stub): each call below is written through callf (no float argument, the repo's call_setf(..., {})) so the
    // three registers carry the callee's answer, not the value the previous call left.
    const u32 first = callf(rt, ctx, 0x088DA788u, {word(rt, self), word(rt, self + 0x10u)}, {}).v0;
    const u32 task = word(rt, word(rt, self) + 0x61Cu);
    u32 state = callf(rt, ctx, 0x088FE518u, {word(rt, self + 0x0Cu)}, {}).v0;
    u32 table = word(rt, source);
    u32 target = word(rt, table + 0x38u);
    const u32 first_key = call_indirect(rt, ctx, target, {source});
    callf(rt, ctx, 0x088FAB84u, {state, frame.at(0x28u), first_key}, {});
    state = callf(rt, ctx, 0x088FE518u, {word(rt, self + 0x0Cu)}, {}).v0;
    table = word(rt, source);
    target = word(rt, table + 0x38u);
    const u32 second_key = call_indirect(rt, ctx, target, {source});
    callf(rt, ctx, 0x088FAC80u, {frame.at(0u), state, second_key}, {float_at(rt, first)});
    callf(rt, ctx, 0x088D390Cu, {task, frame.at(0x10u), frame.at(0x1Cu), 6u},
          {float_at(rt, first), ctx.fpr[22]});
    state = callf(rt, ctx, 0x088FE518u, {word(rt, self + 0x0Cu)}, {}).v0;
    callf(rt, ctx, 0x088FAC80u, {frame.at(8u), state, frame.at(0x10u)}, {float_at(rt, first)});
    const float moved = float_at(rt, frame.at(8u));
    const float start = float_at(rt, frame.at(0u));
    const u32 owner = word(rt, self);
    put_float(rt, self + 0x14Cu, moved);
    put_float(rt, self + 0x148u, start);
    const u32 holder = word(rt, owner + 0x14Cu);
    if (holder != 0u) {
        const u32 node = word(rt, holder + 0x40u);
        if (node != 0u) {
            const u32 next = call_indirect(rt, ctx, word(rt, word(rt, node) + 0x1Cu), {node, word(rt, self + 0x10u)});
            if (next != 0u) {
                call_indirect(rt, ctx, word(rt, word(rt, next) + 0x1Cu), {next});
                put_float(rt, self + 0x150u, ctx.fpr[0]);
            }
        }
    }
    table = word(rt, source);
    target = word(rt, table + 0x3Cu);
    const u32 previous_object = call_indirect(rt, ctx, target, {source});
    const float previous = float_at(rt, previous_object + 4u);
    table = word(rt, source);
    target = word(rt, table + 0x18u);
    call_indirect(rt, ctx, target, {source});
    const float current = ctx.fpr[0];
    callf(rt, ctx, 0x088D2DE0u, {task}, {previous - current});
    const float distance = ctx.fpr[0];
    put_float(rt, self + 0x140u, distance);
    if (distance < 0.0f) put_float(rt, self + 0x140u, -distance);
    put_float(rt, self + 0x144u, current);
    state = callf(rt, ctx, 0x088FE518u, {word(rt, self + 0x0Cu)}, {}).v0;
    callf(rt, ctx, 0x088FB100u, {state, 0u}, {float_at(rt, first + 0xCu), float_at(rt, self + 0x158u)});
    const float height = ctx.fpr[0];
    put_float(rt, self + 0x154u, height);
    if (height < 0.0f) put_float(rt, self + 0x154u, ctx.fpr[22]);
    ctx.fpr[0] = float_at(rt, first + 0xCu);
    put_float(rt, self + 0x158u, ctx.fpr[0]);
}

// 0x0884C244 (self = a0, holder = a1): *holder (08A5BB7C(0x08C9CB80) when null) is asked through its virtual 0x9C with a template
// at sp+8 (08A69B3C) and the object 08A5BC20(0x18, 4) / 08A76ACC made (its vtable 0x08CB6B88, 08A6972C(created + 0x14, template),
// 08A76AB4(sp+0x14, &created), 08A69D68(template)), the answer landing at sp+0x18. Its virtual 0x3C must equal 088D47E4()'s;
// otherwise only sp+0x18 is released. When it does, the same construction runs again at sp+0 (template 0x08C9D054, answer sp+0x1C),
// then 08846E50(self) answers the object whose virtual 0xDC(object, 0) goes to 088D5588(answer, value). v0 = the last release's.

// 0x0885CCDC (owner = a0, index = a1, second = a2, third = a3, payload = t0): under the lock owner + 8 (08B344E0 / 08B3457C) the
// record owner->[index] is claimed: word +0x1C of the index slot is -1, so the used count at owner->+4 (below 4) picks the free
// record at owner->[0] + used * 392, 0885D480(record, 0x08C9F574) and 0885DB04(record) initialise it and the count grows by one;
// the slot stores the index either way. A -1 index answers 0. The record's word +0x1C, when not -1, goes through 08861C2C(owner+4,
// index, 0) and waits for state 3 (0885E4C4, 0x2710 per try, at most 0x15 sleeps). 0888EBE0(second, 0) and 0888EBF4(second, 0, 0)
// must both answer, then 0885DB58(record, first, second answer) and 08862150(owner+4, index) must too; a second wait for state 3
// (0x3E9 tries) ends with 0885E68C(owner+4, index, third, payload). v0 = 1 when the record was taken, 0 otherwise.

// 0x08850958 (out = a0, ignored = a1, - = a2, holder = a3): the object at *holder (08A5BB7C(0x08C9D394) when null) answers its
// virtual 0x3C into s5, and the eleven objects at word(word(sp+8) + 0x14) + 0 / +4 / ... / +0x28 (same assert) answer theirs into
// the halfwords at sp+0x1A .. sp+0x2E, the word at sp+0x18 starting at 0. 08949730(s5, sp+0x18, sp+0x30, sp+0x48) splits them; then
// 08A98C1C(sp+0xC, 0xC) and 08A98C1C(sp+0x10, 0xC) make two containers and, for each of the eleven, 08A85B1C(sp+4, half sp+0x32 + i)
// goes into the first container's +0x14 + 2 * i and 08A85B1C(sp, half sp+0x4A + i) into the second's (assigned only when the target
// is not the temporary, each temporary released). 08A98C1C(sp+0x14, 2) makes the result, which takes the first container's +0x14
// (then +4 more for the second's) and is assigned to `out` unless it is the temporary; the temporaries are released. v0 = the last
// release's.

} // namespace
} // namespace new_batch_main_560_f14
} // namespace gt::game

#define NEW560(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_560_f14::name, gt::ReturnKind::kind)
NEW560(0x088CFEB0u, func_088CFEB0, Word);
