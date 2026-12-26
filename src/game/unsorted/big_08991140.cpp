// 0x08991140 (a0 = self): the destructor of the class whose vtable is 0x08CCC840 (0x08CCCA9C at +0x38), one of two
// identical compiled copies (the other is at 0x089912E8). It stamps its own vtables, replaces the Ref at +0x12C by an
// empty one (0x08A399C0), destroys the 128 std::string slots at +0x228..+0x428 from the last to the first, frees the
// two word vectors at +0x214 and +0x1FC, destroys the string at +0x160, restores the base vtable of the sub-object
// at +0x130 (0x0897D548), releases the Ref at +0x12C and runs the base destructor 0x08995714.
// Every std::string is the libstdc++ copy-on-write one: a string whose characters sit right after the shared empty
// rep (0x08D74FD0) is skipped, otherwise the count at chars-4 drops by one (0x08B60804) and the rep is freed when
// it was not above 0 (0x08B8542C).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08991140 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kEmptyStringRep = 0x08D74FD0u;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// Drops one reference of the string whose characters start at `chars`; `scratch` is the frame address the original
// hands the allocator as its second argument.
void release_string(Runtime &rt, AllegrexContext &ctx, u32 chars, u32 scratch) {
    const u32 rep = chars - 0xCu;
    if (rep == kEmptyStringRep) return;
    const s32 before = static_cast<s32>(call(rt, ctx, 0x08B60804u, {chars - 4u, 0xFFFFFFFFu}));
    if (before <= 0) call(rt, ctx, 0x08B8542Cu, {rep, scratch});
}

// Frees the storage of the word vector (begin, end, capacity end) at `vector`.
void destroy_vector(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 scratch) {
    call(rt, ctx, 0x08BEEA84u, {word(rt, vector), word(rt, vector + 4u), scratch});
    const u32 begin = word(rt, vector);
    const s32 bytes = static_cast<s32>(word(rt, vector + 8u) - begin) >> 2;
    if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, static_cast<u32>(bytes) << 2, 4u});
}

} // namespace
} // namespace big_08991140
} // namespace gt::game

