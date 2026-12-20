// 0x08A22210: an Adhoc script native (a0 = result slot, a1 = pointer to the Ref holding `self`, a2 = argc, a3 = argv).
// It casts `self` to its class (0x08A22050 -> 0x08A21FA4: a null result Ref sends the error 0x08A5BB7C), and when
// argc > 0 calls the vtable method at +0x54 of argv[0] (a Float value object: its number, in f0) and stores that float
// into the record at ((self + 0x14)->word)[+0x264] through 0x08AB87B4. The unrelated 0x08A5BB7C stub is a `jr ra`
// that leaves v0/v1/f0 alone, so every call here goes through call_keep (v0/v1/f0 as after the jal).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A22210 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that also hands on v0/v1/f0 as the callee left them.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
GuestResult call_keepf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

void func_08A22210(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 argc = ctx.gpr[6];
    const u32 argv = ctx.gpr[7];
    call_keep(rt, ctx, 0x08A22050u, {frame.at(0), ctx.gpr[5]});  // the cast of self: the Ref at sp
    const u32 self = word(rt, frame.at(0));
    if (self == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CAAA84u});
    const u32 destination = self + 0x14u;  // the release call's delay slot reads it
    call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(0)});
    if (static_cast<s32>(argc) <= 0) return;
    const u32 object = word(rt, argv);
    if (object == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CAAA48u});
    const u32 table = word(rt, object);          // lw v1, 0x0(s0)
    const u32 method = word(rt, table + 0x54u);  // lw v0, 0x54(v1): the jalr's target
    ctx.gpr[3] = table;
    ctx.gpr[2] = method;
    const GuestResult value = call_keep(rt, ctx, method, {object});
    call_keepf(rt, ctx, 0x08AB87B4u, {destination}, {value.f0});
}

} // namespace
} // namespace big_08A22210
} // namespace gt::game

GT_DECOMP(0x08A22210u, gt::game::big_08A22210::func_08A22210, gt::ReturnKind::Word);
