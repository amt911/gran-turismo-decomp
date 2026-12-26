// Big function 0x08A3E02C: an Adhoc native taking (a0 = the result slot, a1 = a pointer to the Ref holding `self`).
//
// 0x08A3D8B0 casts the Ref to its class (null reports through 0x08A5BB7C) and the object's field +0x14 is a table
// header of two pointers: word 0 is the table in the machine's own byte order, word 1 the one in the other order
// (its words are byte-swapped on reading, the original's `wsbw`). Each table starts with the entry count (+0xC) and
// holds 16-byte entries from +0x10: a C-string pointer at +0x10 and a 32-bit number at +0x18.
// The native builds an Array (0x08A98C1C) of that many pairs: each pair is an Array of two, the first slot a String
// object (0x08B85EB8 builds the std::string, 0x08A6D2D4 the object) and the second an Int64 object (0x08A83160, the
// number sign-extended). The outer Array is assigned to the result slot (0x08A5BAD8) before the local Refs are
// released (0x08A5B9EC). v0 is the last call's, as the original's epilogue leaves it.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A3E02C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// The original's `wsbw`: the bytes of a word in reverse order.
u32 swap_bytes(u32 value) {
    return (value << 24) | ((value & 0xFF00u) << 8) | ((value >> 8) & 0xFF00u) | (value >> 24);
}

constexpr u32 kCastToSelf = 0x08A3D8B0u;
constexpr u32 kNewArray = 0x08A98C1Cu;
constexpr u32 kStringFromCString = 0x08B85EB8u;
constexpr u32 kNewString = 0x08A6D2D4u;
constexpr u32 kNewInt64 = 0x08A83160u;
constexpr u32 kExchangeAndAdd = 0x08B60804u;
constexpr u32 kStringRepDestroy = 0x08B8542Cu;
constexpr u32 kAssignRef = 0x08A5BAD8u;
constexpr u32 kReleaseRef = 0x08A5B9ECu;
constexpr u32 kNullRef = 0x08A5BB7Cu;
constexpr u32 kEmptyStringRep = 0x08D74FD0u;

} // namespace

} // namespace big_08A3E02C
} // namespace gt::game

