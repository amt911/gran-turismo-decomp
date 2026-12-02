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
    if (!(value >= -2287483648.0f && value < 2287483648.0f)) return 0x7FFFFFFF;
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

// Two 64-bit counters: A at 0x08D771C0 (low) / 0x08D771C4 (high), B at 0x08D771B8 / 0x08D771BC.
// a0 == 1 and a1 == 0xFFFF bump A (carry into high); when A is now (1, 0) call 08C3D5A8(0x08D77204, a1 = 0x08D70000).
// Then bump B; when B is now (1, 0) tail-call 08C3D5D8(0x08D771D0).
// a0 == 0 and a1 == 0xFFFF take B down (high = high - 1 + borrow, as the original computes it); when B is 0 call
// 08C3D628(0x08D771D0). Then take A down; when A is 0 tail-call 08C3D638(0x08D77204). Anything else returns.
// Returns the tail target (0 for none); the registers of a tail call are left as the original leaves them.
std::uint32_t counters_step(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t request = G[4];
    if (G[5] != 0xFFFFu || request > 1u) return 0u;
    if (request == 1u) {
        const std::uint32_t a_lo = word(rt, 0x08D771C0u);
        const std::uint32_t a_hi = word(rt, 0x08D771C4u);
        const std::uint32_t a_lo_new = a_lo + 1u;
        const std::uint32_t a_hi_new = a_hi + (a_lo_new < a_lo ? 1u : 0u);
        put(rt, 0x08D771C0u, a_lo_new);
        put(rt, 0x08D771C4u, a_hi_new);
        if (a_lo_new == request && a_hi_new == 0u) {
            G[4] = 0x08D77204u;
            G[5] = 0x08D70000u;
            G[6] = a_lo_new;
            G[7] = a_hi_new;
            call_here(rt, ctx, 0x08C3D5A8u);
        }
        const std::uint32_t b_lo = word(rt, 0x08D771B8u);
        const std::uint32_t b_hi = word(rt, 0x08D771BCu);
        const std::uint32_t b_lo_new = b_lo + 1u;
        const std::uint32_t b_hi_new = b_hi + (b_lo_new < b_lo ? 1u : 0u);
        put(rt, 0x08D771B8u, b_lo_new);
        put(rt, 0x08D771BCu, b_hi_new);
        if (b_lo_new == 1u && b_hi_new == 0u) {
            G[4] = 0x08D771D0u;
            G[5] = 0x08D70000u;
            G[6] = b_lo_new;
            G[7] = b_hi_new;
            return 0x08C3D5D8u;
        }
        return 0u;
    }
    if (request != 0u) return 0u;

    const std::uint32_t b_lo = word(rt, 0x08D771B8u);
    const std::uint32_t b_hi = word(rt, 0x08D771BCu);
    const std::uint32_t b_lo_new = b_lo - 1u;
    const std::uint32_t b_borrow = b_lo_new < b_lo ? 1u : 0u;
    const std::uint32_t b_hi_new = b_borrow + (b_hi - 1u);
    put(rt, 0x08D771B8u, b_lo_new);
    put(rt, 0x08D771BCu, b_hi_new);
    if ((b_lo_new | b_hi_new) == 0u) {
        G[4] = 0x08D771D0u;
        G[5] = b_hi;
        G[6] = b_borrow;
        G[7] = 0x08D70000u;
        call_here(rt, ctx, 0x08C3D628u);
    }

    const std::uint32_t a_lo = word(rt, 0x08D771C0u);
    const std::uint32_t a_hi = word(rt, 0x08D771C4u);
    const std::uint32_t a_lo_new = a_lo - 1u;
    const std::uint32_t a_borrow = a_lo_new < a_lo ? 1u : 0u;
    const std::uint32_t a_hi_new = a_borrow + (a_hi - 1u);
    put(rt, 0x08D771C0u, a_lo_new);
    put(rt, 0x08D771C4u, a_hi_new);
    if ((a_lo_new | a_hi_new) == 0u) {
        G[4] = 0x08D77204u;
        G[5] = a_hi;
        G[6] = a_borrow;
        G[7] = 0x08D70000u;
        return 0x08C3D638u;
    }
    return 0u;
}

