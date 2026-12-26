// Big function 0x08C4EB54 (a0 = a std::map<std::string, ...> header: root at +8, end node at +4, leftmost at +0xC;
// a1 = a pointer to the key's std::string text, whose length sits at text - 0xC): the "insert unique" lookup. It
// descends from the root comparing the key with each node's key text (node + 0x10) through the string compare 0x08B36170
// over the shorter length, goes left when the key sorts before the node and right otherwise, then decides between
// handing back the existing node (v1 = 0) and linking a new node through 0x08C4EA54 (v1 = 1). Twin of 0x08C01800
// (same instructions, other link helper at 0x08C4EA54 and the descent's loop at 0x08C4EB98). v1 is the word at sp+0xC
// of the original's frame, of which only the low byte is stored.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08C4EB54 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kCompare = 0x08B36170u;   // (a, b, length): memcmp-style compare of two texts
constexpr u32 kPredecessor = 0x08B5F174u; // the tree's in-order predecessor of a node
constexpr u32 kLink = 0x08C4EA54u;      // (tree, 0, parent, key holder): links a new node

} // namespace
} // namespace big_08C4EB54
} // namespace gt::game

