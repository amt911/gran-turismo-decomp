// 0x08A79AEC (a0 = the Adhoc result holder, a1 = a collection object, NOT a Ref): the collection's copy, as a new
// Adhoc value handed back through the holder:
//   * an array (vtable slot 0x78): a new array of the same size (slot 0x7C, 0x08A98C1C) whose elements are copied
//     one by one (slot 0x84 builds each into a frame Ref, 0x08A5BAD8 assigns it into the new element);
//   * a dictionary (vtable slot 0x90): a new dictionary (0x08A813F4) filled by walking the source with its iterator
//     (slot 0xA8; the iterator's slot 0x8 asks whether another pair is left, slot 0xC steps and builds the pair
//     array), each pair's element 0 / 1 (slot 0x84) given to the new dictionary's slot 0xA0 (set);
//   * anything else: the holder is cleared (0x08A76AA0).
// A null Ref sends the error 0x08A5BB7C (the original goes on reading through it). The result is the holder.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A79AEC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kNewArray = 0x08A98C1Cu;
constexpr u32 kNewDictionary = 0x08A813F4u;
constexpr u32 kAssign = 0x08A5BAD8u;
constexpr u32 kCopyRef = 0x08A76ABCu;
constexpr u32 kClearRef = 0x08A76AA0u;
constexpr u32 kDestroy = 0x08A5B9ECu;
constexpr u32 kNullCheck = 0x08A5BB7Cu;
constexpr u32 kIteratorText = 0x08CB0E90u;
constexpr u32 kDictionaryText = 0x08CB0F20u;
constexpr u32 kPairText = 0x08CB0E38u;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A virtual call: the slot of the object's vtable.
u32 slot(Runtime &rt, u32 object, u32 offset) { return word(rt, word(rt, object) + offset); }

// The original's `bnez ref; error` before it reads through a Ref's object.
u32 checked(Runtime &rt, AllegrexContext &ctx, u32 ref_slot, u32 text) {
    const u32 object = word(rt, ref_slot);
    if (object == 0u) (void)call(rt, ctx, kNullCheck, {text});
    return object;
}

} // namespace
} // namespace big_08A79AEC
} // namespace gt::game

