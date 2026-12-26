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

} // namespace
} // namespace big_089DCE68
} // namespace gt::game

