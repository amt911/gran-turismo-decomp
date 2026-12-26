// New batch 12 (main session): functions emitted by the recompiler that no src/ file defines or
// registers. Written by hand from `tools/disasm` as structured C; this is a draft batch, not yet
// verified by the differential gate. The helpers below cover the shapes the batch repeats: a call
// that leaves v0/v1/f0 as the original leaves them (the predicate shapes read the callee's v1, the
// high word of a 64-bit result), the compiler's virtual call, the sret store-and-release tail, and
// the four predicate families.
#include "gt/fpu.hpp"
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_12 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u64 = std::uint64_t;
using s64 = std::int64_t;
using s16 = std::int16_t;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A guest call that leaves v0/v1/f0 as the callee left them: the predicate shapes read the callee's
// v1 after the call (the high word of a 64-bit result), and a callee that never sets v0 hands the
// previous one on to the code after it.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The same with float arguments (f12-f15).
GuestResult call_keepf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The compiler's virtual call: v0 = the vtable (object[0]), the callee = vtable[offset], a0 = object.
// v0 stays the vtable at the call, as the original's `lw v0, 0(s0)` leaves it.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[2] = table;
    return call_keep(rt, ctx, function, arguments);
}
// The sret tail the predicate shapes share: when the destination is not the temporary, move the
// constructed value there (the delay slot of the release call reads it), then release the
// temporary; v0 is the release's result, as the asm leaves it.
void release_result(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 temporary) {
    if (destination != temporary) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, temporary)});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {temporary});
}

// The 64-bit equality predicate: the vtable method at a3's object +0x40 returns a 64-bit value in
// v0/v1, compared with the word pair at a0+0x18/+0x1c; the bool goes through 0x08A97A6C at sp.
void predicate_pair64(Runtime &rt, AllegrexContext &ctx, u32 message, bool equal) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    const u32 object = word(rt, ctx.gpr[7]);
    const u32 low = word(rt, self + 0x18u);
    const u32 high = word(rt, self + 0x1Cu);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
    const GuestResult method = call_virtual(rt, ctx, object, 0x40u, {object});
    const bool match = method.v0 == low && method.v1 == high;
    call(rt, ctx, 0x08A97A6Cu, {frame.at(0), (equal ? match : !match) ? 1u : 0u});
    release_result(rt, ctx, destination, frame.at(0));
}

// How the paired comparison result at v0 is turned into the bool.
enum class PairOrder {
    LessThanOneUnsigned,     // sltiu a1, v0, 1
    GreaterThanZeroUnsigned, // sltu a1, zero, v0
    GreaterThanZeroSigned,   // slt a1, zero, v0
    NonNegative,             // slti v0, v0, 0; xori a1, v0, 1
    Negative,                // slti a1, v0, 0
    LessThanOneSigned,       // slti a1, v0, 1
};
// a3's object method at +0x58 returns a 64-bit value; `compare` combines it with a0's +0x18/+0x1c
// pair and returns another 64-bit value whose low word the order test turns into the bool.
void predicate_pair_compare(Runtime &rt, AllegrexContext &ctx, u32 message, u32 compare, PairOrder order) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    const u32 object = word(rt, ctx.gpr[7]);
    const u32 low = word(rt, self + 0x18u);
    const u32 high = word(rt, self + 0x1Cu);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
    const GuestResult method = call_virtual(rt, ctx, object, 0x58u, {object});
    const GuestResult compared = call_keep(rt, ctx, compare, {low, high, method.v0, method.v1});
    const s32 signed_value = static_cast<s32>(compared.v0);
    u32 flag = 0u;
    switch (order) {
    case PairOrder::LessThanOneUnsigned: flag = compared.v0 < 1u ? 1u : 0u; break;
    case PairOrder::GreaterThanZeroUnsigned: flag = 0u < compared.v0 ? 1u : 0u; break;
    case PairOrder::GreaterThanZeroSigned: flag = 0 < signed_value ? 1u : 0u; break;
    case PairOrder::NonNegative: flag = signed_value < 0 ? 0u : 1u; break;
    case PairOrder::Negative: flag = signed_value < 0 ? 1u : 0u; break;
    case PairOrder::LessThanOneSigned: flag = signed_value < 1 ? 1u : 0u; break;
    }
    call(rt, ctx, 0x08A97A6Cu, {frame.at(0), flag});
    release_result(rt, ctx, destination, frame.at(0));
}

// The object variant: the comparison result (v0/v1) builds a predicate object at sp through
// 0x08A8B098 instead of a bool.
void predicate_pair_object(Runtime &rt, AllegrexContext &ctx, u32 message, u32 compare) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    const u32 object = word(rt, ctx.gpr[7]);
    const u32 low = word(rt, self + 0x18u);
    const u32 high = word(rt, self + 0x1Cu);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
    const GuestResult method = call_virtual(rt, ctx, object, 0x58u, {object});
    const GuestResult compared = call_keep(rt, ctx, compare, {low, high, method.v0, method.v1});
    call_keep(rt, ctx, 0x08A8B098u, {frame.at(0), 0u, compared.v0, compared.v1});
    release_result(rt, ctx, destination, frame.at(0));
}

