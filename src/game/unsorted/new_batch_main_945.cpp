// New batch main 945: functions an earlier draft got wrong or skipped twice, rewritten by hand from
// `tools/disasm` as structured C. DRAFT: none of them has run the differential gate yet.
//
// The register discipline the earlier drafts missed: a `jalr` through a register other than v0 hands
// that register's value to the callee (the compiler's `lw a1, slot(vtable); jalr a1` puts the method
// address in a1; `lw $aN, slot0(vtable); jelr $aN` with a0 set leaves a1 alone), the callee's a1
// reaches the caller's next call (GuestResult::a1), and every argument register the original sets
// before the `jal` is passed here. v0 is what the original leaves on every exit path, the delay slot
// of a `jal` runs before the call, and the frame size is the prologue's `addiu sp`.
//
// No names: none of these has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_945 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u64 = std::uint64_t;

// A guest call that leaves v0/v1/f0/a1 as the callee left them: a caller's next call can read a1,
// and a callee that never sets v0 hands the previous one on.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result;
}
// A guest call; afterwards v0 holds its result and v0/v1/f0/a1 are the callee's (call_keep hands the
// whole answer back).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_keep(rt, ctx, target, arguments).v0;
}
// The same with float arguments (f12, f13, ...).
GuestResult call_keepf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result;
}
// `lw v0, slot(vtable); jalr v0`: the callee starts with v0 = its own address, which one that never
// writes v0 returns. `object_offset` picks the member holding the vtable when it is not the object.
GuestResult call_v0(Runtime &rt, AllegrexContext &ctx, u32 object, u32 object_offset, u32 slot,
                    std::initializer_list<u32> arguments) {
    const u32 method = word(rt, word(rt, object + object_offset) + slot);
    ctx.gpr[2] = method;
    return call_keep(rt, ctx, method, arguments);
}
// `lw v0, 0(object); lw a1, slot(v0); jalr a1`: the callee starts with v0 = the vtable and
// a1 = its own address.
GuestResult call_table_a1(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + slot);
    ctx.gpr[2] = table;
    return call_keep(rt, ctx, method, {object, method});
}

// --- the member-pointer dispatch (0x08C0AF24, 0x08C0B060, 0x08C0B204, 0x08C1984C, 0x08C1B07C) -----
// a0 = destination, t0 = the member-pointer holder {offset, index}: `first` fills sp, the object is
// word(sp) + (index >> 1); an odd index takes the target from the vtable (word(word(object)) + offset),
// an even one uses the offset itself (a plain function). The callee takes a0 = object and a1 = index >> 1.
// Its result is built at sp+4 (int through 0x08A85B1C, float through 0x08A87EEC), both temporaries are
// released, and v0 is the last release's answer.
void dispatch_builder(Runtime &rt, AllegrexContext &ctx, u32 first, u32 builder, bool float_result) {
    GuestFrame frame(ctx, 0x20u);
    const u32 destination = ctx.gpr[4];
    const u32 holder = ctx.gpr[8];
    const u32 index = word(rt, holder + 4u);
    const u32 offset = word(rt, holder);
    call(rt, ctx, first, {frame.at(0)});
    const u32 base = word(rt, frame.at(0));
    const u32 half = static_cast<u32>(static_cast<s32>(index) >> 1);
    const u32 object = base + half;
    u32 target = offset;
    if ((index & 1u) != 0u) target = word(rt, word(rt, object) + offset);
    const u32 temporary = frame.at(4);
    if (float_result) {
        const GuestResult result = call_keep(rt, ctx, target, {object, half});
        call_keepf(rt, ctx, builder, {temporary}, {result.f0});
    } else {
        const GuestResult result = call_keep(rt, ctx, target, {object, half});
        call(rt, ctx, builder, {temporary, result.v0});
    }
    if (destination != temporary) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, temporary)});
    call(rt, ctx, 0x08A5B9ECu, {temporary});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
}

// --- the 64-bit predicates (0x08A8B2C8, 0x08A8B36C, 0x08A8B5D4) ----------------------------------
// a0 = the comparison, a1 = the destination, a3 = the holder of the compared object. The object's
// vtable method at +0x58 (a1 receives the method's own address, v0 its vtable) answers a 64-bit
// value; `compare` combines it with a0's +0x18/+0x1C pair and 0x08A8B098 builds the predicate object
// at sp from that answer (a1 carries on from the compare call, as the original's does).
void predicate_pair_object(Runtime &rt, AllegrexContext &ctx, u32 message, u32 compare) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    const u32 object = word(rt, ctx.gpr[7]);
    const u32 low = word(rt, self + 0x18u);
    const u32 high = word(rt, self + 0x1Cu);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
    const GuestResult method = call_table_a1(rt, ctx, object, 0x58u);
    const GuestResult compared = call_keep(rt, ctx, compare, {low, high, method.v0, method.v1});
    call_keep(rt, ctx, 0x08A8B098u, {frame.at(0), ctx.gpr[5], compared.v0, compared.v1});
    if (destination != frame.at(0)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0))});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
}
void func_08A8B36C(Runtime &rt, AllegrexContext &ctx) { predicate_pair_object(rt, ctx, 0x08CB1BE8u, 0x08B71394u); }

