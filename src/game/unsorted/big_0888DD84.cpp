// Big function 0x0888DD84 (a0 = owner, a1 = the course object the lookups take, a2 = u16 entry ids, a3 = count).
// Rewritten from the asm after the real-route fast gate dropped the first reading (RAM at 0x09419A69). The first reading
// skipped 0x0888A878 when the entry's flag byte (+0x11) is clear (the asm's `beqz` goes straight to the call), stored
// the lookup at +0xF0 only when the owner is not in state 1 (the store sits in a delay slot, so it always runs), took
// the flag's compare value from the sample call's $a1 (the delay slot clears it) and word-copied the entry record over
// its padding (the original copies bytes and words field by field).
//
// For every id: the entry record (0x088DA788) is snapshot into the frame at +0xB8, the entry's tables are fixed up,
// then the per-entry checks run; a second pass hands one descriptor per id to the list at owner + 0x18. v0 is the
// list's answer of the last id, the scene word when the count is not positive, or 0 on the early exit.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0888DD84 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A direct `jal`: v0 / v1 / f0 of the callee stay in the context, as the instruction after the delay slot sees them.
GuestResult call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

u32 half(Runtime &rt, u32 address) { return rt.memory().load16(address); }
u32 byte(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// The entry record (a0 + 0xB8 in the frame): every word and the byte fields the original copies, and only those. The
// padding after the byte fields at +0x34, +0x3C, +0x48 and +0x198 (and the two bytes after +0x199) stays untouched.
void copy_record(Runtime &rt, u32 destination, u32 source) {
    for (u32 offset = 0u; offset < 0x1CCu; offset += 4u) {
        if (offset == 0x34u || offset == 0x3Cu || offset == 0x48u || offset == 0x198u) {
            put8(rt, destination + offset, byte(rt, source + offset));
            if (offset == 0x198u) put8(rt, destination + offset + 1u, byte(rt, source + offset + 1u));
            continue;
        }
        put(rt, destination + offset, word(rt, source + offset));
    }
}

} // namespace
} // namespace big_0888DD84
} // namespace gt::game

