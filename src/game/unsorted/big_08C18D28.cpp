// Big function 0x08C18D28 (a0 = the sentinel of a circular list of 0x10-byte nodes): destroys every node. A node is
// {next +0, ?, string +8 (the characters of a libstdc++ copy-on-write std::string), holder +0xC}. For each node: a non-null
// holder at +0xC is released (0x08A5B930); the string is released (the shared empty rep at 0x08D74FD0 is left alone, else the
// reference count at chars-4 drops through 0x08B60804 and the last reference frees the rep with 0x08B8542C); then the node
// itself is freed (0x08A5BC54 with its size 0x10 and alignment 4). An empty list returns with v0 untouched.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08C18D28 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kEmptyStringRep = 0x08D74FD0u;
constexpr u32 kHolderRelease = 0x08A5B930u;
constexpr u32 kExchangeAndAdd = 0x08B60804u;  // __exchange_and_add(int *, int): the value before
constexpr u32 kStringRepDestroy = 0x08B8542Cu;
constexpr u32 kNodeFree = 0x08A5BC54u;        // (block, size, alignment)

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

} // namespace
} // namespace big_08C18D28
} // namespace gt::game

