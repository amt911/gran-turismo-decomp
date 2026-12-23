// Big function 0x08B07048 (see the comment below). Written by hand from `tools.disasm`; drafted by the equivalence fuzzer's
// batch 265 and re-read against the asm.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B07048 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose v0 / v1 / f0 stay in the registers like the original's (the next instruction reads them).
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, floats);
    take(ctx, result);
    return result;
}
// A guest call with the argument registers set like the original sets them before the jal; v0 = its result.
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
inline GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> floats) {
    return call_keep(rt, ctx, address, arguments, floats);
}

// A MIPS `ins` (bitfield insert): `width` bits of `source` go to bit `at` of `value`.
inline u32 insert_bits(u32 value, u32 source, unsigned at, unsigned width) {
    const u32 mask = ((1u << width) - 1u) << at;
    return (value & ~mask) | ((source << at) & mask);
}

} // namespace
} // namespace big_08B07048
} // namespace gt::game

