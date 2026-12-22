// Hot batch 296: seventy-six and seventy-seven-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (a tree copy, an insertion sort of strings, script bridges and a state setup).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <utility>

namespace gt::game {
namespace hot_batch_296 {
namespace {

using namespace gt::game::hot;

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
// `ins value, source, position, 1`: the bit at `position` replaced by source's lowest bit.
constexpr std::uint32_t ins(std::uint32_t value, std::uint32_t source, unsigned position) {
    return (value & ~(1u << position)) | ((source & 1u) << position);
}
// The `lui` half of an address whose `lo` is added as a signed 16-bit immediate.
constexpr std::uint32_t high_half(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }
std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
std::int32_t trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<std::int32_t>(value);
}
// `div`: lo the quotient, hi the remainder, both toward zero; INT_MIN / -1 gives INT_MIN and 0 (no host trap), and a
// zero divisor leaves hi = the dividend and lo = -1 (dividend >= 0) or 1, as Allegrex does.
void divide(psprecomp::AllegrexContext &ctx, std::uint32_t dividend, std::uint32_t divisor) {
    const auto a = static_cast<std::int32_t>(dividend);
    const auto b = static_cast<std::int32_t>(divisor);
    if (b == 0) { ctx.lo = a >= 0 ? 0xFFFFFFFFu : 1u; ctx.hi = dividend; return; }
    if (b == -1) { ctx.lo = static_cast<std::uint32_t>(0u - dividend); ctx.hi = 0u; return; }
    ctx.lo = static_cast<std::uint32_t>(a / b);
    ctx.hi = static_cast<std::uint32_t>(a % b);
}
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// The same inside a frame of `bytes` (`addiu sp, sp, -bytes; sw ra; jal; ...; jr ra`).
void call_with(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::uint32_t bytes) {
    GuestFrame frame(ctx, bytes);
    call_here(rt, ctx, target);
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_08C27F70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x14u), G[31]); put(rt, frame.at(0x8u), G[18]); G[20] = G[4]; G[16] = G[5]; G[17] = G[6]; G[4] = 0x18u; G[5] = 4u; call_here(rt, ctx, 0x08A5BC20u); G[19] = G[2]; G[4] = G[2] + 0x10u; G[5] = G[16] + 0x10u; if (G[4] != 0u) { call_here(rt, ctx, 0x08A6972Cu); G[4] = G[19] + 0x14u; G[5] = G[16] + 0x14u; call_here(rt, ctx, 0x08A5D424u); } put(rt, G[19] + 0xCu, 0u); G[2] = word(rt, G[16]); G[5] = word(rt, G[16] + 0xCu); put(rt, G[19] + 4u, G[17]); put(rt, G[19], G[2]); put(rt, G[19] + 8u, 0u); if (G[5] != 0u) { G[4] = G[20]; G[6] = G[19]; call_here(rt, ctx, 0x08C27F70u); put(rt, G[19] + 0xCu, G[2]); } G[17] = word(rt, G[16] + 8u); G[18] = G[19]; while (G[17] != 0u) { G[4] = 0x18u; G[5] = 4u; call_here(rt, ctx, 0x08A5BC20u); G[16] = G[2]; G[4] = G[2] + 0x10u; G[5] = G[17] + 0x10u; if (G[4] != 0u) { call_here(rt, ctx, 0x08A6972Cu); G[4] = G[16] + 0x14u; G[5] = G[17] + 0x14u; call_here(rt, ctx, 0x08A5D424u); } put(rt, G[16] + 0xCu, 0u); G[4] = G[20]; G[6] = G[16]; G[2] = word(rt, G[17]); G[3] = word(rt, G[17] + 0xCu); put(rt, G[16] + 4u, G[18]); G[5] = G[3]; put(rt, G[16] + 8u, 0u); put(rt, G[16], G[2]); put(rt, G[18] + 8u, G[16]); G[18] = G[16]; if (G[3] != 0u) { call_here(rt, ctx, 0x08C27F70u); put(rt, G[16] + 0xCu, G[2]); } G[2] = word(rt, G[17] + 8u); G[17] = G[2]; } G[2] = G[19]; G[20] = word(rt, frame.at(0x10u)); G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[17] = word(rt, frame.at(0x4u)); G[18] = word(rt, frame.at(0x8u)); }  } }
// Shared body of 0x0882D9F8 and 0x0882E25C (they differ only in the last call, `final_target`). When a2 (count) > 0:
// calls 0x088297A8 on a temporary at sp+4, 0x088294D0, 0x08A5B9EC and 0x088A79AC; calls the vtable (+0x3C) of the
// element at a3 (source) and then `final_target`; when count >= 2 (signed) it also calls the vtable (+0x30) of
// source+4. Then 0x08857EE4 on sp+0, releases sp+0 through 0x08A5BAD8 / 0x08A5B9EC and ends with 0x088A7548.
static void container_update(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t final_target) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x24u), G[21]);
    put(rt, frame.at(0x20u), G[20]);
    put(rt, frame.at(0x1Cu), G[19]);
    put(rt, frame.at(0x28u), G[31]);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x10u), G[16]);
    const std::uint32_t owner = G[4];
    const std::uint32_t source = G[7];
    const std::uint32_t count = G[6];
    if (static_cast<std::int32_t>(count) > 0) {
        const std::uint32_t scratch = frame.at(4u);
        G[4] = scratch;
        call_here(rt, ctx, 0x088297A8u);
        const std::uint32_t first = word(rt, frame.at(4u));
        if (first == 0u) { G[4] = 0x08C9A2F8u; call_here(rt, ctx, 0x08A5BB7Cu); }
        G[4] = first;
        call_here(rt, ctx, 0x088294D0u);
        G[4] = scratch;
        const std::uint32_t mid = G[2];          // asm: s2 = v0 sits in the delay slot of the jal below, so it is the v0 of the call above
        const std::uint32_t temp = frame.at(8u);
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = temp;
        G[5] = 0u;
        call_here(rt, ctx, 0x088A79ACu);
        const std::uint32_t entry = word(rt, source);
        if (entry == 0u) { G[4] = 0x08C9A2B4u; call_here(rt, ctx, 0x08A5BB7Cu); }
        G[3] = word(rt, entry);
        G[2] = word(rt, G[3] + 0x3Cu);
        G[4] = entry;
        call_here(rt, ctx, G[2]);
        G[5] = G[2];
        G[6] = temp;
        G[4] = mid;
        call_here(rt, ctx, final_target);

        const bool below_two = static_cast<std::int32_t>(count) < 2;
        G[2] = below_two ? 1u : 0u;
        G[6] = 0u;
        if (!below_two) {
            const std::uint32_t second = word(rt, source + 4u);
            if (second == 0u) { G[4] = 0x08C9A2B4u; call_here(rt, ctx, 0x08A5BB7Cu); }
            G[3] = word(rt, second);
            G[2] = word(rt, G[3] + 0x30u);
            G[4] = second;
            call_here(rt, ctx, G[2]);
            G[6] = G[2];
        }
        G[4] = frame.at(0u);
        G[5] = temp;
        call_here(rt, ctx, 0x08857EE4u);
        G[5] = word(rt, frame.at(0u));
        if (owner != frame.at(0u)) { G[4] = owner; call_here(rt, ctx, 0x08A5BAD8u); }
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = temp;
        call_here(rt, ctx, 0x088A7548u);
    }
    G[21] = word(rt, frame.at(0x24u));
    G[20] = word(rt, frame.at(0x20u));
    G[19] = word(rt, frame.at(0x1Cu));
    G[18] = word(rt, frame.at(0x18u));
    G[17] = word(rt, frame.at(0x14u));
    G[16] = word(rt, frame.at(0x10u));
}

