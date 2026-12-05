// New batch 535 (main session): the batch-12 draft re-read against tools.disasm before registering. Structured C only;
// every function keeps the original's frame size, its delay-slot stores before the call they precede, and v0 as the asm
// leaves it on every exit. The repeated shapes: the pair predicates (a3's object method at +0x58, a 64-bit compare, the
// bool through 0x08A97A6C), the +0x5C accessor predicate, the t0-holder dispatch builder, the [first, end) record destroy,
// the 64-bit product builder and the copy of the 0x08938DC8 record.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_535_p5 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u64 = std::uint64_t;
using s64 = std::int64_t;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A guest call that also hands on v0/v1/f0 as the callee left them: the predicate shapes read v1 (the high word of a
// 64-bit result) and a float method answers in f0.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
GuestResult call_keepf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The compiler's virtual call: v0 = the vtable (object[0]), the callee = vtable[offset], a0 = object.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[2] = table;
    return call_keep(rt, ctx, function, arguments);
}
// The sret tail the predicate shapes share: when the destination is not the temporary, move the constructed value there
// (the delay slot of the release call reads it), then release the temporary; v0 is the release's result.
void release_result(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 temporary) {
    if (destination != temporary) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, temporary)});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {temporary});
}

// How the paired comparison result at v0 is turned into the bool.
enum class PairOrder {
    LessThanOneUnsigned,     // sltiu a1, v0, 1
    GreaterThanZeroUnsigned, // sltu a1, zero, v0
    GreaterThanZeroSigned,   // slt a1, zero, v0
    Negative,                // slti a1, v0, 0
};
// a3's object method at +0x58 returns a 64-bit value; `compare` combines it with a0's +0x18/+0x1c pair and returns
// another 64-bit value whose low word the order test turns into the bool, built at sp through 0x08A97A6C.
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
    case PairOrder::Negative: flag = signed_value < 0 ? 1u : 0u; break;
    }
    call(rt, ctx, 0x08A97A6Cu, {frame.at(0), flag});
    release_result(rt, ctx, destination, frame.at(0));
}

// The accessor predicate: the object's method at +0x5C fills the word at sp (a0 = sp, a1 = object); the word is compared
// with a0+0x14 (sltu value, limit), the bool built at sp+4 and stored, and 0x08A69D68 releases sp.
void accessor_less(Runtime &rt, AllegrexContext &ctx, u32 message) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    const u32 object = word(rt, ctx.gpr[7]);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
    const u32 method = word(rt, word(rt, object) + 0x5Cu);
    call_keep(rt, ctx, method, {frame.at(0), object});
    const u32 limit = word(rt, self + 0x14u);
    const u32 value = word(rt, frame.at(0));
    call(rt, ctx, 0x08A97A6Cu, {frame.at(4), value < limit ? 1u : 0u});
    if (destination != frame.at(4)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(4))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4)});
    ctx.gpr[2] = call(rt, ctx, 0x08A69D68u, {frame.at(0)});
}

// A virtual dispatch through a holder in t0: index = t0[1], offset = t0[0]. An odd index means the offset is a vtable
// slot (base + index/2 is the object), an even one the function itself. The result is built at sp+4 (int through
// 0x08A85B1C or float through 0x08A87EEC) and both temporaries are released.
void dispatch_builder(Runtime &rt, AllegrexContext &ctx, u32 first, u32 builder, bool float_result) {
    GuestFrame frame(ctx, 0x20u);
    const u32 destination = ctx.gpr[4];
    const u32 holder = ctx.gpr[8];
    const u32 index = word(rt, holder + 4u);
    const u32 offset = word(rt, holder);
    call(rt, ctx, first, {frame.at(0)});
    const u32 base = word(rt, frame.at(0));
    const u32 half = static_cast<u32>(static_cast<s32>(index) >> 1);
    const u32 address = base + half;
    const u32 target = (index & 1u) != 0u ? word(rt, word(rt, address) + offset) : offset;
    const u32 temporary = frame.at(4);
    const GuestResult result = call_keep(rt, ctx, target, {address});
    if (float_result) {
        call_keepf(rt, ctx, builder, {temporary}, {result.f0});
    } else {
        call(rt, ctx, builder, {temporary, result.v0});
    }
    if (destination != temporary) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, temporary)});
    call(rt, ctx, 0x08A5B9ECu, {temporary});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
}

// 0x08896B40 (a0 = object): store the vtable, release a0+0xDC, then release the two member blocks at +0xD0 / +0x8C
// through their vtable's first slot, and tail-call 0x08898F78.

// 0x08928880 (a0 = source, a1 = destination): copy a batch of fields (two words, one virtual's word, two floats and
// another word) from the a0 object into a1, through the 0x0892xxxx accessors.