// Swaps the pointer held in a slot of the object at a0 for the one in the request at a1 (+4, with the value at +0):
// the slot is at self + 0x14 + 8 * (1 - byte at +0x25). The new pointer gets a reference and the old one loses one; an
// old one that reaches zero is destroyed through its vtable (+8, then +0xC once its weak count is also spent).
// Returns the tail target of the last release (0 for none), with a0 = the new pointer and a1 = the request's value.
std::uint32_t slot_swap(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = G[4];
    const std::uint32_t src = G[5];
    const std::uint32_t incoming = word(rt, src + 4u);
    const std::uint32_t value = word(rt, src);
    const std::uint32_t slot = self + ((1u - static_cast<std::uint32_t>(load8(self + 0x25u))) << 3) + 0x14u;
    if (incoming != 0u) add_ref(rt, incoming);
    const std::uint32_t old_ptr = word(rt, slot + 4u);
    put(rt, slot, value);
    const std::uint32_t link = slot + 4u;
    if (incoming != old_ptr) {
        if (incoming != 0u) add_ref(rt, incoming);
        const std::uint32_t prev = word(rt, link);
        if (prev != 0u) {
            const std::uint32_t refs = word(rt, prev + 4u);
            put(rt, prev + 4u, refs - 1u);
            if (refs == 1u) {
                G[4] = prev;
                G[5] = value;
                call_here(rt, ctx, word(rt, word(rt, prev) + 8u));
                const std::uint32_t weak = word(rt, prev + 8u);
                put(rt, prev + 8u, weak - 1u);
                if (weak == 1u) {
                    G[4] = prev;
                    G[5] = value;
                    call_here(rt, ctx, word(rt, word(rt, prev) + 0xCu));
                }
            }
        }
        put(rt, link, incoming);
    }
    if (incoming != 0u) {
        const std::uint32_t refs = word(rt, incoming + 4u);
        put(rt, incoming + 4u, refs - 1u);
        if (refs == 1u) {
            G[4] = incoming;
            G[5] = value;
            call_here(rt, ctx, word(rt, word(rt, incoming) + 8u));
            const std::uint32_t weak = word(rt, incoming + 8u);
            put(rt, incoming + 8u, weak - 1u);
            if (weak == 1u) {
                G[4] = incoming;
                G[5] = value;
                return word(rt, word(rt, incoming) + 0xCu);
            }
        }
    }
    return 0u;
}

// The object step of 0x08BAF270, 0x08BC0190, 0x08BCFFF8, 0x08BD6A6C and 0x08BD7070 (a0 = self, a1 = request): the
// holder at +0x2C gets a reference for the call, self's flags (+0x34) pick the method (bit 0: through the table at
// +0x28 indexed by flags >> 1) and it is called with (flags >> 1 + base, flags, base). Then self's +0xC is set and +0xE
// cleared; when the request's +0xA8 and self's bytes allow it, the object at +8 gets its +0xC method and self is
// handed to 0x08AC05F4. The holder loses its reference, and at zero it is destroyed as in `slot_swap`.
// Returns the tail target (0 for none).
std::uint32_t object_step(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t self,
                          std::uint32_t request) {
    const std::uint32_t holder = word(rt, self + 0x2Cu);
    if (holder != 0u) add_ref(rt, holder);
    const std::uint32_t flags = word(rt, self + 0x34u);
    store8(self + 0xCu, 1u);
    store8(self + 0xEu, 0u);
    const std::uint32_t base = word(rt, self + 0x28u);
    const std::uint32_t half = sra(flags, 1u);
    std::uint32_t method;
    if ((flags & 1u) != 0u) {
        method = word(rt, word(rt, base + half) + word(rt, self + 0x30u));
    } else {
        method = word(rt, self + 0x30u);
    }
    G[4] = base + half;
    G[5] = flags;
    G[6] = base;
    call_here(rt, ctx, method);

    std::uint32_t a1 = flags;
    const std::uint32_t gate = word(rt, request + 0xA8u);
    bool skip;
    if (gate != 0u) {
        skip = load8(self + 0xEu) != 0u;
    } else if (load8(self + 0xDu) != 0u) {
        skip = true;
    } else {
        skip = load8(self + 0xEu) != 0u;
    }
    if (!skip) {
        const std::uint32_t inner = word(rt, self + 8u);
        const std::uint32_t inner_method = word(rt, word(rt, inner) + 0xCu);
        G[4] = inner;
        G[5] = 0u;
        call_here(rt, ctx, inner_method);
        G[4] = self;
        call_here(rt, ctx, 0x08AC05F4u);
        put(rt, self + 8u, 0u);
        a1 = 0u;
    }

    if (holder != 0u) {
        const std::uint32_t refs = word(rt, holder + 4u);
        put(rt, holder + 4u, refs - 1u);
        if (refs == 1u) {
            G[4] = holder;
            G[5] = a1;
            call_here(rt, ctx, word(rt, word(rt, holder) + 8u));
            const std::uint32_t weak = word(rt, holder + 8u);
            put(rt, holder + 8u, weak - 1u);
            if (weak == 1u) {
                G[4] = holder;
                G[5] = a1;
                return word(rt, word(rt, holder) + 0xCu);
            }
        }
    }
    return 0u;
}

} // namespace

// Object initialiser: the method at +0x108 of the object at a0 fills a new object (shared prefix, see `object_prefix`),
// then the object's +0x38 field is swapped for it and four method calls install the table entries 0x089B4158 / 0x089B3DC0 /
// 0x089B3880 / 0x089B3CE4 (0x08CA567C..0x08CA56D4).
void func_089B3BB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x1Cu), G[31]);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x14u), G[17]);
    const std::uint32_t self = G[4];
    object_prefix(rt, ctx, frame, self, 0x08CA567Cu, 0x08A003B4u);
    object_post(rt, ctx, self, 0x08B8850Cu, 0x08CF6F14u, 0x089B4158u);
    object_post(rt, ctx, self, 0x08B87108u, 0x08CA56B4u, 0x089B3DC0u);
    object_post(rt, ctx, self, 0x08B87108u, 0x08CA56C0u, 0x089B3880u);
    object_post(rt, ctx, self, 0x08B87108u, 0x08CA56D4u, 0x089B3CE4u);
    G[18] = word(rt, frame.at(0x18u));
    G[16] = word(rt, frame.at(0x10u));
    G[17] = word(rt, frame.at(0x14u));
}

