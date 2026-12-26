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

} // namespace big_0896108C
} // namespace gt::game

#define BIG1(address, name, kind) GT_DECOMP(address, gt::game::big_0896108C::name, gt::ReturnKind::kind)
