// Big function 0x08C33AE8 (a0 = the tree, a1 = a pointer to the key's std::string characters): the unique-insert of a
// red-black tree keyed by std::string (header at tree + 4, root at +8, leftmost at +0xC, a node's left / right at +8 /
// +0xC and its key's characters pointer at +0x10; a string's length is the word at chars - 0xC). The key is compared
// with each node's key (0x08B36170 on the common length, then the length difference), the search ends at a leaf, and
// when the key is not below the leaf's predecessor it is already in the tree: v0 = that node, byte 0 at sp + 0xC. Otherwise
// 0x08C339E8 inserts it (a1 = 0, a2 = the parent, a3 = the key holder) and v0 = the new node, byte 1.
// v1 = the word at sp + 0xC (the byte stored there plus the stack's other bytes).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08C33AE8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kMemcmp = 0x08B36170u;
constexpr u32 kPredecessor = 0x08B5F174u;
constexpr u32 kInsertNode = 0x08C339E8u;

} // namespace

} // namespace big_08C33AE8
} // namespace gt::game