// Counter step (a0 = 1: bump, a0 = 0: drop, a1 = 0xFFFF): see `counters_step`. Tail-calls 08C3D5D8 or 08C3D638.
void func_08ACB1C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { std::uint32_t tail = 0u; { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x0u), G[31]); G[2] = 1u; G[8] = G[4]; if (G[4] == G[2]) { G[2] = 0xFFFFu; if (G[5] == G[2]) { G[2] = 0x08D70000u; G[4] = word(rt, 0x08D771C0u); G[5] = word(rt, 0x08D771C4u); G[6] = G[4] + 1u; G[3] = G[6] < G[4] ? 1u : 0u; G[7] = G[3] + G[5]; put(rt, 0x08D771C0u, G[6]); put(rt, 0x08D771C4u, G[7]); if (G[6] == G[8] && G[7] == 0u) { G[5] = 0x08D70000u; G[4] = 0x08D77204u; call_here(rt, ctx, 0x08C3D5A8u); } G[5] = 0x08D70000u; G[2] = word(rt, 0x08D771B8u); G[3] = word(rt, 0x08D771BCu); G[6] = G[2] + 1u; G[4] = G[6] < G[2] ? 1u : 0u; G[7] = G[4] + G[3]; G[2] = 1u; put(rt, 0x08D771B8u, G[6]); put(rt, 0x08D771BCu, G[7]); if (G[6] == G[2] && G[7] == 0u) { G[4] = 0x08D771D0u; tail = 0x08C3D5D8u; } } } else { G[2] = 0xFFFFu; if (G[4] == 0u && G[5] == G[2]) { G[7] = 0x08D70000u; G[4] = word(rt, 0x08D771B8u); G[5] = word(rt, 0x08D771BCu); G[2] = G[4] - 1u; G[6] = G[2] < G[4] ? 1u : 0u; G[3] = G[5] - 1u; G[3] = G[6] + G[3]; G[4] = G[2] | G[3]; put(rt, 0x08D771B8u, G[2]); put(rt, 0x08D771BCu, G[3]); if (G[4] == 0u) { G[4] = 0x08D771D0u; call_here(rt, ctx, 0x08C3D628u); } G[7] = 0x08D70000u; G[4] = word(rt, 0x08D771C0u); G[5] = word(rt, 0x08D771C4u); G[2] = G[4] - 1u; G[6] = G[2] < G[4] ? 1u : 0u; G[3] = G[5] - 1u; G[3] = G[6] + G[3]; G[4] = G[2] | G[3]; put(rt, 0x08D771C0u, G[2]); put(rt, 0x08D771C4u, G[3]); if (G[4] == 0u) { G[4] = 0x08D77204u; tail = 0x08C3D638u; } } }  } if (tail != 0u) jump(ctx, tail); }

// Releases a slot of the object at a0 from the request at a1 (see `slot_swap`); tail-calls the release when one is due.
void func_08B97DE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { std::uint32_t tail = 0u; { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0xCu), G[31]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); G[2] = 1u; G[3] = load8(G[4] + 0x25u); G[16] = word(rt, G[5] + 4u); G[5] = word(rt, G[5]); G[2] -= G[3]; G[2] <<= 3; G[2] += G[4]; G[4] = G[2] + 0x14u; if (G[16] != 0u) { G[3] = G[16] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[2] = word(rt, G[4] + 4u); put(rt, G[4], G[5]); G[18] = G[4] + 4u; if (G[16] != G[2]) { if (G[16] != 0u) { G[3] = G[16] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[17] = word(rt, G[18]); if (G[17] != 0u) { G[3] = G[17] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 8u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[3] = G[17] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[17]; call_here(rt, ctx, G[2]); } } } put(rt, G[18], G[16]); } if (G[16] != 0u) { G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[2] = word(rt, G[16]); G[4] = G[16]; G[25] = word(rt, G[2] + 0xCu); tail = G[25]; } } } G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); } if (tail != 0u) jump(ctx, tail); }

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

// Object initialiser (0x08A69208): object_prefix with 0x08CB0428 and 0x08A701B8, then four post-calls.
void func_08A69208(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x1Cu), G[31]);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x14u), G[17]);
    const std::uint32_t self = G[4];
    object_prefix(rt, ctx, frame, self, 0x08CB0428u, 0x08A701B8u);
    object_post(rt, ctx, self, 0x08B8850Cu, 0x08CF6F14u, 0x08A69144u);
    object_post(rt, ctx, self, 0x08B8A004u, 0x08CF6F24u, 0x08A68FF4u);
    object_post(rt, ctx, self, 0x08B87108u, 0x08CB0434u, 0x08A69420u);
    object_post(rt, ctx, self, 0x08B87108u, 0x08CB0440u, 0x08A6933Cu);
    G[18] = word(rt, frame.at(0x18u));
    G[16] = word(rt, frame.at(0x10u));
    G[17] = word(rt, frame.at(0x14u));
}

