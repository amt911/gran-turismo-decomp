// Big function 0x088B4178: structured C written from tools/disasm and repaired against the asm (equiv drafts, 2026-12-16).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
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
s32 half_s(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
// The callee-saved general registers: the originals save and restore them, the bodies set them because callees may read
// them (the harness compares them at return).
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
// --- 088B4178: copies a guest text stream into this's buffer (up to this->length bytes, counting only non-negative
// characters in this->count at +0x10), then moves the collected bit mask into the member at +8 when its length differs.
void func_088B4178(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[18] = source;
    ctx.gpr[17] = self;
    call(rt, ctx, 0x088B4080u, {self, 1u});
    call(rt, ctx, 0x08BB1668u, {source, frame.at(4u)});
    u32 total = word(rt, frame.at(4u));
    if (total == 0u) {
        call(rt, ctx, 0x08BB1694u, {source, self + 0x12u});
        call(rt, ctx, 0x08BB16C0u, {ctx.gpr[2], self + 0x13u});
        return;
    }
    u32 index = 0u;
    for (;;) {
        call(rt, ctx, 0x08BB1694u, {source, frame.at(0u)});
        if (index < word(rt, self + 4u)) {
            put_byte(rt, word(rt, self) + index, byte_u(rt, frame.at(0u)));
            if (byte_s(rt, frame.at(0u)) >= 0) put_half(rt, self + 0x10u, index + 1u);
        }
        const u32 next = index + 1u;
        // lw v1, 4(sp) at 088B41F0: the callee may have rewritten the count since the first read.
        total = word(rt, frame.at(4u));
        if (next >= total) break;
        index = next;
    }
    // The loop exit tests the re-read count; zero goes straight to the tail (beqz at 088B4200).
    if (total == 0u) {
        call(rt, ctx, 0x08BB1694u, {source, self + 0x12u});
        call(rt, ctx, 0x08BB16C0u, {ctx.gpr[2], self + 0x13u});
        return;
    }
    const u32 size = ((total + 0x1Fu) >> 5u) << 2u;
    put(rt, frame.at(0xCu), total);
    put(rt, frame.at(8u), 0u);
    // a1 is whatever the loop left (index + 1) for the next call, then what each callee leaves.
    const GuestResult made = call_guest(rt, ctx, 0x08B6461Cu, {size, index + 1u}, {});
    ctx.gpr[2] = made.v0;
    const u32 buffer = made.v0;
    put(rt, frame.at(8u), buffer);
    // a2 = ((lw 0xC(sp) + 0x1F) >> 5) << 2 after the allocation call: the callee may have rewritten the slot.
    const u32 filled_size = ((word(rt, frame.at(0xCu)) + 0x1Fu) >> 5u) << 2u;
    const GuestResult filled = call_guest(rt, ctx, 0x088BA534u, {source, buffer, filled_size}, {});
    ctx.gpr[2] = filled.v0;
    u32 a1 = filled.a1;
    // The asm skips the copy when self + 8 is the frame slot itself (beq at 088B4244).
    if (self + 8u != frame.at(8u)) {
        const u32 existing = word(rt, self + 0xCu);
        const u32 frame_total = word(rt, frame.at(0xCu));  // lw v0, 0xC(sp): the callee may have changed it
        const u32 frame_size = ((frame_total + 0x1Fu) >> 5u) << 2u;
        const u32 existing_size = ((existing + 0x1Fu) >> 5u) << 2u;
        const u32 copy = existing_size < frame_size ? existing_size : frame_size;
        const GuestResult copied = call_guest(rt, ctx, 0x08B79A88u, {word(rt, self + 8u), word(rt, frame.at(8u)), copy}, {});
        ctx.gpr[2] = copied.v0;
        a1 = copied.a1;
    }
    if (word(rt, frame.at(8u)) != 0u) {
        ctx.gpr[2] = call_guest(rt, ctx, 0x08B61FC0u, {word(rt, frame.at(8u)), a1}, {}).v0;
    }
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    call(rt, ctx, 0x08BB1694u, {source, self + 0x12u});
    call(rt, ctx, 0x08BB16C0u, {ctx.gpr[2], self + 0x13u});
}

} // namespace

} // namespace big_088B4178
} // namespace gt::game

GT_DECOMP(0x088B4178u, gt::game::big_088B4178::func_088B4178, gt::ReturnKind::Word);
