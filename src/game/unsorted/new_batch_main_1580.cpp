// Main-session batch 1580: twenty-eight function-local statics behind the one-time guard pair func_08B6441C /
// func_08B64494, and the two "both objects agree" flag helpers func_08B21FDC / func_08B22054.
// Hand-written structured C from `tools.disasm`; row words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1580 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// func_08B6441C acquires the guard, func_08B64494 releases it.
constexpr u32 kGuardAcquire = 0x08B6441Cu;
constexpr u32 kGuardRelease = 0x08B64494u;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }

// A function-local static built once: a non-zero guard byte at `guard` skips the work; otherwise func_08B6441C(guard)
// acquires it and, when it answers non-zero, the word at `slot` becomes `value` at +0 and func_08B64494(guard) releases
// it. Every path answers v0 = slot; s0 / s1 are scratch in the original and restored, so they are left alone here.
void guarded_static(Runtime &rt, AllegrexContext &ctx, u32 guard, u32 slot, u32 value) {
    GuestFrame frame(ctx, 0x10u);
    if (signed_byte(rt, guard) == 0 && call(rt, ctx, kGuardAcquire, {guard}) != 0u) {
        put(rt, slot, value);
        call(rt, ctx, kGuardRelease, {guard});
    }
    ctx.gpr[2] = slot;
}

// 0x08B88904
void func_08B88904(Runtime &rt, AllegrexContext &ctx) { guarded_static(rt, ctx, 0x08D74FF8u, 0x08D75000u, 0x08CBCBD0u); }
// 0x08B88E58
void func_08B88E58(Runtime &rt, AllegrexContext &ctx) { guarded_static(rt, ctx, 0x08D750F8u, 0x08D75100u, 0x08CBCD90u); }
// 0x08B892B0
void func_08B892B0(Runtime &rt, AllegrexContext &ctx) { guarded_static(rt, ctx, 0x08D75108u, 0x08D75110u, 0x08CBCFE8u); }
// 0x08B89E04
void func_08B89E04(Runtime &rt, AllegrexContext &ctx) { guarded_static(rt, ctx, 0x08D75118u, 0x08D75120u, 0x08CBE310u); }
// 0x08B8D3F8
void func_08B8D3F8(Runtime &rt, AllegrexContext &ctx) { guarded_static(rt, ctx, 0x08D75170u, 0x08D75178u, 0x08CBEBA8u); }
// 0x08B8DB44
void func_08B8DB44(Runtime &rt, AllegrexContext &ctx) { guarded_static(rt, ctx, 0x08D75190u, 0x08D75198u, 0x08CBEC08u); }
// 0x08B8DC40
void func_08B8DC40(Runtime &rt, AllegrexContext &ctx) { guarded_static(rt, ctx, 0x08D751A0u, 0x08D751A8u, 0x08CBEC38u); }
// 0x08B8DD3C
void func_08B8DD3C(Runtime &rt, AllegrexContext &ctx) { guarded_static(rt, ctx, 0x08D751B0u, 0x08D751B8u, 0x08CBED68u); }
// 0x08B8DE38
void func_08B8DE38(Runtime &rt, AllegrexContext &ctx) { guarded_static(rt, ctx, 0x08D751C0u, 0x08D751C8u, 0x08CBED98u); }
// 0x08B8DF34
void func_08B8DF34(Runtime &rt, AllegrexContext &ctx) { guarded_static(rt, ctx, 0x08D751D0u, 0x08D751D8u, 0x08CBEDC8u); }
// 0x08B8E1A4
void func_08B8E1A4(Runtime &rt, AllegrexContext &ctx) { guarded_static(rt, ctx, 0x08D751E0u, 0x08D751E8u, 0x08CBF2D8u); }
// 0x08B8E2A0
void func_08B8E2A0(Runtime &rt, AllegrexContext &ctx) { guarded_static(rt, ctx, 0x08D751F0u, 0x08D751F8u, 0x08CBF308u); }
// 0x08B8E8A8: the slot is not the guard's neighbour here (+0x3C from it).
void func_08B8E8A8(Runtime &rt, AllegrexContext &ctx) { guarded_static(rt, ctx, 0x08D75220u, 0x08D7525Cu, 0x08CBF338u); }
// 0x08B8E920: likewise (+0x38).
void func_08B8E920(Runtime &rt, AllegrexContext &ctx) { guarded_static(rt, ctx, 0x08D75228u, 0x08D75260u, 0x08CBF598u); }
// 0x08B95594
void func_08B95594(Runtime &rt, AllegrexContext &ctx) { guarded_static(rt, ctx, 0x08D752E0u, 0x08D752E8u, 0x08CBF7A8u); }
// 0x08B967F4
void func_08B967F4(Runtime &rt, AllegrexContext &ctx) { guarded_static(rt, ctx, 0x08D75370u, 0x08D7537Cu, 0x08CBF9C8u); }
// 0x08B96EF0
void func_08B96EF0(Runtime &rt, AllegrexContext &ctx) { guarded_static(rt, ctx, 0x08D75398u, 0x08D753ACu, 0x08CBFA60u); }
// 0x08B976C4
void func_08B976C4(Runtime &rt, AllegrexContext &ctx) { guarded_static(rt, ctx, 0x08D753C8u, 0x08D753D0u, 0x08CBFAC0u); }
// 0x08BA45D0
void func_08BA45D0(Runtime &rt, AllegrexContext &ctx) { guarded_static(rt, ctx, 0x08D75DE8u, 0x08D75DF0u, 0x08CC1100u); }
// 0x08BA4720
void func_08BA4720(Runtime &rt, AllegrexContext &ctx) { guarded_static(rt, ctx, 0x08D75DF8u, 0x08D75E00u, 0x08CC1198u); }
// 0x08BA496C
void func_08BA496C(Runtime &rt, AllegrexContext &ctx) { guarded_static(rt, ctx, 0x08D75E08u, 0x08D75E10u, 0x08CC1270u); }
// 0x08BA5310
void func_08BA5310(Runtime &rt, AllegrexContext &ctx) { guarded_static(rt, ctx, 0x08D75E38u, 0x08D75E40u, 0x08CC14C0u); }
// 0x08BAA61C
void func_08BAA61C(Runtime &rt, AllegrexContext &ctx) { guarded_static(rt, ctx, 0x08D75E70u, 0x08D75E80u, 0x08CC1B18u); }
// 0x08BAA694
void func_08BAA694(Runtime &rt, AllegrexContext &ctx) { guarded_static(rt, ctx, 0x08D75E78u, 0x08D75E84u, 0x08CC1B48u); }
// 0x08BAB840
void func_08BAB840(Runtime &rt, AllegrexContext &ctx) { guarded_static(rt, ctx, 0x08D75E88u, 0x08D75E90u, 0x08CC1D18u); }
// 0x08BAB954
void func_08BAB954(Runtime &rt, AllegrexContext &ctx) { guarded_static(rt, ctx, 0x08D75E98u, 0x08D75EA0u, 0x08CC1D48u); }
// 0x08BABA50
void func_08BABA50(Runtime &rt, AllegrexContext &ctx) { guarded_static(rt, ctx, 0x08D75EA8u, 0x08D75EB0u, 0x08CC1D78u); }
// 0x08BAD3B0
void func_08BAD3B0(Runtime &rt, AllegrexContext &ctx) { guarded_static(rt, ctx, 0x08D75EF8u, 0x08D75F00u, 0x08CC23F0u); }

