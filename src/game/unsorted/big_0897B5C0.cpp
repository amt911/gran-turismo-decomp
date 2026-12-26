// Big function 0x0897B5C0 (a0 = an object holding a circular list at +0x18 (the sentinel is a0 + 0x18, node: next +0, previous
// +4, payload holder +8) guarded by the LwMutex at +0x20; a1 = the pointer to the holder that receives the popped payload):
// under the lock, the last node is popped into *a1 (the payload moves through 0x08A5BAD8, the node is unlinked with
// 0x08B5C094, its payload released with 0x08A5B9EC and the 0xC-byte node freed with 0x08A5BC54); then, while nodes remain,
// the object *a1 is asked (its vtable slot 0x110, with the next tail's payload and node) whether that node goes too, and
// the loop pops it when the answer is non-zero. Returns 0 for an empty list and 1 otherwise.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0897B5C0 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kLockMutex = 0x08B344E0u;
constexpr u32 kUnlockMutex = 0x08B3457Cu;
constexpr u32 kAssignHolder = 0x08A5BAD8u;   // (holder *, new value)
constexpr u32 kUnlinkNode = 0x08B5C094u;
constexpr u32 kReleaseHolder = 0x08A5B9ECu;
constexpr u32 kFree = 0x08A5BC54u;           // (block, size, alignment)
constexpr u32 kNullReport = 0x08A5BB7Cu;
constexpr u32 kNullText = 0x08CA2F7Cu;
constexpr u32 kAcceptSlot = 0x110u;          // int accept(this, payload, node)

// Unlinks the node, releases its payload holder and frees it.
void drop_node(Runtime &rt, AllegrexContext &ctx, u32 node) {
    (void)call_guest(rt, ctx, kUnlinkNode, {node});
    (void)call_guest(rt, ctx, kReleaseHolder, {node + 8u});
    (void)call_guest(rt, ctx, kFree, {node, 0xCu, 4u});
}

} // namespace
} // namespace big_0897B5C0
} // namespace gt::game

