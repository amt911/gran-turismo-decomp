// Hot batch 225: sixty-five- to eighty-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_225 {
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
    if (!(value >= -2257483648.0f && value < 2257483648.0f)) return 0x7FFFFFFF;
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

// One reference of `entry` (its count at entry + count_at) dropped. When it was the last one, the virtual at
// word(entry) + slot_at runs with this = entry, and the result is true.
bool drop_reference(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t entry, std::uint32_t count_at,
                    std::uint32_t slot_at) {
    const std::uint32_t count = word(rt, entry + count_at);
    put(rt, entry + count_at, count - 1u);
    ctx.gpr[3] = entry + count_at;
    ctx.gpr[2] = 1u;
    if (count != 1u) return false;
    const std::uint32_t vtable = word(rt, entry);
    ctx.gpr[3] = vtable;
    ctx.gpr[2] = word(rt, vtable + slot_at);
    ctx.gpr[4] = entry;
    call_here(rt, ctx, ctx.gpr[2]);
    return true;
}
// Teardown of a two-entry object (the 0x30-byte family): the object (a0) takes `vtable`, then the entries at +0x18 and
// +0x20 each lose a reference (drop_reference: counts at +4/+8, virtuals at +8/+0xC). Then a walk over the entries at
// +0x10 and +0x0C: unless the walk's sentinel 0x08D75298 is the one they point at, 0x08B60804(entry - 4, -1) runs and,
// when it returns <= 0, 0x08B93554(entry - 0xC, sp). The object takes vtable 0x08CBFB70. base_call runs the base
// teardown 0x08B64654(object) last, whose v0/v1 are the result; otherwise v0 = 0x08CBFB70 and v1 is the walk's last cursor.
void teardown_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, std::uint32_t vtable,
                   bool base_call) {
    constexpr std::uint32_t kSentinel = 0x08D75298u;
    constexpr std::uint32_t kFinalVtable = 0x08CBFB70u;
    put(rt, frame.at(0x1Cu), ctx.gpr[19]);
    put(rt, frame.at(0x20u), ctx.gpr[20]);
    put(rt, frame.at(0x18u), ctx.gpr[18]);
    put(rt, frame.at(0x14u), ctx.gpr[17]);
    put(rt, frame.at(0x24u), ctx.gpr[31]);
    put(rt, frame.at(0x10u), ctx.gpr[16]);

    const std::uint32_t object = ctx.gpr[4];
    put(rt, object, vtable);
    const std::uint32_t end = object + 0x14u;
    if (end != 0u) {
        for (std::uint32_t slot = object + 0x24u; slot != end;) {
            slot -= 8u;
            const std::uint32_t entry = word(rt, slot + 4u);
            if (entry == 0u) continue;
            if (!drop_reference(rt, ctx, entry, 4u, 8u)) continue;
            drop_reference(rt, ctx, entry, 8u, 0xCu);
        }
    }

    std::uint32_t cursor = end;
    const std::uint32_t tail = object + 0xCu;
    if (tail != 0u && end != tail) {
        do {
            const std::uint32_t entry = word(rt, cursor - 4u);
            ctx.gpr[2] = entry;
            ctx.gpr[5] = 0xFFFFFFFFu;
            const std::uint32_t link = cursor - 4u;
            const std::uint32_t target = entry - 0xCu;
            ctx.gpr[4] = entry - 4u;
            if (kSentinel != target) {
                call_here(rt, ctx, 0x08B60804u);
                ctx.gpr[4] = target;
                ctx.gpr[5] = frame.at(0u);
                if (static_cast<std::int32_t>(ctx.gpr[2]) <= 0) call_here(rt, ctx, 0x08B93554u);
            }
            cursor = link;
        } while (cursor != tail);
    }

    ctx.gpr[2] = kFinalVtable;
    put(rt, object, kFinalVtable);
    if (base_call) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x08B64654u);
    } else {
        ctx.gpr[3] = cursor;
    }

    ctx.gpr[18] = word(rt, frame.at(0x18u));
    ctx.gpr[17] = word(rt, frame.at(0x14u));
    ctx.gpr[19] = word(rt, frame.at(0x1Cu));
    ctx.gpr[20] = word(rt, frame.at(0x20u));
    ctx.gpr[16] = word(rt, frame.at(0x10u));
}

