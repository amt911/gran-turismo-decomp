// Big function 0x08A6EB58 (a0 = the result holder, a1 = a pointer to a cell holding the Adhoc value object).
// The object's toString (virtual slot 0xC) is copied into a std::string; the first occurrence of each of the two
// strings at 0x08CB07C4 / 0x08CB07C8 is then erased from it (one character at the found position, 0x08B8634C(text,
// pos, min(len - pos, 1), 0)), and the text is handed back as a new Adhoc string object through the holder
// (0x08A6D2D4, 0x08A5BAD8, 0x08A5B9EC). A position past the end reports through 0x08B5AEDC, which does not return.
// Every std::string is the libstdc++ copy-on-write one: the shared empty rep is 0x08D74FD0, the count at chars-4.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A6EB58 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest `jal` with its argument registers set as the original sets them before the `jal`.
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

constexpr u32 kEmptyStringRep = 0x08D74FD0u;

// The release of a std::string whose chars pointer is at `cell` (frame slot `frame_slot` is the unused allocator).
void release(Runtime &rt, AllegrexContext &ctx, u32 cell, u32 frame_slot) {
    const u32 rep = word(rt, cell) - 0xCu;
    if (rep == kEmptyStringRep) return;
    if (static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {rep + 8u, 0xFFFFFFFFu}).v0) > 0) return;
    (void)call_set(rt, ctx, 0x08B8542Cu, {rep, frame_slot});
}

} // namespace
} // namespace big_08A6EB58
} // namespace gt::game

