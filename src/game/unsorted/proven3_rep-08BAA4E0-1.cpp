// New batch main-3445 (draft for formal proof, tools.equiv). Structured C from tools.disasm; no names (no evidence).
// Skipped: 0x08BB1534 (its only instruction jumps to itself), 0x08B35530 (break), 0x08ACCD54 (the 28 bytes include two
// instructions after the tail jump that no path reaches).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3445_p3 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// 0x08C7A710 (a0 = object): v0 = the word at -0xC of the object's vtable; a0 += v0; tail call 0x08C7A730.

// 0x08B1A06C: a0 = the word at a0; calls 0x08B1A02C.

// 0x08B84938 (t2 = a flag): f0 = 0xFF800000 when t2 is zero, 0xFF80FFFF otherwise; a0 and a2 hold the same values as the asm.

// 0x08B779F0: calls 0x08C7A838 with the arguments unchanged; returns its v0.

// 0x08B77AAC: calls 0x08C7AB10 with the arguments unchanged; returns its v0.

// 0x08B77AC8: calls 0x08C7AB00 with the arguments unchanged; returns its v0.

// 0x089C6760 (a0-a2 pass through): calls 0x089C6610 with a3 = the frame's sp; returns its v0.

// 0x08805AF8: v0 = 0x08B19FA4(); then 0x08B19F60(v0); tail call 0x08805C0C.

// 0x08874BE0 (a0 = object, a1): calls 0x08874820(*(object+0xC), *(object+8), a1); returns its v0.

// 0x08874FC4 (a0 = object, a1): calls 0x08874C04(*(object+0xC), *(object+8), a1); returns its v0.

// 0x08AA60D4 (a0 = object): calls 0x08AA5E24(object); returns the object.

// 0x08AA6150 (a0 = object): calls 0x08AA5E24(object); returns the object.

// 0x08ACC980 (a0 = object): calls 0x08ACC8C0(object), then tail calls 0x08ACC944(object).

// 0x08ACC9A8 (a0 = object): calls 0x08ACC8D8(object), then tail calls 0x08ACC944(object).

// 0x08AA602C (a0 = object, a1 = half): calls 0x08AA5DB4(object, a1 & 0xFFFF); returns the object.

// 0x088FDD40 (a0 = object): v0 = 0x088FD9AC(a0); f0 = the byte-swapped word at +0xC of v0 (v1 holds it too).

} // namespace
} // namespace new_batch_main_3445_p3
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3445_p3::name, gt::ReturnKind::kind)
