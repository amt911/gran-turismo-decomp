// 0x088EC61C (a0 = unused, a1 = the argument, a2 = the state block): claims the guard word at state + 0x4E8
// (0 becomes 2 through an ll/sc pair; 4 is somebody else's claim and also lets the call go on; any other
// value sleeps 0x1F4 through 0x08B2E2B8 and looks again), asks the object at state + 0x538 through its
// virtual +0x74 for the answer (a pointer to a signed byte or 0) and clears that answer in the four
// 0x28-byte records from state + 4 + 0x28 * i (the words at +0x4EC / +0x4F0 are the ring's two indices, the
// walk steps by one modulo 4 until it meets the end index). When the answer's byte is 0..3 the callback at
// state + 0xB8 runs with (byte, word state + 0xBC), then under the lock state + 0xC4 (0x08B344E0 / 0x08B3457C)
// the halfword at table[byte] (table = word state + 0x11C) becomes -1 and the table's byte +0x1A 0 (the store
// sits in the unlock call's delay slot, so it happens before the call), and the slot 0x088EEE98(word
// state + 0x118, byte) loses its first word. The guard is cleared again when it still holds 2.
// v0 = 1 (the result of the last store-conditional).
// The ll/sc pairs run on one core here, so each is a plain read-modify-write.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088EC61C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kSleep = 0x08B2E2B8u;       // (milliseconds)
constexpr u32 kLock = 0x08B344E0u;        // (lock *)
constexpr u32 kUnlock = 0x08B3457Cu;      // (lock *)
constexpr u32 kSlotAddress = 0x088EEE98u; // (table *, index) -> slot address
constexpr u32 kGuardOffset = 0x4E8u;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

} // namespace
} // namespace big_088EC61C
} // namespace gt::game

