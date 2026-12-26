// Main-session batch 1565: small functions (16-18 instructions) the recompiler emitted, written as structured C from
// `tools/disasm`. Shapes: virtual-call forwarders, destructor-shaped vtable stores with member calls and a tail call,
// six copy-assign variants (word / half / float / byte at +0x14), a byte-offset bit test and a VFPU 0x40-byte record
// copy. No names: none has evidence. DRAFT ONLY: the differential gate has not run yet.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1565 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; v0 afterwards holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// ---- 0x08B1A02C: 0x08B34888(this); v0 = the unsigned byte at +0x2C read before the second call; 0x08B34B24(this). ----

// ---- 0x08B56960: copies the 0x40-byte record a0->+0xD10 selects at a0 + 0xD00 to its +0x40 and advances the
// pointer; v0 = the new pointer. The four quad columns stay in C000-C030, as the original leaves them. ----

// ---- 0x0890B158: byte-identical body to 0x08862C4C. ----

// ---- 0x08A5F4C0: copy-assign: when this != a1, 0x08A781D4(this, a1) and this->+0x14 = a1->+0x14 (word); v0 = this. ----

// ---- 0x08A72E00: as 0x08A5F4C0 with the unsigned half at +0x14. ----

// ---- 0x08A877D0: as 0x08A5F4C0 with the float at +0x14 (lwc1 / swc1). ----

// ---- 0x08A97484: byte-identical body to 0x08A95B74. ----

} // namespace
} // namespace new_batch_main_1565
} // namespace gt::game

#define NEWMAIN1565(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1565::name, gt::ReturnKind::kind)
