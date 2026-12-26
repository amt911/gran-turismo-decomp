// New batch main 1041: functions that mismatched the gate in an earlier draft or were skipped twice.
// Not drafted: 0x088877DC. Its exits all leave $v0 holding an incidental value — a refcount decrement's
//     remainder or a data load's word (`lw v0` / `slt v0` between the calls) — so no structured body can
//     state $v0 as the asm leaves it; it needs a Void return contract decided first.
// 0x08A7A614 registers one long run of name/function pairs on a single object: straight-line calls from
//     tools.disasm, including the pairs of words copied out of .data and handed to the registerer by address.
// 0x08941D74 fills three 0x268-byte blocks from three 0xC0-byte source lanes (0x18 entries each), with the
//     PSP's single-precision divides and multiplies in the asm's order.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1041 {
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

// 0x08941D74 (a0 = array base, a1 = 0xC0-byte source lanes, a2 = the lane count written so far): for three
// blocks of 0x268 bytes at a0 + 0x4A8 + (a2*3 + i)*0x268, fill the 0x18-entry runs from the source's bytes,
// scale them, and finish each group with the 0x08946734/0x089468C0 helpers. Returns 3.

}  // namespace
}  // namespace new_batch_main_1041
}  // namespace gt::game

#define NEW1041(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1041::name, gt::ReturnKind::kind)
