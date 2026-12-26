// Main-session batch 1006: functions the extra seeds skipped or that mismatched, structured C from tools.disasm.
// Draft only: the differential gate, the four audits and the synthetic gate run in the verifier.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1006 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using std::uint8_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }
u32 signed_of(u32 v) { return static_cast<u32>(static_cast<s32>(v)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<uint8_t>(value)); }

GuestResult call_with_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                             std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// 0x08B13388: opens a stream, waits for the header to arrive, then lays out the self+0x208.. block from its parameters.
// Known-good shape from the earlier draft (hot_batch_115): v0 = 0x515111D3 when the header's magic is unknown, else the
// last helper's answer.

// 0x08C515B4: insert_unique into a node tree. The key is {flag byte +0, data pointer +4, length +8}; a node stores the
// flag at +0x10, the data pointer at +0x14 and the length at +0x18, and its children at +8 and +0xC. v0 = the node the
// iterator points at, v1 = inserted (the byte the original spills through sp+4).

// 0x08A7D710: same container machinery as 0x08A8CE2C, walking the key container's elements and calling the per-element
// virtuals (+0x1C then +0x10C) on the source; when the key container is empty the first/second sentinel arms build a
// one-element view first, and the third arm calls the source's +0x10C virtual once.

// 0x0897C134: draws/records the object selected by (a1, a2) against the two-float key the two early calls resolve.
// a2 == 1 with both flags already set returns 0; the present-byte table at a0+0x14A[2*a1+a2] gates the second record.
// Objects 0x08CC9888 / 0x08CC9758 are the two vtable-shaped results, and 0x08CDE768 the table of per-entry sizes.

// 0x08A91AEC: walks the chain starting at self+0x14 (each node's next comes from 0x08B5F100 until it reaches the local
// sentinel at sp+0x34) and hands every element whose key field matches self+0x14 to the element's +0x28 virtual; the
// others go through the 0x08A8CE2C view built at sp+0x18..0x24. a1 is the visitor passed to every virtual.

} // namespace
} // namespace new_batch_main_1006
} // namespace gt::game

#define NEW1006(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1006::name, gt::ReturnKind::kind)