// The member order of the accessor predicate's comparison.
enum class MemberOrder {
    GreaterEqual, // sltu a1, v0, limit; xori a1, a1, 1
    LessEqual,    // sltu a1, limit, v0; xori a1, a1, 1
    NotEqual,     // xor a1, limit, v0; sltu a1, zero, a1
    Less,         // sltu a1, v0, limit
};

// 0x08A69E50 / 0x08A69F94 / 0x08A6A0D8 / 0x08A6A038: the +0x5C accessor compared with a0+0x14.
// 0x088288DC / 0x0882897C / 0x08828A1C: build a handle, guard on a2, then getter and builder.
// 0x0882E98C: build a handle at sp+4, unwrap it through 0x088294D0, release, then chain two getters
// and build the result at sp.
// 0x08BFFC10 / 0x08C0AF24 / 0x08C0B060 / 0x08C0B204 / 0x08C1984C / 0x08C1B07C: dispatch through
// the holder in t0 and build the result (int or float).

// 0x08A22210 (a2 = flag, a3 = holder): build a handle at sp, guard on the flag, then call the
// holder object's +0x54 method and pass its float to 0x08AB87B4 at handle+0x14.

// 0x08A72AF4 (a0 = list): reset through 0x08A728FC / 0x08A729F8, then for every entry of the
// array at a0 the count at +0xC selects, build a temporary and assign it into the entry.

// 0x08ABA868 (a0 = object): allocate a 0x80-byte block per a global count, set up the four calls,
// then register a handler and store it at a0+0x40.

// 0x08AC36E0 (a0 = object, a1 = text): with the object's word non-negative, re-run the reset; when
// the text is non-empty, parse it into a0+0xC and store the result at a0/+4/+8; the object's
// +0xC byte is cleared on failure; v0 = 1 on success, 0 otherwise.

// 0x08AC7384 (a0 = object, a1/a2/a3 = outputs): lock through 0x08B344E0, read three words
// through 0x08C7AB30; on a negative result set a0's +0x28 flag, else store the words into the
// outputs; v0 = 1 on success, 0 otherwise.

// 0x089ADA98: build a handle at sp+8, unwrap it through 0x089AA5A0, release it, and when non-null
// build the result at sp+4 through 0x08969188 and store it.

// 0x0887A038 (a0 = destination, a1 = source): build the temporary at sp+4 through 0x08AB85F0 and
// two 0x08AB856C calls, merge it into a0 through 0x088757EC / 0x08879E14, then release the word.

// 0x08A3AD70 (a1 = source, a2 = flag, a3 = holder): with the flag set use the holder object's +0x54
// method as the scale (3.0f otherwise), build a handle at sp through 0x08A3A9D0 and pass the scale
// to 0x08A3A480.

// 0x08B100D0 (a0 = destination, a3 = byte flag): fill sp+0x10 through 0x08B0F4E0 (the masked flag
// in t0) and copy the 0x3C bytes to a0; v0 = a0.

// 0x08B47FD8 (a0 = object, a1/a2/a3 = record words): allocate two 0x10-byte blocks, fill the first
// with the record, hand both to 0x08C524C4, then tail-call 0x08B1FBEC with the second.

// 0x08896B40 (a0 = object): store the vtable, release a0+0xDC, then release the two member blocks
// at +0xD0 / +0x8C through their vtable's first slot, and tail-call 0x08898F78.

// 0x08C32210 (a1 = input, a2 = holder): build at sp+8 through 0x08C31850, then either wrap the
// temporary at sp+4 (null holder) or call the holder object's +0xF4 virtual with the frame; the
// result temporary is released and its v0 returned.

// ---- main-session batch 12, part 2: the remaining functions of the batch ----

// 0x08B01154 (a0 = index holder, a1 = table holder): clear the flag byte at +0x51 of every node from
// the one a0+4 selects (nodes are 84 bytes, the next index is the node's signed halfword at +0x52)
// until a node is null or a child index is negative.

// 0x08B3209C (a0 = result, a1 = record): copy the record's 0x14 bytes around a 0x08B7C830 call and
// return 1 when 0x08C7AEE0's result is non-negative.

// 0x08C5B9A4 (a0-a3, t0-t3): insert the byte a1 into the buffer and copy the tail. When t0 is zero
// the function returns a2 untouched; otherwise it recurses into 0x08C5942C, stores a1 at the returned
// position, copies [a2v or s0-value, s0) and stores the new cursor at t3.

// 0x0885EA5C (a0 = object): the +0x5AC object's two probes decide the returned flag: 1 for a
// non-positive 64-bit value or an exact zero within 0x3A99, 0 for a large value (after 0x2710 ticks)
// or a non-zero small one (after 0x3E8 ticks); v0 = the flag.

// 0x08895BFC (a0 = object): zero the 0x08B36018 range, then fill the record 0x08894B60 returns with
// zeros (and a byte-swapped word at +0x14), reset the object's counters and zero the two 0x0892B440
// blocks.