// 0x089ADA98: build a handle at sp+8, unwrap it through 0x089AA5A0, release it, and when non-null build the result at
// sp+4 through 0x08969188 and store it.
void func_089ADA98(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 destination = ctx.gpr[4];
    const u32 handle_slot = frame.at(8);
    const u32 result_slot = frame.at(4);
    call(rt, ctx, 0x089AB370u, {handle_slot});
    const u32 handle = word(rt, handle_slot);
    if (handle == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA50C4u});
    const u32 inner = call(rt, ctx, 0x089AA5A0u, {handle});
    call(rt, ctx, 0x08A5B9ECu, {handle_slot});
    if (inner == 0u) return;
    put(rt, frame.at(0), inner);
    call(rt, ctx, 0x08969188u, {result_slot, frame.at(0)});
    if (destination != result_slot) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, result_slot)});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {result_slot});
}

// 0x08A1D398 (a0 = object, a1/a3 = words, a2 = record): call 0x08A1CDBC on a0+8, store a1 at +0x38, copy the record's
// two strings into +0x44 / +0x54, store a3 at +0x68, then run the 0x08ACB1BC loop and tail-call 0x08A1CB1C.

// 0x08A3AD70 (a1 = source, a2 = flag, a3 = holder): with the flag set use the holder object's +0x54 method as the scale
// (3.0f otherwise), build a handle at sp through 0x08A3A9D0 and pass the scale to 0x08A3A480.

// 0x08A6A038: the +0x5C accessor compared with a0+0x14 (value < limit).

// 0x08A72AF4 (a0 = list): reset through 0x08A728FC / 0x08A729F8, then for every entry of the array at a0 the count at
// +0xC selects, build a temporary and assign it into the entry. v0 = the loaded count when it starts non-positive, 0
// (the loop's slt) once the loop ends.

// 0x08A8B678: v0 < 1 (unsigned).
// 0x08A8B718: 0 < v0 (unsigned).
// 0x08A8B7B8: 0 < v0 (signed).
void func_08A8B7B8(Runtime &rt, AllegrexContext &ctx) {
    predicate_pair_compare(rt, ctx, 0x08CB1BE8u, 0x08B71A90u, PairOrder::GreaterThanZeroSigned);
}
// 0x08A8B8FC: v0 < 0.

// 0x08B47FD8 (a0 = object, a1/a2/a3 = record words): allocate two 0x10-byte blocks, fill the first with the record, hand
// both to 0x08C524C4, then tail-call 0x08B1FBEC with the second.

// 0x08BDDCC8 (a0 = first, a1 = end): destroy the 0x1C-byte records in [first, end), running 0x08BDD7C8 on the two words
// at +0x10/+0x14, releasing the +0x10 object, then 0x08BDD7B8 on the two words at +0 and +4 and releasing the +0 object.

// 0x08BFFC10 / 0x08C0AF24 / 0x08C0B060 / 0x08C0B204 / 0x08C1984C / 0x08C1B07C: dispatch through the holder in t0 and
// build the result (int or float).
void func_08BFFC10(Runtime &rt, AllegrexContext &ctx) { dispatch_builder(rt, ctx, 0x089BEE4Cu, 0x08A85B1Cu, false); }
void func_08C0B060(Runtime &rt, AllegrexContext &ctx) { dispatch_builder(rt, ctx, 0x089EE140u, 0x08A87EECu, true); }
void func_08C0B204(Runtime &rt, AllegrexContext &ctx) { dispatch_builder(rt, ctx, 0x089EE140u, 0x08A85B1Cu, false); }
void func_08C1B07C(Runtime &rt, AllegrexContext &ctx) { dispatch_builder(rt, ctx, 0x08A33604u, 0x08A85B1Cu, false); }

// 0x08C2E724 (a0 = first, a1 = end, a2 = object): call the object's +8 virtual with each slot from a0-4 downward; a
// non-zero answer destroys the slot (0x08A5BAD8) and loops, a zero answer stops and tail-calls 0x08A5BAD8 with the end.

// 0x08C74D38 (a0 = destination, a1 = offset, a2 = length, a3 = source, t0 = count): run 0x08C74B68, then copy `count`
// bytes from a3 to word(a0)+a1 (one byte directly when count is 1); v0 = a0.
void func_08C74D38(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 offset = ctx.gpr[5];
    const u32 length = ctx.gpr[6];
    const u32 source = ctx.gpr[7];
    const u32 count = ctx.gpr[8];
    call(rt, ctx, 0x08C74B68u, {self, offset, length, count});
    if (count == 0u) { ctx.gpr[2] = self; return; }
    const u32 destination = word(rt, self) + offset;
    if (count == 1u) {
        rt.memory().store8(destination, rt.memory().load8(source));
        ctx.gpr[2] = self;
        return;
    }
    call(rt, ctx, 0x08B79A88u, {destination, source, count});
    ctx.gpr[2] = self;
}

