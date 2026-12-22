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

void func_08C0D100(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = ctx.gpr[4];
    const u32 position = ctx.gpr[5];
    const u32 value = ctx.gpr[6];
    GuestFrame frame(ctx, 0x80u);
    u32 end = word(rt, vector + 4u);
    if (end == word(rt, vector + 8u)) {
        // Full: 2 * size elements (0x40 bytes when empty), the element at position, then the tail.
        const u32 begin = word(rt, vector);
        s32 size = static_cast<s32>(end - begin) >> 6;
        if (static_cast<u32>(size) == kElementLimit) {
            // std::__throw_length_error("vector::_M_insert_aux"): does not return.
            call(rt, ctx, kThrowLength, {0x08CA85BCu});
            return;
        }
        u32 bytes;
        if (size == 0) {
            bytes = kElementSize;
        } else {
            const u32 doubled = static_cast<u32>(size) << 1;
            bytes = doubled < static_cast<u32>(size) ? 0u - kElementSize : doubled << 6;
        }
        const u32 fresh = call(rt, ctx, kElementAllocate, {bytes, 4u});
        const u32 constructed = call(rt, ctx, kElementCopyRange, {word(rt, vector), position, fresh, frame.at(2u)});
        if (constructed != 0u) {
            element_copy_value(rt, constructed, value);
            put(rt, constructed, kElementVtable);  // delay slot of the first call
            call(rt, ctx, kElementCopy, {constructed + 0x20u, value + 0x20u});
            call(rt, ctx, kElementCopy, {constructed + 0x30u, value + 0x30u});
        }
        const u32 end_stale = word(rt, vector + 4u);
        const u32 copied_to = call(rt, ctx, kElementCopyRange,
                                   {position, end_stale, constructed + kElementSize, frame.at(1u)});
        const u32 begin_again = word(rt, vector);
        call(rt, ctx, kElementDestroyRange, {begin_again, word(rt, vector + 4u), frame.at(0u)});
        const u32 begin_final = word(rt, vector);
        if (begin_final != 0u) {
            const u32 used = word(rt, vector + 8u) - begin_final;
            const u32 bytes_used = static_cast<u32>(static_cast<s32>(used) >> 6) << 6;
            call(rt, ctx, kElementDeallocate, {begin_final, bytes_used, 4u});
        }
        const u32 new_end = fresh + bytes;
        put(rt, vector + 8u, new_end);
        put(rt, vector + 4u, copied_to);
        put(rt, vector, fresh);
        ctx.gpr[2] = new_end;
        return;
    }
    if (end != 0u) {
        // Move the last element into the slot being appended, so the insert has a hole to shift into.
        const u32 last = end - kElementSize;
        element_copy_value(rt, end, last);
        put(rt, end, kElementVtable);  // delay slot of the first call
        call(rt, ctx, kElementCopy, {end + 0x20u, last + 0x20u});
        call(rt, ctx, kElementCopy, {end + 0x30u, last + 0x30u});
        end = word(rt, vector + 4u);
    }
    put(rt, vector + 4u, end + kElementSize);
    // The value's own copy on the frame: vtable at +4, its body from +8, members at +0x24 / +0x34.
    put(rt, frame.at(4u), kElementVtable);
    put(rt, frame.at(8u), word(rt, value + 4u));
    put(rt, frame.at(0xCu), word(rt, value + 8u));
    for (u32 index = 0u; index < 5u; ++index)
        put_float(rt, frame.at(0x10u + 4u * index), float_at(rt, value + 0xCu + 4u * index));
    call(rt, ctx, kElementCopy, {frame.at(0x24u), value + 0x20u});
    call(rt, ctx, kElementCopy, {frame.at(0x34u), value + 0x30u});
    const u32 new_end = word(rt, vector + 4u);
    const u32 hole = new_end - 2u * kElementSize;
    const s32 moves = static_cast<s32>(hole - position) >> 6;
    for (s32 index = 0; index < moves; ++index) {
        const u32 target = hole - static_cast<u32>(index) * kElementSize;
        const u32 source = hole - (static_cast<u32>(index) + 1u) * kElementSize;
        element_copy_value(rt, target, source);
        call(rt, ctx, kElementAssign, {target + 0x20u, source + 0x20u});
        call(rt, ctx, kElementAssign, {target + 0x30u, source + 0x30u});
    }
    put_float(rt, position + 0xCu, float_at(rt, frame.at(0x10u)));
    put_float(rt, position + 0x10u, float_at(rt, frame.at(0x14u)));
    put(rt, position + 4u, word(rt, frame.at(8u)));
    put_float(rt, position + 0x14u, float_at(rt, frame.at(0x18u)));
    put_float(rt, position + 0x18u, float_at(rt, frame.at(0x1Cu)));
    put_float(rt, position + 0x1Cu, float_at(rt, frame.at(0x20u)));
    put(rt, position + 8u, word(rt, frame.at(0xCu)));
    call(rt, ctx, kElementAssign, {position + 0x20u, frame.at(0x24u)});
    call(rt, ctx, kElementAssign, {position + 0x30u, frame.at(0x34u)});
    put(rt, frame.at(4u), kElementVtable);
    call(rt, ctx, kElementDestroy, {frame.at(0x34u)});
    call(rt, ctx, kElementDestroy, {frame.at(0x24u)});
    ctx.gpr[2] = call(rt, ctx, kElementDestroyAll, {frame.at(4u)});
}

} // namespace
} // namespace big_08C0D100
} // namespace gt::game

GT_DECOMP(0x08C0D100u, gt::game::big_08C0D100::func_08C0D100, gt::ReturnKind::Word);
