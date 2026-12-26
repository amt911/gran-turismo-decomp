// 0x08A7D710 (a0 = result slot, a1 = list object, a2 = out holder, a3 = source vector of Refs): turns the elements of
// `source` into objects chained through `out`. The element count is 0x08A759BC (size - 1, or 1 for a short vector).
// Element 0 decides the kind: its object is compared with the two singletons at 0x08CF6F04 / 0x08CF6F18, and either a
// new value object is built from the next element (0x08A7B544, out takes it) or the list object's virtual method
// +0x10C(list, out, element 0) fills `out`. Then, when `out` holds an object, every further element goes through
// that object's virtual method +0x1C and the list's +0x10C; an emptied `out` gives the result the null Ref
// (0x08CF6ED8), otherwise the result takes the list Ref. The 0x08A5BB7C error stub is a `jr ra` that leaves
// v0/v1/f0 alone, so every call goes through call_keep. Returns the result slot (a0).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A7D710 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

constexpr u32 kNullRef = 0x08CF6ED8u;

// Stores `value` in a stack slot and builds a Ref from it (0x08A7C0E0 takes a pointer to the pointer).
void make_ref(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 slot, u32 object) {
    rt.memory().store32(slot, object);
    call_keep(rt, ctx, 0x08A7C0E0u, {destination, slot});
}

// Stores the pointer (the value of the Ref at `node`) of a new value object in `out`: out = new, then releases.
void assign_out(Runtime &rt, AllegrexContext &ctx, u32 out, u32 holder) {
    if (out != holder) call_keep(rt, ctx, 0x08A5BAD8u, {out, word(rt, holder)});
}

} // namespace
} // namespace big_08A7D710
} // namespace gt::game

