// 0x089F3D20 (a0 = this): the destructor body of an Adhoc-side class, one link of a destructor chain. It stores its two
// vtable pointers (0x08CC8288 at +0, 0x08CC84C4 at +0x38), releases the eight handle holders at +0x268 down to +0x24C
// (0x08A5B9EC(holder): a holder whose word is non-null is released), drops the eight copy-on-write std::strings at
// +0x248 down to +0x22C (a string that is not the shared empty rep 0x08D74FD0 gives up one reference with
// 0x08B60804(rep + 8, -1) and frees the rep with 0x08B8542C(rep, sp + k) when that count was not positive; k runs 7..0,
// the allocator argument's stack slot), and ends with the base class's destructor body 0x089E2430(this).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089F3D20 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kEmptyRep = 0x08D74FD0u;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

} // namespace

void func_089F3D20(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);

    put(rt, self, 0x08CC8288u);
    put(rt, self + 0x38u, 0x08CC84C4u);

    for (u32 offset = 0x268u; offset >= 0x24Cu; offset -= 4u) call(rt, ctx, 0x08A5B9ECu, {self + offset});

    u32 slot = 7u;
    for (u32 offset = 0x248u; offset >= 0x22Cu; offset -= 4u, --slot) {
        const u32 characters = word(rt, self + offset);
        const u32 rep = characters - 0xCu;
        if (rep == kEmptyRep) continue;
        const s32 references = static_cast<s32>(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu}));
        if (references <= 0) call(rt, ctx, 0x08B8542Cu, {rep, frame.at(slot)});
    }

    call(rt, ctx, 0x089E2430u, {self});
}

} // namespace big_089F3D20
} // namespace gt::game

#define BIG1(address, name, kind) GT_DECOMP(address, gt::game::big_089F3D20::name, gt::ReturnKind::kind)
BIG1(0x089F3D20u, func_089F3D20, Word);
