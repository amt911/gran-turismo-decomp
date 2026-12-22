// New batch, main session 540: functions nothing had taken, written as structured C by hand from `tools/disasm`.
// The 17 with an old draft (commit cdd0795, new_batch_main_17_p12.cpp) start from that draft with the differences the asm
// shows fixed: v1 as well as v0 on every exit, the `sb`/`lw` pair some of them return in v1, the frame popped before
// the tail call, and stores that the original does in a call's delay slot kept before the call.
// Draft only: the differential gate decides; the input shapes are in /tmp/claude-1000/shapes_main540.txt.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_540_p12 {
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

// The same, keeping v1 and f0 (a caller that reads the callee's f0 and passes it on reads it after the jal).
GuestResult call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                        std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// A `lw v0, slot(vtable); jalr v0` call: keeps v1 and f0 as well (a caller reads the callee's f0).
GuestResult call_indirect_result(Runtime &rt, AllegrexContext &ctx, u32 target,
                                 std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// `sra` (arithmetic) as the asm spells it; >> on an unsigned local would be a logical shift.
u32 sra(u32 value, unsigned bits) { return static_cast<u32>(static_cast<s32>(value) >> bits); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// The reference counts the original bumps with an `ll`/`sc` pair: a load, an add and a store, retried only when the
// store is lost to another thread (the single-threaded harness never contends). Answers the value before the add, which
// the original compares with 1 to find the last release.
u32 refcount_add(Runtime &rt, u32 address, s32 delta) {
    const u32 previous = word(rt, address);
    put(rt, address, previous + static_cast<u32>(delta));
    return previous;
}

// --- the two copy-and-append loops ---

// 0x08C2BC8C (a0 = tree with the root at +8 and its end node at +0xC, a1 = pointer to a key): a binary search on the
// unsigned key words at +0x10; an existing key answers its node, a new one is created by 0x08C2BB8C when the walk lands
// on the end node (or on a node whose key is below the new one). v0 = the node, v1 = the word at sp+4 holding the
// "created" byte at +4 (the original stores the byte and loads the word back).

// 0x08C4B284 (a0 = container with its end pointer at +4, a1 = destination, a2 = source): copies the range
// [a2, word(a0+4)) in 112-byte elements (each in 7 chunks of four words), appends through 0x08C4B274 and shrinks the
// container's size by the copied byte count with the low four bits cleared. v0 = a1, v1 = the new size.

// --- one output temporary, classified then built ---

// 0x0882E8B0 (a0 = output, a1): a temporary at sp+8 comes from 0x088297A8, 0x088294D0 / 0x0885E710 reduce it and
// 0x08917A98 classifies it; the answer picks the result at sp+4 (0) or sp (1), which 0x08A85B1C builds and which is
// assigned to a0 when it is not that temporary. v0 = the last destroy's.

// 0x08936ED0 (a0 = object): stores the vtable 0x08CC67B8 and runs the virtual +4 of the 44 pointers at +0x8C and +0x13C
// (four bytes apart), then of +0x1EC and +0x1F0; 0x08938FCC runs on +0x2D0 and the work goes on in 0x08938FCC(+0x1F4).

// 0x089C0EA8 (a0 = output, a1 passed through to the first calls unchanged, a3 unused): a temporary at sp+0xC comes from
// 0x089BEE4C, 0x089BFE58 builds sp+4 from it, 0x08A6D2D4 builds sp+8 from that, which is assigned to a0 when a0 is not
// sp+8; both temporaries are destroyed. a1 at the last release is sp+4 when a0 was sp+8, else the word at sp+8; at the
// final release it is -1 when the head was the constant, else sp. v0, v1 and f0 are the last destroy's.
void func_089C0EA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 incoming_a1 = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x089BEE4Cu, {frame.at(0xCu), incoming_a1});
    const u32 object = word(rt, frame.at(0xCu));
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA5EB4u, incoming_a1});
    call(rt, ctx, 0x089BFE58u, {frame.at(4u), object});
    call(rt, ctx, 0x08A6D2D4u, {frame.at(8u), frame.at(4u)});
    u32 release_arg = frame.at(4u);
    if (out != frame.at(8u)) {
        release_arg = word(rt, frame.at(8u));
        call(rt, ctx, 0x08A5BAD8u, {out, release_arg});
    }
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u), release_arg});
    const u32 temporary = word(rt, frame.at(4u));
    const u32 head = temporary - 0xCu;
    u32 last_arg = 0xFFFFFFFFu;
    if (head != 0x08D74FD0u) {
        const u32 remaining = call(rt, ctx, 0x08B60804u, {temporary - 4u, 0xFFFFFFFFu});
        last_arg = frame.at(0u);
        if (static_cast<s32>(remaining) <= 0) call(rt, ctx, 0x08B8542Cu, {head, frame.at(0u)});
    }
    call_floats(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu), last_arg}, {});
}
// func_089C0EA8 with other constants:
void func_089B3CE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 incoming_a1 = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x089B3840u, {frame.at(0x4u), incoming_a1});
    const u32 object = word(rt, frame.at(0x4u));
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA567Cu, incoming_a1});
    call(rt, ctx, 0x089B3560u, {frame.at(8u), object});
    call(rt, ctx, 0x08A6D2D4u, {frame.at(12u), frame.at(8u)});
    u32 release_arg = frame.at(8u);
    if (out != frame.at(12u)) {
        release_arg = word(rt, frame.at(12u));
        call(rt, ctx, 0x08A5BAD8u, {out, release_arg});
    }
    call(rt, ctx, 0x08A5B9ECu, {frame.at(12u), release_arg});
    const u32 temporary = word(rt, frame.at(8u));
    const u32 head = temporary - 0xCu;
    u32 last_arg = 0xFFFFFFFFu;
    if (head != 0x08D74FD0u) {
        const u32 remaining = call(rt, ctx, 0x08B60804u, {temporary - 4u, 0xFFFFFFFFu});
        last_arg = frame.at(0u);
        if (static_cast<s32>(remaining) <= 0) call(rt, ctx, 0x08B8542Cu, {head, frame.at(0u)});
    }
    call_floats(rt, ctx, 0x08A5B9ECu, {frame.at(0x4u), last_arg}, {});
}
void func_08A33FAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 incoming_a1 = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08A33604u, {frame.at(0x4u), incoming_a1});
    const u32 object = word(rt, frame.at(0x4u));
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CACCECu, incoming_a1});
    call(rt, ctx, 0x08A33850u, {frame.at(8u), object});
    call(rt, ctx, 0x08A6D2D4u, {frame.at(12u), frame.at(8u)});
    u32 release_arg = frame.at(8u);
    if (out != frame.at(12u)) {
        release_arg = word(rt, frame.at(12u));
        call(rt, ctx, 0x08A5BAD8u, {out, release_arg});
    }
    call(rt, ctx, 0x08A5B9ECu, {frame.at(12u), release_arg});
    const u32 temporary = word(rt, frame.at(8u));
    const u32 head = temporary - 0xCu;
    u32 last_arg = 0xFFFFFFFFu;
    if (head != 0x08D74FD0u) {
        const u32 remaining = call(rt, ctx, 0x08B60804u, {temporary - 4u, 0xFFFFFFFFu});
        last_arg = frame.at(0u);
        if (static_cast<s32>(remaining) <= 0) call(rt, ctx, 0x08B8542Cu, {head, frame.at(0u)});
    }
    call_floats(rt, ctx, 0x08A5B9ECu, {frame.at(0x4u), last_arg}, {});
}

