// 0x08A7A0D8 (a0 = an Adhoc dictionary object whose +0x10 is its tree, a1 = the key std::string *, a2 = a Ref * to
// the value): `dictionary[key] = value`, the tree being a std::map<std::string, Ref> (header 0x240 bytes: end node
// at +4, root +8, ends +0xC / +0x10, node count +0x14; nodes 0x18 bytes: Ref at +0x14, key at +0x10):
//   * no tree yet: a null value does nothing; otherwise the tree is allocated (0x08A5BC20), the key's place found
//     (0x08C25AF4) and, when the key is not there, a node inserted (0x08C25E64) holding a copy of the key;
//   * a tree without the key (0x08C25C78): the same, again only for a non-null value;
//   * a tree with the key: a non-null value is handed to the held object's vtable slot 0x64 when that object's slot 0x28
//     says so, else assigned into the node's Ref (0x08A5BAD8); a null value removes the node (0x08B5F444, frees it)
//     and drops the count;
//   * the paths that touched an existing node end by freeing a tree left empty (0x08C25BFC, 0x08A5BC54).
// The return is v0 as the original leaves it.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A7A0D8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kFind = 0x08C25C78u;
constexpr u32 kLowerBound = 0x08C25AF4u;
constexpr u32 kInsert = 0x08C25E64u;
constexpr u32 kErase = 0x08B5F444u;
constexpr u32 kTreeDestroy = 0x08C25BFCu;
constexpr u32 kAlloc = 0x08A5BC20u;
constexpr u32 kFree = 0x08A5BC54u;
constexpr u32 kAssign = 0x08A5BAD8u;
constexpr u32 kClearRef = 0x08A76AA0u;
constexpr u32 kCopyRef = 0x08A76ABCu;
constexpr u32 kStringCopy = 0x08A6972Cu;
constexpr u32 kStringDestroy = 0x08A69D68u;
constexpr u32 kDestroy = 0x08A5B9ECu;
constexpr u32 kNullCheck = 0x08A5BB7Cu;
constexpr u32 kHolderText = 0x08CB0E38u;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

} // namespace
} // namespace big_08A7A0D8
} // namespace gt::game

