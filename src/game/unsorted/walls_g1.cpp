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

void func_0893769C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    GuestFrame frame(ctx, 0x120u);
    const u32 text = frame.at(0u);

    call(rt, ctx, kTextCopy, {text, self + 0xCu});
    call(rt, ctx, kTextAppend, {text, word(rt, 0x08CDDE40u + (index << 2))});
    const u32 slot = self + (index << 2);
    const u32 record = call(rt, ctx, 0x08B62344u, {0x64u});
    call(rt, ctx, 0x08938554u, {record});
    put(rt, slot + 0x13Cu, record);
    if (call(rt, ctx, 0x08936498u, {self, index}) != 0u) {
        const u32 first = call(rt, ctx, 0x089372C8u, {self, text, kSeparator});
        const u32 second = call(rt, ctx, 0x08937AFCu, {0x10u, first});
        call(rt, ctx, kTextAppend, {text, word(rt, 0x08CDDE0Cu + (word(rt, self + 8u) << 2))});
        call(rt, ctx, kTextAppend, {text, kSeparator});
        call(rt, ctx, 0x08938B0Cu, {word(rt, slot + 0x13Cu), text, second, first});
    } else {
        call(rt, ctx, kTextAppend, {text, kSeparator});
        call(rt, ctx, 0x08938BECu, {word(rt, slot + 0x13Cu), text});
    }
}

}  // namespace
}  // namespace part

namespace request {
namespace {

// A guest `jal`: v0 / v1 / f0 afterwards are the callee's.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call_v0(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    return call_full(rt, ctx, address, arguments).v0;
}
constexpr u32 kCopyText = 0x08B7C830u;
constexpr u32 kStart = 0x08ACB5B4u;
constexpr u32 kBusy = 0x08ACB1BCu;
constexpr u32 kStatus = 0x08A1CB1Cu;
constexpr u32 kDefaultBytes = 0x08C8E450u;

void store_any(Runtime &rt, u32 address, u32 value) {
    if ((address & 3u) == 0u) {
        put(rt, address, value);
        return;
    }
    for (u32 i = 0u; i < 4u; ++i) rt.memory().store8(address + i, static_cast<std::uint8_t>(value >> (8u * i)));
}

}  // namespace
}  // namespace request

}  // namespace walls_g1
}  // namespace gt::game

GT_DECOMP(0x0893769Cu, gt::game::walls_g1::part::func_0893769C, gt::ReturnKind::Word);