// Insertion step over 4-byte elements in [a0, a1). The owner (a2) compares through its vtable (+0x8); the element
// goes through a temporary at sp+4. When the compare says "before", the run shifts up one slot (0x08A5BAD8) and the
// element is written at its start; otherwise 0x08C2E724 places it. The loop runs while the end is not reached.
void func_08C2E7C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(0x30u), G[30]);
    put(rt, frame.at(0x28u), G[22]);
    put(rt, frame.at(0x24u), G[21]);
    put(rt, frame.at(0x34u), G[31]);
    put(rt, frame.at(0x2Cu), G[23]);
    put(rt, frame.at(0x20u), G[20]);
    put(rt, frame.at(0x1Cu), G[19]);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x10u), G[16]);
    const std::uint32_t first = G[4];
    const std::uint32_t last = G[5];
    const std::uint32_t owner = G[6];
    const std::uint32_t temp = frame.at(4u);
    const std::uint32_t scratch = frame.at(0u);
    if (last != first) {
        std::uint32_t cur = first + 4u;
        G[5] = cur;
        if (last != cur) {
            do {
                G[4] = temp;
                call_here(rt, ctx, 0x08A76ABCu);
                const std::uint32_t vtable = word(rt, owner);
                G[3] = vtable;
                G[2] = word(rt, vtable + 8u);
                G[4] = owner;
                G[5] = temp;
                G[6] = first;
                call_here(rt, ctx, G[2]);
                if (G[2] != 0u) {
                    const std::uint32_t count = sra(cur - first, 2);
                    const std::uint32_t next = cur + 4u;
                    if (static_cast<std::int32_t>(count) > 0) {
                        std::uint32_t slot = next - 4u;
                        std::uint32_t moved = 0u;
                        while (true) {
                            cur -= 4u;
                            moved += 1u;
                            if (slot != cur) {
                                G[4] = slot;
                                G[5] = word(rt, cur);
                                call_here(rt, ctx, 0x08A5BAD8u);
                            }
                            if (moved == count) break;
                            slot -= 4u;
                        }
                    }
                    cur = next;
                    if (first != temp) {
                        G[5] = word(rt, temp);
                        G[4] = first;
                        call_here(rt, ctx, 0x08A5BAD8u);
                    }
                } else {
                    G[4] = scratch;
                    G[5] = temp;
                    call_here(rt, ctx, 0x08A76ABCu);
                    G[4] = cur;
                    G[5] = scratch;
                    G[6] = owner;
                    call_here(rt, ctx, 0x08C2E724u);
                    G[4] = scratch;
                    call_here(rt, ctx, 0x08A5B9ECu);
                    cur += 4u;
                }
                G[4] = temp;
                call_here(rt, ctx, 0x08A5B9ECu);
                G[5] = cur;
            } while (last != cur);
        }
    }
    G[30] = word(rt, frame.at(0x30u));
    G[22] = word(rt, frame.at(0x28u));
    G[21] = word(rt, frame.at(0x24u));
    G[23] = word(rt, frame.at(0x2Cu));
    G[20] = word(rt, frame.at(0x20u));
    G[19] = word(rt, frame.at(0x1Cu));
    G[18] = word(rt, frame.at(0x18u));
    G[17] = word(rt, frame.at(0x14u));
    G[16] = word(rt, frame.at(0x10u));
}

