// New batch main 533: hand-written structured C from tools.disasm, drafted on top of the batch-11 drafts of
// b76bda0b48f11b126acf1ee106465526c55f269e (renamed namespace, two argument fixes: 088E6548's virtual call takes
// the object in a0, 08A8DAB4's growth call keeps its a2 = first + 0x20).
// Not gate-verified yet: these need synthetic shapes (taken from /tmp's shapes_main533.txt) because their cases were
// never reachable with useful inputs. Before registering: frame_audit, literal_check, sp_loads, arg_reads, the gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_533 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

s32 signed_of(u32 value) { return static_cast<s32>(value); }

// A guest call: the argument registers are set as the original sets them before the jal (a0-a3, t0-t3 in order) and
// afterwards v0 holds the result.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The same, keeping v1 / f0 (a 64-bit or float result) and the callee's a1, which the caller's next call can read.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : floats) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// `lw v1, 0(object); lw v0, slot(v1); jalr v0`, both registers set like the original sets them.
GuestResult call_virtual_keep(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments = {},
                              std::initializer_list<float> floats = {}) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_keep(rt, ctx, ctx.gpr[2], arguments, floats);
}
u32 call_virtual_at(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments = {}) {
    return call_virtual_keep(rt, ctx, object, slot, arguments).v0;
}

// Allegrex wsbw: the four bytes of a word reversed.
u32 wsbw(u32 value) { return __builtin_bswap32(value); }

inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// The dispatch pair of the value-object library: func_08A5BAD8(dst, object) assigns, func_08A5B9EC(object) destroys.
constexpr u32 kAssign = 0x08A5BAD8u;
constexpr u32 kDestroy = 0x08A5B9ECu;
constexpr u32 kReportNull = 0x08A5BB7Cu;  // (message): what the originals do with a null pointer
constexpr u32 kEmptyStringRep = 0x08D74FD0u;
constexpr u32 kStringRepDestroy = 0x08B8542Cu;

// The end of a function that built a value object at `temporary`: assigned to `target` (skipped when the target is
// that temporary itself), then the temporary is destroyed.
void keep_temporary(Runtime &rt, AllegrexContext &ctx, u32 target, u32 temporary) {
    if (target != temporary) call(rt, ctx, kAssign, {target, word(rt, temporary)});
    call(rt, ctx, kDestroy, {temporary});
}

// The release of a libstdc++ copy-on-write string cell: nothing when the rep `data - 0xC` is the shared empty cell
// `empty`, otherwise func_08B60804(data - 4, -1) steps its count and `dispose`(rep, frame) frees it when the old
// count was not positive.
void release_cell(Runtime &rt, AllegrexContext &ctx, u32 data, u32 flag, u32 empty, u32 dispose) {
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = data - 4u;  // the delay slot of the compare
    if (data - 0xCu == empty) return;
    const u32 references = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    ctx.gpr[4] = data - 0xCu;
    ctx.gpr[5] = flag;  // the delay slot of the branch
    if (signed_of(references) <= 0) call(rt, ctx, dispose, {data - 0xCu, flag});
}

// The same, but `produce` answers a 64-bit value (v0:v1) that becomes the temporary's: func_08A5DEE8(temp, -, a2:a3).
void value_from_pair(Runtime &rt, AllegrexContext &ctx, u32 build, u32 message, u32 unwrap, u32 produce) {
    const u32 target = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 temporary = frame.at(4u);
    call(rt, ctx, build, {temporary});
    u32 value = word(rt, temporary);
    ctx.gpr[4] = message;
    if (value == 0u) call(rt, ctx, kReportNull, {message});
    value = call(rt, ctx, unwrap, {value});
    call(rt, ctx, kDestroy, {temporary});
    const GuestResult produced = call_keep(rt, ctx, produce, {value});
    call(rt, ctx, 0x08A5DEE8u, {frame.at(0u), produced.a1, produced.v0, produced.v1});
    keep_temporary(rt, ctx, target, frame.at(0u));
}