// 0x08A8B858: the same pair, but the answer is combined by 0x08B71B30 and the bool at sp is
// `!(v0 < 0)` (slti v0, v0, 0; xori a1, v0, 1).

// --- the +0x5C accessor predicate (0x08A69E50, 0x08A69F94, 0x08A6A0D8) ---------------------------
enum class MemberOrder {
    GreaterEqual, // sltu a1, v0, limit; xori a1, a1, 1
    LessEqual,    // sltu a1, limit, v0; xori a1, a1, 1
    NotEqual,     // xor a1, limit, v0; sltu a1, zero, a1
};
// a0 = the comparison, a1 = the destination, a3 = the holder. The object's +0x5C method fills the
// word at sp (a0 = sp, a1 = object); that word is compared with a0+0x14 and the bool built at sp+4,
// which is moved to the destination, released, and the sp temporary destroyed by 0x08A69D68.
void accessor_predicate(Runtime &rt, AllegrexContext &ctx, u32 message, MemberOrder order) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    const u32 object = word(rt, ctx.gpr[7]);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0x5Cu);
    ctx.gpr[2] = method;  // v0 holds the method at the `jalr`
    call_keep(rt, ctx, method, {frame.at(0), object});
    const u32 limit = word(rt, self + 0x14u);
    const u32 value = word(rt, frame.at(0));
    u32 flag = 0u;
    switch (order) {
    case MemberOrder::GreaterEqual: flag = value >= limit ? 1u : 0u; break;
    case MemberOrder::LessEqual: flag = limit >= value ? 1u : 0u; break;
    case MemberOrder::NotEqual: flag = value != limit ? 1u : 0u; break;
    }
    call(rt, ctx, 0x08A97A6Cu, {frame.at(4), flag});
    if (destination != frame.at(4)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(4))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4)});
    ctx.gpr[2] = call(rt, ctx, 0x08A69D68u, {frame.at(0)});
}

// 0x08A5E294 (a0 = the pair, a1 = the destination, a3 = the holder): the object's +0x50 virtual
// (v0 = its own address) answers a 64-bit value; the product of it with a0's +0x18/+0x1C pair goes to
// 0x08A5DEE8 at sp with a1 = the destination, and the temporary is released; v0 = that release's.

// 0x08A22210 (a2 = flag, a3 = holder): build the handle at sp, release it, and only when the flag is
// positive take the holder's object, call its +0x54 virtual (v0 = its own address) and pass the float
// it answers to 0x08AB87B4 with the handle's +0x14 as a0.

// 0x08833954 (a0 = destination): build the handle at sp+4, unwrap it through 0x088294D0, release it,
// pass the result and sp+8 to 0x0885EE7C, and when that answers non-null build the result at sp
// through 0x08A44D9C (a2 = the word 0x0885EE7C wrote at sp+8, a3 = 0) and store it; v0 = 0 on the
// guarded-out path, the last release's otherwise.

// 0x0887F458 (a0 = object): store the two vtables (+0 and +0x70), run 0x0886AA0C with modes 5, 2, 4
// and 3, release the member at +0x74 through its first virtual (a1 = the member's +0x74 word, as the
// jal's delay slot sets it), clear it, store the final vtable at +0x70 and tail-call 0x0886A858.

// 0x088B4894 (a0 = object): zero a0+0xF0 (0xC8 bytes), initialize a0+4 through 0x088C37C0, call the
// a0+0x38 object's +0xC virtual (a1 = a0+4, v0 = the method), write 0x0002BF20 at the a0+0x28
// object's +8 when a0+0xC's +0x6C4 float is at least 13.89f, and set a0+0x120 to 1.0f when
// 0x088B19F4(a0+4) answers zero; v0 = that last call's answer.

// 0x088EC328 (a0 = index, a1 = value, a2 = object): call the +0x74 virtual of the object at a2+0x538
// (v0 = the method), store a1 and its answer at the index-selected slot's +0x598/+0x5A8 while the
// a2+0xEC lock is held, then tail-call 0x08B0A338 with the writer 0x08B0979C answers and the stored
// answer's +0xB and +0x38 fields.

// 0x0891AB20 (a0 = object, a1 = value): read the a0+0x1F8 object's timer, add 0.2 (f12) with f13 = 0
// and feed it back through 0x0891A6A0, store a1 at its +8, then run 0x0892632C(a0+0x1F8, a0+0x10) and
// 0x08B4A774(a0+0x1E4, a0+0x10, {0, 0, 0, 1.0f}).

