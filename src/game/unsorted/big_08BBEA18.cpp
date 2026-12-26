// Big function 0x08BBEA18 (a0 = the sentinel of a circular list of nodes; node: next +0, previous +4, name text pointer +8, owner
// holder +0x10, flag byte +0x14, element list header +0x18 (head, tail, count)): destroys the nodes that are idle: a node whose flag byte at +0x14 is set, or whose owner holder has a non-zero word at +4, is
// kept (the walk goes on to the next one); the others are unlinked first (0x08B5C094). For each node taken, its elements are destroyed (each
// one erased from the header with 0x08BBD1B8, which reads the element pointer and the previously destroyed one from the frame
// words at sp+4 / sp+8, then its virtual slot 4 runs), the owner holder's use count at +8 is dropped (when it was 1 the owner's own
// virtual slot 0xC runs with the owner), the name text (a counted std::string: use count at text - 4, the shared empty text at 0x08D75298 is
// left alone) is released (0x08B60804 / 0x08B93554) and the node is freed (0x08B35254).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08BBEA18 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kEmptyText = 0x08D75298u;      // the shared empty counted text (its characters would start at +0xC)
constexpr u32 kExchangeAndAdd = 0x08B60804u; // (counter *, delta): the use count after the update
constexpr u32 kTextDestroy = 0x08B93554u;    // (text rep, frame): frees a counted text
constexpr u32 kFree = 0x08B35254u;
constexpr u32 kEraseElement = 0x08BBD1B8u;   // (element list header, pointer to {element, previous})
constexpr u32 kUnlinkNode = 0x08B5C094u;

} // namespace
} // namespace big_08BBEA18
} // namespace gt::game

