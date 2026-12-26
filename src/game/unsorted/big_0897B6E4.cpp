// 0x0897B6E4 (a0 = this): drains a work queue. 0x0897B5C0(this, ref) pops the last node of the list at this+0x18 into
// the Ref at sp (it answers 1 when it popped, 0 when the list was empty); the popped object's virtual method +0x108 runs,
// and the loop goes on while the bit (count - 1) of the bitset at this+0x7C (count at this+0x80) is set. Then the object
// at this+0x180 goes through 0x089ABF68 and 0x089A9570, byte +0x1B5 is cleared and the Ref is released.
// The 0x08A5BB7C error stub is a `jr ra` that leaves v0/v1/f0 alone, so every call goes through call_keep.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0897B6E4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// Is bit (count - 1) of the bitset set? The original's signed division by 32 (a negative index reads the word before).
bool last_bit_set(Runtime &rt, u32 bitset, s32 count) {
    const s32 index = count - 1;
    const u32 correction = static_cast<u32>(index >> 31) >> 27;  // 31 when negative, else 0
    const s32 adjusted = index < 0 ? count + 0x1E : index;
    u32 address = bitset + static_cast<u32>(adjusted >> 5) * 4u;
    s32 bit = static_cast<s32>(((static_cast<u32>(index) + correction) & 0x1Fu) - correction);
    if (bit < 0) {
        bit += 0x20;
        address -= 4u;
    }
    return (word(rt, address) & (1u << static_cast<u32>(bit))) != 0u;
}

} // namespace
} // namespace big_0897B6E4
} // namespace gt::game