// 0x08833954 (a0 = destination, a2 = out slot): unwrap the handle at sp+4, pass the result and sp+8 to 0x0885EE7C, and
// when non-null build the result at sp through 0x08A44D9C and store it.

// 0x0887F458 (a0 = object): store the two vtables, run 0x0886AA0C with modes 5, 2, 4 and 3, release the member at
// +0x74 through its first virtual, store the final vtable and tail-call 0x0886A858.

// 0x088B4894 (a0 = object): zero a0+0xF0, initialize a0+4 through 0x088C37C0, call the a0+0x38 object's +0xC virtual
// with a0+4, write 0x0002BF20 at the a0+0x28 object's +8 when the a0+0xC float is at least 13.89f, and set a0+0x120 to
// 1.0f when 0x088B19F4(a0+4) returns zero.

// 0x088EC328 (a0 = index, a1 = value, a2 = object): call the +0x74 virtual, store a1 and the result in the a0*4-selected
// slot at +0x598/+0x5A8, then tail-call 0x08B0A338 with the +0xB and +0x38 fields of the stored result.

// 0x0891AB20 (a0 = object, a1 = value): advance the a0+0x1F8 object's timer by 0.2 and set its float, store a1 at its
// +8, then run 0x0892632C(a0+0x10) and 0x08B4A774(a0+0x1E4, a0+0x10, {0,0,0,1.0f}).
void func_0891AB20(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const u32 inner = word(rt, self + 0x1F8u);
    const float f0 = call_keepf(rt, ctx, 0x0891A698u, {inner}, {}).f0;
    const float scale = std::bit_cast<float>(0x3E4CCCCDu);  // 0.2f
    call_keepf(rt, ctx, 0x0891A6A0u, {inner}, {f0 + scale, 0.0f});
    const u32 holder = word(rt, self + 0x1F8u);
    put(rt, holder + 8u, value);
    call(rt, ctx, 0x0892632Cu, {word(rt, self + 0x1F8u), self + 0x10u});
    put(rt, frame.at(0), 0u);
    put(rt, frame.at(4), 0u);
    put(rt, frame.at(8), 0u);
    put_float(rt, frame.at(0xCu), 1.0f);
    call(rt, ctx, 0x08B4A774u, {self + 0x1E4u, self + 0x10u, frame.at(0)});
}

// 0x08937BFC / 0x08937EBC (a0 = object): build the 0x3C-byte record 0x08938DC8 returns, copy it into the frame, store
// its +0x10 and +0x20 words at a0+8 / a0+4, call the target and return the +0x10 word when the call reports, -1
// otherwise.
void copy_record_pair(Runtime &rt, AllegrexContext &ctx, u32 target) {
    GuestFrame frame(ctx, 0x90u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08938DC8u, {frame.at(0x40)});
    for (u32 i = 0; i < 0x3Cu; i += 4u) put(rt, frame.at(i), word(rt, frame.at(0x40) + i));
    const u32 field8 = word(rt, frame.at(0x10));
    const u32 field4 = word(rt, frame.at(0x20));
    put(rt, self + 8u, field8);
    put(rt, self + 4u, field4);  // sw in the jal's delay slot: the callee reads a0+4 first
    const u32 result = call(rt, ctx, target, {self});
    ctx.gpr[2] = (result != 0u) ? field8 : 0xFFFFFFFFu;  // movn v1, s0, v0
}
void func_08937EBC(Runtime &rt, AllegrexContext &ctx) { copy_record_pair(rt, ctx, 0x08937DCCu); }

// 0x08A22210 (a2 = flag, a3 = holder): build a handle at sp, guard on the flag, then call the holder object's +0x54
// method and pass its float to 0x08AB87B4 at handle+0x14.

// 0x08A5E294 (a0 = comparison, a1 = result, a3 = holder): the 64-bit product of a0+0x18/+0x1c and the object's vtable
// method at +0x50, handed to the builder at sp.

} // namespace
} // namespace new_batch_main_535_p5
} // namespace gt::game

#define NEW535(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_535_p5::name, gt::ReturnKind::kind)
NEW535(0x0891AB20u, func_0891AB20, Word);
NEW535(0x08937EBCu, func_08937EBC, Word);
NEW535(0x089ADA98u, func_089ADA98, Word);
NEW535(0x08A8B7B8u, func_08A8B7B8, Word);
NEW535(0x08BFFC10u, func_08BFFC10, Word);
NEW535(0x08C0B060u, func_08C0B060, Word);
NEW535(0x08C0B204u, func_08C0B204, Word);
NEW535(0x08C1B07Cu, func_08C1B07C, Word);
NEW535(0x08C74D38u, func_08C74D38, Word);
