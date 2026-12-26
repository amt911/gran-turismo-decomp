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

// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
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

// Float row (0x20 frame; see float_row_update) of the table's rows: mode 0 fills the output with the row's float, mode 1
// calls the virtual of the entry at a3 and stores the result's float at target + base + store_hi and + store_lo and
// the mode byte at target + base + 0xC4. Other modes leave v0 = 1.
struct FloatRowTable {
    std::uint32_t lookup;
    std::uint32_t null_item;
    std::uint32_t null_deref;
    std::uint32_t read_at;
    std::uint32_t store_lo;
    std::uint32_t store_hi;
    std::uint32_t base = 0xF0u; // the looked-up object's member that takes the flag and the two floats
};
void float_row_update(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, const FloatRowTable &t) {
    put(rt, frame.at(0x18u), ctx.gpr[18]);
    put(rt, frame.at(0x14u), ctx.gpr[17]);
    put(rt, frame.at(0x10u), ctx.gpr[16]);
    put(rt, frame.at(0x1Cu), ctx.gpr[31]);

    const std::uint32_t object = ctx.gpr[4];
    const std::uint32_t source = ctx.gpr[7];
    const std::uint32_t mode = ctx.gpr[6];
    if (mode == 0u) {
        const std::uint32_t out = frame.at(4u);
        ctx.gpr[4] = out;
        call_here(rt, ctx, t.lookup);
        const std::uint32_t item = word(rt, frame.at(4u));
        if (item == 0u) {
            ctx.gpr[4] = t.null_item;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.fpr[12] = float_at(rt, item + t.read_at);
        ctx.gpr[4] = frame.at(8u);
        call_here(rt, ctx, 0x08A87EECu);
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
            ctx.gpr[4] = frame.at(0u);
            call_here(rt, ctx, t.lookup);
            const std::uint32_t target = word(rt, frame.at(0u));
            if (target == 0u) {
                ctx.gpr[4] = t.null_item;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            const std::uint32_t self = word(rt, source);
            if (self == 0u) {
                ctx.gpr[4] = t.null_deref;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            ctx.gpr[3] = word(rt, self);
            ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x54u);
            ctx.gpr[4] = self;
            call_here(rt, ctx, ctx.gpr[2]);
            rt.memory().store8(target + t.base + 0xC4u, static_cast<std::uint8_t>(mode));
            put_float(rt, target + t.base + t.store_hi, ctx.fpr[0]);
            put_float(rt, target + t.base + t.store_lo, ctx.fpr[0]);
            ctx.gpr[4] = frame.at(0u);
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }

    ctx.gpr[18] = word(rt, frame.at(0x18u));
    ctx.gpr[17] = word(rt, frame.at(0x14u));
    ctx.gpr[16] = word(rt, frame.at(0x10u));
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_08849F6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); G[18] = G[7]; G[17] = G[4]; if (static_cast<std::int32_t>(G[6]) > 0) { G[19] = frame.at(8u); G[4] = G[19]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(8u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9CBBCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[4] = G[19]; G[17] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[18]); if (G[16] == 0u) { G[4] = 0x08C9CB80u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2] != 0u ? 1u : 0u; G[4] = G[17]; call_here(rt, ctx, 0x088D4C0Cu); } else { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9CBBCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x088D4BFCu); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(0u)); if (G[17] != frame.at(0u)) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[19] = word(rt, frame.at(0x1Cu)); G[16] = word(rt, frame.at(0x10u)); } }
void func_0884A07C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); G[18] = G[7]; G[17] = G[4]; if (static_cast<std::int32_t>(G[6]) > 0) { G[19] = frame.at(8u); G[4] = G[19]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(8u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9CBBCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[4] = G[19]; G[17] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[18]); if (G[16] == 0u) { G[4] = 0x08C9CB80u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2] != 0u ? 1u : 0u; G[4] = G[17]; call_here(rt, ctx, 0x088D4C28u); } else { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9CBBCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x088D4C18u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(0u)); if (G[17] != frame.at(0u)) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[19] = word(rt, frame.at(0x1Cu)); G[16] = word(rt, frame.at(0x10u)); } }
void func_0884A18C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); G[18] = G[7]; G[17] = G[4]; if (static_cast<std::int32_t>(G[6]) > 0) { G[19] = frame.at(8u); G[4] = G[19]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(8u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9CBBCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[4] = G[19]; G[17] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[18]); if (G[16] == 0u) { G[4] = 0x08C9CB80u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2] != 0u ? 1u : 0u; G[4] = G[17]; call_here(rt, ctx, 0x088D4C44u); } else { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9CBBCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x088D4C34u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(0u)); if (G[17] != frame.at(0u)) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[19] = word(rt, frame.at(0x1Cu)); G[16] = word(rt, frame.at(0x10u)); } }
void func_0884A4BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); G[18] = G[7]; G[17] = G[4]; if (static_cast<std::int32_t>(G[6]) > 0) { G[19] = frame.at(8u); G[4] = G[19]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(8u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9CBBCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[4] = G[19]; G[17] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[18]); if (G[16] == 0u) { G[4] = 0x08C9CB80u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2] != 0u ? 1u : 0u; G[4] = G[17]; call_here(rt, ctx, 0x088D47DCu); } else { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9CBBCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x088D47D4u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(0u)); if (G[17] != frame.at(0u)) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[19] = word(rt, frame.at(0x1Cu)); G[16] = word(rt, frame.at(0x10u)); } }
void func_0884A7EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); G[18] = G[7]; G[17] = G[4]; if (static_cast<std::int32_t>(G[6]) > 0) { G[19] = frame.at(8u); G[4] = G[19]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(8u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9CBBCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[4] = G[19]; G[17] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[18]); if (G[16] == 0u) { G[4] = 0x08C9CB80u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2] != 0u ? 1u : 0u; G[4] = G[17]; call_here(rt, ctx, 0x088D4DE4u); } else { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9CBBCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x088D4DD4u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(0u)); if (G[17] != frame.at(0u)) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[19] = word(rt, frame.at(0x1Cu)); G[16] = word(rt, frame.at(0x10u)); } }
void func_0884B8C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); G[18] = G[7]; G[17] = G[4]; if (static_cast<std::int32_t>(G[6]) > 0) { G[19] = frame.at(8u); G[4] = G[19]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(8u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9CBBCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[4] = G[19]; G[17] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[18]); if (G[16] == 0u) { G[4] = 0x08C9CB80u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2] != 0u ? 1u : 0u; G[4] = G[17]; call_here(rt, ctx, 0x088D500Cu); } else { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9CBBCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x088D4FFCu); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(0u)); if (G[17] != frame.at(0u)) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[19] = word(rt, frame.at(0x1Cu)); G[16] = word(rt, frame.at(0x10u)); } }
void func_0884BBBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); G[18] = G[7]; G[17] = G[4]; if (static_cast<std::int32_t>(G[6]) > 0) { G[19] = frame.at(8u); G[4] = G[19]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(8u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9CBBCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[4] = G[19]; G[17] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[18]); if (G[16] == 0u) { G[4] = 0x08C9CB80u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2] != 0u ? 1u : 0u; G[4] = G[17]; call_here(rt, ctx, 0x088D4CF8u); } else { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9CBBCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x088D4CE8u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(0u)); if (G[17] != frame.at(0u)) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[19] = word(rt, frame.at(0x1Cu)); G[16] = word(rt, frame.at(0x10u)); } }
// List copy (0x20 frame), see copy_pair_list: the source pairs replace the destination pairs (new pointers gain a reference,
// old ones lose one).
void func_08BA9388(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[22]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); G[21] = G[5]; G[20] = G[6]; if (G[4] != G[5]) { G[18] = G[4]; G[22] = 1u; do { G[2] = word(rt, G[20]); G[3] = word(rt, G[4] + 4u); put(rt, G[4], G[2]); G[17] = word(rt, G[20] + 4u); G[19] = G[4] + 4u; if (G[17] != G[3]) { if (G[17] != 0u) { G[3] = G[17] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[16] = word(rt, G[19]); if (G[16] != 0u) { G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[22]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[22]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[16]; call_here(rt, ctx, G[2]); } } } put(rt, G[19], G[17]); } G[18] += 8u; G[4] = G[18]; } while (G[18] != G[21]); } G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[22] = word(rt, frame.at(0x18u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); } }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_225
} // namespace gt::game

#define HOT225(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_225::name, gt::ReturnKind::kind)
// HOT225(0x08849F6Cu, func_08849F6C, Word);  // no comparable synthetic case yet
// HOT225(0x0884A07Cu, func_0884A07C, Word);  // no comparable synthetic case yet
// HOT225(0x0884A18Cu, func_0884A18C, Word);  // no comparable synthetic case yet
// HOT225(0x0884A4BCu, func_0884A4BC, Word);  // no comparable synthetic case yet
// HOT225(0x0884A7ECu, func_0884A7EC, Word);  // no comparable synthetic case yet
// HOT225(0x0884B8C0u, func_0884B8C0, Word);  // no comparable synthetic case yet
// HOT225(0x0884BBBCu, func_0884BBBC, Word);  // no comparable synthetic case yet
// HOT225(0x08BA9388u, func_08BA9388, Word);  // no comparable synthetic case yet
