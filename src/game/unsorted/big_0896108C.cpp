// 0x0896108C (a0 = holder, a1 = the 0x30-byte element to place): a sorted insert into a bounded array of element
// pointers. The holder's word +0 is the array of element pointers, +4 its capacity and +8 its count (+0xC mirrors the
// count). The elements stay sorted ascending by the float at +0xC.
//   * count 0: the element is copied onto the element word(array) points at; both counts become 1; v0 = 1.
//   * otherwise the array is walked from its start for the first element whose float is above the new one's:
//       - found, count < capacity: [position, end) shifts up one slot, position gets the pointer that sat at end
//         (the free element), the new element is copied onto it, both counts + 1; v0 = the new count;
//       - found, count >= capacity: nothing to drop in front of position = start (v0 = 0); otherwise
//         [start, position - 4) shifts down one slot, position - 4 gets the old first pointer and the element is
//         copied onto it (the lowest element falls out); the counts stay;
//       - not found, count < capacity: the element is copied onto word(end); counts + 1; v0 = the new count;
//       - not found, count >= capacity: like the full found case with position = end.
// In the two full-array cases that copy, v0 is the original's last copy-loop load (source word 0x20): the copy loop
// uses v0 / v1 / a0 / a1 as its temporaries and the function returns without setting v0 again.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>

namespace gt::game {
namespace big_0896108C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kElementBytes = 0x30u;

// Four words are loaded, then stored, per round (the original's loop); returns the first word of the last round
// (the original's v0 on leaving the loop).
u32 copy_element(Runtime &rt, u32 destination, u32 source) {
    u32 first_of_round = 0u;
    for (u32 offset = 0u; offset != kElementBytes; offset += 0x10u) {
        const u32 w0 = word(rt, source + offset), w1 = word(rt, source + offset + 4u);
        const u32 w2 = word(rt, source + offset + 8u), w3 = word(rt, source + offset + 0xCu);
        first_of_round = w0;
        put(rt, destination + offset, w0);
        put(rt, destination + offset + 4u, w1);
        put(rt, destination + offset + 8u, w2);
        put(rt, destination + offset + 0xCu, w3);
    }
    return first_of_round;
}

} // namespace

void func_0896108C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const s32 count = static_cast<s32>(word(rt, self + 8u));
    const u32 begin = word(rt, self);

    if (count == 0) {
        copy_element(rt, word(rt, begin), source);
        put(rt, self + 0xCu, 1u);
        put(rt, self + 8u, 1u);
        ctx.gpr[2] = 1u;
        return;
    }

    const u32 end = begin + (static_cast<u32>(count) << 2);
    // The first element whose float is above the new one's. position == end when there is none; a count whose byte size
    // wraps the address (end <= begin) never enters the walk and leaves position at begin, as the original does.
    u32 first = 0u;
    u32 position = begin;
    bool found = false;
    if (begin < end) {
        first = word(rt, begin);  // the original loads it in the delay slot of the jump into the walk
        const float wanted = float_at(rt, source + 0xCu);
        if (wanted < float_at(rt, first + 0xCu)) {
            found = true;
        } else {
            for (position = begin + 4u; position < end; position += 4u) {
                if (wanted < float_at(rt, word(rt, position) + 0xCu)) {
                    found = true;
                    break;
                }
            }
        }
    }

    const bool room = count < static_cast<s32>(word(rt, self + 4u));

    if (room) {
        // Found: the free element is the pointer past the live ones (word(end)) and [position, end) shifts up one slot;
        // not found: it is the pointer at position.
        const u32 free_element = word(rt, found ? end : position);
        if (found) {
            for (u32 at = end; at != position; at -= 4u) put(rt, at, word(rt, at - 4u));
            put(rt, position, free_element);
        }
        copy_element(rt, free_element, source);
        const u32 next = static_cast<u32>(count) + 1u;
        put(rt, self + 0xCu, next);
        put(rt, self + 8u, next);
        ctx.gpr[2] = next;
        return;
    }

    if (found && position == begin) {
        ctx.gpr[2] = 0u;
        return;
    }

    // Full: [begin, position - 4) shifts down, the old first pointer lands at position - 4 and takes the element.
    if (!found) first = word(rt, begin);
    const u32 last = position - 4u;
    for (u32 at = begin; at != last; at += 4u) put(rt, at, word(rt, at + 4u));
    put(rt, last, first);
    ctx.gpr[2] = copy_element(rt, first, source);
}

} // namespace big_0896108C
} // namespace gt::game

#define BIG1(address, name, kind) GT_DECOMP(address, gt::game::big_0896108C::name, gt::ReturnKind::kind)
BIG1(0x0896108Cu, func_0896108C, Word);
