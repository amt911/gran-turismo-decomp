// Hot batch 228: seventy-four- to ninety-four-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_228 {
namespace {

using namespace gt::game::hot;

void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

namespace {

// Reference count at +4 of a refcounted object (the original's `ll`/`sc` pair is a plain increment here).
void add_ref(psprecomp::Runtime &rt, std::uint32_t object) { put(rt, object + 4u, word(rt, object + 4u) + 1u); }

// Start of the object initialisers 0x089B3BB0, 0x08A61310, 0x08A69208 and 0x08AB3034: calls self's method at +0x108
// with a stack word (a1 = slot) that gets the new object; the object's +0x38 field then takes the result of `pre_fn`,
// the old +0x38 value is released through 0x08A5B930. `a1` of `pre_fn` is -1 (object not found) or the object's frame slot.
void object_prefix(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, const GuestFrame &frame, std::uint32_t self,
                   std::uint32_t table, std::uint32_t pre_fn) {
    const std::uint32_t slot = frame.at(4u);
    G[5] = table;
    G[6] = frame.at(1u);
    G[4] = slot;
    const std::uint32_t method = word(rt, word(rt, self) + 0x108u);
    call_here(rt, ctx, 0x08B85EB8u);
    G[4] = self;
    G[5] = slot;
    call_here(rt, ctx, method);

    const std::uint32_t value = word(rt, slot);
    const std::uint32_t object = value - 0xCu;
    G[4] = value - 4u;
    G[5] = 0xFFFFFFFFu;
    if (object != 0x08D74FD0u) {
        call_here(rt, ctx, 0x08B60804u);
        G[4] = object;
        G[5] = frame.at(0u);
        if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    call_here(rt, ctx, pre_fn);
    const std::uint32_t result = G[2];
    G[4] = result;
    if (result != 0u) call_here(rt, ctx, 0x08A5BA08u);
    const std::uint32_t old = word(rt, self + 0x38u);
    G[4] = old;
    if (old != 0u) call_here(rt, ctx, 0x08A5B930u);
    put(rt, self + 0x38u, result);
}

// One of the four calls after `object_prefix`: method `target` on self with a1 and a2.
void object_post(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t self, std::uint32_t target,
                 std::uint32_t a1, std::uint32_t a2) {
    G[4] = self;
    G[5] = a1;
    G[6] = a2;
    call_here(rt, ctx, target);
}

} // namespace

namespace {

// Shared body of the four counter steps (0x08ACB1C8, 0x08ACB7CC, 0x08ACC314, 0x08AD00F8). a0 = 1 with a1 = 0xFFFF bumps the
// 64-bit counter A (0x08D771C0 low, 0x08D771C4 high) and then counter B (0x08D771B8 / 0x08D771BC); a0 = 0 with a1 = 0xFFFF
// drops B and then A. A pair that reaches (1, 0) on a bump, or (0, 0) on a drop, makes its call or tail call. Returns the
// tail target (0 for none); v0 is left as the original leaves it on every path (1 after a bump, the new low word after a
// drop, 0xFFFF for any other request).
std::uint32_t counter_step_body(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t request = ctx.gpr[4];
    if (request == 1u && ctx.gpr[5] == 0xFFFFu) {
        const std::uint32_t a_lo = word(rt, 0x08D771C0u);
        const std::uint32_t a_hi = word(rt, 0x08D771C4u);
        const std::uint32_t a_lo_new = a_lo + 1u;
        const std::uint32_t a_hi_new = a_hi + (a_lo_new < a_lo ? 1u : 0u);
        put(rt, 0x08D771C0u, a_lo_new);
        put(rt, 0x08D771C4u, a_hi_new);
        if (a_lo_new == 1u && a_hi_new == 0u) {
            ctx.gpr[4] = 0x08D77204u;
            ctx.gpr[5] = 0x08D70000u;
            ctx.gpr[6] = a_lo_new;
            ctx.gpr[7] = a_hi_new;
            call_here(rt, ctx, 0x08C3D5A8u);
        }
        const std::uint32_t b_lo = word(rt, 0x08D771B8u);
        const std::uint32_t b_hi = word(rt, 0x08D771BCu);
        const std::uint32_t b_lo_new = b_lo + 1u;
        const std::uint32_t b_hi_new = b_hi + (b_lo_new < b_lo ? 1u : 0u);
        put(rt, 0x08D771B8u, b_lo_new);
        put(rt, 0x08D771BCu, b_hi_new);
        ctx.gpr[2] = 1u;
        ctx.gpr[5] = 0x08D70000u;
        ctx.gpr[6] = b_lo_new;
        ctx.gpr[7] = b_hi_new;
        if (b_lo_new == 1u && b_hi_new == 0u) {
            ctx.gpr[4] = 0x08D771D0u;
            return 0x08C3D5D8u;
        }
        return 0u;
    }
    if (request == 0u && ctx.gpr[5] == 0xFFFFu) {
        const std::uint32_t b_lo = word(rt, 0x08D771B8u);
        const std::uint32_t b_hi = word(rt, 0x08D771BCu);
        const std::uint32_t b_lo_new = b_lo - 1u;
        const std::uint32_t b_borrow = b_lo_new < b_lo ? 1u : 0u;
        const std::uint32_t b_hi_new = (b_hi - 1u) + b_borrow;
        put(rt, 0x08D771B8u, b_lo_new);
        put(rt, 0x08D771BCu, b_hi_new);
        if ((b_lo_new | b_hi_new) == 0u) {
            ctx.gpr[4] = 0x08D771D0u;
            ctx.gpr[5] = b_hi;
            ctx.gpr[6] = b_borrow;
            ctx.gpr[7] = 0x08D70000u;
            call_here(rt, ctx, 0x08C3D628u);
        }
        const std::uint32_t a_lo = word(rt, 0x08D771C0u);
        const std::uint32_t a_hi = word(rt, 0x08D771C4u);
        const std::uint32_t a_lo_new = a_lo - 1u;
        const std::uint32_t a_borrow = a_lo_new < a_lo ? 1u : 0u;
        const std::uint32_t a_hi_new = (a_hi - 1u) + a_borrow;
        put(rt, 0x08D771C0u, a_lo_new);
        put(rt, 0x08D771C4u, a_hi_new);
        ctx.gpr[2] = a_lo_new;
        if ((a_lo_new | a_hi_new) == 0u) {
            ctx.gpr[4] = 0x08D77204u;
            ctx.gpr[5] = a_hi;
            ctx.gpr[6] = a_borrow;
            ctx.gpr[7] = 0x08D70000u;
            return 0x08C3D638u;
        }
        return 0u;
    }
    ctx.gpr[2] = 0xFFFFu;
    return 0u;
}

// Shared body of the five slot releases (0x08B97DE0, 0x08B97F58, 0x08B997FC, 0x08BA3EEC, 0x08BA68F0): the slot of the object
// at a0 takes the pointer in the request at a1 (see `slot_swap`), the old one loses a reference, and an object whose count
// reaches zero is destroyed through its vtable. Returns the tail target (0 for none): the last release is then a tail call
// with a0 = the object and a1 = the request's value. v0 is left as the original leaves it on every path.
std::uint32_t slot_release_body(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t incoming = word(rt, ctx.gpr[5] + 4u);
    const std::uint32_t value = word(rt, ctx.gpr[5]);
    const std::uint32_t slot = self + ((1u - static_cast<std::uint32_t>(load8(self + 0x25u))) << 3) + 0x14u;
    if (incoming != 0u) add_ref(rt, incoming);
    const std::uint32_t old = word(rt, slot + 4u);
    put(rt, slot, value);
    const std::uint32_t link = slot + 4u;
    std::uint32_t v0 = old;
    if (incoming != old) {
        if (incoming != 0u) {
            add_ref(rt, incoming);
            v0 = 1u;  // the sc's success flag
        }
        const std::uint32_t prev = word(rt, link);
        if (prev != 0u) {
            v0 = 1u;
            const std::uint32_t refs = word(rt, prev + 4u);
            put(rt, prev + 4u, refs - 1u);
            if (refs == 1u) {
                ctx.gpr[4] = prev;
                ctx.gpr[5] = value;
                call_here(rt, ctx, word(rt, word(rt, prev) + 8u));
                const std::uint32_t weak = word(rt, prev + 8u);
                put(rt, prev + 8u, weak - 1u);
                v0 = 1u;
                if (weak == 1u) {
                    ctx.gpr[4] = prev;
                    ctx.gpr[5] = value;
                    call_here(rt, ctx, word(rt, word(rt, prev) + 0xCu));
                    v0 = ctx.gpr[2];
                }
            }
        }
        put(rt, link, incoming);
    }
    if (incoming != 0u) {
        v0 = 1u;
        const std::uint32_t refs = word(rt, incoming + 4u);
        put(rt, incoming + 4u, refs - 1u);
        if (refs == 1u) {
            ctx.gpr[4] = incoming;
            ctx.gpr[5] = value;
            call_here(rt, ctx, word(rt, word(rt, incoming) + 8u));
            const std::uint32_t weak = word(rt, incoming + 8u);
            put(rt, incoming + 8u, weak - 1u);
            v0 = 1u;
            if (weak == 1u) {
                // Tail call: v0 = the vtable, t9 = its +0xC entry, a0 = the object, a1 = the request's value.
                ctx.gpr[2] = word(rt, incoming);
                ctx.gpr[3] = incoming + 8u;
                ctx.gpr[4] = incoming;
                ctx.gpr[5] = value;
                ctx.gpr[25] = word(rt, ctx.gpr[2] + 0xCu);
                return ctx.gpr[25];
            }
        }
    }
    ctx.gpr[2] = v0;
    return 0u;
}

} // namespace


// Counter step (a0 = 1: bump, a0 = 0: drop, a1 = 0xFFFF): see `counter_step_body`. Tail-calls 08C3D5D8 or 08C3D638.
void func_08ACB1C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    std::uint32_t tail = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, frame.at(0x0u), G[31]);
        tail = counter_step_body(rt, ctx);
    }
    if (tail != 0u) jump(ctx, tail);
}
// func_08ACB1C8 with other constants:
void func_08ACF190(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    std::uint32_t tail = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, frame.at(0x0u), G[31]);
        tail = counter_step_body(rt, ctx);
    }
    if (tail != 0u) jump(ctx, tail);
}