// 0x089C1440 (a0 = object, a2 = a value): under the lock at a0+0x2B0, 0x08B85EB8 / 0x08B855E0 put the value into
// a0+0x230 (the temporary at sp+8 drops its count at sp+1), 0x089C5680 builds sp+4 from a0+0x22C, which is assigned to
// a0+0x264 when different, and the lock is released. v0 = the unlock's.

// --- one builder picked by a count, then a finish and two destroys ---

// The shared body of 0x089D0D4C / 0x089D0E28 / 0x089E9544 / 0x089E9620 / 0x089E96FC / 0x089E97D8 / 0x08A084D4
// (a0 = output, a2 = a count, a3 = pointer to a source): a temporary at sp+4 comes from `make`, its value (the initial
// one when the count is not positive, else the source's virtual +0x3C) goes through the site's own builder and
// `finish`, which fills sp; the result is assigned to a0 when a0 is not sp and both temporaries are destroyed.
// v0 = the last destroy's.
void build_through_count(Runtime &rt, AllegrexContext &ctx, u32 make, u32 assert_source, u32 assert_temp, u32 build,
                         u32 finish, u32 initial_value) {
    const u32 out = ctx.gpr[4];
    const u32 count = ctx.gpr[6];
    const u32 source = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, make, {frame.at(4u)});
    u32 value = initial_value;
    if (static_cast<s32>(count) > 0) {
        const u32 object = word(rt, source);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {assert_source});
        value = call_indirect_result(rt, ctx, word(rt, word(rt, object) + 0x3Cu), {object}).v0;
    }
    const u32 temporary = word(rt, frame.at(4u));
    if (temporary == 0u) call(rt, ctx, 0x08A5BB7Cu, {assert_temp});
    const u32 built = call(rt, ctx, build, {temporary, value});
    call(rt, ctx, finish, {frame.at(0u), built});
    if (out != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
}


