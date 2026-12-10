// New batch, main session 957: functions drafted before that the gate never compared or that faulted, rewritten against their
// asm (`tools.disasm`). Nothing verified here; the differential gate decides afterwards. No names: none has evidence yet.
// Grouped where the asm repeats: the conversion-through-a-temporary family (10 sites, the same shape as
// target_setting/setting_of_0884D660 in hot_leaves.cpp), one plain function each for the rest.
//
// Skipped, with the reason (all three call a callee that has no entry of its own in the generated units, so a decompiled
// call to them cannot be dispatched and the case faults instead of comparing):
//   0x089FB168 (calls 0x08C0DBBC: the gate stopped at "no function at 0x08C0D870"),
//   0x08B27780 (calls 0x08B26EB8), 0x08BE81A0 (calls 0x08BE6244: the gate faulted at 0x00000004).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_957_p23 {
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
// `sra` (arithmetic) as the asm spells it; >> on an unsigned local would be a logical shift.
u32 sra(u32 value, unsigned bits) { return static_cast<u32>(static_cast<s32>(value) >> bits); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// --- conversion through a stack temporary, 10 sites ---

// 0x0884DDA8 family (a0 = the output string, a1 unused, a2 = a count, a3 = pointer to the held object): `make` fills the
// temporary at sp+4, `convert` turns the object it wrote (asserted non-null) into a value; the temporary is released. With a
// positive count the held object's virtual +0x3C is forwarded to `set` (as 0/1 for the `as_bool` sites), otherwise `get`
// formats the value into the temporary at sp and that is assigned to the output (then released as well).
void convert_from_source(Runtime &rt, AllegrexContext &ctx, u32 make, u32 make_message, u32 convert, u32 held_message,
                         u32 set, u32 get, bool as_bool) {
    const u32 out = ctx.gpr[4];
    const u32 count = ctx.gpr[6];
    const u32 holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const u32 made = frame.at(4u);
    call(rt, ctx, make, {made});
    const u32 object = word(rt, made);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {make_message});
    const u32 converted = call(rt, ctx, convert, {object});
    call(rt, ctx, 0x08A5B9ECu, {made});
    if (static_cast<s32>(count) > 0) {
        const u32 held = word(rt, holder);
        if (held == 0u) call(rt, ctx, 0x08A5BB7Cu, {held_message});
        const u32 value = call_indirect(rt, ctx, word(rt, word(rt, held) + 0x3Cu), {held});
        ctx.gpr[2] = call(rt, ctx, set, {converted, as_bool ? (value != 0u ? 1u : 0u) : value});
        return;
    }
    const u32 text = call(rt, ctx, get, {converted});
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0u), text});
    if (out != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}


// 0x0883365C (a0 = the output string): looks an object up (0x088297A8, asserted non-null at 0x08C9A2F8), converts it
// (0x088294D0), asks 0x08891608 whether there is anything to write - if not, v0 = 0 - sizes it with 0x08892138 into
// 0x08B2B5E0, fills it with 0x08B79A88 from 0x088915E0's count and formats it into the output with 0x08A44D9C.

// 0x0885FD54 (a0 = self, a2 = third, a3 = fourth): sets the flag byte at +0x3FDB of the object at word(a0), takes the handle
// at that object's +0x5AC, waits the two conditions out (0x0885EBDC, then 0x088D6E9C and 0x0885E9B8, sleeping 0x3E80 with
// 0x08B2E2B8), then hands the handle+4 with a2/a3 and t0 = 0 to 0x088D5ED0 and finishes it with 0x088DE9CC/0x088D9FB4/0x088D8154.
// v0 = 1.

// 0x088AAE08 (a0 = self, a1 = second, a2 = third): makes a 0x20-byte local from 0x088A6088/0x088A0DD4, runs 0x08BAC9EC on the
// object's +0x4C and, when it produced an object (sp+4), decrements its counters at +4 and then at +8 (a counter that was 1
// runs the vtable's +8 / +0xC). v0 = 0 without an object, 1 when a counter was not the last, else the +0xC virtual's result.

// 0x088E7894 (a0 = self, a1..a3 = arguments, f12 = scale): the object at word(a0) hands +0x148 (a handle) and +0x14C (asked
// through 0x088F8D58), word(a0) itself through 0x088DAF88. The handle's virtual +0x30 gets eight arguments (a1..a3, 0, 0, the
// 0x088F8D58 answer, the 0x088DAF88 answer), then +0x44 gets a1 and the scale times 0x3E8E38E4, then the 0x088F8D58 answer's
// +0x1C gets 1, and the function ends in a tail call of that answer's +0x10 with 0.

// 0x089C0538 (a0 = the output string, a1 = source object, a2 = a count, a3 = pointer to the held object): with a positive
// count the held object's virtual +0x3C is stored as a flag byte at +0x260 of the object 0x089BEE4C looks up (asserted
// non-null); with a count of at most 0 that flag goes the other way round into the output through 0x08A85B1C. v0 = the last
// release.

// 0x089D9850 (a0 = destination object, a1 = pointer to the source object): builds the 0x18-byte wrapper at sp+4 (vtable
// 0x08CCD9D8 then 0x08CCD990, the shared empty block at +4/+0xC, -1 at +0x10, its own address at +0x14), lets the source's
// virtual +8 fill it, releases the block it names (0x08B60804/0x08B8542C when it is not the empty one), runs 0x089D86E8 with
// the destination, and releases the wrapper's block the same way. v0 is whatever the last step left there, as the asm.

