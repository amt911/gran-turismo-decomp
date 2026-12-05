// New batch main-3446 (draft, for the formal proof tools.equiv). Structured C from tools.disasm of each address.
// Skipped: 0x08B2E030 (reads v1 after the call: the callee's v1 is not returned by call()), 0x0890F838 (sets f12).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3446_p3 {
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

// 0x08B1A890: loop: while (0x08B1A844() == 0) 0x08B2E064(); v0 = the last 0x08B1A844 answer.

// 0x08B193CC (a0 = object): a1 = 0x08B1935C(a0); tail 0x08B18C78(a0, a1).

// 0x08AA5FA8 (a0 = object, a1 = byte): 0x08AA5D90(a0, a1 & 0xFF); v0 = object.

// 0x08AB4B48 (a0, a1): when a0 != a1, 0x08A781D4(a0, a1); v0 = a0.

// 0x08B2BCA0 (a0 = object, a1): 0x08B344E0(a0, a1); 0x08B2BC5C(a0, a1); tail 0x08B3457C(a0, a1).

// 0x08AC1130 (a0..a2, a3 = byte): 0x08AC1060(a0, a1, a2, &block, a3 & 0xFF) with block = {0, 0, 0, 0} (16 bytes at sp).
void func_08AC1130(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 mode = ctx.gpr[7] & 0xFFu;
    const u32 block = ctx.gpr[29];
    put(rt, block, 0u);
    put(rt, block + 4u, 0u);
    put(rt, block + 8u, 0u);
    put(rt, block + 0xCu, 0u);
    call(rt, ctx, 0x08AC1060u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], block, mode});
}

// 0x08AC1164 (t0 = source record, a0..a3, t1 = byte): copies the two words of the record into a local block with zeros
// after them and calls 0x08AC0F08(a0, a1, a2, a3, &block, t1 & 0xFF).

// 0x08B0FBC8 (a0..a2, a3 = record, t0 = byte): copies the two words of the record into a local block and calls
// 0x08B0F840(a0, a1, a2, &block, t0 & 0xFF) with two zero words before them.

// 0x08AA646C (a0 = object, a1 = out): 0x08AA643C(a0, a1); the halfword result goes to *a1; v0 = a0.

// 0x08AA6538 (a0 = object, a1 = out): 0x08AA64DC(a0, a1); the byte result goes to *a1; v0 = a0.

// 0x0880BF34 (a0 = object): 0x08A5B9EC(object + 0x208); 0x088697E8(object + 0x30); 0x0880BEE8(object + 0x28); tail 0x08B28DC4(object).

// 0x08A31808 (a0, a1 = object): 0x08A76AB4(a0, 0x08CF6ED8); tail 0x08A3171C(a0, a1).

// 0x08A59828 (a0, a1 = object): 0x08A52AB0(a0, 0x08CF6ED8); tail 0x08A5973C(a0, a1).

// 0x08AB182C (a0, a1 = object): 0x08A76AB4(a0, 0x08CF6ED8); tail 0x08AB173C(a0, a1).

// 0x08A21858 (a0, a1 = object): 0x08A76AB4(a0, 0x08CF6ED8); tail 0x08A2176C(a0, a1).

// 0x08992860 (a0, a1 = object): 0x08A0D868(a0, 0x08CF6ED8); tail 0x08992754(a0, a1).

// 0x089FF088 (a0, a1 = object): 0x08965854(a0, 0x08CF6ED8); tail 0x089FEFDC(a0, a1).

// 0x089C5890 (a0, a1 = object): 0x08A76AB4(a0, 0x08CF6ED8); tail 0x089C57A4(a0, a1).

} // namespace
} // namespace new_batch_main_3446_p3
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3446_p3::name, gt::ReturnKind::kind)
NEWM(0x08AC1130u, func_08AC1130, Word);
