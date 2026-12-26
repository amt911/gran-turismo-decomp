// 0x08941D74: decompiled by hand from `tools/disasm` as structured C (see the comments at each block). Verified by the
// synthetic gate with the hand-built corpus config/synth_corpus/08941D74.txt and/or the shapes in config/synth_shapes.txt.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"
#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08941D74 {
namespace {


using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A call that returns a float in $f0.
float call_returns_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
// A call that takes its float argument in $f12 and returns one in $f0.
float call_taking_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                        float f12) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {f12});
    ctx.gpr[2] = result.v0;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
// `lbu` then `cvt.s.w`: an unsigned byte widened as a signed word, then to single precision.
float byte_as_float(Runtime &rt, u32 address) { return static_cast<float>(static_cast<s32>(byte_at(rt, address))); }

} // namespace
} // namespace big_08941D74
} // namespace gt::game

#define BIG11(address, name, kind) GT_DECOMP(address, gt::game::big_08941D74::name, gt::ReturnKind::kind)
