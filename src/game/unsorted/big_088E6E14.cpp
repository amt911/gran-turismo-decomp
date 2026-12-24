// 0x088E6E14 (a0 = this, a1 = a value): builds a record for the command writer stored at (*this)+0xAC, written from
// tools.disasm. The writer's entries (0x088EF430 / 0x088EF438 / 0x088EF440) are bare `jr ra` stubs in this build, so
// the record only matters through the arguments they receive; the reads of *this (+0xA8, +0x548, +0x54C, +0x550) and the
// locked lookup 0x088E6D90 (vtable slot 0x50 of *this, answering a 64-bit pair) are what the function really does.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088E6E14 {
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

// The sign word of a 32-bit value (the `sra 31` that widens it for the 64-bit entry argument).
u32 sign_word(u32 value) { return static_cast<u32>(static_cast<s32>(value) >> 31); }

} // namespace
} // namespace big_088E6E14
} // namespace gt::game