// Object initialiser (0x08AB3034): object_prefix with 0x08CB3BD8 and 0x08A70C44, then four post-calls.
void func_08AB3034(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x1Cu), G[31]);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x14u), G[17]);
    const std::uint32_t self = G[4];
    object_prefix(rt, ctx, frame, self, 0x08CB3BD8u, 0x08A70C44u);
    object_post(rt, ctx, self, 0x08B8850Cu, 0x08CF6F14u, 0x08AB2F70u);
    object_post(rt, ctx, self, 0x08B8A004u, 0x08CF6F24u, 0x08AB2E20u);
    object_post(rt, ctx, self, 0x08B87108u, 0x08CB3BE4u, 0x08AB3168u);
    object_post(rt, ctx, self, 0x08B87108u, 0x08CB3BF0u, 0x08AB3420u);
    G[18] = word(rt, frame.at(0x18u));
    G[16] = word(rt, frame.at(0x10u));
    G[17] = word(rt, frame.at(0x14u));
}

// Counter step, the same as 0x08ACB1C8 (see `counters_step`).
void func_08ACB7CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { std::uint32_t tail = 0u; { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x0u), G[31]); G[2] = 1u; G[8] = G[4]; if (G[4] == G[2]) { G[2] = 0xFFFFu; if (G[5] == G[2]) { G[2] = 0x08D70000u; G[4] = word(rt, 0x08D771C0u); G[5] = word(rt, 0x08D771C4u); G[6] = G[4] + 1u; G[3] = G[6] < G[4] ? 1u : 0u; G[7] = G[3] + G[5]; put(rt, 0x08D771C0u, G[6]); put(rt, 0x08D771C4u, G[7]); if (G[6] == G[8] && G[7] == 0u) { G[5] = 0x08D70000u; G[4] = 0x08D77204u; call_here(rt, ctx, 0x08C3D5A8u); } G[5] = 0x08D70000u; G[2] = word(rt, 0x08D771B8u); G[3] = word(rt, 0x08D771BCu); G[6] = G[2] + 1u; G[4] = G[6] < G[2] ? 1u : 0u; G[7] = G[4] + G[3]; G[2] = 1u; put(rt, 0x08D771B8u, G[6]); put(rt, 0x08D771BCu, G[7]); if (G[6] == G[2] && G[7] == 0u) { G[4] = 0x08D771D0u; tail = 0x08C3D5D8u; } } } else { G[2] = 0xFFFFu; if (G[4] == 0u && G[5] == G[2]) { G[7] = 0x08D70000u; G[4] = word(rt, 0x08D771B8u); G[5] = word(rt, 0x08D771BCu); G[2] = G[4] - 1u; G[6] = G[2] < G[4] ? 1u : 0u; G[3] = G[5] - 1u; G[3] = G[6] + G[3]; G[4] = G[2] | G[3]; put(rt, 0x08D771B8u, G[2]); put(rt, 0x08D771BCu, G[3]); if (G[4] == 0u) { G[4] = 0x08D771D0u; call_here(rt, ctx, 0x08C3D628u); } G[7] = 0x08D70000u; G[4] = word(rt, 0x08D771C0u); G[5] = word(rt, 0x08D771C4u); G[2] = G[4] - 1u; G[6] = G[2] < G[4] ? 1u : 0u; G[3] = G[5] - 1u; G[3] = G[6] + G[3]; G[4] = G[2] | G[3]; put(rt, 0x08D771C0u, G[2]); put(rt, 0x08D771C4u, G[3]); if (G[4] == 0u) { G[4] = 0x08D77204u; tail = 0x08C3D638u; } } }  } if (tail != 0u) jump(ctx, tail); }