// Object initialiser (shared prefix, a different table and pre-call): see `object_prefix`, then two post-calls
// (0x08CB01F0 table, 0x08A76A94 pre-call, 0x08CB01FC / 0x08CB0208 / 0x08CB0210 entries).
void func_08A61310(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x1Cu), G[31]);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x14u), G[17]);
    const std::uint32_t self = G[4];
    object_prefix(rt, ctx, frame, self, 0x08CB01F0u, 0x08A76A94u);
    object_post(rt, ctx, self, 0x08B8850Cu, 0x08CF6F14u, 0x08A60F70u);
    object_post(rt, ctx, self, 0x08B87108u, 0x08CB01FCu, 0x08A60FB0u);
    object_post(rt, ctx, self, 0x08B87108u, 0x08CB0208u, 0x08A614A8u);
    object_post(rt, ctx, self, 0x08B87108u, 0x08CB0210u, 0x08A611C0u);
    G[18] = word(rt, frame.at(0x18u));
    G[16] = word(rt, frame.at(0x10u));
    G[17] = word(rt, frame.at(0x14u));
}

// Counter step, the same as 0x08ACB1C8 (see `counter_step_body`).
void func_08ACB7CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    std::uint32_t tail = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, frame.at(0x0u), G[31]);
        tail = counter_step_body(rt, ctx);
    }
    if (tail != 0u) jump(ctx, tail);
}