// 0x08A06BF8 (a0 = object, a1 = pointer to a source): a 0x34-byte record at sp+4 (vtable 0x08CCE190, a static head,
// -1, four 1.0 floats and a pointer to sp+0x20) goes to the source's virtual +8; the head is released and 0x08A05490
// runs on the object with the record. v0 = that call's.

// 0x08A21928 (a0 = output, a2 = a count, a3 = pointer to a source): a temporary at sp+4 comes from 0x08A21818; with a
// positive count the source's virtual +0x54 (a float) lands at +0x1C of it, otherwise its own +0x1C float goes through
// 0x08A87EEC into sp. Both temporaries are destroyed; v0 = the last destroy's.

// 0x08A41F4C (a0 = output): a temporary at sp+4 comes from 0x08A40E90, 0x08B88F44 builds sp+8 from its +0x44, and
// 0x08A6D2D4 builds sp+0xC from that, which is assigned to a0 when a0 is not sp+0xC; all temporaries are destroyed.
// v0 = the last destroy's.

// 0x08AB3420 (a0 = output): a temporary at sp+8 comes from 0x08AB2D80, 0x08AB3330 builds sp+0xC from it, which
// 0x08A6D2D4 turns into sp+4 for a0 (when a0 is not sp+4); all three temporaries are destroyed. v0 = the last head
// call's result, or the head constant itself when there was nothing to release.

// --- predicates, refcounts and copies ---

// 0x08ACBACC (a0 = object): under the lock at a0+0xA8, 0x08C7B198's state with the byte at +0xA5 set and a state of
// 1..4 goes to 0x08C7B188 on +0x60 (a non-negative answer sets the byte at +0xA4); otherwise state 2 asks 0x08C7B1B0
// and states 3 or a negative answer ask 0x08C7B1E8, after whose success a zero state clears +0xA4 through 0x08B34CA0.
// The lock is always released by the tail call 0x08B34B24.

// 0x08BBE774 (a0 = container with its end pointer at +4, a1 = destination, a2 = source): copies the range
// [a2, word(a0+4)) in 16-byte elements through 0x08B957D8 (which takes the first word) plus the three words after it,
// appends through 0x08BBE6F0 and shrinks the container's size by the copied byte count with the low four bits cleared.
// v0 = a1, v1 = the new size.