// Counter step, the same as 0x08ACB1C8 (see `counters_step`).
void func_08ACC314(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { std::uint32_t tail = 0u; { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x0u), G[31]); G[2] = 1u; G[8] = G[4]; if (G[4] == G[2]) { G[2] = 0xFFFFu; if (G[5] == G[2]) { G[2] = 0x08D70000u; G[4] = word(rt, 0x08D771C0u); G[5] = word(rt, 0x08D771C4u); G[6] = G[4] + 1u; G[3] = G[6] < G[4] ? 1u : 0u; G[7] = G[3] + G[5]; put(rt, 0x08D771C0u, G[6]); put(rt, 0x08D771C4u, G[7]); if (G[6] == G[8] && G[7] == 0u) { G[5] = 0x08D70000u; G[4] = 0x08D77204u; call_here(rt, ctx, 0x08C3D5A8u); } G[5] = 0x08D70000u; G[2] = word(rt, 0x08D771B8u); G[3] = word(rt, 0x08D771BCu); G[6] = G[2] + 1u; G[4] = G[6] < G[2] ? 1u : 0u; G[7] = G[4] + G[3]; G[2] = 1u; put(rt, 0x08D771B8u, G[6]); put(rt, 0x08D771BCu, G[7]); if (G[6] == G[2] && G[7] == 0u) { G[4] = 0x08D771D0u; tail = 0x08C3D5D8u; } } } else { G[2] = 0xFFFFu; if (G[4] == 0u && G[5] == G[2]) { G[7] = 0x08D70000u; G[4] = word(rt, 0x08D771B8u); G[5] = word(rt, 0x08D771BCu); G[2] = G[4] - 1u; G[6] = G[2] < G[4] ? 1u : 0u; G[3] = G[5] - 1u; G[3] = G[6] + G[3]; G[4] = G[2] | G[3]; put(rt, 0x08D771B8u, G[2]); put(rt, 0x08D771BCu, G[3]); if (G[4] == 0u) { G[4] = 0x08D771D0u; call_here(rt, ctx, 0x08C3D628u); } G[7] = 0x08D70000u; G[4] = word(rt, 0x08D771C0u); G[5] = word(rt, 0x08D771C4u); G[2] = G[4] - 1u; G[6] = G[2] < G[4] ? 1u : 0u; G[3] = G[5] - 1u; G[3] = G[6] + G[3]; G[4] = G[2] | G[3]; put(rt, 0x08D771C0u, G[2]); put(rt, 0x08D771C4u, G[3]); if (G[4] == 0u) { G[4] = 0x08D77204u; tail = 0x08C3D638u; } } }  } if (tail != 0u) jump(ctx, tail); }

// Counter step, the same as 0x08ACB1C8 (see `counters_step`).
void func_08AD00F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { std::uint32_t tail = 0u; { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x0u), G[31]); G[2] = 1u; G[8] = G[4]; if (G[4] == G[2]) { G[2] = 0xFFFFu; if (G[5] == G[2]) { G[2] = 0x08D70000u; G[4] = word(rt, 0x08D771C0u); G[5] = word(rt, 0x08D771C4u); G[6] = G[4] + 1u; G[3] = G[6] < G[4] ? 1u : 0u; G[7] = G[3] + G[5]; put(rt, 0x08D771C0u, G[6]); put(rt, 0x08D771C4u, G[7]); if (G[6] == G[8] && G[7] == 0u) { G[5] = 0x08D70000u; G[4] = 0x08D77204u; call_here(rt, ctx, 0x08C3D5A8u); } G[5] = 0x08D70000u; G[2] = word(rt, 0x08D771B8u); G[3] = word(rt, 0x08D771BCu); G[6] = G[2] + 1u; G[4] = G[6] < G[2] ? 1u : 0u; G[7] = G[4] + G[3]; G[2] = 1u; put(rt, 0x08D771B8u, G[6]); put(rt, 0x08D771BCu, G[7]); if (G[6] == G[2] && G[7] == 0u) { G[4] = 0x08D771D0u; tail = 0x08C3D5D8u; } } } else { G[2] = 0xFFFFu; if (G[4] == 0u && G[5] == G[2]) { G[7] = 0x08D70000u; G[4] = word(rt, 0x08D771B8u); G[5] = word(rt, 0x08D771BCu); G[2] = G[4] - 1u; G[6] = G[2] < G[4] ? 1u : 0u; G[3] = G[5] - 1u; G[3] = G[6] + G[3]; G[4] = G[2] | G[3]; put(rt, 0x08D771B8u, G[2]); put(rt, 0x08D771BCu, G[3]); if (G[4] == 0u) { G[4] = 0x08D771D0u; call_here(rt, ctx, 0x08C3D628u); } G[7] = 0x08D70000u; G[4] = word(rt, 0x08D771C0u); G[5] = word(rt, 0x08D771C4u); G[2] = G[4] - 1u; G[6] = G[2] < G[4] ? 1u : 0u; G[3] = G[5] - 1u; G[3] = G[6] + G[3]; G[4] = G[2] | G[3]; put(rt, 0x08D771C0u, G[2]); put(rt, 0x08D771C4u, G[3]); if (G[4] == 0u) { G[4] = 0x08D77204u; tail = 0x08C3D638u; } } }  } if (tail != 0u) jump(ctx, tail); }

// Slot release, the same as 0x08B97DE0 (see `slot_swap`).
void func_08B97F58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { std::uint32_t tail = 0u; { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0xCu), G[31]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); G[2] = 1u; G[3] = load8(G[4] + 0x25u); G[16] = word(rt, G[5] + 4u); G[5] = word(rt, G[5]); G[2] -= G[3]; G[2] <<= 3; G[2] += G[4]; G[4] = G[2] + 0x14u; if (G[16] != 0u) { G[3] = G[16] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[2] = word(rt, G[4] + 4u); put(rt, G[4], G[5]); G[18] = G[4] + 4u; if (G[16] != G[2]) { if (G[16] != 0u) { G[3] = G[16] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[17] = word(rt, G[18]); if (G[17] != 0u) { G[3] = G[17] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 8u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[3] = G[17] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[17]; call_here(rt, ctx, G[2]); } } } put(rt, G[18], G[16]); } if (G[16] != 0u) { G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[2] = word(rt, G[16]); G[4] = G[16]; G[25] = word(rt, G[2] + 0xCu); tail = G[25]; } } } G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); } if (tail != 0u) jump(ctx, tail); }

