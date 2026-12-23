// 0x089BC7E4 (a0 = this, a1, a2 = map, a3 = list head of strings): after the same-arguments pass 0x08A7F3D0 it either
// registers `this`'s model object (this+0x3C) in the map `a2` or, when the list is not empty, checks the first string of
// the list against the literal at 0x08CA5D44. With an empty list and a model whose +4 is set, the key Ref of the global
// 0x08CF6F10 is looked up (0x08BFE7D0) in the map, inserted when missing (0x08BFEBAC), and the entry's value becomes
// a wrapper (0x08A7B544) of the key and the model. With a non-empty list whose first string equals the literal, that
// node leaves the list and the model's virtual method +0x100 (a1, map, list) runs; a fresh node holding the literal is
// then added in front of the list. The 0x08A5BB7C error stub is not used here, so every call goes through call_keep
// only for v0/v1/f0 as the callee left them.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089BC7E4 {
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

constexpr u32 kEmptyRep = 0x08D74FD0u;  // the shared empty string representation
constexpr u32 kLiteral = 0x08CA5D44u;

// Drops a reference of the string whose data pointer is `data` (representation 12 bytes before).
void release_string(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 rep = data - 0xCu;
    if (rep == kEmptyRep) return;
    if (static_cast<s32>(call_keep(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}).v0) > 0) return;
    call_keep(rt, ctx, 0x08B8542Cu, {rep, scratch});
}

} // namespace
} // namespace big_089BC7E4
} // namespace gt::game