// `produce` answers one word that is stored in the frame before `make` builds the value object from it.
void value_from_word(Runtime &rt, AllegrexContext &ctx, u32 build, u32 message, u32 unwrap, u32 make) {
    const u32 target = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    const u32 outer = frame.at(8u);
    const u32 inner = frame.at(4u);
    call(rt, ctx, build, {outer});
    u32 value = word(rt, outer);
    ctx.gpr[4] = message;
    if (value == 0u) call(rt, ctx, kReportNull, {message});
    value = call(rt, ctx, unwrap, {value});
    put(rt, frame.at(0u), value);
    call(rt, ctx, make, {inner, frame.at(0u)});
    keep_temporary(rt, ctx, target, inner);
    call(rt, ctx, kDestroy, {outer});
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08A997D0(range, compare): sorts the words of range's [+0x14, +0x18) with compare — func_08C2EF40(begin, end,
// merge_count, compare) then a tail jump to func_08C2E8F4(begin, end, compare). An empty range returns at once and
// leaves v0 alone. merge_count is 0 for one word, otherwise twice the number of halvings that reach one.

// 0x08AAE994(self): destructor-shaped. Stores the vtable 0x08CD5618 at +0, runs func_08C2ADCC from the three words at
// +0x3C, +0x40, +0x44 into the frame, frees the array those delimit (count = (word(+0x44) - word(+0x3C)) / 4 words,
// when the base is not null), releases the member pair around +0x24, then the plain members, then frees self (0x48
// bytes, alignment 4).

// 0x08B10DC4(self, other): runs the lock at self + 0x14, refills the two lists at self + 0x40 and self + 0x4C from
// other's list at +0x3C, flags other->+0xA4 = 1, unlocks other + 4, releases self + 0x64, then a tail jump to the
// unlock of self + 0x14.

// 0x08B3433C(out): zeroes out[0..0xC], asks func_08C7A820(0x08CB5504, 0x02425818, &{out+4, 0, 0, 0, 0}, 4, 0, 0)
// (with word(frame+0) pointing at frame+4) and, when it answers 0, copies frame +4, +8, +0x10, +0x14 into
// out +0, +4, +8, +0xC. v0 = the call's answer.

// 0x08BD3088(out, begin, end, record): out = {+0: record->+0, +4: record->+4, +8: record->+8}, one func_08AFA208 call
// per halfword in [begin, end) with (word(record->+4), record->+0, record->+8, halfword, record->+4); v0 = out.

// 0x08C799C4(self, source): makes self a copy of source: self->+0 = source->+0, and the two member object slots are
// copied at self + word(source->+X - 0xC) (X = 4 and 0); then func_08C771D4(self + 4) and
// func_08C54A7C(self + word(self->+0 - 0xC), self + 4).

// 0x0880B938(self): the interval is the word at 0x08CFFAAC's +0xF0 as a number times 1e-6, clamped to
// [1/60, 0.05]; takes the lock at self, passes it in f12 to func_08869444(self + 0x30), then a tail jump to the
// unlock func_08B3457C(self).

// 0x0882F708(target): a value object at frame +4 (word reported as 0x08C9A2F8 when null) gives func_088294D0, is
// destroyed, func_0885EBD0's 64-bit answer (and its a1) goes into func_08A5DEE8 at frame +0, which is assigned to the
// target and destroyed.

// 0x08833CAC(target): the same start, then func_0885EDF8 -> func_088DE9CC whose answer func_08A97A6C turns into the
// value object at frame +4 that the target receives (the first temporary is destroyed last).

// 0x0883916C(target): the value object at frame +4 (message 0x08C9BBF8) unwrapped, destroyed, and func_08931970's
// 64-bit answer goes into func_08A5DEE8 at frame +0.

// 0x08841D04, 0x08841D9C, 0x08841E34, 0x08841F80, 0x088420B0, 0x08842908 (target): one shape — the value object at
// frame +4 (message 0x08C9C584) unwrapped and destroyed, func_0888EB9C's member at `offset` byte-reversed (wsbw), which
// func_08A85B1C turns into the value object at frame +0 that the target receives.
void value_from_swapped_member(Runtime &rt, AllegrexContext &ctx, u32 offset) {
    const u32 target = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 temporary = frame.at(4u);
    call(rt, ctx, 0x088418B4u, {temporary});
    u32 value = word(rt, temporary);
    ctx.gpr[4] = 0x08C9C584u;
    if (value == 0u) call(rt, ctx, kReportNull, {0x08C9C584u});
    value = call(rt, ctx, 0x0884177Cu, {value});
    call(rt, ctx, kDestroy, {temporary});
    const u32 object = call(rt, ctx, 0x0888EB9Cu, {value});
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0u), wsbw(word(rt, object + offset))});
    keep_temporary(rt, ctx, target, frame.at(0u));
}