// Slot release, the same as 0x08B97DE0 (see `slot_swap`).
void func_08B997FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { std::uint32_t tail = 0u; { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0xCu), G[31]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); G[2] = 1u; G[3] = load8(G[4] + 0x25u); G[16] = word(rt, G[5] + 4u); G[5] = word(rt, G[5]); G[2] -= G[3]; G[2] <<= 3; G[2] += G[4]; G[4] = G[2] + 0x14u; if (G[16] != 0u) { G[3] = G[16] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[2] = word(rt, G[4] + 4u); put(rt, G[4], G[5]); G[18] = G[4] + 4u; if (G[16] != G[2]) { if (G[16] != 0u) { G[3] = G[16] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[17] = word(rt, G[18]); if (G[17] != 0u) { G[3] = G[17] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 8u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[3] = G[17] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[17]; call_here(rt, ctx, G[2]); } } } put(rt, G[18], G[16]); } if (G[16] != 0u) { G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[2] = word(rt, G[16]); G[4] = G[16]; G[25] = word(rt, G[2] + 0xCu); tail = G[25]; } } } G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); } if (tail != 0u) jump(ctx, tail); }

// Slot release, the same as 0x08B97DE0 (see `slot_swap`).
void func_08BA3EEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { std::uint32_t tail = 0u; { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0xCu), G[31]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); G[2] = 1u; G[3] = load8(G[4] + 0x25u); G[16] = word(rt, G[5] + 4u); G[5] = word(rt, G[5]); G[2] -= G[3]; G[2] <<= 3; G[2] += G[4]; G[4] = G[2] + 0x14u; if (G[16] != 0u) { G[3] = G[16] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[2] = word(rt, G[4] + 4u); put(rt, G[4], G[5]); G[18] = G[4] + 4u; if (G[16] != G[2]) { if (G[16] != 0u) { G[3] = G[16] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[17] = word(rt, G[18]); if (G[17] != 0u) { G[3] = G[17] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 8u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[3] = G[17] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[17]; call_here(rt, ctx, G[2]); } } } put(rt, G[18], G[16]); } if (G[16] != 0u) { G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[2] = word(rt, G[16]); G[4] = G[16]; G[25] = word(rt, G[2] + 0xCu); tail = G[25]; } } } G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); } if (tail != 0u) jump(ctx, tail); }

// Slot release, the same as 0x08B97DE0 (see `slot_swap`).
void func_08BA68F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { std::uint32_t tail = 0u; { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0xCu), G[31]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); G[2] = 1u; G[3] = load8(G[4] + 0x25u); G[16] = word(rt, G[5] + 4u); G[5] = word(rt, G[5]); G[2] -= G[3]; G[2] <<= 3; G[2] += G[4]; G[4] = G[2] + 0x14u; if (G[16] != 0u) { G[3] = G[16] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[2] = word(rt, G[4] + 4u); put(rt, G[4], G[5]); G[18] = G[4] + 4u; if (G[16] != G[2]) { if (G[16] != 0u) { G[3] = G[16] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[17] = word(rt, G[18]); if (G[17] != 0u) { G[3] = G[17] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 8u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[3] = G[17] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[17]; call_here(rt, ctx, G[2]); } } } put(rt, G[18], G[16]); } if (G[16] != 0u) { G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[2] = word(rt, G[16]); G[4] = G[16]; G[25] = word(rt, G[2] + 0xCu); tail = G[25]; } } } G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); } if (tail != 0u) jump(ctx, tail); }

// Object step (a0 = object, a1 = request): see `object_step`.
void func_08BAF270(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { std::uint32_t tail = 0u; { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0xCu), G[31]); put(rt, frame.at(0x4u), G[17]); G[18] = G[5]; G[17] = word(rt, G[4] + 0x2Cu); G[16] = G[4]; if (G[17] != 0u) { G[3] = G[17] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[5] = word(rt, G[16] + 0x34u); G[2] = 1u; store8(G[16] + 0xCu, G[2]); G[3] = G[5] & 1u; store8(G[16] + 0xEu, 0u); G[6] = word(rt, G[16] + 0x28u); if (G[3] != 0u) { G[2] = G[6] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 1); G[3] = word(rt, G[2]); G[4] = word(rt, G[16] + 0x30u); G[3] += G[4]; G[3] = word(rt, G[3]); } else { G[3] = word(rt, G[16] + 0x30u); } G[4] = G[6] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 1); call_here(rt, ctx, G[3]); G[2] = word(rt, G[18] + 0xA8u); bool skip; if (G[2] != 0u) { G[2] = load8(G[16] + 0xEu); skip = G[2] != 0u; } else { G[2] = load8(G[16] + 0xDu); if (G[2] != 0u) skip = true; else { G[2] = load8(G[16] + 0xEu); skip = G[2] != 0u; } } if (!skip) { G[4] = word(rt, G[16] + 8u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xCu); G[5] = 0u; call_here(rt, ctx, G[2]); G[4] = G[16]; call_here(rt, ctx, 0x08AC05F4u); put(rt, G[16] + 8u, 0u); } if (G[17] != 0u) { G[3] = G[17] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 8u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[3] = G[17] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[2] = word(rt, G[17]); G[4] = G[17]; G[25] = word(rt, G[2] + 0xCu); tail = G[25]; } } } G[18] = word(rt, frame.at(0x8u)); G[16] = word(rt, frame.at(0x0u)); G[17] = word(rt, frame.at(0x4u)); } if (tail != 0u) jump(ctx, tail); }