// Runs only when a2 >= 2 (signed). Calls 0x088248E4 on a temporary at sp+8 and reads the two pointers it fills;
// then 0x08A5B9EC, the vtable (+0x3C) of the element at a3, 0x0885BBF0 and, when the result is >= 0, 0x088547C4,
// 0x08854678 and 0x0885C978. Finally 0x08A97A6C and 0x08A5BAD8 / 0x08A5B9EC release the temporary at sp+0.
void func_08826A4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x24u), G[21]);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x28u), G[31]);
    put(rt, frame.at(0x20u), G[20]);
    put(rt, frame.at(0x1Cu), G[19]);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x10u), G[16]);
    const std::uint32_t owner = G[4];
    const std::uint32_t source = G[7];
    const bool below_two = static_cast<std::int32_t>(G[6]) < 2;
    G[6] = below_two ? 1u : 0u;
    if (!below_two) {
        const std::uint32_t out = frame.at(8u);
        G[4] = out;
        call_here(rt, ctx, 0x088248E4u);
        const std::uint32_t first = word(rt, frame.at(8u));
        if (first == 0u) { G[4] = 0x08C99B4Cu; call_here(rt, ctx, 0x08A5BB7Cu); }
        G[4] = out;
        G[19] = word(rt, first + 0x14u);
        call_here(rt, ctx, 0x08A5B9ECu);
        const std::uint32_t second = word(rt, source);
        if (second == 0u) { G[4] = 0x08C99B24u; call_here(rt, ctx, 0x08A5BB7Cu); }
        G[3] = word(rt, second);
        G[2] = word(rt, G[3] + 0x3Cu);
        G[4] = second;
        call_here(rt, ctx, G[2]);
        G[5] = G[2];
        G[4] = G[19];
        call_here(rt, ctx, 0x0885BBF0u);
        const std::uint32_t index = G[2];
        if (static_cast<std::int32_t>(index) >= 0) {
            const std::uint32_t tmp = frame.at(4u);
            G[5] = source + 4u;
            G[4] = tmp;
            call_here(rt, ctx, 0x088547C4u);
            const std::uint32_t holder = word(rt, frame.at(4u));
            if (holder == 0u) { G[4] = 0x08C9A184u; call_here(rt, ctx, 0x08A5BB7Cu); }
            G[4] = holder;
            call_here(rt, ctx, 0x08854678u);
            const std::uint32_t copy = G[2];
            G[4] = tmp;
            call_here(rt, ctx, 0x08A5B9ECu);
            G[4] = G[19];
            G[5] = index;
            G[6] = copy;
            call_here(rt, ctx, 0x0885C978u);
        }
        G[5] = (~index) >> 31;
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A97A6Cu);
        G[5] = word(rt, frame.at(0u));
        if (owner != frame.at(0u)) { G[4] = owner; call_here(rt, ctx, 0x08A5BAD8u); }
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
    G[21] = word(rt, frame.at(0x24u));
    G[18] = word(rt, frame.at(0x18u));
    G[20] = word(rt, frame.at(0x20u));
    G[19] = word(rt, frame.at(0x1Cu));
    G[17] = word(rt, frame.at(0x14u));
    G[16] = word(rt, frame.at(0x10u));
}

