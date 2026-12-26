// New batch main 992: functions earlier drafts skipped or mismatched. Structured C written from `tools.disasm`; the
// frame sizes are the prologue's `addiu sp`, the s-registers are left alone (the original restores them), and v0 is the
// asm's on every exit path. Shifts and compares keep the asm's signedness, delay slots run before the call/branch.
// Not verified yet: hand off to the gate (fast + synthetic) and the boot check.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_992 {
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
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
GuestResult call_all(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                     std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats) {
    return call_all(rt, ctx, target, arguments, floats).f0;
}

// 0x0888C2B8 (a0 = object, a1 = value the helpers take): per item of the list behind the +0x10 member (0x08893D14 gives
// the count, 0x08893D38 the item) record the item's three floats plus its signed byte at +0xC and hand that to
// 0x088DAF90 / 0x088E0984 (skipped when that call answers negative). Then 0x088928F4 or 0x08892084 by the +0x1C mode,
// four calls on the +4 member, and for every slot of 0x088D9F80 either a 0x088DA1C8 short or a zero into the +0x34
// table's +0x1558, then 0x088D6358 / 0x088D62FC / 0x088DB2C8 / 0x088D4DB8 pick a stride (0xC wins over 2 or 1) for
// 0x088D31B0 and 0x088D3020. v0 is the last 0x088936A4 call.

// 0x088BDEE0 (a0 = object, a1 = something the 0x088C50C4 helper takes): builds the 0x088C50B8 / 0x088C50C4 temporary,
// asks 0x088B1A0C for the 0..3 mode (1 for 2, 2 for 3, else 0) and 0x088BD6BC for a factor, then 0x088BB664 for f24
// around the +0x18 member's floats. The +0x14 member's bytes at +0xD/+0xE and the +8 object's byte +3 gate two blocks
// (0x089468C0 / 0x088BB5C4, then 0x089468C0 with the 0x78 / 0x98 floats), the +2 signed byte (below -0x7E means zero)
// times 0x3E8E38E4 adds onto the +0x10 float, and the global 0x08CE3090 byte picks a 0x08B6441C / 0x08B64494 pair
// that stores 0x40B1C71D at 0x08CE30AC. f0 is the result, clamped to [0x08CE30AC, word(a0+4)+0x1360].

} // namespace

#define NEW992(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_992::name, gt::ReturnKind::kind)

} // namespace new_batch_main_992
} // namespace gt::game