// Object step, the same as 0x08BAF270 (see `object_step`).
void func_08BC0190(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { std::uint32_t tail = 0u; { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0xCu), G[31]); put(rt, frame.at(0x4u), G[17]); G[18] = G[5]; G[17] = word(rt, G[4] + 0x2Cu); G[16] = G[4]; if (G[17] != 0u) { G[3] = G[17] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[5] = word(rt, G[16] + 0x34u); G[2] = 1u; store8(G[16] + 0xCu, G[2]); G[3] = G[5] & 1u; store8(G[16] + 0xEu, 0u); G[6] = word(rt, G[16] + 0x28u); if (G[3] != 0u) { G[2] = G[6] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 1); G[3] = word(rt, G[2]); G[4] = word(rt, G[16] + 0x30u); G[3] += G[4]; G[3] = word(rt, G[3]); } else { G[3] = word(rt, G[16] + 0x30u); } G[4] = G[6] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 1); call_here(rt, ctx, G[3]); G[2] = word(rt, G[18] + 0xA8u); bool skip; if (G[2] != 0u) { G[2] = load8(G[16] + 0xEu); skip = G[2] != 0u; } else { G[2] = load8(G[16] + 0xDu); if (G[2] != 0u) skip = true; else { G[2] = load8(G[16] + 0xEu); skip = G[2] != 0u; } } if (!skip) { G[4] = word(rt, G[16] + 8u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xCu); G[5] = 0u; call_here(rt, ctx, G[2]); G[4] = G[16]; call_here(rt, ctx, 0x08AC05F4u); put(rt, G[16] + 8u, 0u); } if (G[17] != 0u) { G[3] = G[17] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 8u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[3] = G[17] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[2] = word(rt, G[17]); G[4] = G[17]; G[25] = word(rt, G[2] + 0xCu); tail = G[25]; } } } G[18] = word(rt, frame.at(0x8u)); G[16] = word(rt, frame.at(0x0u)); G[17] = word(rt, frame.at(0x4u)); } if (tail != 0u) jump(ctx, tail); }

// Object step, the same as 0x08BAF270 (see `object_step`).
void func_08BCFFF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { std::uint32_t tail = 0u; { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0xCu), G[31]); put(rt, frame.at(0x4u), G[17]); G[18] = G[5]; G[17] = word(rt, G[4] + 0x2Cu); G[16] = G[4]; if (G[17] != 0u) { G[3] = G[17] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[5] = word(rt, G[16] + 0x34u); G[2] = 1u; store8(G[16] + 0xCu, G[2]); G[3] = G[5] & 1u; store8(G[16] + 0xEu, 0u); G[6] = word(rt, G[16] + 0x28u); if (G[3] != 0u) { G[2] = G[6] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 1); G[3] = word(rt, G[2]); G[4] = word(rt, G[16] + 0x30u); G[3] += G[4]; G[3] = word(rt, G[3]); } else { G[3] = word(rt, G[16] + 0x30u); } G[4] = G[6] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 1); call_here(rt, ctx, G[3]); G[2] = word(rt, G[18] + 0xA8u); bool skip; if (G[2] != 0u) { G[2] = load8(G[16] + 0xEu); skip = G[2] != 0u; } else { G[2] = load8(G[16] + 0xDu); if (G[2] != 0u) skip = true; else { G[2] = load8(G[16] + 0xEu); skip = G[2] != 0u; } } if (!skip) { G[4] = word(rt, G[16] + 8u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xCu); G[5] = 0u; call_here(rt, ctx, G[2]); G[4] = G[16]; call_here(rt, ctx, 0x08AC05F4u); put(rt, G[16] + 8u, 0u); } if (G[17] != 0u) { G[3] = G[17] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 8u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[3] = G[17] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[2] = word(rt, G[17]); G[4] = G[17]; G[25] = word(rt, G[2] + 0xCu); tail = G[25]; } } } G[18] = word(rt, frame.at(0x8u)); G[16] = word(rt, frame.at(0x0u)); G[17] = word(rt, frame.at(0x4u)); } if (tail != 0u) jump(ctx, tail); }