// 0x08928880 (a0 = source, a1 = destination): copy a batch of fields (two words, one virtual's word,
// two floats and another word) from the a0 object into a1, through the 0x0892xxxx accessors.

// 0x0897BB68 (a0 = object): clear the bits from a0+0x74/a0+0x78 to a0+0x7C/a0+0x80 (one bit per
// iteration, the word pointer advancing every 0x20 bits); v0 = 1 << the last bit index.

// 0x08A1D398 (a0 = object, a1/a3 = words, a2 = record): call 0x08A1CDBC on a0+8, store a1 at +0x38,
// copy the record's two strings into +0x44 / +0x54, store a3 at +0x68, then run the 0x08ACB1BC loop
// and tail-call 0x08A1CB1C.

// 0x08AA9AC8 (a0 = object): build a 0x08B85EB8 record, unwrap it through 0x08C31E0C, then use the
// object's +0xC word as a sentinel: the word at +0x14 of the result when it matches, 0 otherwise.

// 0x08B95080 (a0 = object, a1 = node): walk the +0xC chain, recurse into each node's +0xC child,
// destroy the +0x14 object and release the node; v0 = the last 0x08B35254 result.

// 0x08C2E724 (a0 = first, a1 = end, a2 = object): call the object's +8 virtual with each slot from
// a0-4 downward; a non-zero answer destroys the slot (0x08A5BAD8) and loops, a zero answer stops and
// tail-calls 0x08A5BAD8 with the end slot.

// 0x08C74D38 (a0 = destination, a1 = offset, a2 = length, a3 = source, t0 = count): run 0x08C74B68,
// then copy `t0` bytes from a3 to word(a0)+a1 (one byte directly when t0 is 1); v0 = a0.

// 0x0887F458 (a0 = object): store the two vtables, run 0x0886AA0C with modes 5, 2, 4 and 3, release
// the member at +0x74 through its first virtual, store the final vtable and tail-call 0x0886A858.

// 0x088B4894 (a0 = object): zero a0+0xF0, initialize a0+4 through 0x088C37C0, call the a0+0x38
// object's +0xC virtual with a0+4, write 0x0002BF20 at the a0+0x28 object's +8 when the a0+0xC float
// is at least 13.89f, and set a0+0x120 to 1.0f when 0x088B19F4(a0+4) returns zero.

// 0x088EC328 (a0 = index, a1 = value, a2 = object, a3 = flag): call the +0x74 virtual, store a1 and
// the result in the a0*4-selected slot at +0x598/+0x5A8, then tail-call 0x08B0A338 with the +0xB
// and +0x38 fields of the stored result.

// 0x0891AB20 (a0 = object, a1 = value): advance the a0+0x1F8 object's timer by 0.2 and set its float,
// store a1 at its +8, then run 0x0892632C(a0+0x10) and 0x08B4A774(a0+0x1E4, a0+0x10, {0,0,0,1.0f}).

// 0x08B26E14 (a0 = node table, a1 = index, a2 = count): store count+1 at node+0xE and return the
// larger of the two recursive child counts (the node's signed halfwords at +8 and +0xA), or count when
// a child is negative.
u32 count_tree(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 base = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 next = count + 1u;
    const u32 node = base + (index << 4);
    const s32 child1 = static_cast<s16>(rt.memory().load16(node + 8u));
    rt.memory().store16(node + 0xEu, static_cast<std::uint16_t>(count));
    u32 result = count;
    if (child1 >= 0) {
        ctx.gpr[4] = base;
        ctx.gpr[5] = static_cast<u32>(child1);
        ctx.gpr[6] = next;
        result = count_tree(rt, ctx);
    }
    const s32 child2 = static_cast<s16>(rt.memory().load16(node + 0xAu));
    u32 other = count;
    if (child2 >= 0) {
        ctx.gpr[4] = base;
        ctx.gpr[5] = static_cast<u32>(child2);
        ctx.gpr[6] = next;
        other = count_tree(rt, ctx);
    }
    if (result < other) result = other;
    return result;
}
void func_08B26E14(Runtime &rt, AllegrexContext &ctx) { ctx.gpr[2] = count_tree(rt, ctx); }

// 0x08833954 (a0 = destination, a2 = out slot): unwrap the handle at sp+4, pass the result and sp+8
// to 0x0885EE7C, and when non-null build the result at sp through 0x08A44D9C and store it.

// 0x08AC87E4: tear down the global state: store 0 at 0x08CFFF99, release 0x08CFFF9C, clear it,
// spin on 0x08CFFF98 through 0x08B2EFDC while it is zero, then run the four shutdown calls and
// tail-call the last one.

// 0x08B55F14 (a0 = state, f12 = angle): build the rotation matrix in VFPU M000 (columns 0/1 from vrot.q,
// columns 2/3 from vidt.q), multiply it by the matrix in M300 (loaded from the state's +0xD10-indexed
// table), write the result back through M100 and store it at the table entry; v0 = 0x3C360B61.

} // namespace
} // namespace new_batch_main_12
} // namespace gt::game

#define NEW12(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_12::name, gt::ReturnKind::kind)
NEW12(0x08B26E14u, func_08B26E14, Word);