// 0x089ECE50 (a0 = self): a destructor - stores the vtable 0x08CCFA30, runs 0x089EC798, frees the vector at +0x14
// (0x08C0A850, then 0x08A5BC54 of its (end - begin)/4 words), releases the smart pointer at +0x10, releases the two blocks at
// +8 and +4 (0x08B60804/0x08B8542C unless one is the empty block 0x08D74FD0) and finishes with 0x08B64654. v0 = that last
// call's result.

// 0x08B2C62C (a0 = tree, a1 = node, a2 = hint, a3 = alignment mask): the node's parent (+4) masked with -a3 gives the slot
// `target` = masked - hint. When that is not the node itself: below the tree's +0x54 limit the node is relinked into it
// (parent stored at target+4, the node's +0 the left child, the parent's +0 set when it is below the tree's +8), otherwise
// 0x08B2C42C/0x08B2C504 rebalance and give the target. Then a target whose +4 is within the limit of the mask is the answer,
// else 0x08B2C42C/0x08B2C504 rebalance again. v0 = the target.

// 0x08BBF9B8 (a0 = first source record, a1 = one past the last, a2 = destination): copies the 0x14-byte records with
// 0x08B9432C; after each, the destination's inner vector (+4: the word at +4 comes from the source's +4) is cleared, given
// (count << 4) bytes from 0x08B35DA0 where the count is the source's (end - begin)/0x10, filled with the source's range by
// 0x08BBEC68 and the record's +0x10 word copied. v0 = the destination past the last copied record.
void func_08BBF9B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 begin = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    u32 destination = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    if (begin == end) {
        ctx.gpr[2] = destination;
        return;
    }
    u32 source = begin;
    while (source != end) {
        const u32 next_source = source + 0x14u;
        if (destination != 0u) {
            const u32 vector = destination + 4u;
            call(rt, ctx, 0x08B9432Cu, {destination, source});
            const u32 count = sra(word(rt, source + 8u) - word(rt, source + 4u), 4);
            put(rt, destination + 4u, 0u);
            put(rt, vector + 4u, 0u);
            put(rt, vector + 8u, 0u);
            u32 buffer = 0u;
            u32 capacity_end = 0u;
            if (count != 0u) {
                buffer = call(rt, ctx, 0x08B35DA0u, {count << 4});
                capacity_end = buffer + (count << 4);
            }
            put(rt, vector + 4u, buffer);
            put(rt, vector, buffer);
            put(rt, vector + 8u, capacity_end);
            const u32 finish =
                call(rt, ctx, 0x08BBEC68u, {word(rt, source + 4u), word(rt, source + 8u), buffer, frame.at(0u)});
            put(rt, vector + 4u, finish);
            put(rt, destination + 0x10u, word(rt, source + 0x10u));
        }
        source = next_source;
        destination += 0x14u;
    }
    ctx.gpr[2] = destination;
}

// 0x08BF8ECC (a0 = first 8-byte element, a1 = one past the last): an insertion step of a sort. Each element from a0+8 on is
// keyed by its word's +0x134 (ties by its +4); one that compares below the first element's is shifted to the front by moving
// [begin, element) up one slot, otherwise 0x08BF8E6C places it. Nothing is returned (the asm never writes v0).

// 0x08C2C1FC (a0 = container, a1 = destination, a2 = source): moves the (end - source)/12 elements from source to destination
// (0x08A6A23C plus the word at +4 and, when the addresses differ, the smart pointer at +8 through 0x08A5BAD8), lets 0x08C2B500
// fix what is left, and shrinks the container's end (+4) by (source - destination) with its low two bits cleared.
// v0 = the entry destination.
void func_08C2C1FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 entry_destination = ctx.gpr[5];
    const u32 entry_source = ctx.gpr[6];
    u32 destination = entry_destination;
    u32 source = entry_source;
    GuestFrame frame(ctx, 0x40u);
    const u32 scaled = static_cast<u32>(sra(word(rt, self + 4u) - entry_source, 2)) * 0xAAAAAAABu;
    const s32 count = static_cast<s32>(scaled);
    for (s32 i = 0; i < count; ++i) {
        call(rt, ctx, 0x08A6A23Cu, {destination, source});
        put(rt, destination + 4u, word(rt, source + 4u));
        if (destination + 8u != source + 8u) call(rt, ctx, 0x08A5BAD8u, {destination + 8u, word(rt, source + 8u)});
        destination += 0xCu;
        source += 0xCu;
    }
    call(rt, ctx, 0x08C2B500u, {destination, word(rt, self + 4u), frame.at(0u)});
    put(rt, self + 4u, word(rt, self + 4u) - ((entry_source - entry_destination) & ~3u));
    ctx.gpr[2] = entry_destination;
}

} // namespace
} // namespace new_batch_main_957_p23
} // namespace gt::game

#define NEW957(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_957_p23::name, gt::ReturnKind::kind)

NEW957(0x08BBF9B8u, func_08BBF9B8, Word);
NEW957(0x08C2C1FCu, func_08C2C1FC, Word);