// Object step, the same as 0x08BAF270 (see `object_step`).
void func_08BD6A6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { std::uint32_t tail = 0u; { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0xCu), G[31]); put(rt, frame.at(0x4u), G[17]); G[18] = G[5]; G[17] = word(rt, G[4] + 0x2Cu); G[16] = G[4]; if (G[17] != 0u) { G[3] = G[17] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[5] = word(rt, G[16] + 0x34u); G[2] = 1u; store8(G[16] + 0xCu, G[2]); G[3] = G[5] & 1u; store8(G[16] + 0xEu, 0u); G[6] = word(rt, G[16] + 0x28u); if (G[3] != 0u) { G[2] = G[6] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 1); G[3] = word(rt, G[2]); G[4] = word(rt, G[16] + 0x30u); G[3] += G[4]; G[3] = word(rt, G[3]); } else { G[3] = word(rt, G[16] + 0x30u); } G[4] = G[6] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 1); call_here(rt, ctx, G[3]); G[2] = word(rt, G[18] + 0xA8u); bool skip; if (G[2] != 0u) { G[2] = load8(G[16] + 0xEu); skip = G[2] != 0u; } else { G[2] = load8(G[16] + 0xDu); if (G[2] != 0u) skip = true; else { G[2] = load8(G[16] + 0xEu); skip = G[2] != 0u; } } if (!skip) { G[4] = word(rt, G[16] + 8u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xCu); G[5] = 0u; call_here(rt, ctx, G[2]); G[4] = G[16]; call_here(rt, ctx, 0x08AC05F4u); put(rt, G[16] + 8u, 0u); } if (G[17] != 0u) { G[3] = G[17] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 8u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[3] = G[17] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[2] = word(rt, G[17]); G[4] = G[17]; G[25] = word(rt, G[2] + 0xCu); tail = G[25]; } } } G[18] = word(rt, frame.at(0x8u)); G[16] = word(rt, frame.at(0x0u)); G[17] = word(rt, frame.at(0x4u)); } if (tail != 0u) jump(ctx, tail); }

// Object step, the same as 0x08BAF270 (see `object_step`).
void func_08BD7070(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { std::uint32_t tail = 0u; { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0xCu), G[31]); put(rt, frame.at(0x4u), G[17]); G[18] = G[5]; G[17] = word(rt, G[4] + 0x2Cu); G[16] = G[4]; if (G[17] != 0u) { G[3] = G[17] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[5] = word(rt, G[16] + 0x34u); G[2] = 1u; store8(G[16] + 0xCu, G[2]); G[3] = G[5] & 1u; store8(G[16] + 0xEu, 0u); G[6] = word(rt, G[16] + 0x28u); if (G[3] != 0u) { G[2] = G[6] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 1); G[3] = word(rt, G[2]); G[4] = word(rt, G[16] + 0x30u); G[3] += G[4]; G[3] = word(rt, G[3]); } else { G[3] = word(rt, G[16] + 0x30u); } G[4] = G[6] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 1); call_here(rt, ctx, G[3]); G[2] = word(rt, G[18] + 0xA8u); bool skip; if (G[2] != 0u) { G[2] = load8(G[16] + 0xEu); skip = G[2] != 0u; } else { G[2] = load8(G[16] + 0xDu); if (G[2] != 0u) skip = true; else { G[2] = load8(G[16] + 0xEu); skip = G[2] != 0u; } } if (!skip) { G[4] = word(rt, G[16] + 8u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xCu); G[5] = 0u; call_here(rt, ctx, G[2]); G[4] = G[16]; call_here(rt, ctx, 0x08AC05F4u); put(rt, G[16] + 8u, 0u); } if (G[17] != 0u) { G[3] = G[17] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 8u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[3] = G[17] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[2] = word(rt, G[17]); G[4] = G[17]; G[25] = word(rt, G[2] + 0xCu); tail = G[25]; } } } G[18] = word(rt, frame.at(0x8u)); G[16] = word(rt, frame.at(0x0u)); G[17] = word(rt, frame.at(0x4u)); } if (tail != 0u) jump(ctx, tail); }



#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_228
} // namespace gt::game

#define HOT228(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_228::name, gt::ReturnKind::kind)
HOT228(0x089B3BB0u, func_089B3BB0, Word);
HOT228(0x08ACB1C8u, func_08ACB1C8, Word);
HOT228(0x08B97DE0u, func_08B97DE0, Word);
// HOT228(0x08BAF270u, func_08BAF270, Word);  // no comparable synthetic case yet
HOT228(0x08A61310u, func_08A61310, Word);
HOT228(0x08A69208u, func_08A69208, Word);
HOT228(0x08AB3034u, func_08AB3034, Word);
HOT228(0x08ACB7CCu, func_08ACB7CC, Word);
HOT228(0x08ACC314u, func_08ACC314, Word);
HOT228(0x08AD00F8u, func_08AD00F8, Word);
HOT228(0x08B97F58u, func_08B97F58, Word);
HOT228(0x08B997FCu, func_08B997FC, Word);
HOT228(0x08BA3EECu, func_08BA3EEC, Word);
HOT228(0x08BA68F0u, func_08BA68F0, Word);
// HOT228(0x08BC0190u, func_08BC0190, Word);  // no comparable synthetic case yet
// HOT228(0x08BCFFF8u, func_08BCFFF8, Word);  // no comparable synthetic case yet
HOT228(0x08BD6A6Cu, func_08BD6A6C, Word);
HOT228(0x08BD7070u, func_08BD7070, Word);
