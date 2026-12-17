// 0x089DCE68: rebuilds one of the two 16-byte-element vectors of a sequence object from the values of its holder's children (see the comment on the function). Written against the asm (tools.disasm).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089DCE68 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// Leave v0/v1/f0 as the callee left them: the next instruction sees them, and a callee that never writes v0 hands
// the caller's previous v0 on.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// A guest call whose argument registers are set as the original sets them (a0-a3, t0-t3 in order); v0 is the result.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments)
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    return call_keep(rt, ctx, target, arguments).v0;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0`: both registers are left as the original leaves them.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_keep(rt, ctx, ctx.gpr[2], arguments);
}
s32 signed_of(u32 value) { return static_cast<s32>(value); }

// The message the null checks pass to 0x08A5BB7C (an empty function in this build: the check only survives as the
// argument load).
constexpr u32 kNullMessage = 0x08CA74F8u;

// The +0x54 float of child `index` (built through the vtable's +0x84 into the frame slot at `slot_offset`): the
// float is stored at `destination` before the child is released (the asm's store sits in the release call's delay
// slot, so it lands before the call). v0 is the release's result.
void child_float(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 owner, u32 slot_offset, u32 index,
                 u32 destination) {
    const u32 slot = frame.at(slot_offset);
    call_virtual(rt, ctx, owner, 0x84u, {slot, owner, index});
    const u32 child = word(rt, slot);
    if (child == 0u) call(rt, ctx, 0x08A5BB7Cu, {kNullMessage});
    const GuestResult value = call_virtual(rt, ctx, child, 0x54u, {child});
    put_float(rt, frame.at(destination), value.f0);
    call(rt, ctx, 0x08A5B9ECu, {slot});
}

// std::vector<16-byte element>::resize `count` through the two guest helpers the original calls: the tail past
// `count` is erased when the vector is longer (0x08C06570(vector, first, last)), otherwise `count - size` copies of
// the 16 bytes at `fill` are inserted at the end (0x08C0729C(vector, position, n, value)).
void vector_resize(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 count, u32 fill) {
    const u32 begin = word(rt, vector + 0xCu);
    const u32 end = word(rt, vector + 0x10u);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 4);
    // the helpers take the std::vector object, which starts at +0xC of the sequence object's vector block
    const u32 object = vector + 0xCu;
    if (count < size) call(rt, ctx, 0x08C06570u, {object, begin + (count << 4), end});
    else call(rt, ctx, 0x08C0729Cu, {object, end, count - size, fill});
}
// The same three-field teardown as the vector's destructor: read the fields, zero them, then hand the old storage
// back (the element loop 0x08C06684 — empty for this trivial type — and the heap free 0x08B35254).
void vector_destroy(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 vector) {
    const u32 begin = word(rt, vector + 0xCu);
    const u32 end = word(rt, vector + 0x10u);
    put(rt, vector + 0xCu, 0u);
    put(rt, vector + 0x10u, 0u);
    put(rt, vector + 0x14u, 0u);
    ctx.gpr[2] = vector;  // the asm's v0 is still the vector at this call
    call(rt, ctx, 0x08C06684u, {begin, end, frame.at(0u)});
    if (begin != 0u) call(rt, ctx, 0x08B35254u, {begin});
}

// 0x089DCE68 (a0 = sequence object, a1 = pointer to its current holder): the object owns two vectors of 16-byte
// values at +0x110 and +0x11C; bit 9 of (a0+0x140 ^ 0x200) selects one. The holder object's vtable +0x7C gives the
// element count, its vtable +0x78 (of element 0) decides how the values are built:
//  - count 0: the vector is destroyed;
//  - +0x78 count 0: one element, holding the +0x54 float of up to four children (vtable +0x84), the rest 1.0f;
//  - otherwise: `count` elements, each holding three (child kind 3) or four (kind 4) +0x54 floats of its children,
//    the missing one 1.0f. A kind that is neither leaves the value as it was (1.0f from the fill on the first pass).
void func_089DCE68(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0xA0u);
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    const u32 variant = ((word(rt, self + 0x140u) ^ 0x200u) >> 9) & 1u;
    const u32 vector = self + 0x110u + variant * 12u;
    const u32 values = frame.at(0x60u);  // the four floats an element is built from
    u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {kNullMessage});
    const u32 total = call_virtual(rt, ctx, object, 0x7Cu, {object}).v0;
    if (total == 0u) {
        vector_destroy(rt, ctx, frame, vector);
        return;
    }
    // Element 0's +0x78 count: zero means the whole vector collapses to one element.
    object = word(rt, holder);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {kNullMessage});
    call_virtual(rt, ctx, object, 0x84u, {frame.at(0x24u), object, 0u});
    const u32 first = word(rt, frame.at(0x24u));
    if (first == 0u) call(rt, ctx, 0x08A5BB7Cu, {kNullMessage});
    const u32 count = call_virtual(rt, ctx, first, 0x78u, {first}).v0;
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x24u)});
    if (count == 0u) {
        // The four values start at 1.0f, then each of up to four children's +0x54 float replaces one of them.
        ctx.fpr[0] = 1.0f;  // `mtc1 $at, $f0`: the register the values are stored from, and what a callee leaving f0 alone returns
        for (u32 slot = 0x60u; slot <= 0x6Cu; slot += 4u) put_float(rt, frame.at(slot), 1.0f);
        u32 index = 0u;
        while (index != total && index != 4u) {
            const u32 owner = word(rt, holder);
            if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {kNullMessage});
            call_virtual(rt, ctx, owner, 0x84u, {frame.at(4u), owner, index});
            const u32 child = word(rt, frame.at(4u));
            if (child == 0u) call(rt, ctx, 0x08A5BB7Cu, {kNullMessage});
            const GuestResult value = call_virtual(rt, ctx, child, 0x54u, {child});
            put_float(rt, frame.at(0x60u + index * 4u), value.f0);
            ++index;
            call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
        }
        // Exactly one element, written from the four values.
        ctx.fpr[0] = 1.0f;  // `mtc1 $at, $f0` (089DD3D0)
        for (u32 slot = 0x40u; slot <= 0x4Cu; slot += 4u) put_float(rt, frame.at(slot), 1.0f);
        vector_resize(rt, ctx, vector, 1u, frame.at(0x40u));
        call(rt, ctx, 0x089641C4u, {word(rt, vector + 0xCu), values});
        return;
    }
    // One element per count: the fill value (8 floats, all 1.0f) is at sp+0x50.
    ctx.fpr[0] = 1.0f;  // `mtc1 $at, $f0` (089DCF54)
    for (u32 slot = 0x50u; slot <= 0x6Cu; slot += 4u) put_float(rt, frame.at(slot), 1.0f);
    vector_resize(rt, ctx, vector, total, frame.at(0x50u));
    u32 index = 0u;
    do {
        const u32 owner = word(rt, holder);
        if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {kNullMessage});
        call_virtual(rt, ctx, owner, 0x84u, {frame.at(0x28u), owner, index});
        const u32 child = word(rt, frame.at(0x28u));
        if (child == 0u) call(rt, ctx, 0x08A5BB7Cu, {kNullMessage});
        const u32 kind = call_virtual(rt, ctx, child, 0x7Cu, {child}).v0;
        if (kind == 3u) {
            child_float(rt, ctx, frame, child, 0x20u, 0u, 0x60u);
            child_float(rt, ctx, frame, child, 0x1Cu, 1u, 0x64u);
            child_float(rt, ctx, frame, child, 0x18u, 2u, 0x68u);
            put_float(rt, frame.at(0x6Cu), 1.0f);
        } else {
            // The original dispatches a second time through +0x7C for the other kinds (it does not reuse the
            // first result across the call).
            const u32 again = word(rt, frame.at(0x28u));
            if (again == 0u) call(rt, ctx, 0x08A5BB7Cu, {kNullMessage});
            if (call_virtual(rt, ctx, again, 0x7Cu, {again}).v0 == 4u) {
                child_float(rt, ctx, frame, again, 0x14u, 0u, 0x60u);
                child_float(rt, ctx, frame, again, 0x10u, 1u, 0x64u);
                child_float(rt, ctx, frame, again, 0x0Cu, 2u, 0x68u);
                child_float(rt, ctx, frame, again, 0x08u, 3u, 0x6Cu);
            }
        }
        call(rt, ctx, 0x089641C4u, {word(rt, vector + 0xCu) + (index << 4), values});
        ++index;
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0x28u)});
    } while (index != total);
}

} // namespace
} // namespace big_089DCE68
} // namespace gt::game

GT_DECOMP(0x089DCE68u, gt::game::big_089DCE68::func_089DCE68, gt::ReturnKind::Word);