// Family B (08BA7880, ...): for each 8-byte slot from a0 up to a1, copies the pair of the source list (a2) into the slot.
// Each pair's pointer at +0 is replaced by the source's, which gains a reference (count at +4); the old pointer loses one
// (drop_reference) and, when that was the last, its two virtuals run. v0/v1 are left as the emitter leaves them: the last
// reference operation's values, or the callee's when a virtual ran.
void copy_pair_list(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame) {
    put(rt, frame.at(0x14u), ctx.gpr[21]);
    put(rt, frame.at(0x10u), ctx.gpr[20]);
    put(rt, frame.at(0x1Cu), ctx.gpr[31]);
    put(rt, frame.at(0x18u), ctx.gpr[22]);
    put(rt, frame.at(0xCu), ctx.gpr[19]);
    put(rt, frame.at(0x8u), ctx.gpr[18]);
    put(rt, frame.at(0x4u), ctx.gpr[17]);
    put(rt, frame.at(0x0u), ctx.gpr[16]);

    const std::uint32_t end = ctx.gpr[5];
    const std::uint32_t source = ctx.gpr[6];
    if (ctx.gpr[4] != end) {
        std::uint32_t dst = ctx.gpr[4];
        do {
            ctx.gpr[2] = word(rt, source);
            ctx.gpr[3] = word(rt, dst + 4u);
            put(rt, dst, ctx.gpr[2]);
            const std::uint32_t incoming = word(rt, source + 4u);
            const std::uint32_t slot = dst + 4u;
            if (incoming != ctx.gpr[3]) {
                if (incoming != 0u) {
                    ctx.gpr[3] = incoming + 4u;
                    ctx.gpr[2] = word(rt, ctx.gpr[3]) + 1u;
                    put(rt, ctx.gpr[3], ctx.gpr[2]);
                    ctx.gpr[2] = 1u;
                }
                const std::uint32_t old = word(rt, slot);
                if (old != 0u && drop_reference(rt, ctx, old, 4u, 8u)) drop_reference(rt, ctx, old, 8u, 0xCu);
                put(rt, slot, incoming);
            }
            dst += 8u;
            ctx.gpr[4] = dst;
        } while (dst != end);
    }

    ctx.gpr[21] = word(rt, frame.at(0x14u));
    ctx.gpr[20] = word(rt, frame.at(0x10u));
    ctx.gpr[22] = word(rt, frame.at(0x18u));
    ctx.gpr[19] = word(rt, frame.at(0xCu));
    ctx.gpr[18] = word(rt, frame.at(0x8u));
    ctx.gpr[17] = word(rt, frame.at(0x4u));
    ctx.gpr[16] = word(rt, frame.at(0x0u));
}

