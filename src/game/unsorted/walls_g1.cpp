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

void func_08A1D07C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 kind = ctx.gpr[5];
    const u32 record = ctx.gpr[6];
    const u32 settings = ctx.gpr[7];
    const u32 t0 = ctx.gpr[8];
    const u32 inner = self + 0x8u;
    GuestFrame frame(ctx, 0xE0u);

    put(rt, frame.at(0x90u), word(rt, record));
    const u32 second_name = word(rt, record + 4u);
    put(rt, frame.at(0xA0u), kind);
    put(rt, frame.at(0x94u), second_name);
    const u32 third_name = word(rt, record + 8u);
    for (u32 offset = 0u; offset <= 0x10u; offset += 4u) put(rt, frame.at(offset), 0u);
    put(rt, frame.at(0x9Cu), word(rt, record + 0x18u));
    const u32 extra = word(rt, record + 0x20u);
    put(rt, frame.at(0x98u), word(rt, record + 0x14u));
    const u32 path = word(rt, record + 0x10u);
    const u32 title = word(rt, record + 0xCu);
    const u32 count = word(rt, record + 0x1Cu);

    (void)call_full(rt, ctx, 0x08A1CDBCu, {inner});

    put(rt, inner + 0x30u, word(rt, frame.at(0xA0u)));
    put(rt, inner + 0x38u, 0u);
    (void)call_full(rt, ctx, kCopyText, {self + 0x44u, word(rt, frame.at(0x90u)), 0xDu});
    (void)call_full(rt, ctx, kCopyText, {self + 0x54u, word(rt, frame.at(0x94u)), 0x14u});
    put(rt, inner + 0x60u, t0);
    (void)call_full(rt, ctx, kCopyText, {self + 0x6Cu, third_name, 0xDu});
    put(rt, inner + 0x74u, count);
    put(rt, inner + 0x7Cu, extra);
    put(rt, inner + 0x78u, extra);
    (void)call_full(rt, ctx, kCopyText, {self + 0x88u, title, 0x80u});
    (void)call_full(rt, ctx, kCopyText, {self + 0x108u, path, 0x80u});
    (void)call_full(rt, ctx, kCopyText, {self + 0x188u, word(rt, frame.at(0x98u)), 0x400u});

    rt.memory().store8(inner + 0x580u, static_cast<std::uint8_t>(word(rt, frame.at(0x9Cu))));
    rt.memory().store8(inner + 0x581u, 6u);
    put(rt, inner + 0x584u, word(rt, settings));
    u32 defaults[4];
    for (u32 i = 0u; i < 4u; ++i) defaults[i] = word(rt, kDefaultBytes + 4u * i);
    put(rt, inner + 0x588u, word(rt, settings + 4u));
    put(rt, inner + 0x58Cu, word(rt, settings + 4u));
    put(rt, inner + 0x594u, word(rt, settings + 0x10u));
    put(rt, inner + 0x598u, word(rt, settings + 0x14u));
    put(rt, inner + 0x59Cu, word(rt, settings + 0x14u));
    put(rt, inner + 0x5A4u, word(rt, settings + 8u));
    put(rt, inner + 0x5A8u, word(rt, settings + 0xCu));
    put(rt, inner + 0x5ACu, word(rt, settings + 0xCu));
    put(rt, inner + 0x5B4u, word(rt, settings + 0x18u));
    put(rt, inner + 0x5B8u, word(rt, settings + 0x1Cu));
    const u32 last = word(rt, settings + 0x1Cu);
    put(rt, inner + 0x5C4u, frame.at(0x0u));
    put(rt, inner + 0x5BCu, last);
    const u32 start_value = word(rt, settings);
    const u32 size_value = word(rt, settings + 4u);
    put(rt, inner + 0x5ECu, 0u);
    put(rt, frame.at(0x0u), start_value);
    put(rt, frame.at(0x8u), size_value);
    put(rt, frame.at(0x4u), size_value);
    for (u32 i = 0u; i < 4u; ++i) store_any(rt, self + 0x5E4u + 4u * i, defaults[i]);

    if (word(rt, frame.at(0xA0u)) != 8u) {
        (void)call_full(rt, ctx, kStart, {self, inner});
        while (call_v0(rt, ctx, kBusy, {self}) != 0u) {}
        (void)call_full(rt, ctx, kStatus, {self});
        return;
    }
    for (u32 offset = 0x14u; offset <= 0x24u; offset += 4u) put(rt, frame.at(offset), 0u);
    (void)call_full(rt, ctx, 0x08B36018u, {frame.at(0x44u), 0u, 0x40u});
    put(rt, inner + 0x30u, word(rt, frame.at(0xA0u)));
    put(rt, inner + 0x5D0u, frame.at(0x14u));
    put(rt, inner + 0x5D4u, frame.at(0x44u));
    for (u32 offset = 0x28u; offset <= 0x40u; offset += 4u) put(rt, frame.at(offset), 0u);
    (void)call_full(rt, ctx, kCopyText, {frame.at(0x44u), word(rt, frame.at(0x90u)), 0xDu});
    (void)call_full(rt, ctx, kCopyText, {frame.at(0x54u), word(rt, frame.at(0x94u)), 0x14u});
    put(rt, inner + 0x5D8u, frame.at(0x28u));
    (void)call_full(rt, ctx, kStart, {self, inner});
    while (call_v0(rt, ctx, kBusy, {self}) != 0u) {}
    u32 result;
    if (call_v0(rt, ctx, kStatus, {self}) == 3u) {
        ctx.gpr[3] = 3u;
        result = word(rt, frame.at(0x38u));
    } else {
        const u32 done = word(rt, frame.at(0x6Cu));
        const u32 skipped = word(rt, frame.at(0x1Cu));
        ctx.gpr[3] = done;
        result = word(rt, frame.at(0x2Cu)) - done - skipped;
    }
    put(rt, self + 0x608u, result);
    ctx.gpr[2] = word(rt, self + 0x608u);
}

}  // namespace
}  // namespace request

}  // namespace walls_g1
}  // namespace gt::game

GT_DECOMP(0x0893769Cu, gt::game::walls_g1::part::func_0893769C, gt::ReturnKind::Word);
GT_DECOMP(0x08A1D07Cu, gt::game::walls_g1::request::func_08A1D07C, gt::ReturnKind::Word);
