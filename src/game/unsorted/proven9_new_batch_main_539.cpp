// New batch, main session 539: functions whose old drafts were never verified because the gate could not give them
// useful inputs; the shared bodies below are re-read against `tools.disasm` and the input shapes sketched in
// /tmp/claude-1000/shapes_main539.txt. Structured C: named locals, G[n] only at the call boundary, v0 as the asm.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_539_p9 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The same, keeping v1 (a caller that passes the callee's v1 on reads it after the jal), f0 and a1.
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// A `lw v0, slot(vtable); jalr v0` call, keeping v1 / f0 / a1 as well.
GuestResult call_indirect_result(Runtime &rt, AllegrexContext &ctx, u32 target,
                                 std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// The same with float arguments ($f12-$f15 in order).
GuestResult call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                        std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// `sra` (arithmetic) as the asm spells it; >> on an unsigned local would be a logical shift.
u32 sra(u32 value, unsigned bits) { return static_cast<u32>(static_cast<s32>(value) >> bits); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// 0x08A22090 (a0, a1, a2 = a count, a3 = pointer to two objects): a temporary at sp comes from 0x08A22050 and is
// destroyed; with a count of 2 or more the two objects' virtuals +0x54 (a float) and +0x30 run and 0x08AB87C0 gets the
// temporary's +0x14 with them.

// The shared body of 0x08A5E338 / 0x08A5E40C / 0x08A835B0 / 0x08A83684 / 0x08A8B410 (a0 = object, a1 = output, a3 =
// pointer to the list object): the list object's virtual at `virtual_offset` runs twice (a2 = the second call's v0 and a3
// its v1 go on), the middle call combines the object's +0x18/+0x1C with it, `last` builds the result at sp from the
// middle call's v0/v1, the result is assigned to a1 when a1 is not sp and destroyed.
void build_from_two_virtuals(Runtime &rt, AllegrexContext &ctx, u32 assert_string, u32 virtual_offset, u32 middle,
                             u32 last) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 source = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {assert_string});
    call_indirect_result(rt, ctx, word(rt, word(rt, object) + virtual_offset), {object});
    object = word(rt, source);
    const u32 first = word(rt, self + 0x18u);
    const u32 second = word(rt, self + 0x1Cu);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {assert_string});
    ctx.gpr[3] = word(rt, object);  // v1 = the vtable at the jalr: a method with no high word leaves it
    const GuestResult inner = call_indirect_result(rt, ctx, word(rt, word(rt, object) + virtual_offset), {object});
    const GuestResult middle_result = call_result(rt, ctx, middle, {first, second, inner.v0, inner.v1});
    // The final call's a1 is the middle callee's leftover: the asm never sets it again before the `jal`.
    call_result(rt, ctx, last, {frame.at(0u), middle_result.a1, middle_result.v0, middle_result.v1});
    if (out != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

void func_08A83684(Runtime &rt, AllegrexContext &ctx) {
    build_from_two_virtuals(rt, ctx, 0x08CB168Cu, 0x40u, 0x08B6FBA4u, 0x08A83160u);
}

// 0x08A78A4C (a0 = object, a1 = pointer to a source): the source's virtual +0x10 goes through 0x08B85EB8 at sp+4,
// 0x08A6D2D4 builds the result at sp+8 from it, the result is assigned to a0 when a0 is not sp+8, and the temporary at
// sp+4 drops its count.
void func_08A78A4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    const u32 source = word(rt, ctx.gpr[5]);
    if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
    const u32 value = call_indirect_result(rt, ctx, word(rt, word(rt, source) + 0x10u), {source}).v0;
    call(rt, ctx, 0x08B85EB8u, {frame.at(4u), value, frame.at(1u)});
    call(rt, ctx, 0x08A6D2D4u, {frame.at(8u), frame.at(4u)});
    if (self != frame.at(8u)) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, frame.at(8u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    const u32 temporary = word(rt, frame.at(4u));
    const u32 head = temporary - 0xCu;
    ctx.gpr[2] = 0x08D74FD0u;  // the shared static head's address also lands in v0 here
    if (head != 0x08D74FD0u) {
        const u32 remaining = call(rt, ctx, 0x08B60804u, {temporary - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(remaining) <= 0) call(rt, ctx, 0x08B8542Cu, {head, frame.at(0u)});
    }
}

// 0x08AB6E80 (a0, a1, a2 = pointer to a source): the source's virtual +0xC fills sp+4, 0x08AB6A50 turns it into the
// result at sp+8, which is assigned to a0 when a0 is not sp+8; both temporaries drop their counts. v0 = the last
// destroy's.
void func_08AB6E80(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    const u32 source = word(rt, ctx.gpr[6]);
    if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB419Cu});
    const GuestResult inner =
        call_indirect_result(rt, ctx, word(rt, word(rt, source) + 0xCu), {frame.at(4u), source});
    // a1 of the next two calls is the preceding callee's leftover (the asm never sets it again).
    const GuestResult middle = call_result(rt, ctx, 0x08AB6A50u, {frame.at(4u), inner.a1});
    call_result(rt, ctx, 0x08A83160u, {frame.at(8u), middle.a1, middle.v0, middle.v1});
    if (self != frame.at(8u)) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, frame.at(8u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    const u32 temporary = word(rt, frame.at(4u));
    const u32 head = temporary - 0xCu;
    ctx.gpr[2] = 0x08D74FD0u;  // the shared static head's address also lands in v0 here
    if (head != 0x08D74FD0u) {
        const u32 remaining = call(rt, ctx, 0x08B60804u, {temporary - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(remaining) <= 0) call(rt, ctx, 0x08B8542Cu, {head, frame.at(0u)});
    }
}

// 0x08C206DC (a0 = object, a1 = output): 0x08A98C1C fills sp from the object's +8, 0x08A6159C builds a list of that
// many entries, and the object at sp runs its virtual +0x88 once per entry; 0x08A61584 hands the list back and the
// temporary at sp is destroyed.

// 0x08C40088 (a0 = output, a1 = begin, a2 = end, a3 = a {table, size, kind} range): for every 0x20-byte element of
// [begin, end) the entry at table + size/2 runs (a word from a table of tables when size is odd) with the kind byte;
// the range header is copied to the output. v0 = a0.

// 0x08833D44 (a0 = output, a1): a temporary at sp+4 comes from 0x08A2DA98, 0x088297A8 turns a1 into sp, 0x088294D0 /
// 0x0885EDF8 reduce it, then the first temporary's +0x14 through 0x08A2D1B8 is combined by 0x088D9F2C; the value is
// assigned to a0 when it is not sp+4. Both temporaries are destroyed; v0 = the last destroy's.
void func_08833D44(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 arg1 = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08A2DA98u, {frame.at(4u)});
    call(rt, ctx, 0x088297A8u, {frame.at(0u), arg1});
    const u32 first = word(rt, frame.at(0u));
    if (first == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9A2F8u});
    const u32 reduced = call(rt, ctx, 0x088294D0u, {first});
    const u32 value = call(rt, ctx, 0x0885EDF8u, {reduced});
    const u32 second = word(rt, frame.at(4u));
    if (second == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9B464u});
    const u32 inner = call(rt, ctx, 0x08A2D1B8u, {second});
    const u32 result = call(rt, ctx, 0x088D9F2Cu, {value, inner});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    if (result != 0u && out != frame.at(4u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(4u))});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
}

