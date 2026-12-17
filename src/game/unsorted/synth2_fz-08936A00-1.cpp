// Main-session batch 3579: functions no game route reaches, drafted from tools.disasm to be verified by formal proof.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3579_s2 {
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
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }

// The empty string representation: a string whose header (data - 12) is this one is never released.
constexpr u32 kEmptyRep = 0x08D74FD0u;

// Drops one reference of the string whose characters are at `data`; the last one frees it (`scratch` is an unused local).
void release_string(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 rep = data - 12u;
    if (rep != kEmptyRep) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B8542Cu, {rep, scratch});
    }
}


// A debug dump of `count` records of 0x70 bytes: the pairwise sums for matching ids, then one value per record.

// Reads up to nine values from a stream and stores them, transposed, into the 3x3 matrix at *(self + 0xC).

// Selects one of nine named entries (by `name`) and, when it changes, relabels the widgets of the current page.
void func_08936A00(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kModeNames = 0x08CDDE0Cu;
    constexpr u32 kItemNames = 0x08CDDE40u;
    constexpr u32 kPageItems = 0x08CDDEF0u;
    const u32 self = ctx.gpr[4];
    const u32 name = ctx.gpr[5];
    GuestFrame frame(ctx, 0x130u);
    put(rt, frame.at(0x120u), ctx.gpr[30]);  // sw fp (the caller's)
    put(rt, frame.at(0x110u), ctx.gpr[20]);  // sw s4
    put(rt, frame.at(0x10Cu), ctx.gpr[19]);  // sw s3
    put(rt, frame.at(0x108u), ctx.gpr[18]);  // sw s2
    put(rt, frame.at(0x104u), ctx.gpr[17]);  // sw s1
    put(rt, frame.at(0x100u), ctx.gpr[16]);  // sw s0
    put(rt, frame.at(0x124u), ctx.gpr[31]);  // sw ra
    put(rt, frame.at(0x11Cu), ctx.gpr[23]);  // sw s7
    put(rt, frame.at(0x118u), ctx.gpr[22]);  // sw s6
    put(rt, frame.at(0x114u), ctx.gpr[21]);  // sw s5
    u32 mode = 0u;
    for (u32 i = 0u; i != 9u; ++i) {
        if (call(rt, ctx, 0x08B35FD8u, {name, word(rt, kModeNames + i * 4u)}) == 0u) {
            mode = i;
            break;
        }
    }
    const u32 current = word(rt, self + 8u);
    ctx.gpr[2] = 2254u << 16u;  // lui v0, %hi in the delay slot of the beq: v0 on both paths (not the current mode)
    if (mode == current) return;
    put(rt, self + 8u, mode);

    const u32 text = frame.at(0u);
    const u32 prefix = self + 0xCu;
    const auto compose = [&](u32 item_name_at, u32 suffix) {
        call(rt, ctx, 0x08B7BB6Cu, {text, prefix});
        call(rt, ctx, 0x08B7B9ACu, {text, word(rt, item_name_at)});
        call(rt, ctx, 0x08B7B9ACu, {text, word(rt, (word(rt, self + 8u) << 2) + kModeNames)});
        call(rt, ctx, 0x08B7B9ACu, {text, suffix});
    };
    const auto apply = [&](u32 target, u32 widget) {
        call(rt, ctx, target, {widget, text, word(rt, widget + 4u), word(rt, widget + 8u)});
    };
    for (u32 i = 0u; i != 0x2Cu; ++i) {
        if (call(rt, ctx, 0x08936498u, {self, i}) != 0u) {
            compose(kItemNames + i * 4u, 0x08CA21C8u);
            apply(0x08938B0Cu, word(rt, self + i * 4u + 0x13Cu));
        }
    }
    s32 item = signed_byte(rt, kPageItems);
    if (item != 0x2C) {
        u32 next = kPageItems + 1u;
        do {
            const u32 offset = static_cast<u32>(item) << 2;
            if (call(rt, ctx, 0x08936498u, {self, static_cast<u32>(item)}) != 0u) {
                compose(offset + kItemNames, 0x08CA21D0u);
                apply(0x08937F60u, word(rt, offset + self + 0x8Cu));
            }
            item = signed_byte(rt, next);
            ++next;
        } while (item != 0x2C);
    }
    call(rt, ctx, 0x08B7BB6Cu, {text, prefix});
    call(rt, ctx, 0x08B7B9ACu, {text, word(rt, (word(rt, self + 8u) << 2) + kModeNames)});
    call(rt, ctx, 0x08B7B9ACu, {text, 0x08CA21D8u});
    apply(0x08937CA0u, word(rt, self + 0x1F0u));
}

} // namespace
} // namespace new_batch_main_3579_s2
} // namespace gt::game

#define NEWMAIN3579(address, name) GT_DECOMP(address, gt::game::new_batch_main_3579_s2::name, gt::ReturnKind::Word)
NEWMAIN3579(0x08936A00u, func_08936A00);
