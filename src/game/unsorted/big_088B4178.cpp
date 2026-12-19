// 0x088B4178: reads a serialized record from a stream (a1) into this (a0): a byte buffer at +0 (capacity +4, count
// at +0x10), a bit vector at +8 (bit length +0xC), then two trailing fields at +0x12 / +0x13. Written by hand from
// `tools/disasm`; each value is taken where the asm loads it (the count in the frame is re-read after every call).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088B4178 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
s32 byte_s(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// The callee-saved registers: the original saves and restores them; the body sets them because callees may read them.
struct SavedRegisters {
    AllegrexContext &ctx;
    u32 saved[10];
    explicit SavedRegisters(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0u; i < 8u; ++i) saved[i] = c.gpr[16u + i];
        saved[8] = c.gpr[28];
        saved[9] = c.gpr[30];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
        ctx.gpr[28] = saved[8];
        ctx.gpr[30] = saved[9];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;
};

void func_088B4178(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    // a2 as the asm leaves it: the incoming value, until the copy below writes it; every later call passes it on.
    u32 a2 = ctx.gpr[6];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[18] = source;
    ctx.gpr[17] = self;
    call(rt, ctx, 0x088B4080u, {self, 1u});
    call(rt, ctx, 0x08BB1668u, {source, frame.at(4u)});
    if (word(rt, frame.at(4u)) == 0u) {
        call(rt, ctx, 0x08BB1694u, {source, self + 0x12u, a2});
        const GuestResult done = call_guest(rt, ctx, 0x08BB16C0u, {ctx.gpr[2], self + 0x13u, a2}, {});
        ctx.gpr[2] = done.v0;
        ctx.gpr[3] = done.v1;
        ctx.fpr[0] = done.f0;
        return;
    }
    // s0 is the loop index; the asm sets it to 0, then to index + 1 at the end of every pass (0x088B41FC).
    u32 index = 0u;
    u32 total = 0u;
    u32 next = 1u;
    ctx.gpr[16] = 0u;
    for (;;) {
        ctx.gpr[16] = index;
        call(rt, ctx, 0x08BB1694u, {source, frame.at(0u)});
        next = index + 1u;
        if (index < word(rt, self + 4u)) {
            put_byte(rt, word(rt, self) + index, byte_u(rt, frame.at(0u)));
            if (byte_s(rt, frame.at(0u)) >= 0) put_half(rt, self + 0x10u, next);
        }
        total = word(rt, frame.at(4u));
        ctx.gpr[16] = next;
        if (next >= total) break;
        index = next;
    }
    if (total == 0u) {
        call(rt, ctx, 0x08BB1694u, {source, self + 0x12u, a2});
        const GuestResult done = call_guest(rt, ctx, 0x08BB16C0u, {ctx.gpr[2], self + 0x13u, a2}, {});
        ctx.gpr[2] = done.v0;
        ctx.gpr[3] = done.v1;
        ctx.fpr[0] = done.f0;
        return;
    }
    const u32 size = ((total + 0x1Fu) >> 5u) << 2u;
    put(rt, frame.at(0xCu), total);
    put(rt, frame.at(8u), 0u);
    // a1 at this call is the loop's last `index + 1` (0x088B41D0), not a fresh value.
    const u32 buffer = call(rt, ctx, 0x08B6461Cu, {size, next});
    put(rt, frame.at(8u), buffer);
    const u32 copy_size = ((word(rt, frame.at(0xCu)) + 0x1Fu) >> 5u) << 2u;
    a2 = copy_size;
    call(rt, ctx, 0x088BA534u, {source, buffer, copy_size});
    if (self + 8u != frame.at(8u)) {
        const u32 existing_size = ((word(rt, self + 0xCu) + 0x1Fu) >> 5u) << 2u;
        a2 = existing_size < copy_size ? existing_size : copy_size;
        call(rt, ctx, 0x08B79A88u, {word(rt, self + 8u), buffer, a2});
    }
    if (word(rt, frame.at(8u)) != 0u) call(rt, ctx, 0x08B61FC0u, {word(rt, frame.at(8u)), buffer, a2});
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    call(rt, ctx, 0x08BB1694u, {source, self + 0x12u, a2});
    const GuestResult done = call_guest(rt, ctx, 0x08BB16C0u, {ctx.gpr[2], self + 0x13u, a2}, {});
    ctx.gpr[2] = done.v0;
    ctx.gpr[3] = done.v1;
    ctx.fpr[0] = done.f0;
}

} // namespace
} // namespace big_088B4178
} // namespace gt::game

GT_DECOMP(0x088B4178u, gt::game::big_088B4178::func_088B4178, gt::ReturnKind::Word);