// Calls 0x08892474 on the owner (a0); on success calls 0x08891290 too. The owner's slot at +0x74 selects an entry
// (sentinel 0x481907FF means none); a valid one is refreshed through 0x0889144C, 0x088984D4, 0x08890288, 0x08890C5C,
// 0x08890B20, 0x08896070, 0x0888F548 and 0x08892468, and the function then tail-jumps to 0x088963C4 with a0 = owner+0x28.
void func_08892544(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, frame.at(0x8u), G[18]);
        put(rt, frame.at(0xCu), G[31]);
        put(rt, frame.at(0x4u), G[17]);
        put(rt, frame.at(0x0u), G[16]);
        const std::uint32_t self = G[4];
        call_here(rt, ctx, 0x08892474u);
        if (G[2] == 0u) {
            G[4] = self;
            call_here(rt, ctx, 0x08891290u);
            G[3] = 0x48190000u;
            if (G[2] != 0u) {
                const std::uint32_t sentinel = 0x481907FFu;
                G[3] = sentinel;
                G[2] = self + (word(rt, self + 0x74u) << 2);
                G[5] = word(rt, G[2] + 0x50u);
                G[4] = self;
                if (G[5] != G[3]) {
                    call_here(rt, ctx, 0x0889144Cu);
                    G[4] = word(rt, self + 0xCu);
                    G[5] = word(rt, self + 0x1Cu);
                    call_here(rt, ctx, 0x088984D4u);
                    put(rt, self + 0x28u, G[2]);
                    G[3] = self + (word(rt, self + 0x74u) << 2);
                    G[6] = word(rt, G[3] + 0x38u);
                    G[4] = word(rt, G[3] + 0x44u);
                    G[5] = word(rt, G[3] + 0x2Cu);
                    call_here(rt, ctx, 0x08890288u);
                    G[5] = 0u;
                    const std::uint32_t stored = word(rt, self + 0x28u);
                    G[3] = self + (word(rt, self + 0x74u) << 2);
                    G[4] = word(rt, G[3] + 0x44u);
                    call_here(rt, ctx, 0x08890C5Cu);
                    const std::uint32_t mid = G[2];
                    G[5] = 0u;
                    G[2] = self + (word(rt, self + 0x74u) << 2);
                    G[4] = word(rt, G[2] + 0x44u);
                    call_here(rt, ctx, 0x08890B20u);
                    G[6] = G[2];
                    G[5] = mid;
                    G[4] = stored;
                    call_here(rt, ctx, 0x08896070u);
                    const std::uint32_t head = word(rt, self);
                    G[2] = self + (word(rt, self + 0x74u) << 2);
                    G[4] = word(rt, G[2] + 0x44u);
                    call_here(rt, ctx, 0x0888F548u);
                    G[7] = word(rt, self + 0x1Cu);
                    G[8] = word(rt, self + 0x4u);
                    G[9] = word(rt, self + 0xCu);
                    G[4] = head;
                    G[5] = G[2];
                    G[6] = 0u;
                    call_here(rt, ctx, 0x08892468u);
                    G[4] = word(rt, self + 0x28u);
                    tail = true;
                }
            }
        }
        G[18] = word(rt, frame.at(0x8u));
        G[17] = word(rt, frame.at(0x4u));
        G[16] = word(rt, frame.at(0x0u));
    }
    if (tail) jump(ctx, 0x088963C4u);
}

// 0x0882D9F8: the shared body with the final call 0x08861C2C (see container_update).
void func_0882D9F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { container_update(rt, ctx, 0x08861C2Cu); }

// 0x0882E25C: the shared body with the final call 0x0885FF1C (see container_update).
void func_0882E25C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { container_update(rt, ctx, 0x0885FF1Cu); }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_296
} // namespace gt::game

#define HOT296(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_296::name, gt::ReturnKind::kind)
// HOT296(0x08C27F70u, func_08C27F70, Word);  // no comparable synthetic case yet
HOT296(0x08C2E7C4u, func_08C2E7C4, Word);
HOT296(0x08826A4Cu, func_08826A4C, Word);
HOT296(0x0882D9F8u, func_0882D9F8, Word);
HOT296(0x0882E25Cu, func_0882E25C, Word);
HOT296(0x08892544u, func_08892544, Word);