// Family C (08981C1C, ...): one row of a table (a0 = object, a1 = the row's argument, a2 = mode). Mode 0 looks up
// a row through `lookup` and fills it; mode 1 does the same through the second lookup path. Any other mode leaves
// v0 = 1 and v1 as they were. The call targets and constants are the table's (see RowsTable).
struct RowsTable {
    std::uint32_t lookup;
    std::uint32_t null_a;
    std::uint32_t offset;
    std::uint32_t null_b;
};
void row_update(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, const RowsTable &t) {
    put(rt, frame.at(0x18u), ctx.gpr[18]);
    put(rt, frame.at(0x10u), ctx.gpr[16]);
    put(rt, frame.at(0x20u), ctx.gpr[31]);
    put(rt, frame.at(0x1Cu), ctx.gpr[19]);
    put(rt, frame.at(0x14u), ctx.gpr[17]);

    const std::uint32_t object = ctx.gpr[4];
    const std::uint32_t arg = ctx.gpr[5];
    const std::uint32_t mode = ctx.gpr[6];
    if (mode == 0u) {
        const std::uint32_t out = frame.at(4u);
        ctx.gpr[4] = out;
        call_here(rt, ctx, t.lookup);
        const std::uint32_t item = word(rt, frame.at(4u));
        if (item == 0u) {
            ctx.gpr[4] = t.null_a;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.gpr[5] = item + t.offset;
        ctx.gpr[4] = frame.at(8u);
        call_here(rt, ctx, 0x08A042F4u);
        ctx.gpr[5] = word(rt, frame.at(8u));
        if (object != frame.at(8u)) {
            ctx.gpr[4] = object;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = frame.at(8u);
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = out;
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        ctx.gpr[2] = 1u;
        if (mode == 1u) {
            const std::uint32_t out = frame.at(0xCu);
            ctx.gpr[5] = ctx.gpr[7];
            ctx.gpr[4] = out;
            call_here(rt, ctx, 0x08A03E58u);
            ctx.gpr[4] = frame.at(0u);
            ctx.gpr[5] = arg;
            call_here(rt, ctx, t.lookup);
            const std::uint32_t target = word(rt, frame.at(0u));
            std::uint32_t where = word(rt, frame.at(0xCu));
            if (target == 0u) {
                ctx.gpr[4] = t.null_a;
                call_here(rt, ctx, 0x08A5BB7Cu);
                where = word(rt, frame.at(0xCu));
            }
            std::uint32_t item_end = where + 0x20u;
            if (where == 0u) {
                ctx.gpr[4] = t.null_b;
                call_here(rt, ctx, 0x08A5BB7Cu);
                item_end = where + 0x20u;
            }
            where = target + t.offset;
            ctx.gpr[4] = where;
            if (item_end != where) {
                ctx.gpr[5] = item_end;
                call_here(rt, ctx, 0x089641C4u);
                put(rt, where + 0x10u, word(rt, item_end + 0x10u));
            }
            ctx.gpr[4] = frame.at(0u);
            call_here(rt, ctx, 0x08A5B9ECu);
            ctx.gpr[4] = out;
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }

    ctx.gpr[18] = word(rt, frame.at(0x18u));
    ctx.gpr[16] = word(rt, frame.at(0x10u));
    ctx.gpr[19] = word(rt, frame.at(0x1Cu));
    ctx.gpr[17] = word(rt, frame.at(0x14u));
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_08981230(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); G[18] = G[4]; G[17] = G[7]; G[16] = G[6]; if (G[6] == 0u) { G[17] = frame.at(4u); G[4] = G[17]; call_here(rt, ctx, 0x0897E844u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08CA3400u; call_here(rt, ctx, 0x08A5BB7Cu); } ctx.fpr[12] = float_at(rt, G[16] + 0x130u); G[16] = frame.at(8u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(8u)); if (G[18] != G[16]) { G[4] = G[18]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[4] = frame.at(0u); call_here(rt, ctx, 0x0897E844u); G[18] = word(rt, frame.at(0u)); if (G[18] == 0u) { G[4] = 0x08CA3400u; call_here(rt, ctx, 0x08A5BB7Cu); } G[17] = word(rt, G[17]); if (G[17] == 0u) { G[4] = 0x08CA3390u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[2] = G[18] + 0xF0u; store8(G[2] + 0xC4u, G[16]); G[4] = frame.at(0u); put_float(rt, G[2] + 0xBCu, ctx.fpr[0]); put_float(rt, G[2] + 0x40u, ctx.fpr[0]); call_here(rt, ctx, 0x08A5B9ECu); } } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } }
void func_08849F6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); G[18] = G[7]; G[17] = G[4]; if (static_cast<std::int32_t>(G[6]) > 0) { G[19] = frame.at(8u); G[4] = G[19]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(8u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9CBBCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[4] = G[19]; G[17] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[18]); if (G[16] == 0u) { G[4] = 0x08C9CB80u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2] != 0u ? 1u : 0u; G[4] = G[17]; call_here(rt, ctx, 0x088D4C0Cu); } else { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9CBBCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x088D4BFCu); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(0u)); if (G[17] != frame.at(0u)) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[19] = word(rt, frame.at(0x1Cu)); G[16] = word(rt, frame.at(0x10u)); } }
void func_08B978F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x10u), G[16]); G[2] = 0x08CBFB30u; G[19] = G[4] + 0x14u; G[20] = G[4]; G[18] = 1u; G[17] = G[4] + 0x24u; put(rt, G[4], G[2]); if (G[19] != 0u) { for (;;) { const bool done = G[17] == G[19]; G[17] -= 8u; if (done) break; G[16] = word(rt, G[17] + 4u); if (G[16] == 0u) continue; G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] != G[18]) continue; G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] != G[18]) continue; G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[16]; call_here(rt, ctx, G[2]); } } G[18] = G[20] + 0xCu; G[2] = 0x08CC0000u; if (G[18] != 0u && G[19] != G[18]) { G[3] = G[19]; G[2] = 0x08D70000u; G[19] = 0x08D75298u; do { G[2] = word(rt, G[3] - 4u); G[5] = 0xFFFFFFFFu; G[17] = G[3] - 4u; G[16] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[19] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } G[3] = G[17]; } while (G[17] != G[18]); G[2] = 0x08CC0000u; } G[2] = 0x08CBFB70u; put(rt, G[20], G[2]); G[4] = G[20]; call_here(rt, ctx, 0x08B64654u); G[19] = word(rt, frame.at(0x1Cu)); G[20] = word(rt, frame.at(0x20u)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } }
void func_08B97A30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x10u), G[16]); G[2] = 0x08CBFB30u; G[19] = G[4] + 0x14u; G[20] = G[4]; G[18] = 1u; G[17] = G[4] + 0x24u; put(rt, G[4], G[2]); if (G[19] != 0u) { for (;;) { const bool done = G[17] == G[19]; G[17] -= 8u; if (done) break; G[16] = word(rt, G[17] + 4u); if (G[16] == 0u) continue; G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] != G[18]) continue; G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] != G[18]) continue; G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[16]; call_here(rt, ctx, G[2]); } } G[18] = G[20] + 0xCu; G[2] = 0x08CC0000u; if (G[18] != 0u && G[19] != G[18]) { G[3] = G[19]; G[2] = 0x08D70000u; G[19] = 0x08D75298u; do { G[2] = word(rt, G[3] - 4u); G[5] = 0xFFFFFFFFu; G[17] = G[3] - 4u; G[16] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[19] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } G[3] = G[17]; } while (G[17] != G[18]); G[2] = 0x08CC0000u; } G[2] = 0x08CBFB70u; put(rt, G[20], G[2]); G[19] = word(rt, frame.at(0x1Cu)); G[20] = word(rt, frame.at(0x20u)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } }
void func_08BA7770(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[22]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); G[21] = G[5]; G[20] = G[6]; if (G[4] != G[5]) { G[18] = G[4]; G[22] = 1u; do { G[2] = word(rt, G[20]); G[3] = word(rt, G[4] + 4u); put(rt, G[4], G[2]); G[17] = word(rt, G[20] + 4u); G[19] = G[4] + 4u; if (G[17] != G[3]) { if (G[17] != 0u) { G[3] = G[17] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[16] = word(rt, G[19]); if (G[16] != 0u) { G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[22]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[22]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[16]; call_here(rt, ctx, G[2]); } } } put(rt, G[19], G[17]); } G[18] += 8u; G[4] = G[18]; } while (G[18] != G[21]); } G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[22] = word(rt, frame.at(0x18u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); } }
void func_08981904(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x14u), G[17]); G[18] = G[4]; G[16] = G[5]; if (G[6] == 0u) { G[19] = frame.at(4u); G[4] = G[19]; call_here(rt, ctx, 0x0897E844u); G[17] = word(rt, frame.at(4u)); G[16] = frame.at(8u); if (G[17] == 0u) { G[4] = 0x08CA3400u; call_here(rt, ctx, 0x08A5BB7Cu); G[16] = frame.at(8u); } G[5] = G[17] + 0x140u; G[4] = G[16]; call_here(rt, ctx, 0x08A042F4u); G[5] = word(rt, frame.at(8u)); if (G[18] != G[16]) { G[4] = G[18]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[19] = frame.at(0xCu); G[5] = G[7]; G[4] = G[19]; call_here(rt, ctx, 0x08A03E58u); G[4] = frame.at(0u); G[5] = G[16]; call_here(rt, ctx, 0x0897E844u); G[18] = word(rt, frame.at(0u)); G[16] = word(rt, frame.at(0xCu)); if (G[18] == 0u) { G[4] = 0x08CA3400u; call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, frame.at(0xCu)); } G[17] = G[16] + 0x20u; if (G[16] == 0u) { G[4] = 0x08CA36A8u; call_here(rt, ctx, 0x08A5BB7Cu); G[17] = G[16] + 0x20u; } G[16] = G[18] + 0x140u; G[4] = G[16]; if (G[17] != G[16]) { G[5] = G[17]; call_here(rt, ctx, 0x089641C4u); G[3] = word(rt, G[17] + 0x10u); put(rt, G[16] + 0x10u, G[3]); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } } G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0x1Cu)); G[17] = word(rt, frame.at(0x14u)); } }
void func_08981334(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); G[18] = G[4]; G[17] = G[7]; G[16] = G[6]; if (G[6] == 0u) { G[17] = frame.at(4u); G[4] = G[17]; call_here(rt, ctx, 0x0897E844u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08CA3400u; call_here(rt, ctx, 0x08A5BB7Cu); } ctx.fpr[12] = float_at(rt, G[16] + 0x134u); G[16] = frame.at(8u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(8u)); if (G[18] != G[16]) { G[4] = G[18]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[4] = frame.at(0u); call_here(rt, ctx, 0x0897E844u); G[18] = word(rt, frame.at(0u)); if (G[18] == 0u) { G[4] = 0x08CA3400u; call_here(rt, ctx, 0x08A5BB7Cu); } G[17] = word(rt, G[17]); if (G[17] == 0u) { G[4] = 0x08CA3390u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[2] = G[18] + 0xF0u; store8(G[2] + 0xC4u, G[16]); G[4] = frame.at(0u); put_float(rt, G[2] + 0xC0u, ctx.fpr[0]); put_float(rt, G[2] + 0x44u, ctx.fpr[0]); call_here(rt, ctx, 0x08A5B9ECu); } } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } }
void func_0898C050(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); G[18] = G[4]; G[17] = G[7]; G[16] = G[6]; if (G[6] == 0u) { G[17] = frame.at(4u); G[4] = G[17]; call_here(rt, ctx, 0x089896CCu); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08CA39F0u; call_here(rt, ctx, 0x08A5BB7Cu); } ctx.fpr[12] = float_at(rt, G[16] + 0x130u); G[16] = frame.at(8u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(8u)); if (G[18] != G[16]) { G[4] = G[18]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[4] = frame.at(0u); call_here(rt, ctx, 0x089896CCu); G[18] = word(rt, frame.at(0u)); if (G[18] == 0u) { G[4] = 0x08CA39F0u; call_here(rt, ctx, 0x08A5BB7Cu); } G[17] = word(rt, G[17]); if (G[17] == 0u) { G[4] = 0x08CA39E8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[2] = G[18] + 0xF0u; store8(G[2] + 0xC4u, G[16]); G[4] = frame.at(0u); put_float(rt, G[2] + 0xBCu, ctx.fpr[0]); put_float(rt, G[2] + 0x40u, ctx.fpr[0]); call_here(rt, ctx, 0x08A5B9ECu); } } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } }
void func_0898C154(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); G[18] = G[4]; G[17] = G[7]; G[16] = G[6]; if (G[6] == 0u) { G[17] = frame.at(4u); G[4] = G[17]; call_here(rt, ctx, 0x089896CCu); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08CA39F0u; call_here(rt, ctx, 0x08A5BB7Cu); } ctx.fpr[12] = float_at(rt, G[16] + 0x134u); G[16] = frame.at(8u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(8u)); if (G[18] != G[16]) { G[4] = G[18]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[4] = frame.at(0u); call_here(rt, ctx, 0x089896CCu); G[18] = word(rt, frame.at(0u)); if (G[18] == 0u) { G[4] = 0x08CA39F0u; call_here(rt, ctx, 0x08A5BB7Cu); } G[17] = word(rt, G[17]); if (G[17] == 0u) { G[4] = 0x08CA39E8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[2] = G[18] + 0xF0u; store8(G[2] + 0xC4u, G[16]); G[4] = frame.at(0u); put_float(rt, G[2] + 0xC0u, ctx.fpr[0]); put_float(rt, G[2] + 0x44u, ctx.fpr[0]); call_here(rt, ctx, 0x08A5B9ECu); } } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } }
void func_0898F064(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); G[18] = G[4]; G[17] = G[7]; G[16] = G[6]; if (G[6] == 0u) { G[17] = frame.at(4u); G[4] = G[17]; call_here(rt, ctx, 0x0898E170u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08CA3CB8u; call_here(rt, ctx, 0x08A5BB7Cu); } ctx.fpr[12] = float_at(rt, G[16] + 0x170u); G[16] = frame.at(8u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(8u)); if (G[18] != G[16]) { G[4] = G[18]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[4] = frame.at(0u); call_here(rt, ctx, 0x0898E170u); G[18] = word(rt, frame.at(0u)); if (G[18] == 0u) { G[4] = 0x08CA3CB8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[17] = word(rt, G[17]); if (G[17] == 0u) { G[4] = 0x08CA3C7Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[2] = G[18] + 0x130u; store8(G[2] + 0xC4u, G[16]); G[4] = frame.at(0u); put_float(rt, G[2] + 0xBCu, ctx.fpr[0]); put_float(rt, G[2] + 0x40u, ctx.fpr[0]); call_here(rt, ctx, 0x08A5B9ECu); } } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } }
void func_0898F168(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); G[18] = G[4]; G[17] = G[7]; G[16] = G[6]; if (G[6] == 0u) { G[17] = frame.at(4u); G[4] = G[17]; call_here(rt, ctx, 0x0898E170u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08CA3CB8u; call_here(rt, ctx, 0x08A5BB7Cu); } ctx.fpr[12] = float_at(rt, G[16] + 0x174u); G[16] = frame.at(8u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(8u)); if (G[18] != G[16]) { G[4] = G[18]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[4] = frame.at(0u); call_here(rt, ctx, 0x0898E170u); G[18] = word(rt, frame.at(0u)); if (G[18] == 0u) { G[4] = 0x08CA3CB8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[17] = word(rt, G[17]); if (G[17] == 0u) { G[4] = 0x08CA3C7Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[2] = G[18] + 0x130u; store8(G[2] + 0xC4u, G[16]); G[4] = frame.at(0u); put_float(rt, G[2] + 0xC0u, ctx.fpr[0]); put_float(rt, G[2] + 0x44u, ctx.fpr[0]); call_here(rt, ctx, 0x08A5B9ECu); } } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } }
void func_0884A07C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); G[18] = G[7]; G[17] = G[4]; if (static_cast<std::int32_t>(G[6]) > 0) { G[19] = frame.at(8u); G[4] = G[19]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(8u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9CBBCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[4] = G[19]; G[17] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[18]); if (G[16] == 0u) { G[4] = 0x08C9CB80u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2] != 0u ? 1u : 0u; G[4] = G[17]; call_here(rt, ctx, 0x088D4C28u); } else { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9CBBCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x088D4C18u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(0u)); if (G[17] != frame.at(0u)) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[19] = word(rt, frame.at(0x1Cu)); G[16] = word(rt, frame.at(0x10u)); } }
void func_0884A18C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); G[18] = G[7]; G[17] = G[4]; if (static_cast<std::int32_t>(G[6]) > 0) { G[19] = frame.at(8u); G[4] = G[19]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(8u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9CBBCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[4] = G[19]; G[17] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[18]); if (G[16] == 0u) { G[4] = 0x08C9CB80u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2] != 0u ? 1u : 0u; G[4] = G[17]; call_here(rt, ctx, 0x088D4C44u); } else { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9CBBCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x088D4C34u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(0u)); if (G[17] != frame.at(0u)) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[19] = word(rt, frame.at(0x1Cu)); G[16] = word(rt, frame.at(0x10u)); } }
void func_0884A4BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); G[18] = G[7]; G[17] = G[4]; if (static_cast<std::int32_t>(G[6]) > 0) { G[19] = frame.at(8u); G[4] = G[19]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(8u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9CBBCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[4] = G[19]; G[17] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[18]); if (G[16] == 0u) { G[4] = 0x08C9CB80u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2] != 0u ? 1u : 0u; G[4] = G[17]; call_here(rt, ctx, 0x088D47DCu); } else { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9CBBCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x088D47D4u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(0u)); if (G[17] != frame.at(0u)) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[19] = word(rt, frame.at(0x1Cu)); G[16] = word(rt, frame.at(0x10u)); } }
void func_0884A7EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); G[18] = G[7]; G[17] = G[4]; if (static_cast<std::int32_t>(G[6]) > 0) { G[19] = frame.at(8u); G[4] = G[19]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(8u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9CBBCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[4] = G[19]; G[17] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[18]); if (G[16] == 0u) { G[4] = 0x08C9CB80u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2] != 0u ? 1u : 0u; G[4] = G[17]; call_here(rt, ctx, 0x088D4DE4u); } else { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9CBBCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x088D4DD4u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(0u)); if (G[17] != frame.at(0u)) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[19] = word(rt, frame.at(0x1Cu)); G[16] = word(rt, frame.at(0x10u)); } }
void func_0884B8C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); G[18] = G[7]; G[17] = G[4]; if (static_cast<std::int32_t>(G[6]) > 0) { G[19] = frame.at(8u); G[4] = G[19]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(8u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9CBBCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[4] = G[19]; G[17] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[18]); if (G[16] == 0u) { G[4] = 0x08C9CB80u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2] != 0u ? 1u : 0u; G[4] = G[17]; call_here(rt, ctx, 0x088D500Cu); } else { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9CBBCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x088D4FFCu); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(0u)); if (G[17] != frame.at(0u)) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[19] = word(rt, frame.at(0x1Cu)); G[16] = word(rt, frame.at(0x10u)); } }
void func_0884BBBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); G[18] = G[7]; G[17] = G[4]; if (static_cast<std::int32_t>(G[6]) > 0) { G[19] = frame.at(8u); G[4] = G[19]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(8u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9CBBCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[4] = G[19]; G[17] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[18]); if (G[16] == 0u) { G[4] = 0x08C9CB80u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2] != 0u ? 1u : 0u; G[4] = G[17]; call_here(rt, ctx, 0x088D4CF8u); } else { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9CBBCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x088D4CE8u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(0u)); if (G[17] != frame.at(0u)) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[19] = word(rt, frame.at(0x1Cu)); G[16] = word(rt, frame.at(0x10u)); } }
void func_08B97B68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x10u), G[16]); G[2] = 0x08CBFC50u; G[19] = G[4] + 0x14u; G[20] = G[4]; G[18] = 1u; G[17] = G[4] + 0x24u; put(rt, G[4], G[2]); if (G[19] != 0u) { for (;;) { const bool done = G[17] == G[19]; G[17] -= 8u; if (done) break; G[16] = word(rt, G[17] + 4u); if (G[16] == 0u) continue; G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] != G[18]) continue; G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] != G[18]) continue; G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[16]; call_here(rt, ctx, G[2]); } } G[18] = G[20] + 0xCu; G[2] = 0x08CC0000u; if (G[18] != 0u && G[19] != G[18]) { G[3] = G[19]; G[2] = 0x08D70000u; G[19] = 0x08D75298u; do { G[2] = word(rt, G[3] - 4u); G[5] = 0xFFFFFFFFu; G[17] = G[3] - 4u; G[16] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[19] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } G[3] = G[17]; } while (G[17] != G[18]); G[2] = 0x08CC0000u; } G[2] = 0x08CBFB70u; put(rt, G[20], G[2]); G[4] = G[20]; call_here(rt, ctx, 0x08B64654u); G[19] = word(rt, frame.at(0x1Cu)); G[20] = word(rt, frame.at(0x20u)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } }
void func_08B98400(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x10u), G[16]); G[2] = 0x08CBFC50u; G[19] = G[4] + 0x14u; G[20] = G[4]; G[18] = 1u; G[17] = G[4] + 0x24u; put(rt, G[4], G[2]); if (G[19] != 0u) { for (;;) { const bool done = G[17] == G[19]; G[17] -= 8u; if (done) break; G[16] = word(rt, G[17] + 4u); if (G[16] == 0u) continue; G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] != G[18]) continue; G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] != G[18]) continue; G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[16]; call_here(rt, ctx, G[2]); } } G[18] = G[20] + 0xCu; G[2] = 0x08CC0000u; if (G[18] != 0u && G[19] != G[18]) { G[3] = G[19]; G[2] = 0x08D70000u; G[19] = 0x08D75298u; do { G[2] = word(rt, G[3] - 4u); G[5] = 0xFFFFFFFFu; G[17] = G[3] - 4u; G[16] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[19] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } G[3] = G[17]; } while (G[17] != G[18]); G[2] = 0x08CC0000u; } G[2] = 0x08CBFB70u; put(rt, G[20], G[2]); G[4] = G[20]; call_here(rt, ctx, 0x08B64654u); G[19] = word(rt, frame.at(0x1Cu)); G[20] = word(rt, frame.at(0x20u)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } }
void func_08B98678(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x10u), G[16]); G[2] = 0x08CBFB30u; G[19] = G[4] + 0x14u; G[20] = G[4]; G[18] = 1u; G[17] = G[4] + 0x24u; put(rt, G[4], G[2]); if (G[19] != 0u) { for (;;) { const bool done = G[17] == G[19]; G[17] -= 8u; if (done) break; G[16] = word(rt, G[17] + 4u); if (G[16] == 0u) continue; G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] != G[18]) continue; G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] != G[18]) continue; G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[16]; call_here(rt, ctx, G[2]); } } G[18] = G[20] + 0xCu; G[2] = 0x08CC0000u; if (G[18] != 0u && G[19] != G[18]) { G[3] = G[19]; G[2] = 0x08D70000u; G[19] = 0x08D75298u; do { G[2] = word(rt, G[3] - 4u); G[5] = 0xFFFFFFFFu; G[17] = G[3] - 4u; G[16] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[19] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } G[3] = G[17]; } while (G[17] != G[18]); G[2] = 0x08CC0000u; } G[2] = 0x08CBFB70u; put(rt, G[20], G[2]); G[4] = G[20]; call_here(rt, ctx, 0x08B64654u); G[19] = word(rt, frame.at(0x1Cu)); G[20] = word(rt, frame.at(0x20u)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } }
// Teardown, see teardown_pair: vtable 0x08CBFD38u, base teardown called last.
void func_08B99AF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    teardown_pair(rt, ctx, frame, 0x08CBFD38u, true);
}
// Teardown, see teardown_pair: vtable 0x08CC0F88u, base teardown called last.
void func_08BA3DAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    teardown_pair(rt, ctx, frame, 0x08CC0F88u, true);
}
// Teardown, see teardown_pair: vtable 0x08CC1800u, base teardown called last.
void func_08BA67B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    teardown_pair(rt, ctx, frame, 0x08CC1800u, true);
}
// Teardown, see teardown_pair: vtable 0x08CC1800u, base teardown called last.
void func_08BA72A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    teardown_pair(rt, ctx, frame, 0x08CC1800u, true);
}
// Teardown, see teardown_pair: vtable 0x08CBFC50u, base teardown not called (v0 = 0x08CBFB70).
void func_08B97CA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    teardown_pair(rt, ctx, frame, 0x08CBFC50u, false);
}
// Teardown, see teardown_pair: vtable 0x08CBFB30u, base teardown not called (v0 = 0x08CBFB70).
void func_08B98540(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    teardown_pair(rt, ctx, frame, 0x08CBFB30u, false);
}
// Teardown, see teardown_pair: vtable 0x08CBFD38u, base teardown not called (v0 = 0x08CBFB70).
void func_08B99C34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    teardown_pair(rt, ctx, frame, 0x08CBFD38u, false);
}
// Teardown, see teardown_pair: vtable 0x08CC0F88u, base teardown not called (v0 = 0x08CBFB70).
void func_08BA3C74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    teardown_pair(rt, ctx, frame, 0x08CC0F88u, false);
}
// Teardown, see teardown_pair: vtable 0x08CC1800u, base teardown not called (v0 = 0x08CBFB70).
void func_08BA6678(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    teardown_pair(rt, ctx, frame, 0x08CC1800u, false);
}
// List copy (0x20 frame), see copy_pair_list: the source pairs replace the destination pairs (new pointers gain a reference,
// old ones lose one).
void func_08BA7880(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[22]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); G[21] = G[5]; G[20] = G[6]; if (G[4] != G[5]) { G[18] = G[4]; G[22] = 1u; do { G[2] = word(rt, G[20]); G[3] = word(rt, G[4] + 4u); put(rt, G[4], G[2]); G[17] = word(rt, G[20] + 4u); G[19] = G[4] + 4u; if (G[17] != G[3]) { if (G[17] != 0u) { G[3] = G[17] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[16] = word(rt, G[19]); if (G[16] != 0u) { G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[22]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[22]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[16]; call_here(rt, ctx, G[2]); } } } put(rt, G[19], G[17]); } G[18] += 8u; G[4] = G[18]; } while (G[18] != G[21]); } G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[22] = word(rt, frame.at(0x18u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); } }
// List copy (0x20 frame), see copy_pair_list: the source pairs replace the destination pairs (new pointers gain a reference,
// old ones lose one).
void func_08BA9388(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[22]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); G[21] = G[5]; G[20] = G[6]; if (G[4] != G[5]) { G[18] = G[4]; G[22] = 1u; do { G[2] = word(rt, G[20]); G[3] = word(rt, G[4] + 4u); put(rt, G[4], G[2]); G[17] = word(rt, G[20] + 4u); G[19] = G[4] + 4u; if (G[17] != G[3]) { if (G[17] != 0u) { G[3] = G[17] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[16] = word(rt, G[19]); if (G[16] != 0u) { G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[22]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[22]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[16]; call_here(rt, ctx, G[2]); } } } put(rt, G[19], G[17]); } G[18] += 8u; G[4] = G[18]; } while (G[18] != G[21]); } G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[22] = word(rt, frame.at(0x18u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); } }
// List copy (0x20 frame), see copy_pair_list: the source pairs replace the destination pairs (new pointers gain a reference,
// old ones lose one).
void func_08BA9600(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    copy_pair_list(rt, ctx, frame);
}
// List copy (0x20 frame), see copy_pair_list: the source pairs replace the destination pairs (new pointers gain a reference,
// old ones lose one).
void func_08BDC228(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[22]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); G[21] = G[5]; G[20] = G[6]; if (G[4] != G[5]) { G[18] = G[4]; G[22] = 1u; do { G[2] = word(rt, G[20]); G[3] = word(rt, G[4] + 4u); put(rt, G[4], G[2]); G[17] = word(rt, G[20] + 4u); G[19] = G[4] + 4u; if (G[17] != G[3]) { if (G[17] != 0u) { G[3] = G[17] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[16] = word(rt, G[19]); if (G[16] != 0u) { G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[22]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[22]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[16]; call_here(rt, ctx, G[2]); } } } put(rt, G[19], G[17]); } G[18] += 8u; G[4] = G[18]; } while (G[18] != G[21]); } G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[22] = word(rt, frame.at(0x18u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); } }
// Row update (0x30 frame; see row_update): table lookup 0x0897E844u, null objects 0x08CA3400u and 0x08CA36A8u, offset 0x170u.
void func_08981C1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    row_update(rt, ctx, frame, RowsTable{0x0897E844u, 0x08CA3400u, 0x170u, 0x08CA36A8u});
}
// Row update (0x30 frame; see row_update): table lookup 0x089896CCu, null objects 0x08CA39F0u and 0x08CA3C54u, offset 0x140u.
void func_0898C724(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    row_update(rt, ctx, frame, RowsTable{0x089896CCu, 0x08CA39F0u, 0x140u, 0x08CA3C54u});
}
// Row update (0x30 frame; see row_update): table lookup 0x089896CCu, null objects 0x08CA39F0u and 0x08CA3C54u, offset 0x170u.
void func_0898CA3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    row_update(rt, ctx, frame, RowsTable{0x089896CCu, 0x08CA39F0u, 0x170u, 0x08CA3C54u});
}
// Row update (0x30 frame; see row_update): table lookup 0x0898E170u, null objects 0x08CA3CB8u and 0x08CA3CF4u, offset 0x180u.
void func_0898F738(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    row_update(rt, ctx, frame, RowsTable{0x0898E170u, 0x08CA3CB8u, 0x180u, 0x08CA3CF4u});
}
// Row update (0x30 frame; see row_update): table lookup 0x0898E170u, null objects 0x08CA3CB8u and 0x08CA3CF4u, offset 0x1B0u.
void func_0898FA50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    row_update(rt, ctx, frame, RowsTable{0x0898E170u, 0x08CA3CB8u, 0x1B0u, 0x08CA3CF4u});
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_225
} // namespace gt::game

