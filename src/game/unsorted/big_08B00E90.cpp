// Big function 0x08B00E90 (a0 = the owner whose halfword +0xEC is a head index and whose halfword +0xE2 is a mask,
// a1 = the container: +0 the table of 0xF0-byte records (halfword +0xE2 = their flags), +0x44 the vector of 8-byte
// elements {halfword flags, halfword record, ?, halfword next}).
// Walks the chain of elements that starts at the element the owner's head index names (a negative head is "no chain").
// An element whose flag bit 0 is set, or whose record's flags share bit 2 with the owner's mask, is kept and the walk
// moves on to its next element; any other element is removed from its chain by 0x08C46854 (it fills a replacement
// iterator on the frame and updates the chain block on the frame) and released with 0x08B016F4. At the end the head
// index of the owner is stored back from the chain block's first halfword (the removals may have changed it).
// The two blocks live on the frame because the callees take their addresses: the chain block at +0x60 {halfword head,
// halfword -1, count, vector *} and the iterator at +0x80 {?, vector *, element, flags}; 0x08C46854 writes its answer
// to +0x90 and the original copies it back over the iterator.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B00E90 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kChainRemove = 0x08C46854u;
constexpr u32 kElementRelease = 0x08B016F4u;

// A guest `jal`: v0 / v1 / f0 afterwards are the callee's; the argument registers hold what the caller set.
void call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
u32 half(Runtime &rt, u32 address) { return rt.memory().load16(address); }

} // namespace

} // namespace big_08B00E90
} // namespace gt::game

