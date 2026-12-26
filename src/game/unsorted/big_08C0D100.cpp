// 0x08C0D100 (a0 = vector, a1 = position, a2 = value): std::vector<Element>::insert(position, value) for the 0x40-byte element
// (vtable 0x08CCFC90 at +0, two words, five floats +0xC..+0x1C, and two 0x10-byte sub-vectors at +0x20 / +0x30 with their own
// copy (0x089FA280), assign (0x089FB570) and destroy (0x089F9B74)). Vector = {begin +0, end +4, capacity +8}.
// With room left the last element is copied to the end, the value is copied to a temporary on the frame (sp+4), the elements from
// the position are shifted up by one assignment each, and the temporary is assigned to the position. Full: a vector of twice the
// size is allocated (0x08A5BC20), the two ranges are copied around the new element, the old buffer is destroyed and freed.
// Repaired from the 2026-12-16 draft: no hand-made prologue spills (GuestFrame only); the throw helper is a plain call + return.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08C0D100 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

constexpr u32 kElementSize = 0x40u;
constexpr u32 kElementLimit = 0x3FFFFFFu;
constexpr u32 kThrowLength = 0x08B5ADDCu;
constexpr u32 kElementVtable = 0x08CCFC90u;
constexpr u32 kElementCopy = 0x089FA280u;        // copy-constructs a member: (dest, source)
constexpr u32 kElementAssign = 0x089FB570u;      // assigns a member: (dest, source)
constexpr u32 kElementDestroy = 0x089F9B74u;     // destroys a member: (member)
constexpr u32 kElementDestroyAll = 0x089D6684u;  // destroys an element: (element)
constexpr u32 kElementCopyRange = 0x08BE8588u;   // copy-constructs [a0, a1) at a2: (from, to, dest, flag)
constexpr u32 kElementDestroyRange = 0x08BE5988u;
constexpr u32 kElementAllocate = 0x08A5BC20u;
constexpr u32 kElementDeallocate = 0x08A5BC54u;

// The bits the original copies behind the vtable: two words and five floats.
void element_copy_value(Runtime &rt, u32 dest, u32 source) {
    const u32 first = word(rt, source + 4u);
    const u32 second = word(rt, source + 8u);
    const float f0 = float_at(rt, source + 0xCu);
    const float f1 = float_at(rt, source + 0x10u);
    const float f2 = float_at(rt, source + 0x14u);
    const float f3 = float_at(rt, source + 0x18u);
    const float f4 = float_at(rt, source + 0x1Cu);
    put(rt, dest + 4u, first);
    put(rt, dest + 8u, second);
    put_float(rt, dest + 0xCu, f0);
    put_float(rt, dest + 0x10u, f1);
    put_float(rt, dest + 0x14u, f2);
    put_float(rt, dest + 0x18u, f3);
    put_float(rt, dest + 0x1Cu, f4);
}

} // namespace
} // namespace big_08C0D100
} // namespace gt::game

