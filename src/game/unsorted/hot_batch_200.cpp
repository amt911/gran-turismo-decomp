// Hot batch 200: thirty-five-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_200 {
namespace {

using namespace gt::game::hot;

using u32 = std::uint32_t;
using s32 = std::int32_t;
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// Binary search over 8-byte records [a0, a1) for the first one that `0x08B35FD8` does not order before the key at *a2 (the byte a3 is
// parked in the frame); `key_first` swaps the compare's arguments and the sense (advance past records the key is not before).
// v0 = the record found.
void search_records(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, bool key_first) {
    const u32 begin = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    const u32 key_at = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 3);
    u32 first = begin;
    rt.memory().store8(frame.at(0u), static_cast<std::uint8_t>(ctx.gpr[7]));
    if (static_cast<s32>(count) > 0) {
        const u32 key = word(rt, key_at);
        u32 half = static_cast<u32>(static_cast<s32>(count) >> 1);
        do {
            const u32 middle = (half << 3) + first;
            const u32 order = key_first ? call(rt, ctx, 0x08B35FD8u, {key, word(rt, middle)})
                                        : call(rt, ctx, 0x08B35FD8u, {word(rt, middle), key});
            const u32 rest = count - half;
            count = half;
            const bool advance = key_first ? static_cast<s32>(order) >= 0 : static_cast<s32>(order) < 0;
            if (advance) {
                first = middle + 8u;
                count = rest - 1u;
            }
            half = static_cast<u32>(static_cast<s32>(count) >> 1);
        } while (static_cast<s32>(count) > 0);
    }
    ctx.gpr[2] = first;
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_08BDA464(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    search_records(rt, ctx, false);
}
void func_08C40B10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    search_records(rt, ctx, false);
}
void func_08C40C04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    search_records(rt, ctx, false);
}
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_200
} // namespace gt::game

#define HOT200(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_200::name, gt::ReturnKind::kind)
HOT200(0x08BDA464u, func_08BDA464, Word);
// HOT200(0x0896DA20u, func_0896DA20, Word);  // no comparable synthetic case yet
// HOT200(0x088258D4u, func_088258D4, Word);  // no comparable synthetic case yet
// HOT200(0x089BFEF0u, func_089BFEF0, Word);  // no comparable synthetic case yet
HOT200(0x08C40B10u, func_08C40B10, Word);
HOT200(0x08C40C04u, func_08C40C04, Word);
// HOT200(0x0896DAACu, func_0896DAAC, Word);  // no comparable synthetic case yet
// HOT200(0x0896DB38u, func_0896DB38, Word);  // no comparable synthetic case yet
// HOT200(0x0882629Cu, func_0882629C, Word);  // no comparable synthetic case yet
// HOT200(0x08826328u, func_08826328, Word);  // no comparable synthetic case yet
// HOT200(0x088263B4u, func_088263B4, Word);  // no comparable synthetic case yet
// HOT200(0x089BFF7Cu, func_089BFF7C, Word);  // no comparable synthetic case yet
// HOT200(0x089C0008u, func_089C0008, Word);  // no comparable synthetic case yet
// HOT200(0x0880C020u, func_0880C020, Word);  // no comparable synthetic case yet
// HOT200(0x0881D908u, func_0881D908, Word);  // no comparable synthetic case yet
// HOT200(0x0888B2D4u, func_0888B2D4, Word);  // no comparable synthetic case yet
// HOT200(0x088FAD1Cu, func_088FAD1C, Word);  // no comparable synthetic case yet
// HOT200(0x0898E268u, func_0898E268, Word);  // no comparable synthetic case yet
// HOT200(0x089FA398u, func_089FA398, Word);  // no comparable synthetic case yet
// HOT200(0x08A3F458u, func_08A3F458, Word);  // no comparable synthetic case yet
// HOT200(0x08B10EF0u, func_08B10EF0, Word);  // no comparable synthetic case yet
// HOT200(0x08B14E34u, func_08B14E34, Word);  // no comparable synthetic case yet
// HOT200(0x08B87CACu, func_08B87CAC, Word);  // no comparable synthetic case yet
// HOT200(0x08C2C4E0u, func_08C2C4E0, Word);  // no comparable synthetic case yet
