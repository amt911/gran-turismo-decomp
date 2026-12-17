// Big function 0x089DBE58 (a0 = the object being destroyed; a destructor). Stores the vtable words 0x08CBC738 (+0) and
// 0x08CBC970 (+0x38), releases the two Adhoc holders at +0x13C and +0x138 (0x08A5B9EC), drops the reference on the
// std::string characters at +0x134 (the shared empty rep 0x08D74FD0 is left alone), then destroys three ranges of two
// 12-byte {pointer, size} elements from the last element down: [+0x11C, +0x134) with 0x08C06684, [+0x104, +0x11C) and
// [+0xEC, +0x104) with 0x08BF0BF0, each as (pointer, size, marker slot) and then freeing the pointer (0x08B35254)
// when it is not null. 0x0896BC0C(this) finishes; v0 is its result.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089DBE58 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kEmptyStringRep = 0x08D74FD0u;
constexpr u32 kReleaseHolder = 0x08A5B9ECu;
constexpr u32 kExchangeAndAdd = 0x08B60804u;
constexpr u32 kStringRepDestroy = 0x08B8542Cu;
constexpr u32 kDestroyFirst = 0x08C06684u;
constexpr u32 kDestroyOther = 0x08BF0BF0u;
constexpr u32 kFree = 0x08B35254u;
constexpr u32 kFinish = 0x0896BC0Cu;

// A guest call as the compiler issues it: v0 / v1 / f0 keep the callee's values.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// Destroys the elements [first, last) from the last one down.
void destroy_range(Runtime &rt, AllegrexContext &ctx, u32 first, u32 last, u32 destroy, u32 marker) {
    if (first == 0u || first == last) return;
    u32 element = last;
    do {
        element -= 0xCu;
        call_full(rt, ctx, destroy, {word(rt, element), word(rt, element + 4u), marker});
        const u32 pointer = word(rt, element);
        if (pointer != 0u) call_full(rt, ctx, kFree, {pointer});
    } while (element != first);
}

void func_089DBE58(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08CBC738u);
    put(rt, self + 0x38u, 0x08CBC970u);
    call_full(rt, ctx, kReleaseHolder, {self + 0x13Cu});
    call_full(rt, ctx, kReleaseHolder, {self + 0x138u});
    const u32 chars = word(rt, self + 0x134u);
    const u32 rep = chars - 0xCu;
    if (rep != kEmptyStringRep) {
        if (static_cast<s32>(call_full(rt, ctx, kExchangeAndAdd, {chars - 4u, 0xFFFFFFFFu}).v0) <= 0)
            call_full(rt, ctx, kStringRepDestroy, {rep, frame.at(3u)});
    }
    destroy_range(rt, ctx, self + 0x11Cu, self + 0x134u, kDestroyFirst, frame.at(2u));
    destroy_range(rt, ctx, self + 0x104u, self + 0x11Cu, kDestroyOther, frame.at(1u));
    destroy_range(rt, ctx, self + 0xECu, self + 0x104u, kDestroyOther, frame.at(0u));
    call_full(rt, ctx, kFinish, {self});
}

} // namespace
} // namespace big_089DBE58
} // namespace gt::game

GT_DECOMP(0x089DBE58u, gt::game::big_089DBE58::func_089DBE58, gt::ReturnKind::Word);
