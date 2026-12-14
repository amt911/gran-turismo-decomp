// Main-session batch 3578: functions no route reaches, structured C from tools.disasm, to be verified by formal proof.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3578_p49 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A nested call that leaves v0, v1 and f0 as the callee left them.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
u32 call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments, float first) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {first});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }
void put_byte(Runtime &rt, u32 a, u32 value) { rt.memory().store8(a, static_cast<std::uint8_t>(value)); }

// The callee-saved registers the originals use.
struct SavedRegisters {
    AllegrexContext &ctx;
    u32 s[6];
    float f20;
    explicit SavedRegisters(AllegrexContext &c) : ctx(c), f20(c.fpr[20]) {
        for (int i = 0; i < 6; ++i) s[i] = c.gpr[16 + i];
    }
    ~SavedRegisters() {
        for (int i = 0; i < 6; ++i) ctx.gpr[16 + i] = s[i];
        ctx.fpr[20] = f20;
    }
};

// Builds a copy of the string at `*source` in a new string and releases the temporary that `holder` points at.
void func_0897F6A4(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kLock = 0x08CF4100u;
    constexpr u32 kEmptyRep = 0x08D74FD0u;
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    ctx.gpr[19] = self;
    ctx.gpr[16] = source;
    ctx.gpr[21] = 0x08CF0000u;
    call(rt, ctx, 0x08B344E0u, {kLock, source});

    const u32 list = self + 0x1E4u;
    const u32 first = word(rt, list);
    if (first != list) {
        call(rt, ctx, 0x08B88F44u, {frame.at(0xC), first + 8u});
    } else {
        put(rt, frame.at(0xC), kEmptyRep + 0xCu);
    }
    ctx.gpr[20] = kEmptyRep;

    const u32 text = word(rt, source);
    // Releases the temporary string held at sp + `slot`, using sp + `allocator` as the allocator object.
    const auto release = [&](u32 slot, u32 allocator) {
        const u32 data = word(rt, frame.at(slot));
        const u32 rep = data - 0xCu;
        ctx.gpr[16] = rep;
        if (kEmptyRep == rep) return;
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) return;
        call(rt, ctx, 0x08B8542Cu, {rep, frame.at(allocator)});
    };
    // Appends a node holding a copy of the string at sp + `slot` to the list.
    const auto append = [&](u32 slot) {
        ctx.gpr[17] = word(rt, list);
        const u32 node = call(rt, ctx, 0x08A5BC20u, {0xCu, 4u});
        ctx.gpr[16] = node;
        if (node + 8u != 0u) call(rt, ctx, 0x08B88F44u, {node + 8u, frame.at(slot)});
        call(rt, ctx, 0x08B5C078u, {node, ctx.gpr[17]});
    };
    if (word(rt, text - 0xCu) == 0u) {
        put(rt, frame.at(8), kEmptyRep + 0xCu);
        append(8u);
        release(8u, 2u);
    } else {
        ctx.gpr[18] = frame.at(4);
        call(rt, ctx, 0x08B85EB8u, {frame.at(4), text, frame.at(3)});
        append(4u);
        release(4u, 1u);
    }

    const u32 head = word(rt, list);
    const u32 other = word(rt, frame.at(0xC));
    const u32 entry = word(rt, head + 8u);
    ctx.gpr[17] = other;
    const u32 other_rep = other - 0xCu;
    ctx.gpr[18] = other_rep;
    const u32 length = word(rt, entry - 0xCu);
    put(rt, frame.at(0x10), length);
    const u32 other_length = word(rt, other - 0xCu);
    put(rt, frame.at(0x14), other_length);
    const u32 shorter = other_length < length ? frame.at(0x14) : frame.at(0x10);
    const u32 difference = length - other_length;
    ctx.gpr[16] = difference;
    const u32 count = word(rt, shorter);
    const u32 order = call(rt, ctx, 0x08B36170u, {word(rt, head + 8u), other, count});
    if (order != 0u) ctx.gpr[16] = order;
    const u32 result = ctx.gpr[16];
    if (other_rep != kEmptyRep) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {other - 4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B8542Cu, {other_rep, frame.at(0)});
    }
    call(rt, ctx, 0x08B3457Cu, {kLock});
    if (result != 0u) call(rt, ctx, 0x0897E2E0u, {self});
}

// Two passes over the linked objects of `self` (240-byte records, next index at +0xE8).

// Normalises the path in *path against the base path in *base into the string object `out`; returns `out`.

} // namespace
} // namespace new_batch_main_3578_p49
} // namespace gt::game

#define NEW3578(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3578_p49::name, gt::ReturnKind::kind)
NEW3578(0x0897F6A4u, func_0897F6A4, Word);