// Counter step, the same as 0x08ACB1C8 (see `counter_step_body`).
void func_08ACC314(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    std::uint32_t tail = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, frame.at(0x0u), G[31]);
        tail = counter_step_body(rt, ctx);
    }
    if (tail != 0u) jump(ctx, tail);
}

// Counter step, the same as 0x08ACB1C8 (see `counter_step_body`).
void func_08AD00F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    std::uint32_t tail = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, frame.at(0x0u), G[31]);
        tail = counter_step_body(rt, ctx);
    }
    if (tail != 0u) jump(ctx, tail);
}

// Slot release, the same as 0x08B97DE0 (see `slot_release_body`).
void func_08BA3EEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    std::uint32_t tail = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, frame.at(0xCu), G[31]);
        put(rt, frame.at(0x8u), G[18]);
        put(rt, frame.at(0x4u), G[17]);
        put(rt, frame.at(0x0u), G[16]);
        tail = slot_release_body(rt, ctx);
        G[18] = word(rt, frame.at(0x8u));
        G[17] = word(rt, frame.at(0x4u));
        G[16] = word(rt, frame.at(0x0u));
    }
    if (tail != 0u) jump(ctx, tail);
}

// Object step (a0 = object, a1 = request): see `object_step`.
void func_08BAF270(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { std::uint32_t tail = 0u; { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0xCu), G[31]); put(rt, frame.at(0x4u), G[17]); G[18] = G[5]; G[17] = word(rt, G[4] + 0x2Cu); G[16] = G[4]; if (G[17] != 0u) { G[3] = G[17] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[5] = word(rt, G[16] + 0x34u); G[2] = 1u; store8(G[16] + 0xCu, G[2]); G[3] = G[5] & 1u; store8(G[16] + 0xEu, 0u); G[6] = word(rt, G[16] + 0x28u); if (G[3] != 0u) { G[2] = G[6] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 1); G[3] = word(rt, G[2]); G[4] = word(rt, G[16] + 0x30u); G[3] += G[4]; G[3] = word(rt, G[3]); } else { G[3] = word(rt, G[16] + 0x30u); } G[4] = G[6] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 1); call_here(rt, ctx, G[3]); G[2] = word(rt, G[18] + 0xA8u); bool skip; if (G[2] != 0u) { G[2] = load8(G[16] + 0xEu); skip = G[2] != 0u; } else { G[2] = load8(G[16] + 0xDu); if (G[2] != 0u) skip = true; else { G[2] = load8(G[16] + 0xEu); skip = G[2] != 0u; } } if (!skip) { G[4] = word(rt, G[16] + 8u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xCu); G[5] = 0u; call_here(rt, ctx, G[2]); G[4] = G[16]; call_here(rt, ctx, 0x08AC05F4u); put(rt, G[16] + 8u, 0u); } if (G[17] != 0u) { G[3] = G[17] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 8u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[3] = G[17] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[2] = word(rt, G[17]); G[4] = G[17]; G[25] = word(rt, G[2] + 0xCu); tail = G[25]; } } } G[18] = word(rt, frame.at(0x8u)); G[16] = word(rt, frame.at(0x0u)); G[17] = word(rt, frame.at(0x4u)); } if (tail != 0u) jump(ctx, tail); }