// 0x0885D3A0 (a0 = object): destroys the two-element arrays at +0x158/+0x128, runs 0x088A7548 on +0x120, the
// two-element arrays at +0xE8/+0xB8 (when present and not empty) and +0x88/+0x58, and goes on in 0x088A7548 with
// +0x50.

// 0x08898570 (a0 = object, a1, a2, a3): 0x088F8D58 makes the base whose +0x20 0x08897470 fills from a3; with an object
// at +0x40 and a non-null a3, a kind of 1 runs 0x0889854C and 0x088970E0 / 0x088984E4, anything else the object's
// virtual +0x14 with a zeroed three-word record at sp.

// 0x08938188 (a0 = object, a1 = key): a binary search over the table at word(a0+4) (elements of 8 bytes, keys at +0x14)
// with 0x08938088 as the comparison; the found element's key answers, else -1. v0 = the key word or -1.

// 0x0897F474 (a0, a1, a2, a3 = pointer to a source): a temporary at sp+8 comes from 0x0897E844, the source's virtual
// +0xC fills sp+4, 0x0897F34C combines them, the head at sp+4 drops its count and the temporary is destroyed.

// 0x089C121C (a3 = pointer to a source): a temporary at sp+8 comes from 0x089BEE4C, the source's virtual +0xC fills
// sp+4, 0x08B855E0 turns it into the target, the head at sp+4 drops its count and the temporary at sp+8 is destroyed.

// 0x08A52EC4 (a0 = output, a1, a2 = a count, a3 = pointer to a source): with a positive count the source's virtual +0x3C
// gives a value (else -1), 0x08A52A18 fills sp, 0x08A52D3C builds the result at sp+4 from it, which is assigned to a0
// when a0 is not sp+4; both temporaries are destroyed. v0 = the last destroy's.

// 0x08A5EEA4 (a0 = object with a 64-bit value at +0x18/+0x1C, a1 = output, a3 = pointer to a source): the source's
// virtual +0x50 is the shift amount, the value is shifted left into (low, high), 0x08B6EE4C runs, and 0x08A5DEE8 builds
// the result at sp, which is assigned to a1 when a1 is not sp and destroyed. v0 = the destroy's.