// 0x08937BFC / 0x08937EBC (a0 = object): build the 0x3C-byte record 0x08938DC8 returns at sp+0x40,
// copy it to sp, store its +0x10 and +0x20 words at a0+8 / a0+4, call the given target (a1 keeps the
// record word the copy left there) and answer the +0x10 word when the call reports, -1 otherwise.
void copy_record(Runtime &rt, AllegrexContext &ctx, u32 target) {
    GuestFrame frame(ctx, 0x90u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08938DC8u, {frame.at(0x40)});
    u32 source = frame.at(0x40);
    u32 destination = frame.at(0);
    const u32 source_end = frame.at(0x70);
    for (; source != source_end; source += 0x10u, destination += 0x10u) {
        put(rt, destination, word(rt, source));
        put(rt, destination + 4u, word(rt, source + 4u));
        put(rt, destination + 8u, word(rt, source + 8u));
        put(rt, destination + 0xCu, word(rt, source + 0xCu));
    }
    put(rt, destination, word(rt, source));
    put(rt, destination + 8u, word(rt, source + 8u));
    put(rt, destination + 4u, word(rt, source + 4u));
    const u32 field8 = word(rt, frame.at(0x10));
    const u32 field4 = word(rt, frame.at(0x20));
    put(rt, self + 8u, field8);
    put(rt, self + 4u, field4);
    const u32 result = call(rt, ctx, target, {self, word(rt, source + 4u)});
    ctx.gpr[2] = result != 0u ? field8 : 0xFFFFFFFFu;
}

// 0x08C0E054 (a0 = first record, a1 = the end, a2 = the output): for every 0xC-byte record (the loop
// stops when the source reaches a1) 0x08B35840(0x10, (word+4 minus word) rounded down to 32) allocates
// the block the output's +0/+4 point at (+8 is its end) and 0x08C0D7F8(the record's +0/+4, the block,
// sp) fills it, its answer left at the output's +4. v0 = the output record the loop stopped at.

// 0x08C2E724 (a0 = first, a1 = end, a2 = object): call the object's +8 virtual (v0 = the method) with
// (a0 = object, a1 = end, a2 = the slot below first); a non-zero answer destroys the previous slot
// through 0x08A5BAD8 and steps down, a zero answer ends the loop — tail-calling 0x08A5BAD8 with the
// end slot when the current one is not the end, or returning 0.

// 0x08C74D38 (a0 = self, a1 = offset, a2 = length, a3 = source, t0 = count): run 0x08C74B68 with
// (self, offset, length, count), then, when count is non-zero, copy it from a3 to word(self)+offset
// (one byte when count is 1, otherwise through 0x08B79A88); v0 = self.

// 0x08C3216C (a1 = the erase key source, a2 = the holder): prepare the pair at sp+8 through
// 0x08C317CC, then either erase on the pair at sp+4 (no node: `erase` also gets a1 = sp+8, and the
// holder is released when it is not that pair) or erase on sp and run the node's vtable +0xF4 (a0 =
// node, a1 = sp) — then destroy the temporary; v0 = the last release's answer.

// 0x08ABA868 (a0 = object): allocate a 0x80-byte block per the global count 0x08C1A1B8(0x08CFFA70),
// register it with 0x08B2B760(0x08CFFA54, block, size, 0x80), run 0x08AD3E70, set the byte at +0x4C,
// and register the handler {0x08ABAD68, self} with 0x08B1B96C at +0x40.

// 0x08AC36E0 (a0 = object, a1 = text): with the object's word non-negative, re-run 0x08AC2CDC; when
// the text is non-empty, parse it into a0+0xC (0x180 bytes) and store the result at a0/+4/+8, clearing
// the byte at +0xC on failure; v0 = 1 on success, 0 otherwise.

// 0x08AC7384 (a0 = object, a1/a2/a3 = outputs): lock a0 through 0x08B344E0, read three words through
// 0x08C7AB30(a0+0x2C, sp, sp+4, sp+8); a negative answer sets a0+0x28, otherwise the words go to the
// outputs; the lock is released and v0 = 1 on success, 0 otherwise.

// 0x08B28524 (a0 = object): with a positive count at +4, 0x08B28470 answers 1; otherwise, with the
// count still positive and 0xFFFF below the word at +0x64, that word becomes 0xFFFF, the byte at +0x58
// is cleared and the 0x8000 bytes from where +0x5C points go through 0x08B272D4. Every path that does
// not answer 1 ends in 0x08B279BC, whose answer is v0.

// 0x08B2D4E0: bring three pieces up in order, recording the stage in the global word 0x08D68CFC
// (0, 1, 2, 3). A negative answer ends the sequence with the cleanup 0x08B2D45C (a0 = 0x1CB) and
// answers that value; v0 = the last answer.

} // namespace
} // namespace new_batch_main_945
} // namespace gt::game

#define NEW945(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_945::name, gt::ReturnKind::kind)
NEW945(0x08A8B36Cu, func_08A8B36C, Word);