#define HOT225(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_225::name, gt::ReturnKind::kind)
HOT225(0x08981230u, func_08981230, Word);
// HOT225(0x08849F6Cu, func_08849F6C, Word);  // no comparable synthetic case yet
HOT225(0x08B978F0u, func_08B978F0, Word);
HOT225(0x08B97A30u, func_08B97A30, Word);
HOT225(0x08BA7770u, func_08BA7770, Word);
HOT225(0x08981904u, func_08981904, Word);
HOT225(0x08981334u, func_08981334, Word);
HOT225(0x0898C050u, func_0898C050, Word);
HOT225(0x0898C154u, func_0898C154, Word);
HOT225(0x0898F064u, func_0898F064, Word);
HOT225(0x0898F168u, func_0898F168, Word);
// HOT225(0x0884A07Cu, func_0884A07C, Word);  // no comparable synthetic case yet
// HOT225(0x0884A18Cu, func_0884A18C, Word);  // no comparable synthetic case yet
// HOT225(0x0884A4BCu, func_0884A4BC, Word);  // no comparable synthetic case yet
// HOT225(0x0884A7ECu, func_0884A7EC, Word);  // no comparable synthetic case yet
// HOT225(0x0884B8C0u, func_0884B8C0, Word);  // no comparable synthetic case yet
// HOT225(0x0884BBBCu, func_0884BBBC, Word);  // no comparable synthetic case yet
HOT225(0x08B97B68u, func_08B97B68, Word);
HOT225(0x08B98400u, func_08B98400, Word);
HOT225(0x08B98678u, func_08B98678, Word);
HOT225(0x08B99AF4u, func_08B99AF4, Word);
HOT225(0x08BA3DACu, func_08BA3DAC, Word);
HOT225(0x08BA67B0u, func_08BA67B0, Word);
HOT225(0x08BA72A4u, func_08BA72A4, Word);
HOT225(0x08B97CA8u, func_08B97CA8, Word);
HOT225(0x08B98540u, func_08B98540, Word);
HOT225(0x08B99C34u, func_08B99C34, Word);
HOT225(0x08BA3C74u, func_08BA3C74, Word);
HOT225(0x08BA6678u, func_08BA6678, Word);
HOT225(0x08BA7880u, func_08BA7880, Word);
// HOT225(0x08BA9388u, func_08BA9388, Word);  // no comparable synthetic case yet
HOT225(0x08BA9600u, func_08BA9600, Word);
HOT225(0x08BDC228u, func_08BDC228, Word);
HOT225(0x08981C1Cu, func_08981C1C, Word);
HOT225(0x0898C724u, func_0898C724, Word);
HOT225(0x0898CA3Cu, func_0898CA3C, Word);
HOT225(0x0898F738u, func_0898F738, Word);
HOT225(0x0898FA50u, func_0898FA50, Word);
