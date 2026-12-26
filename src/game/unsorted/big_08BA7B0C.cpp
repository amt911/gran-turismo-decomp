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

} // namespace
} // namespace big_08BA7B0C
} // namespace gt::game