// 0x08B21FDC(self, other): the flag at +0x2 of *(*(self + 0x60) + 0xF4) gates everything. Bit 0 clear answers 0;
// set, it answers the bits both func_08B214D8 answers agree on (s0 = first, s0 & (s0 ^ second)), where the second
// call is func_08B214D8(*(*(self + 0x5C) + 0xF4), other).
void func_08B21FDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    u32 result = 0u;
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, word(rt, self + 0x60u) + 0xF4u);
    if ((rt.memory().load16(object + 2u) & 1u) != 0u) {
        const u32 first = call(rt, ctx, 0x08B214D8u, {object});
        const u32 second = call(rt, ctx, 0x08B214D8u, {word(rt, word(rt, self + 0x5Cu) + 0xF4u), other});
        result = first & (first ^ second);
    }
    ctx.gpr[2] = result;
}

// 0x08B22054(self, other): the same shape as func_08B21FDC over func_08B21484.
void func_08B22054(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    u32 result = 0u;
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, word(rt, self + 0x60u) + 0xF4u);
    if ((rt.memory().load16(object + 2u) & 1u) != 0u) {
        const u32 first = call(rt, ctx, 0x08B21484u, {object});
        const u32 second = call(rt, ctx, 0x08B21484u, {word(rt, word(rt, self + 0x5Cu) + 0xF4u), other});
        result = first & (first ^ second);
    }
    ctx.gpr[2] = result;
}
} // namespace
} // namespace new_batch_main_1580
} // namespace gt::game

#define NEW1580(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1580::name, gt::ReturnKind::kind)
NEW1580(0x08B21FDCu, func_08B21FDC, Word);
NEW1580(0x08B22054u, func_08B22054, Word);
NEW1580(0x08B88904u, func_08B88904, Word);
NEW1580(0x08B88E58u, func_08B88E58, Word);
NEW1580(0x08B892B0u, func_08B892B0, Word);
NEW1580(0x08B89E04u, func_08B89E04, Word);
NEW1580(0x08B8D3F8u, func_08B8D3F8, Word);
NEW1580(0x08B8DB44u, func_08B8DB44, Word);
NEW1580(0x08B8DC40u, func_08B8DC40, Word);
NEW1580(0x08B8DD3Cu, func_08B8DD3C, Word);
NEW1580(0x08B8DE38u, func_08B8DE38, Word);
NEW1580(0x08B8DF34u, func_08B8DF34, Word);
NEW1580(0x08B8E1A4u, func_08B8E1A4, Word);
NEW1580(0x08B8E2A0u, func_08B8E2A0, Word);
NEW1580(0x08B8E8A8u, func_08B8E8A8, Word);
NEW1580(0x08B8E920u, func_08B8E920, Word);
NEW1580(0x08B95594u, func_08B95594, Word);
NEW1580(0x08B967F4u, func_08B967F4, Word);
NEW1580(0x08B96EF0u, func_08B96EF0, Word);
NEW1580(0x08B976C4u, func_08B976C4, Word);
NEW1580(0x08BA45D0u, func_08BA45D0, Word);
NEW1580(0x08BA4720u, func_08BA4720, Word);
NEW1580(0x08BA496Cu, func_08BA496C, Word);
NEW1580(0x08BA5310u, func_08BA5310, Word);
NEW1580(0x08BAA61Cu, func_08BAA61C, Word);
NEW1580(0x08BAA694u, func_08BAA694, Word);
NEW1580(0x08BAB840u, func_08BAB840, Word);
NEW1580(0x08BAB954u, func_08BAB954, Word);
NEW1580(0x08BABA50u, func_08BABA50, Word);
NEW1580(0x08BAD3B0u, func_08BAD3B0, Word);