// 0x088E6548(holder): locks word(holder) + 0xEC, then for index 0..3 asks that object's virtual slot 0x50 with the
// object in a0 and the index in a1, and sets byte object + 0x4AC + index to 1 when the answer is not 0; sets
// object + 0x52B to 1 and tail jumps to the unlock of object + 0xEC.

// 0x089C7090(target): a value object at frame +8 (message 0x08CA63A0) unwrapped by func_089C4FD4 whose word goes into
// the argument word at frame +0, func_08977AE4 builds the value object at frame +4 from it, which the target receives;
// then both temporaries are destroyed.

// 0x089C83A4(self): destroys the node at self + 0x2C (func_08C00FEC(node + 0x18, node->+0x20), func_08C012FC(node,
// node->+8), func_08B64654(node)), then when the list sentinel self + 0x30 is not empty takes its next node
// (self->+0x34), stores that node's +8 at self + 0x2C, runs func_08B5C094(node) and tail jumps to the free of the node
// (0xC bytes, alignment 4). The empty case stores 0 at self + 0x2C and answers v0 = self + 0x30.

// 0x089FD794(self): destructor of a list holder at self + 4. Stores the vtable 0x08CCFD88 at +0; from the first node
// self->+0x10 it runs each node's virtual slot 4 (a node at +0x14 of the previous one) and steps with func_08B5F100
// until self + 8; then func_08BF913C(self + 4, word(self + 0xC)) and a tail jump to func_08B64654(self).

// 0x08A025F4(target): a value object at frame +8 (message 0x08CA8B14) unwrapped by func_08A0095C, its word into the
// argument word at frame +0, func_08A76AAC builds the value object at frame +4 for the target; both are destroyed.

// 0x08A4064C(target, formatter, argument): the formatter's function at +0x14 runs with (its halfword +0x1A, argument,
// 4), func_08B85EB8 makes a string at frame +4 from its answer, func_08A6D2D4 gives it to target, and the string is
// released. v0 = target.

// 0x08A5767C(first, object): when object's virtual slot 0x28 answers 0, func_08A78490(first) runs and v0 = first.
// Otherwise func_08A56884 builds a value at frame +0 (null word reported as 0x08CAF778), the object's virtual slot 0xC
// runs with (first, word), the temporary is destroyed and v0 = first.
void func_08A5767C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    if (call_virtual_at(rt, ctx, object, 0x28u, {object}) == 0u) {
        call(rt, ctx, 0x08A78490u, {first, object});
        ctx.gpr[2] = first;
        return;
    }
    call(rt, ctx, 0x08A56884u, {frame.at(0u), object});
    const u32 value = word(rt, frame.at(0u));
    ctx.gpr[4] = 0x08CAF778u;
    if (value == 0u) call(rt, ctx, kReportNull, {0x08CAF778u});
    call_virtual_at(rt, ctx, value, 0xCu, {first, value});
    call(rt, ctx, kDestroy, {frame.at(0u)});
    ctx.gpr[2] = first;
}
// func_08A5767C with other constants:
void func_08A56A24(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    if (call_virtual_at(rt, ctx, object, 0x28u, {object}) == 0u) {
        call(rt, ctx, 0x08A76E0Cu, {first, object});
        ctx.gpr[2] = first;
        return;
    }
    call(rt, ctx, 0x08A56884u, {frame.at(0u), object});
    const u32 value = word(rt, frame.at(0u));
    ctx.gpr[4] = 0x08CAF778u;
    if (value == 0u) call(rt, ctx, kReportNull, {0x08CAF778u});
    call_virtual_at(rt, ctx, value, 0x5Cu, {first, value});
    call(rt, ctx, kDestroy, {frame.at(0u)});
    ctx.gpr[2] = first;
}