// 0x08ACC504 (a0 = object): under the 0x08B34888 lock, 0x08C7B1C8 gives a state; a set byte at +0x8C with a state
// outside 1..4 makes 0x08C7B170 create the object at +0x98 (recorded at +0x90, +0x8D set when it failed), otherwise
// state 2/3 run 0x08C7B1B8(1) / 0x08C7B1A0 and state 0 with +0x8D set hands the value at +0x2D8 to +0x94 and
// 0x08B34CA0; state 0 with +0x8D clear returns 0 without releasing. The object's +0x60 goes on to 0x08B34B24.

// 0x08ACE4F4 (a0 = object): stores the vtable 0x08CD6B28 at +0 and runs the teardown of the sub-object ranges
// (+0x4A0/+0x474/+0x448/+0x420, +0x3B8/+0x38C/+0x360/+0x334) unless they are empty, then +0x164/+0x40; the rest goes on
// in 0x08B64654.

// 0x08AEE608: waits until 0x08C7B118's bit 0x20 is set, answering 1 then (naming the assert sites at 0x08C924C4 /
// 0x08C924D4 with the flag at 0x08CDFB3C), and answers 0 when 0x08AD9E64 says so in between; 0x08C7A988 waits 0xC350.

// 0x08B0E784 (a0 = object, a1 = a flag byte): under the 0x08B34888 lock, every node of the list at +0xFC has its
// object's virtual +0xC called with the flag; with an empty list and a set flag the object's own virtual +0x24 runs with
// the byte at +0x68 cleared. When that byte was set the work goes on in 0x08B0DEB0.

// 0x08B1916C (a0 = object, a1 = a begin, a2 = an end or 0): 0x08B19154 seeds a walk at sp; every node's string at +8
// is compared byte for byte with [a1, a2) (or, with a2 == 0, checked by 0x08B35FD8), the node answers the address when
// it matches and 0x08B18CEC moves to the next node. v0 = the node or 0.

// 0x08B94DF8 (a0 = tree with the root at +8 and its end node at +0xC, a1 = pointer to a key): a signed binary search on
// the key words at +0x10; an existing key answers its node, a new one is created by 0x08B94D30 (through 0x08B5F174
// when the walk lands on a node whose key is above the sought one) when the walk lands on the tree's end node. v0 =
// the node, new or found; the byte flag at sp+4 says whether one was created.

// 0x08BDB668 (a0 = element array, a1 = index, a2 = count; no frame of its own): the sift-down step of a heap over
// 8-byte elements whose key word is at +4: while the larger child (the right one, or the left on a signed key tie
// broken by an unsigned value compare) keeps being smaller than the count, it is copied down into the hole; the last
// element then fills the hole when the walk ended on the last index. The work goes on in 0x08BDB598.

// The shared body of 0x08BECB24 (frame 0x30) / 0x08C10B60 (frame 0x40): a0 = object, a2 = pointer to the base word,
// t0 = the source. 0x08AA2A30 runs on t0, `make` fills sp from t0+4, and the object's two size/pointer pairs at
// +0x14/+0x18 and +0x1C/+0x20 pick the two virtual calls (an odd size selects a word from a table of function-ish
// entries); the second call gets the first call's v0 and the temporary at sp.
void two_temporary_lookup(Runtime &rt, AllegrexContext &ctx, u32 frame_bytes, u32 make) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[8];
    GuestFrame frame(ctx, frame_bytes);
    call(rt, ctx, 0x08AA2A30u, {argument});
    const u32 made = call(rt, ctx, make, {frame.at(0u), argument + 4u});
    const u32 base = word(rt, ctx.gpr[6]);
    const u32 size1 = word(rt, self + 0x18u);
    const u32 inner1 = word(rt, self + 0x14u);
    const u32 at1 = base + sra(size1, 1);
    const u32 target1 = (size1 & 1u) != 0u ? word(rt, word(rt, at1) + inner1) : inner1;
    const u32 first = call(rt, ctx, target1, {at1, size1});
    const u32 size2 = word(rt, self + 0x20u);
    const u32 inner2 = word(rt, self + 0x1Cu);
    const u32 at2 = first + sra(size2, 1);
    const u32 target2 = (size2 & 1u) != 0u ? word(rt, word(rt, at2) + inner2) : inner2;
    call_indirect_result(rt, ctx, target2, {at2, made, frame.at(0u)});
}


} // namespace
} // namespace new_batch_main_539_p9
} // namespace gt::game

#define NEW539(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_539_p9::name, gt::ReturnKind::kind)
NEW539(0x08A78A4Cu, func_08A78A4C, Word);
NEW539(0x08A83684u, func_08A83684, Word);
NEW539(0x08AB6E80u, func_08AB6E80, Word);
NEW539(0x08833D44u, func_08833D44, Word);
