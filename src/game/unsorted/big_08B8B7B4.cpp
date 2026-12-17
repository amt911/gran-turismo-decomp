// Big function 0x08B8B7B4: the sift-down of a heap of 24-byte records (see the comment on the function).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B8B7B4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3).
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    take(ctx, result);
    return result.v0;
}
inline s32 signed_of(u32 value) { return static_cast<s32>(value); }

// 0x08B8B7B4: the sift-down of a heap of 24-byte records
// ---------------------------------------------------------------------------------------------------------------------------------------------------
// The records are 24 bytes: two words at +0 / +4 and a three-word vector at +8 (begin, end, capacity end); the comparator
// 0x08B8A72C reads the [begin, end) words of two of them. a1 is the hole the value must reach, a2 the count (the end index), a3
// the value (a record: its two words and its vector). The caller (0x08B8BC08) copies the value to a temporary and passes its
// address.
//
// The loop: while 2 * hole + 2 < count (signed `slt`), the two children are 2 * hole + 1 (left) and 2 * hole + 2 (right); when
// 0x08B8A72C(right, left) answers 0 the right child goes into the hole, else the left one: the chosen record's two words are
// copied and its vector move-assigned (0x08B8AD88) unless the destination tail is the source tail; the hole becomes that child.
// When the loop stops because the child index equals count, a lone left child (count - 1) is moved up the same way.
// Then the value a3 becomes a temporary record on the frame (its words copied, its vector copied with 0x08A5BC20 +
// 0x08B8A654 into sp + 0x10..0x18), pushed by 0x08B8B630(first, hole, a1, &temporary, capacity end), destroyed (0x08B8A644) and
// its storage freed (0x08A5BC54(begin, bytes, 4)).
// v0: the last call's, or - when nothing was allocated - the `sra` of (capacity end - begin) by one that the asm leaves in v0.
void func_08B8B7B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 start = ctx.gpr[5];
    const s32 count = signed_of(ctx.gpr[6]);
    const u32 value = ctx.gpr[7];
    GuestFrame frame(ctx, 0x60u);
    u32 hole = start;          // s5
    u32 position = start;      // s2: the hole index, and inside the loop body the chosen record's tail address
    u32 child = 2u * start + 2u;
    while (signed_of(child) < count) {
        const u32 left_index = child - 1u;
        const u32 left = first + 24u * left_index;    // s1
        const u32 right = first + 24u * child;        // s0
        // The four argument loads sit before the jal (a3 in its delay slot); the comparator gets right first.
        const bool left_chosen = call_set(rt, ctx, 0x08B8A72Cu,
                                          {word(rt, right + 8u), word(rt, right + 0xCu), word(rt, left + 8u), word(rt, left + 0xCu)}) != 0u;
        const u32 chosen = left_chosen ? left : right;
        const u32 chosen_tail = chosen + 8u;
        const u32 destination = first + 24u * hole;
        put(rt, destination, word(rt, chosen));
        put(rt, destination + 4u, word(rt, chosen + 4u));
        if (destination + 8u != chosen_tail) (void)call_set(rt, ctx, 0x08B8AD88u, {destination + 8u, chosen_tail});
        position = left_chosen ? left_index : child;
        hole = position;
        child = 2u * hole + 2u;
    }
    if (count == signed_of(child)) {  // a lone left child: the loop's child index reached count exactly
        const u32 single = child - 1u;
        const u32 source = first + 24u * single;
        const u32 destination = first + 24u * position;
        put(rt, destination, word(rt, source));
        put(rt, destination + 4u, word(rt, source + 4u));
        if (destination + 8u != source + 8u) (void)call_set(rt, ctx, 0x08B8AD88u, {destination + 8u, source + 8u});
        position = single;
    }
    const u32 record = frame.at(8u);           // sp + 8: the temporary record, its vector at +8 (sp + 0x10)
    const u32 source_tail = value + 8u;
    const u32 bytes = (word(rt, source_tail + 4u) - word(rt, source_tail)) & ~1u;
    put(rt, record + 0x10u, 0u);               // the `sw zero, 0x18(sp)` before the allocation
    put(rt, record + 4u, word(rt, value + 4u));
    put(rt, record, word(rt, value));
    put(rt, record + 8u, 0u);
    put(rt, record + 0xCu, 0u);
    const u32 storage = call_set(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    const u32 capacity_end = storage + bytes;
    put(rt, record + 0x10u, capacity_end);
    put(rt, record + 8u, storage);
    put(rt, record + 0xCu, storage);
    const u32 filled = call_set(rt, ctx, 0x08B8A654u, {word(rt, value + 8u), word(rt, source_tail + 4u), storage, frame.at(1u)});
    put(rt, record + 0xCu, filled);            // the delay slot of the push below
    (void)call_set(rt, ctx, 0x08B8B630u, {first, position, start, record, capacity_end});
    (void)call_set(rt, ctx, 0x08B8A644u, {word(rt, record + 8u), word(rt, record + 0xCu), frame.at(0u)});
    const u32 base = word(rt, record + 8u);
    const s32 half = static_cast<s32>(word(rt, record + 0x10u) - base) >> 1;
    if (base != 0u) {
        (void)call_set(rt, ctx, 0x08A5BC54u, {base, static_cast<u32>(half) << 1, 4u});
    } else {
        ctx.gpr[2] = static_cast<u32>(half);  // the `sra v0, v0, 1` the asm leaves in v0 when nothing is freed
    }
}

} // namespace
} // namespace big_08B8B7B4
} // namespace gt::game

GT_DECOMP(0x08B8B7B4u, gt::game::big_08B8B7B4::func_08B8B7B4, gt::ReturnKind::Word);