// Object step, the same as 0x08BAF270 (see `object_step`).
void func_08BC0190(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { std::uint32_t tail = 0u; { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0xCu), G[31]); put(rt, frame.at(0x4u), G[17]); G[18] = G[5]; G[17] = word(rt, G[4] + 0x2Cu); G[16] = G[4]; if (G[17] != 0u) { G[3] = G[17] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[5] = word(rt, G[16] + 0x34u); G[2] = 1u; store8(G[16] + 0xCu, G[2]); G[3] = G[5] & 1u; store8(G[16] + 0xEu, 0u); G[6] = word(rt, G[16] + 0x28u); if (G[3] != 0u) { G[2] = G[6] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 1); G[3] = word(rt, G[2]); G[4] = word(rt, G[16] + 0x30u); G[3] += G[4]; G[3] = word(rt, G[3]); } else { G[3] = word(rt, G[16] + 0x30u); } G[4] = G[6] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 1); call_here(rt, ctx, G[3]); G[2] = word(rt, G[18] + 0xA8u); bool skip; if (G[2] != 0u) { G[2] = load8(G[16] + 0xEu); skip = G[2] != 0u; } else { G[2] = load8(G[16] + 0xDu); if (G[2] != 0u) skip = true; else { G[2] = load8(G[16] + 0xEu); skip = G[2] != 0u; } } if (!skip) { G[4] = word(rt, G[16] + 8u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xCu); G[5] = 0u; call_here(rt, ctx, G[2]); G[4] = G[16]; call_here(rt, ctx, 0x08AC05F4u); put(rt, G[16] + 8u, 0u); } if (G[17] != 0u) { G[3] = G[17] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 8u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[3] = G[17] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[2] = word(rt, G[17]); G[4] = G[17]; G[25] = word(rt, G[2] + 0xCu); tail = G[25]; } } } G[18] = word(rt, frame.at(0x8u)); G[16] = word(rt, frame.at(0x0u)); G[17] = word(rt, frame.at(0x4u)); } if (tail != 0u) jump(ctx, tail); }

