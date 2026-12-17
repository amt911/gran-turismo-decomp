// Big function 0x08BA7B0C (a0 = the vector of 8-byte entries {word, counted pointer} whose end pointer is at +4,
// a1 = destination iterator, a2 = source iterator inside the same vector). The vector's erase-by-move: copies the
// entries [a2, end) down to a1 (the word is copied, and the counted pointer is replaced: the new one is retained with
// an atomic increment of its count at +4, the old one released with an atomic decrement; when the count was 1 its
// virtual slot 8 disposes it and when the weak count at +8 was then 1 its virtual slot 0xC destroys it). The entries
// left over [dst end, end) are destroyed with 0x08BA7AC8(dst end, end, sp) and the vector's end moves back by the
// bytes erased. v0 = the destination iterator.
// The original's ll/sc loops are plain read-modify-writes here (the gate is single-threaded).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08BA7B0C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kDestroyRange = 0x08BA7AC8u;

// A guest call as the compiler issues it: v0 / v1 / f0 keep the callee's values.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0`: v0 starts as the target.
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + slot);
    ctx.gpr[3] = table;
    ctx.gpr[2] = target;
    return call_full(rt, ctx, target, {object});
}
// ll / addiu / sc on the word at `address`: returns the word before.
u32 fetch_add(Runtime &rt, u32 address, u32 delta) {
    const u32 old = word(rt, address);
    put(rt, address, old + delta);
    return old;
}

void func_08BA7B0C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 vector = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    put(rt, frame.at(0x10u), source);
    const s32 count = static_cast<s32>(word(rt, vector + 4u) - source) >> 3;
    u32 to = destination;
    u32 from = source;
    for (s32 index = 0; index < count; ++index, to += 8u, from += 8u) {
        const u32 old_pointer = word(rt, to + 4u);
        put(rt, to, word(rt, from));
        const u32 new_pointer = word(rt, from + 4u);
        if (new_pointer == old_pointer) continue;
        if (new_pointer != 0u) fetch_add(rt, new_pointer + 4u, 1u);
        const u32 released = word(rt, to + 4u);
        if (released != 0u) {
            if (fetch_add(rt, released + 4u, 0xFFFFFFFFu) != 1u) {
                put(rt, to + 4u, new_pointer);
                continue;
            }
            call_virtual(rt, ctx, released, 8u);
            if (fetch_add(rt, released + 8u, 0xFFFFFFFFu) != 1u) {
                put(rt, to + 4u, new_pointer);
                continue;
            }
            call_virtual(rt, ctx, released, 0xCu);
        }
        put(rt, to + 4u, new_pointer);
    }
    call_full(rt, ctx, kDestroyRange, {to, word(rt, vector + 4u), frame.at(0u)});
    const u32 erased = (word(rt, frame.at(0x10u)) - destination) & ~7u;
    put(rt, vector + 4u, word(rt, vector + 4u) - erased);
    ctx.gpr[2] = destination;
}

} // namespace
} // namespace big_08BA7B0C
} // namespace gt::game

GT_DECOMP(0x08BA7B0Cu, gt::game::big_08BA7B0C::func_08BA7B0C, gt::ReturnKind::Word);