// 0x08A8DAB4(first, second, third): the vector at first + 0x14 gets one more element: when its end (+4) differs from its
// limit (+8) the slot is built by func_08AAE3A8(end, first + 0x20) and the end steps by 4, otherwise func_08C2B298
// grows it (with first + 0x20 as its a2); then a tail jump to func_08A8D574(first, second, third).

// 0x08A927B8(first, hole, hole, other) / 0x08A92850: func_08A92548 builds a value object at frame +4 (with the a1
// argument) and another at frame +8 (with other); their words compared by xor ("equal" when the xor is below one, or
// for 0x08A92850 "equal" when it is zero) go to func_08A85B1C at frame +0, which the target receives; all three are
// destroyed.
void value_compare(Runtime &rt, AllegrexContext &ctx, bool equal_when_zero) {
    const u32 target = ctx.gpr[4];
    const u32 other = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const u32 first = frame.at(4u);
    const u32 second = frame.at(8u);
    call(rt, ctx, 0x08A92548u, {first, ctx.gpr[5]});
    call(rt, ctx, 0x08A92548u, {second, other});
    const u32 differ = word(rt, first) ^ word(rt, second);
    const u32 answer = equal_when_zero ? (differ != 0u ? 1u : 0u) : (differ < 1u ? 1u : 0u);
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0u), answer});
    keep_temporary(rt, ctx, target, frame.at(0u));
    call(rt, ctx, kDestroy, {second});
    call(rt, ctx, kDestroy, {first});
}

// 0x08AA6908(target, source): func_08AA65E4(source, source) gives a string word; the target becomes the shared empty
// rep + 0xC (0x08D74FDC) and, when that word is not null, func_08B86674(target, word, 0) installs it, a negative count
// at word(target) - 4 first runs func_08B88FF8(target), and func_08AA61D8(source, word(target), word) finishes. v0 = target.

// 0x08ABBE60(out, first, second, third): walks the list at 0x08D7718C (next at +0, object at +4) and asks each object's
// virtual slot 0x38 with (object, out, first, second, third); the first non-zero answer ends the walk and is 1. A walk
// that finds nothing stores a 0 byte at out and answers 0.

// 0x08B10FE8: when the flag at 0x08D47494 is clear, a tail jump to func_08B2E064 answers. Otherwise it walks the list at
// 0x08D47460 (next at +8, word at +0) running func_08B105D0, then the list at 0x08D77350 (next at +0, word at +4)
// running func_08B10F7C, then func_08B174D4, and clears the flag.

// 0x08B2D584: while the flag at 0x08D68D4C is set, func_08C7A988(0x64) runs; then func_08C7A820(0x08CB542C,
// 0x03415002, 0x08D68D48, 4, 0, 0), func_08B2D45C() and, when 0x08D68D44 is set, func_08B2EE2C and func_08B64654 on it;
// finally a tail jump to func_08C7AA00(word(0x08D68D48)).

} // namespace
} // namespace new_batch_main_533
} // namespace gt::game

#define NEW533(address, name) GT_DECOMP(address, gt::game::new_batch_main_533::name, gt::ReturnKind::Word)
NEW533(0x08A5767Cu, func_08A5767C);
NEW533(0x08A56A24u, func_08A56A24);