// Object step, the same as 0x08BAF270 (see `object_step`).
void func_08BCFFF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { std::uint32_t tail = 0u; { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0xCu), G[31]); put(rt, frame.at(0x4u), G[17]); G[18] = G[5]; G[17] = word(rt, G[4] + 0x2Cu); G[16] = G[4]; if (G[17] != 0u) { G[3] = G[17] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[5] = word(rt, G[16] + 0x34u); G[2] = 1u; store8(G[16] + 0xCu, G[2]); G[3] = G[5] & 1u; store8(G[16] + 0xEu, 0u); G[6] = word(rt, G[16] + 0x28u); if (G[3] != 0u) { G[2] = G[6] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 1); G[3] = word(rt, G[2]); G[4] = word(rt, G[16] + 0x30u); G[3] += G[4]; G[3] = word(rt, G[3]); } else { G[3] = word(rt, G[16] + 0x30u); } G[4] = G[6] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 1); call_here(rt, ctx, G[3]); G[2] = word(rt, G[18] + 0xA8u); bool skip; if (G[2] != 0u) { G[2] = load8(G[16] + 0xEu); skip = G[2] != 0u; } else { G[2] = load8(G[16] + 0xDu); if (G[2] != 0u) skip = true; else { G[2] = load8(G[16] + 0xEu); skip = G[2] != 0u; } } if (!skip) { G[4] = word(rt, G[16] + 8u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xCu); G[5] = 0u; call_here(rt, ctx, G[2]); G[4] = G[16]; call_here(rt, ctx, 0x08AC05F4u); put(rt, G[16] + 8u, 0u); } if (G[17] != 0u) { G[3] = G[17] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 8u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[3] = G[17] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[2] = word(rt, G[17]); G[4] = G[17]; G[25] = word(rt, G[2] + 0xCu); tail = G[25]; } } } G[18] = word(rt, frame.at(0x8u)); G[16] = word(rt, frame.at(0x0u)); G[17] = word(rt, frame.at(0x4u)); } if (tail != 0u) jump(ctx, tail); }



#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_228
} // namespace gt::game

#define HOT228(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_228::name, gt::ReturnKind::kind)
HOT228(0x08ACB1C8u, func_08ACB1C8, Word);
HOT228(0x08ACF190u, func_08ACF190, Word);
// HOT228(0x08BAF270u, func_08BAF270, Word);  // no comparable synthetic case yet
HOT228(0x08A61310u, func_08A61310, Word);
HOT228(0x08ACB7CCu, func_08ACB7CC, Word);
HOT228(0x08ACC314u, func_08ACC314, Word);
HOT228(0x08AD00F8u, func_08AD00F8, Word);
HOT228(0x08BA3EECu, func_08BA3EEC, Word);
// HOT228(0x08BC0190u, func_08BC0190, Word);  // no comparable synthetic case yet
// HOT228(0x08BCFFF8u, func_08BCFFF8, Word);  // no comparable synthetic case yet
