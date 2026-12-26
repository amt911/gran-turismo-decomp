// Functions behind harness walls, batch walls-g1. Hand-written from `tools.disasm`; bodies started from the walls-2 drafts.
//
// 0x0893769C (a0 = builder, a1 = part index): makes the 0x64-byte record of one part and fills it from the part's name.
// 0x08A1D07C (a0 = self, a1 = kind, a2 = record, a3 = settings, t0): copies a request into its object and runs it.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace walls_g1 {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// ---- 0x0893769C ----
namespace part {
namespace {

u32 call(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

constexpr u32 kTextCopy = 0x08B7BB6Cu;
constexpr u32 kTextAppend = 0x08B7B9ACu;
constexpr u32 kSeparator = 0x08CA21C8u;

}  // namespace
}  // namespace part

namespace request {
namespace {

constexpr u32 kCopyText = 0x08B7C830u;
constexpr u32 kStart = 0x08ACB5B4u;
constexpr u32 kBusy = 0x08ACB1BCu;
constexpr u32 kStatus = 0x08A1CB1Cu;
constexpr u32 kDefaultBytes = 0x08C8E450u;

}  // namespace
}  // namespace request

}  // namespace walls_g1
}  // namespace gt::game