// 0x08BCF9E4 (a0 = first, a1 = second, a2 = third, a3 = fourth, t0 = fifth, t1 = pointer to a pair of words): the pair
// is copied to sp (the word at +4, when not null, has its count at +4 bumped first) and 0x08961928 is called with
// a0-a3, t0, t1 = fifth and t2 = sp; the word at sp+4 then gives up a reference at +4 and, when that was the last, its
// virtual +8 and the count at +8 (its virtual +0xC when that was the last as well). v0 = the call's / the virtual's,
// or 1 when a count was not the last reference.

// 0x08BF48E4 (a0 = object, a2 = pointer to a source word, t0 = an argument of the two 0x08AA2A30 / 0x08AA2898 calls):
// the object's size/table pairs at +0x14/+0x18 and +0x1C/+0x20 select two indexed calls (an odd size selects a word from
// a table), the first with the source's word plus half the size, the second with the first's answer plus half the other
// size; the second goes on as a tail call with the second argument and the float the middle call left in f0.

// 0x08C0EBC0 (a0 = container with its end pointer at +4, a1 = destination, a2 = source): copies the range
// [a2, word(a0+4)) in 12-byte elements, each through 0x08C0E654 when destination and source differ, appends through
// 0x08C0DCF0 and shrinks the container's size by the copied byte count with the low two bits cleared.
// v0 = a1, v1 = the new size.

// 0x088187AC (a0 = output, a1 = a count, a2 = pointer to a source word): with a positive count the source's virtual
// +0x3C, less 5, is taken modulo 7 (the original's 0x92492493 magic division, then value - 7 * quotient) into the field
// 0x08A85B1C builds at sp+4; otherwise the constant 0x08CF6ED8 fills sp. The temporary is assigned to a0 when a0 is not
// it and destroyed. v0 = the last destroy's.

// 0x08879CB8 (a0 = object whose +0 is the owner): 0x08AB85F0 fills a temporary at sp+4, 0x08AB856C's answer goes
// through 0x08B77BFC and stands unless that temporary's +0xC is positive (then 0x0886B4E8 on the owner answers);
// 0x0886B080's object gets both as arguments through its virtual +8 (a0 = 0, a1 = the answer, a2 = a3 = 0) and
// 0x08875524(sp) -> 0x0887BEF4(->, 0) -> 0x0886BFC0(owner) follow; the temporary is released.
// v0 = the last call's.

// 0x089C10C8 (a0 = object): under the lock at a0+0x2B0, 0x089C15FC builds sp+8 from the constant 0x08CF6ED8, which is
// assigned to a0+0x264 when different; 0x08B85EB8 / 0x08B855E0 put the value 0x08C8CAE8 into a0+0x230 (the temporary
// at sp+4 drops its count at sp+1) and the lock is released. v0 = the unlock's.

// 0x089C5AD8 (a0 = object whose list head is at +0x54 and whose end node is +0x4C, a1 = pointer to a key): under the
// global lock 0x08CF4E98 the list is walked from the head; each node's +0x14 is asked through 0x089F0B0C (a hit answers
// 0x089F0B28 on it) and the walk goes on through 0x08B5F100 until the end node, which answers 0. v0 = the answer
// (0 when nothing matched); the unlock 0x08B3457C comes last.

// 0x08A14418 (a0 = object): marks +0x10C, initialises the block at +0xD8 (0x08B28C74) with +0x108 cleared, feeds
// +0x104 to 0x08B2E224 / 0x08B2E28C, gets a temporary at sp from 0x089C9C34 and its +0x1B4 through 0x089C4FD4,
// sets 0x08B1C47C up (no arguments), runs 0x08A1AA24 / 0x08AC0090 / 0x08AC00D8 on +0x18, the temporary object's
// virtual +0x128, 0x089C5E4C on it again and releases the temporary. v0 = the release.

} // namespace
} // namespace new_batch_main_540_p12
} // namespace gt::game

#define NEW540(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_540_p12::name, gt::ReturnKind::kind)
NEW540(0x089C0EA8u, func_089C0EA8, Word);
NEW540(0x089B3CE4u, func_089B3CE4, Word);
NEW540(0x08A33FACu, func_08A33FAC, Word);
