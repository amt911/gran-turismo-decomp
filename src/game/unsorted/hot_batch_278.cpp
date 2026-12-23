// Hot batch 278: sixty-three to sixty-six-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (a bit-count tail call, list teardown, stream flush, table regeneration and
// one-shot dispatchers).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_278 {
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

using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee
// does not take stays as the caller had it; v0 / v1 / f0 afterwards are the callee's.
u32 call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// Where the prologue of a function stores a callee-saved register: `reg` 0-31 is a general register, 32-63 a floating one (32 + its number).
struct SavedSlot {
    unsigned reg;
    u32 offset;
};

// The callee-saved registers (s0-s7, fp, f20-f31) a function keeps values in, and the stores of its prologue: the rewrite stores them where the asm
// does (a callee can read the stack below its caller's frame), sets the registers as the asm does because callees can read them too, and gives
// the caller's values back when it returns.
class SavedRegisters {
public:
    SavedRegisters(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, std::initializer_list<SavedSlot> slots) : ctx_(ctx) {
        for (unsigned i = 0; i < 8; ++i) gpr_[i] = ctx.gpr[16 + i];
        fp_ = ctx.gpr[30];
        for (unsigned i = 0; i < 12; ++i) fpr_[i] = ctx.fpr[20 + i];
        for (const SavedSlot &slot : slots) {
            if (slot.reg < 32u) put(rt, frame.at(slot.offset), ctx.gpr[slot.reg]);
            else put_float(rt, frame.at(slot.offset), ctx.fpr[slot.reg - 32u]);
        }
    }
    ~SavedRegisters() {
        for (unsigned i = 0; i < 8; ++i) ctx_.gpr[16 + i] = gpr_[i];
        ctx_.gpr[30] = fp_;
        for (unsigned i = 0; i < 12; ++i) ctx_.fpr[20 + i] = fpr_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    psprecomp::AllegrexContext &ctx_;
    u32 gpr_[8];
    u32 fp_;
    float fpr_[12];
};

u32 signed_byte(psprecomp::Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(address))));
}
u32 signed_half(psprecomp::Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(address))));
}

// A `jal` with a0.. loaded from `arguments` first; v0 / v1 / f0 as the callee left them.
std::uint32_t call_args(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target,
                        std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    call_here(rt, ctx, target);
    return ctx.gpr[2];
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// 0x08894B70 (a0 = the object, a1 = a count): a 64-bit shift-and-subtract loop over a1 - 1 (a1 of 0 or 1 gives count 0 and
// remainder 0) finds `count` and the remainder. 0x08B1CA60 then runs twice on object + 0x28 ((-1, -1, count) and (0, 0, 1))
// and is tail-called with (remainder, count).
void func_08894B70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x20u);
        put(rt, frame.at(0xCu), G[19]);
        put(rt, frame.at(0x8u), G[18]);
        put(rt, frame.at(0x0u), G[16]);
        put(rt, frame.at(0x10u), G[31]);
        put(rt, frame.at(0x4u), G[17]);
        const u32 object = G[4];
        u32 a1 = G[5];
        u32 low = 0u;
        u32 high = 0u;
        u32 count = 0u;
        if (a1 != 0u && a1 - 1u != 0u) {
            low = a1 - 1u;
            high = 0u;
            a1 = 1u;
            u32 step_lo = 1u;
            u32 step_hi = 0u;
            for (;;) {
                const u32 diff_lo = low - step_lo;
                const u32 borrow = low < diff_lo ? 1u : 0u;
                u32 diff_hi = high - step_hi - borrow;
                count += 1u;
                const u32 bit = a1 << (count & 31u);
                const bool upper = (count & 0x20u) != 0u;
                step_hi = upper ? bit : 0u;
                step_lo = upper ? 0u : bit;
                low = diff_lo;
                high = diff_hi;
                if (high < step_hi) break;
                if (high == step_hi && low < step_lo) break;
            }
        }
        G[5] = a1;
        const u32 table = object + 0x28u;
        G[4] = table;
        G[6] = 0xFFFFFFFFu;
        G[7] = 0xFFFFFFFFu;
        G[8] = count;
        call_here(rt, ctx, 0x08B1CA60u);
        G[4] = table;
        G[6] = 0u;
        G[7] = 0u;
        G[8] = 1u;
        call_here(rt, ctx, 0x08B1CA60u);
        G[4] = table;
        G[6] = low;
        G[7] = high;
        G[8] = count;
        G[31] = word(rt, frame.at(0x10u));
        G[19] = word(rt, frame.at(0xCu));
        G[18] = word(rt, frame.at(0x8u));
        G[17] = word(rt, frame.at(0x4u));
        G[16] = word(rt, frame.at(0x0u));
    }
    jump(ctx, 0x08B1CA60u);
}
// 0x08B3EBFC (a0 = the object): when the object's +0x24 count is set, finds the first byte in +0x20.. that is set (index 0 when
// +0x20 itself is set) and walks the list at object + 4 * index: each node's first word gets 0x08B2CE7C with the object's +0x2C
// block, then the node itself. Either way the object's +0 .. +0x2F bookkeeping is zeroed; v0 is left at object + 0x10.
void func_08B3EBFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16, 0x0u}, {17, 0x4u}, {18, 0x8u}});
    put(rt, frame.at(0xCu), G[31]);
    const u32 object = G[4];
    G[18] = object;
    const u32 count = word(rt, object + 0x24u);
    if (count != 0u) {
        bool found = false;
        u32 index = 0u;
        if (load8(object + 0x20u) != 0u) {
            found = true;
        } else {
            for (u32 k = 1u; k != count; ++k) {
                if (load8(object + 0x20u + k) != 0u) {
                    found = true;
                    index = k;
                    break;
                }
            }
        }
        if (found) {
            G[2] = (index << 2) + object;
            G[17] = word(rt, G[2]);
            if (G[17] != 0u) {
                u32 node = G[17];
                do {
                    const u32 first = word(rt, node);
                    if (first != 0u) {
                        G[4] = word(rt, object + 0x2Cu);
                        G[5] = first;
                        call_here(rt, ctx, 0x08B2CE7Cu);
                    }
                    const u32 next = word(rt, node + 8u);
                    G[4] = word(rt, object + 0x2Cu);
                    G[5] = node;
                    call_here(rt, ctx, 0x08B2CE7Cu);
                    node = next;
                } while (node != 0u);
            }
        }
    }
    const u32 table = object + 0x10u;
    const u32 block = object + 0x20u;
    G[2] = table;
    G[3] = block;
    put(rt, table, 0u);
    store8(block, 0u);
    put(rt, object + 0x28u, 0u);
    put(rt, table + 0xCu, 0u);
    store8(block + 3u, 0u);
    put(rt, object, 0u);
    put(rt, object + 4u, 0u);
    put(rt, object + 8u, 0u);
    put(rt, object + 0xCu, 0u);
    put(rt, table + 4u, 0u);
    put(rt, table + 8u, 0u);
    store8(block + 1u, 0u);
    store8(block + 2u, 0u);
}
// 0x08B43A38 (a0 = the object): runs the +0xA4 virtual of the object, the +0x8DC sub-block's 0x08B3EBF4 first (its result
// goes to +0x940). When that virtual answers non-zero, the +0xB0 object's +0x3C virtual and 0x08B3F098 run, and a zero answer
// there (or a zero first answer) falls to the +0xB6 / +0xC0 checks and 0x08B408B0. Then 0x08B40DD8, the +0xA4 virtual again, and
// when both answers are set the +0x936 flag decides a tail call to 0x08B439A4 or to the vtable's +0x40 entry.
void func_08B43A38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { int tail = 0; { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x8u), G[31]); G[17] = G[4] + 0x8DCu; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B3EBF4u); G[3] = word(rt, G[16]); put(rt, G[16] + 0x940u, G[2]); G[2] = word(rt, G[3] + 0xA4u); G[4] = G[16]; call_here(rt, ctx, G[2]); bool check = true; if (G[2] != 0u) { G[4] = word(rt, G[16] + 0xB0u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x3Cu); call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = G[17]; G[7] = G[3]; call_here(rt, ctx, 0x08B3F098u); check = G[2] == 0u; } if (check) { G[2] = load8(G[16] + 0xB6u); if (G[2] == 0u) { G[2] = word(rt, G[16] + 0xC0u); if (static_cast<std::int32_t>(G[2]) >= 0) { G[4] = G[16]; call_here(rt, ctx, 0x08B408B0u); } } } G[4] = G[16]; call_here(rt, ctx, 0x08B40DD8u); G[3] = word(rt, G[16]); G[17] = G[2]; G[2] = word(rt, G[3] + 0xA4u); G[4] = G[16]; call_here(rt, ctx, G[2]); if (G[2] != 0u && G[17] != 0u) { G[2] = load8(G[16] + 0x936u); if (G[2] != 0u) { G[4] = G[16]; tail = 1; } else { G[2] = word(rt, G[16]); G[4] = G[16]; G[25] = word(rt, G[2] + 0x40u); tail = 2; } } G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); } if (tail == 1) jump(ctx, 0x08B439A4u); else if (tail == 2) jump(ctx, G[25]); } }
// 0x08B7807C (a0 = the stream object; 0 = the default one, passed on to 0x08B794F4 as a tail call with this function's address).
// Otherwise: the object's pending bytes (+0x10 to +0x0, the rest through its +0x24 write callback with a0 = +0x1C) are written; when the
// callback stops short the object's flags get 0x40 and -1 is returned, else 0. The return value is v1 as the asm leaves it.
void func_08B7807C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16, 0x0u}, {17, 0x4u}, {18, 0x8u}});
        put(rt, frame.at(0xCu), ctx.gpr[31]);
        ctx.gpr[17] = object;  // the callees see s1 and s2
        if (object != 0u) {
            u32 state = call_args(rt, ctx, 0x08B796C4u, {object});
            if (word(rt, state + 0x38u) == 0u) {
                state = call_args(rt, ctx, 0x08B796C4u, {});
                call_args(rt, ctx, 0x08B78430u, {state});
            }
            const u32 flags = sext(load16(object + 0xCu), 16);
            u32 status = 0u;
            if ((flags & 8u) != 0u) {
                const u32 pending_base = word(rt, object + 0x10u);
                ctx.gpr[18] = pending_base;
                if (pending_base != 0u) {
                    u32 data = pending_base;
                    u32 remaining = word(rt, object) - data;
                    put(rt, object, data);
                    put(rt, object + 8u, (flags & 3u) == 0u ? word(rt, object + 0x14u) : 0u);
                    while (static_cast<s32>(remaining) > 0) {
                        const u32 writer = word(rt, object + 0x24u);
                        ctx.gpr[2] = writer;
                        const u32 written = call_args(rt, ctx, writer, {word(rt, object + 0x1Cu), data, remaining});
                        remaining -= written;
                        data += written;
                        ctx.gpr[18] = data;
                        if (static_cast<s32>(written) <= 0) {
                            store16(object + 0xCu, load16(object + 0xCu) | 0x40u);
                            status = 0xFFFFFFFFu;
                            break;
                        }
                    }
                }
            }
            ctx.gpr[2] = status;
            ctx.gpr[3] = status;
            return;
        }
    }
    tail_call(ctx, 0x08B794F4u, {word(rt, 0x08CE0E60u), 0x08B7807Cu});
}
// 0x08806628 (a0 = the object, a1 = a second argument, a2 = a count, a3 = a pointer to a pointer): does nothing for a count <= 0;
// otherwise it calls the object at *a3 through its +0x3C virtual, runs 0x08A57854 on the answer, looks up the record in the
// result block (+0x1C, else +0x18 then +0xC) and adds the count to the record's +8 (capped at 10000), then 0x08A85B1C / 0x08A5BAD8.
void func_08806628(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16, 0x10u}, {17, 0x14u}, {18, 0x18u}, {19, 0x1Cu}, {20, 0x20u}});
    put(rt, frame.at(0x24u), ctx.gpr[31]);
    const u32 object = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 holder = ctx.gpr[7];
    if (static_cast<s32>(count) <= 0) return;
    const u32 target = word(rt, holder);
    if (target == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C97DA8u});
    const u32 vtable = word(rt, target);
    const u32 method = word(rt, vtable + 0x3Cu);
    ctx.gpr[2] = method;
    ctx.gpr[3] = vtable;
    const u32 answer = call_set(rt, ctx, method, {target});
    const u32 result = frame.at(4u);
    call_set(rt, ctx, 0x08A57854u, {result, argument});
    const u32 block = word(rt, result);
    if (block == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C97DD8u});
    u32 record = word(rt, block + 0x1Cu);
    ctx.gpr[2] = record;
    if (record == 0u) {
        const u32 inner = word(rt, block + 0x18u);
        if (inner == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C97DBCu});
        record = word(rt, inner + 0xCu);
    }
    call_set(rt, ctx, 0x08A5B9ECu, {result});
    u32 total = answer + word(rt, record + 8u);
    const bool underCap = static_cast<s32>(total) < 0x2711;
    ctx.gpr[2] = underCap ? 1u : 0u;
    put(rt, record + 8u, total);
    if (!underCap) {
        total = 0x2710u;
        put(rt, record + 8u, total);
    }
    const u32 scratch = frame.at(0u);
    call_set(rt, ctx, 0x08A85B1Cu, {scratch, total});
    const u32 value = word(rt, scratch);
    ctx.gpr[5] = value;
    if (object != scratch) call_set(rt, ctx, 0x08A5BAD8u, {object, value});
    call_set(rt, ctx, 0x08A5B9ECu, {scratch});
}
void func_0884FE7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); G[17] = frame.at(4u); G[18] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x088547C4u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08C9D3BCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[16] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x088A5D0Cu); G[4] = 0x38u; G[16] = G[2]; call_here(rt, ctx, 0x08B2B5E0u); G[6] = G[2]; G[7] = G[2]; G[8] = G[16] + 0x30u; do { G[2] = word(rt, G[16]); G[3] = word(rt, G[16] + 4u); G[4] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 0xCu); put(rt, G[7], G[2]); G[16] += 0x10u; G[7] += 0x10u; put(rt, G[7] - 0xCu, G[3]); put(rt, G[7] - 8u, G[4]); put(rt, G[7] - 4u, G[5]); } while (G[16] != G[8]); G[2] = word(rt, G[16] + 4u); G[3] = word(rt, G[16]); put(rt, G[7] + 4u, G[2]); G[8] = 0x0884F734u; put(rt, G[7], G[3]); G[4] = frame.at(0u); G[7] = 0xFFFFFFFFu; G[5] = word(rt, 0x08CE2D08u); G[9] = 0u; call_here(rt, ctx, 0x08A52AB8u); if (G[18] != frame.at(0u)) { G[4] = G[18]; G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } else G[5] = word(rt, frame.at(0u)); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = word(rt, 0x08CE2CECu); G[2] += 1u; put(rt, 0x08CE2CECu, G[2]); G[17] = word(rt, frame.at(0x14u)); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); }  } }
void func_0885046C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); G[17] = frame.at(4u); G[18] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x088547C4u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08C9D3BCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[16] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x088A5D0Cu); G[16] = G[2]; G[2] = load8(G[2] + 0x300u); G[4] = 0x18u; G[17] = G[16] + 0x300u; if (G[2] != 0u) { call_here(rt, ctx, 0x08B2B5E0u); G[4] = word(rt, G[16] + 0x300u); G[5] = word(rt, G[17] + 8u); G[9] = word(rt, G[17] + 0xCu); G[11] = word(rt, G[17] + 0x14u); G[3] = word(rt, G[17] + 4u); G[10] = word(rt, G[17] + 0x10u); G[6] = G[2]; put(rt, G[2], G[4]); G[8] = 0x0884F734u; G[4] = frame.at(0u); put(rt, G[2] + 0xCu, G[9]); G[7] = 0xFFFFFFFFu; put(rt, G[2] + 4u, G[3]); G[9] = 0u; put(rt, G[2] + 8u, G[5]); put(rt, G[2] + 0x10u, G[10]); put(rt, G[2] + 0x14u, G[11]); G[5] = word(rt, 0x08CE2CF0u); call_here(rt, ctx, 0x08A52AB8u); if (G[18] != frame.at(0u)) { G[4] = G[18]; G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } else G[5] = word(rt, frame.at(0u)); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = word(rt, 0x08CE2CECu); G[2] += 1u; put(rt, 0x08CE2CECu, G[2]); } G[17] = word(rt, frame.at(0x14u)); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); }  } }
// 0x0887C3AC (a0 = the object): the object's first count (+0x364, halfword) entries of 12 bytes from +0xC each get the virtual +0x20
// of their first word's object (a1 = the entry); then +0x364 is cleared and, for the count at +0x366, each 12-byte record from +0x128
// (the object at +0x128 of the record) gets its virtual +0x10, +0x14 (with a1 = +0x124), the +0x24 of the object with the record at +0x12C,
// and +0x14 again with the first answer. +0x366 is cleared last; v0 is left as the asm leaves it.
void func_0887C3AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16, 0x0u}, {17, 0x4u}, {18, 0x8u}, {19, 0xCu}, {20, 0x10u}});
    put(rt, frame.at(0x14u), ctx.gpr[31]);
    const u32 object = ctx.gpr[4];
    ctx.gpr[18] = object;  // the callees see s2
    // `lw v1, offset(table); jalr v1` / `lw v0, offset(table); jalr v0`: the table and the target are what the callee finds in v0 and v1.
    auto method = [&](u32 target_object, u32 offset, bool target_in_v1, std::initializer_list<u32> arguments) {
        const u32 table = word(rt, target_object);
        const u32 target = word(rt, table + offset);
        ctx.gpr[2] = target_in_v1 ? table : target;
        ctx.gpr[3] = target_in_v1 ? target : table;
        return call_args(rt, ctx, target, arguments);
    };
    if (static_cast<s32>(sext(load16(object + 0x364u), 16)) > 0) {
        u32 done = 0u;
        u32 entry = object + 0xCu;
        bool more = true;
        while (more) {
            const u32 owner = word(rt, object);
            method(owner, 0x20u, true, {owner, entry});
            ++done;
            entry += 0xCu;
            more = static_cast<s32>(done) < static_cast<s32>(sext(load16(object + 0x364u), 16));
            ctx.gpr[2] = more ? 1u : 0u;
        }
    }
    const u32 span_count = sext(load16(object + 0x366u), 16);
    ctx.gpr[2] = span_count;
    store16(object + 0x364u, 0u);
    if (static_cast<s32>(span_count) > 0) {
        u32 cursor = object;
        u32 span = object + 0x12Cu;
        u32 done = 0u;
        bool more = true;
        while (more) {
            const u32 first = word(rt, cursor + 0x128u);
            const u32 result = method(first, 0x10u, false, {first});
            ++done;
            const u32 second = word(rt, cursor + 0x128u);
            method(second, 0x14u, false, {second, word(rt, cursor + 0x124u)});
            const u32 owner = word(rt, object);
            method(owner, 0x24u, false, {owner, word(rt, cursor + 0x128u), span});
            span += 0xCu;
            const u32 third = word(rt, cursor + 0x128u);
            method(third, 0x14u, true, {third, result});
            cursor += 0xCu;
            more = static_cast<s32>(done) < static_cast<s32>(sext(load16(object + 0x366u), 16));
            ctx.gpr[2] = more ? 1u : 0u;
        }
    }
    store16(object + 0x366u, 0u);
}
// 0x08881E10 (a0 = the object, a1 = a 0x30-byte source, a2 = a flag byte): with the object's word +0x4C null nothing happens; otherwise it is asked its
// virtual +0x20 and, when the answer is non-zero, 0x0889A968(that word + 0x28, source, object + 0x54, bit 1 of the object's +0x16EC, 1, 0, 1) runs. With the
// flag set the same 0x30-byte block is copied from the source into a frame copy (its words at +0, +0x10, +8, +0xC, +0x18, +0x24 and the byte at +0x28, the
// words at +0x10, +0x14, +0x1C, +0x20 and +0x2C zero) and 0x0889A968 runs again with the copy.
void func_08881E10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4], source = ctx.gpr[5], flag = ctx.gpr[6] & 0xFFu;
    GuestFrame frame(ctx, 0x50u);
    SavedRegisters saved(rt, ctx, frame, {{20u, 0x40u}, {18u, 0x38u}, {17u, 0x34u}, {31u, 0x44u}, {19u, 0x3Cu}, {16u, 0x30u}});
    ctx.gpr[20] = flag;
    ctx.gpr[18] = self;
    ctx.gpr[17] = source;
    const u32 holder = word(rt, self + 0x4Cu);
    ctx.gpr[4] = holder;
    if (holder == 0u) return;
    const u32 method = word(rt, word(rt, holder) + 0x20u);
    ctx.gpr[2] = method;
    const u32 accepted = call_set(rt, ctx, method, {holder});
    const u32 target = self + 0x54u;
    ctx.gpr[19] = target;
    ctx.gpr[5] = source;
    ctx.gpr[6] = target;
    ctx.gpr[8] = 1u;
    ctx.gpr[9] = 0u;
    ctx.gpr[10] = 1u;
    if (accepted == 0u) return;
    const u32 block = word(rt, self + 0x4Cu) + 0x28u;
    ctx.gpr[16] = block;
    const u32 flags = word(rt, self + 0x16ECu);
    ctx.gpr[4] = block;
    ctx.gpr[7] = (flags >> 1u) & 1u;
    call_set(rt, ctx, 0x0889A968u, {block, source, target, (flags >> 1u) & 1u, 1u, 0u, 1u});
    ctx.gpr[5] = frame.at(0x0u);
    ctx.gpr[6] = target;
    ctx.gpr[8] = 1u;
    ctx.gpr[9] = 0u;
    ctx.gpr[10] = 1u;
    if (flag == 0u) return;
    const u32 second = word(rt, self + 0x16ECu);
    ctx.gpr[7] = (second >> 1u) & 1u;
    const u32 word_00 = word(rt, source), word_10 = word(rt, source + 0x10u);
    const u32 word_24 = word(rt, source + 0x24u), word_18 = word(rt, source + 0x18u);
    const u32 word_08 = word(rt, source + 0x8u), word_0C = word(rt, source + 0xCu);
    const u32 byte_28 = load8(source + 0x28u);
    put(rt, frame.at(0x0u), word_00);
    put(rt, frame.at(0x4u), word_10);
    put(rt, frame.at(0x8u), word_08);
    put(rt, frame.at(0xCu), word_0C);
    put(rt, frame.at(0x18u), word_18);
    put(rt, frame.at(0x24u), word_24);
    store8(frame.at(0x28u), byte_28);
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x14u), 0u);
    put(rt, frame.at(0x1Cu), 0u);
    put(rt, frame.at(0x20u), 0u);
    put(rt, frame.at(0x2Cu), 0u);
    call_set(rt, ctx, 0x0889A968u, {block, frame.at(0x0u), target, (second >> 1u) & 1u, 1u, 0u, 1u});
}
// 0x0889A19C (a0 = the object, a1 = a flag (its low byte), f12 = a float; v0 = the byte at +0xB09, or 0): with the object's byte +0x8EC set nothing happens.
// With the flag set and the object's +0xB08 byte set the answer is its +0xB09 byte. Otherwise the object's word +0x20 leads (through its word +8) to a holder
// whose word +0x30 (s1) must be non-null; the leading word twice more gives a node whose halfword +0x10 must be at least 6, and the node's word +0x30 plus
// 0xF0 must be non-zero. Then 0x08B54288(s1 + 4)'s float times s1's own float, 0x08CE2FE0 and f12 is compared with 1.0: below it +0xB09 becomes 1, else 0, and
// the flag also sets +0xB08 to 1. v0 answers +0xB09 read back.
void func_0889A19C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x8u}, {16u, 0x0u}, {31u, 0xCu}, {17u, 0x4u}, {52u, 0x10u}});
    ctx.gpr[18] = flag;
    ctx.gpr[16] = self;
    ctx.fpr[20] = ctx.fpr[12];
    if (load8(self + 0x8ECu) != 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    if (flag != 0u && load8(self + 0xB08u) != 0u) {
        ctx.gpr[2] = load8(self + 0xB09u);
        return;
    }
    const u32 leading = word(rt, self + 0x20u);
    const u32 holder = leading != 0u ? word(rt, leading + 0x8u) : 0u;
    const u32 block = word(rt, holder + 0x30u);
    ctx.gpr[17] = block;
    if (block == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 next = word(rt, self + 0x20u);
    const u32 node = next != 0u ? word(rt, next + 0x8u) : 0u;
    if (static_cast<s32>(load16(node + 0x10u)) < 6) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 deep = next != 0u ? word(rt, next + 0x8u) : 0u;
    if (word(rt, deep + 0x30u) + 0xF0u == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    call_set(rt, ctx, 0x08B54288u, {block + 0x4u});
    const float scaled = psp_mul(psp_mul(psp_mul(ctx.fpr[0], float_at(rt, block)), float_at(rt, 0x08CE2FE0u)), ctx.fpr[20]);
    ctx.gpr[2] = scaled < 1.0f ? 1u : 0u;
    store8(self + 0xB09u, ctx.gpr[2]);
    if (flag != 0u) store8(self + 0xB08u, 1u);
    ctx.gpr[2] = load8(self + 0xB09u);
}
// 0x088F6DFC (a0 = the object, a1..a3 and f12, f13 = the parameters): 0x088F63C8 and 0x088F7364 fill a scratch block on the
// stack; from its three floats the object's block at +0x34 gets f13, 27.0, a quotient (with 0.5) through 0x088F6C54 on
// +0x50, -0.2 and f12. Then bit 11 of the word at +0x100 is cleared, bit 10 set and its low byte zeroed. The constants are the
// ones the asm loads.
void func_088F6DFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    auto &F = ctx.fpr;
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0x28u), G[18]);
    put(rt, frame.at(0x24u), G[17]);
    put(rt, frame.at(0x20u), G[16]);
    put(rt, frame.at(0x30u), G[31]);
    put(rt, frame.at(0x2Cu), G[19]);
    put_float(rt, frame.at(0x44u), F[21]);
    put_float(rt, frame.at(0x40u), F[20]);
    const u32 object = G[4];
    const u32 a1_in = G[5];
    const u32 a2_in = G[6];
    const u32 a3_in = G[7];
    const float f12_in = F[12];
    const float f13_in = F[13];

    F[14] = std::bit_cast<float>(0x3A83126Fu);
    F[12] = std::bit_cast<float>(0x45F61000u);
    F[13] = std::bit_cast<float>(0x40266666u);
    G[4] = frame.at(0u);
    call_here(rt, ctx, 0x088F63C8u);
    G[4] = object;
    G[5] = a1_in;
    G[6] = a2_in;
    G[7] = frame.at(0u);
    call_here(rt, ctx, 0x088F7364u);

    const u32 block = object + 0x34u;
    F[1] = float_at(rt, frame.at(0xCu));
    F[0] = 0.5f;
    F[2] = float_at(rt, frame.at(8u));
    F[1] = F[1] * F[0];
    F[0] = float_at(rt, frame.at(4u));
    put_float(rt, block, f13_in);
    F[1] = F[1] * F[0];
    F[0] = std::bit_cast<float>(0x41D80000u);
    put_float(rt, block + 4u, F[0]);
    F[1] = F[1] / F[2];
    G[5] = a3_in;
    G[4] = object + 0x50u;
    put_float(rt, block + 0x18u, F[1]);
    call_here(rt, ctx, 0x088F6C54u);
    F[0] = std::bit_cast<float>(0xBE60389Bu);
    put_float(rt, block + 0x3Cu, F[0]);
    put_float(rt, block + 0x38u, f12_in);
    G[2] = word(rt, object + 0x100u);
    G[2] &= ~(1u << 11);
    G[2] |= 0x400u;
    put(rt, object + 0x100u, G[2]);
    store8(object + 0x100u, 0u);
    G[31] = word(rt, frame.at(0x30u));
}
// 0x08902554 (a0 = the object, a1 = a pointer, a2 = a pointer to a float triple): returns 0 when the pair's first float is
// below the object's +0x24 float. Otherwise it takes the smaller of the object's +0x30 float and the pair's first float, and
// calls 0x08908A14 when the +0x8C or +0x90 word of the object is zero; if both are set, it calls 0x08901DB8 with the
// +0x94 count minus one.
void func_08902554(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(0x30u), G[31]);
    const u32 object = G[4];
    const u32 input_a1 = G[5];
    const u32 pair = G[6];
    float f0 = float_at(rt, pair + 4u);
    const float limit = float_at(rt, object + 0x24u);
    G[2] = 0u;
    if (!(f0 < limit)) {
        G[2] = word(rt, object + 0x8Cu);
        bool path_b = false;
        if (G[2] != 0u) {
            G[2] = word(rt, object + 0x90u);
            path_b = G[2] != 0u;
        }
        if (!path_b) {
            const float object_f1 = float_at(rt, object + 0x30u);
            if (!(f0 < object_f1)) f0 = object_f1;
            const float pair_f2 = float_at(rt, pair);
            const float pair_f1 = float_at(rt, pair + 8u);
            put_float(rt, frame.at(0x1Cu), f0);
            put_float(rt, frame.at(0x18u), pair_f2);
            put_float(rt, frame.at(0x28u), -1.0f);
            put(rt, frame.at(0x24u), 0u);
            put(rt, frame.at(0x2Cu), 0u);
            put_float(rt, frame.at(0x20u), pair_f1);
            G[4] = input_a1;
            G[5] = object;
            G[6] = frame.at(0x18u);
            G[7] = pair;
            G[8] = input_a1;
            call_here(rt, ctx, 0x08908A14u);
        } else {
            float f1 = f0;
            const float object_f0 = float_at(rt, object + 0x30u);
            const float pair_f3 = float_at(rt, pair);
            put_float(rt, frame.at(0x0u), pair_f3);
            if (!(f1 < object_f0)) f1 = object_f0;
            const u32 count = word(rt, object + 0x94u) - 1u;
            const float pair_f0 = float_at(rt, pair + 8u);
            put_float(rt, frame.at(0x4u), f1);
            put_float(rt, frame.at(0xCu), pair_f3);
            put_float(rt, frame.at(0x10u), limit);
            put_float(rt, frame.at(0x14u), pair_f0);
            put_float(rt, frame.at(0x8u), pair_f0);
            G[4] = object;
            G[5] = input_a1;
            G[6] = object + 0x20u;
            G[7] = frame.at(0x0u);
            G[8] = frame.at(0xCu);
            G[9] = 0u;
            G[10] = count;
            G[11] = 0u;
            call_here(rt, ctx, 0x08901DB8u);
        }
    }
    G[31] = word(rt, frame.at(0x30u));
}
// 0x0892B7E8 (a0 = the object, a1 = a value, a2 = a record): the record's +0x24 word, with the object's old word cleared, becomes the
// object's new word; bits 4, 5, 6 go to the object's +0x14, +0x15, +0x16 flags, and bits 4 and 6 call 0x0892B778 and 0x0892B7D0.
// The record's +0x34 word plus bit 7 minus bit 8 is the count; when it is set, 0x0892B768 runs and, with a non-zero result, 0x0892B7E0's
// answer and the count go as a tail call to 0x0892B558 with the value as a1.
void func_0892B7E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{16, 0x0u}, {17, 0x4u}, {18, 0x8u}, {19, 0xCu}});
        put(rt, frame.at(0x10u), G[31]);
        const u32 object = G[4];
        const u32 argument = G[5];
        const u32 source = G[6];
        G[5] = 0xFFFFFFFFu;
        const u32 incoming = word(rt, source + 0x24u);
        const u32 old = word(rt, object);
        const u32 flags = incoming & ~old;
        const u32 bit4 = (flags >> 4) & 1u;
        const u32 bit5 = (flags >> 5) & 1u;
        const u32 bit6 = (flags >> 6) & 1u;
        store8(object + 0x15u, bit5);
        store8(object + 0x16u, bit6);
        put(rt, object, incoming);
        store8(object + 0x14u, bit4);
        if (bit4 != 0u) {
            G[4] = object;
            call_here(rt, ctx, 0x0892B778u);
        }
        G[5] = 1u;
        if (load8(object + 0x15u) != 0u) {
            G[4] = object;
            call_here(rt, ctx, 0x0892B778u);
        }
        if (load8(object + 0x16u) != 0u) {
            G[4] = object;
            call_here(rt, ctx, 0x0892B7D0u);
        }
        u32 count = word(rt, source + 0x34u);
        count = count + ((flags >> 7) & 1u) - ((flags >> 8) & 1u);
        const u32 nonzero = count != 0u ? 1u : 0u;
        store8(object + 0x17u, nonzero);
        G[4] = object;
        call_here(rt, ctx, 0x0892B768u);
        if (G[2] != 0u && nonzero != 0u) {
            G[4] = object;
            call_here(rt, ctx, 0x0892B7E0u);
            G[5] = G[2];
            G[4] = argument;
            G[6] = count;
            tail = true;
        }
    }
    if (tail) jump(ctx, 0x0892B558u);
}
// 0x089DB454 (a0 = the object, a1 = a flag byte; v0 = the last call's): under the lock at 0x08CF5428 (0x08B344E0), when the flag is set or the object's word
// +0x13C is still null, the text at +0x134 is rebuilt: with a count in its header (0xC bytes back) 0x089BD4DC(object, 0x08CF6ED8) makes a new text that
// 0x089A50A0(sp + 4, new, object + 0x134, bits 2, 1 and 0 of the object's word +0x140) takes into the object's +0x13C (0x08A5BAD8 first when it is not the slot
// where the text stands, then 0x08A5B9EC releases the slot); without one 0x089E4C14(sp) makes the empty text, taken the same way from sp. Either way the
// object's word +0x1B8 becomes 1 and 0x08B3457C releases the lock.
void func_089DB454(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] & 0xFFu;
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x24u}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x28u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}});
    const u32 lock = 0x08CF5428u;
    ctx.gpr[21] = lock;
    ctx.gpr[17] = self;
    ctx.gpr[16] = flag;
    call_set(rt, ctx, 0x08B344E0u, {lock});
    if (flag != 0u || word(rt, self + 0x13Cu) == 0u) {
        const u32 slot = self + 0x13Cu;
        const u32 text = word(rt, self + 0x134u);
        ctx.gpr[19] = slot;
        ctx.gpr[18] = self + 0x134u;
        ctx.gpr[20] = frame.at(0x4u);
        if (word(rt, text - 0xCu) != 0u) {
            const u32 made = call_set(rt, ctx, 0x089BD4DCu, {self, 0x08CF6ED8u});
            const u32 bits = word(rt, self + 0x140u);
            call_set(rt, ctx, 0x089A50A0u, {frame.at(0x4u), made, self + 0x134u, (bits >> 2u) & 1u, (bits >> 1u) & 1u, bits & 1u});
            if (slot != frame.at(0x4u)) call_set(rt, ctx, 0x08A5BAD8u, {slot, word(rt, frame.at(0x4u))});
            call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x4u)});
        } else {
            call_set(rt, ctx, 0x089E4C14u, {frame.at(0x0u), 0x08CF6ED8u});
            if (slot != frame.at(0x0u)) call_set(rt, ctx, 0x08A5BAD8u, {slot, word(rt, frame.at(0x0u))});
            call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x0u)});
        }
    }
    put(rt, self + 0x1B8u, 1u);
    call_set(rt, ctx, 0x08B3457Cu, {lock});
}
// 0x08A02110 (a0 = the object, a1 = a flag byte; v0 = the last call's): under the lock at 0x08CF5D34 (0x08B344E0), when the flag is set or the object's word
// +0x108 is still null, the text at +0x104 is rebuilt: with a count in its header (0xC bytes back) 0x089BD4DC(object, 0x08CF6ED8) makes a new text that
// 0x089A50A0(sp + 4, new, object + 0x104, bits 3, 2 and 1 of the object's word +0x110) takes into the object's +0x108 (0x08A5BAD8 first when it is not the
// slot where the text stands, then 0x08A5B9EC releases the slot); without one 0x089E4C14(sp) makes the empty text, taken the same way from sp. Either way the
// object's word +0x114 becomes 1 and 0x08B3457C releases the lock.
// 0x08A02110 (a0 = the object, a1 = a flag byte; v0 = the last call's): under the lock at 0x08CF5D34 (0x08B344E0), when the flag is set or the object's word
// +0x108 is still null, the text at +0x104 is rebuilt: with a count in its header (0xC bytes back) 0x089BD4DC(object, 0x08CF6ED8) makes a new text that
// 0x089A50A0(sp + 4, new, object + 0x104, bits 3, 2 and 1 of the object's word +0x110) takes into the object's +0x108 (0x08A5BAD8 first when it is not the
// slot where the text stands, then 0x08A5B9EC releases the slot); without one 0x089E4C14(sp) makes the empty text, taken the same way from sp. Either way the
// object's word +0x114 becomes 1 and 0x08B3457C releases the lock.
void func_08A02110(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] & 0xFFu;
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x24u}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x28u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}});
    const u32 lock = 0x08CF5D34u;
    ctx.gpr[21] = lock;
    ctx.gpr[17] = self;
    ctx.gpr[16] = flag;
    call_set(rt, ctx, 0x08B344E0u, {lock});
    if (flag != 0u || word(rt, self + 0x108u) == 0u) {
        const u32 slot = self + 0x108u;
        const u32 text = word(rt, self + 0x104u);
        ctx.gpr[19] = slot;
        ctx.gpr[18] = self + 0x104u;
        ctx.gpr[20] = frame.at(0x4u);
        if (word(rt, text - 0xCu) != 0u) {
            const u32 made = call_set(rt, ctx, 0x089BD4DCu, {self, 0x08CF6ED8u});
            const u32 bits = word(rt, self + 0x110u);
            call_set(rt, ctx, 0x089A50A0u, {frame.at(0x4u), made, self + 0x104u, (bits >> 3u) & 1u, (bits >> 2u) & 1u, (bits >> 1u) & 1u});
            if (slot != frame.at(0x4u)) call_set(rt, ctx, 0x08A5BAD8u, {slot, word(rt, frame.at(0x4u))});
            call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x4u)});
        } else {
            call_set(rt, ctx, 0x089E4C14u, {frame.at(0x0u), 0x08CF6ED8u});
            if (slot != frame.at(0x0u)) call_set(rt, ctx, 0x08A5BAD8u, {slot, word(rt, frame.at(0x0u))});
            call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x0u)});
        }
    }
    put(rt, self + 0x114u, 1u);
    call_set(rt, ctx, 0x08B3457Cu, {lock});
}
// 0x08A4094C (a0 = the object, a1 = a pointer to a record pointer): the record (0 = the error block at 0x08CADB50) goes through
// 0x08A6BFFC and 0x08B21938; the answer is stored at the object's +0x14. When it is set, the record's +0xC virtual runs on the
// output block (sp+4), then 0x08B855E0 on the object's +0x108 block and the output's size: a size word that is not the constant
// 0x08D74FD0 + 0xC goes to 0x08B60804 and 0x08B8542C when that answer is not positive. Otherwise 0x08B855E0 runs alone.
// Ends with 0x08A3EC10 on the object.
void func_08A4094C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16, 0x10u}, {17, 0x14u}, {18, 0x18u}, {19, 0x1Cu}});
    put(rt, frame.at(0x20u), G[31]);
    const u32 object = G[4];
    const u32 source = G[5];
    const u32 out = frame.at(4u);
    u32 record = word(rt, source);
    if (record == 0u) {
        G[4] = 0x08CADB50u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    G[4] = record;
    call_here(rt, ctx, 0x08A6BFFCu);
    G[4] = G[2];
    call_here(rt, ctx, 0x08B21938u);
    G[5] = 0x08CF6848u;
    G[4] = object + 0x108u;
    put(rt, object + 0x14u, G[2]);
    if (G[2] != 0u) {
        record = word(rt, source);
        G[4] = 0x08CADB50u;
        if (record == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        G[3] = word(rt, record);
        G[5] = record;
        G[2] = word(rt, G[3] + 0xCu);
        G[4] = out;
        call_here(rt, ctx, G[2]);
        G[4] = object + 0x108u;
        G[5] = out;
        call_here(rt, ctx, 0x08B855E0u);
        const u32 size_word = word(rt, out);
        const u32 candidate = size_word - 0xCu;
        G[5] = 0xFFFFFFFFu;
        G[4] = size_word - 4u;
        if (candidate != 0x08D74FD0u) {
            call_here(rt, ctx, 0x08B60804u);
            G[4] = candidate;
            G[5] = frame.at(0u);
            if (static_cast<s32>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
        }
    } else {
        call_here(rt, ctx, 0x08B855E0u);
    }
    G[4] = object;
    call_here(rt, ctx, 0x08A3EC10u);
}
// 0x08B1EB50 (a0 = the object, a1 = an argument passed on): runs the callback in the object's first word's +4 (a1 unchanged),
// then the object's +8 goes to 0x08B61FC0 when set, +4 becomes 1 and +8 0; a 0x20-byte block (+4 = the object) goes to 0x08C4F32C
// with 100; the object's +0 becomes 0x08B38568's result and, when set, +8 becomes a table of count 8-byte pairs of -1 (count = +4).
// Then 0x08C4F218 runs on the block; returns 1 when the object's +0 was set before that call, and 0x08B35254 runs when the block's first word is set.
void func_08B1EB50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{16, 0x30u}, {17, 0x34u}});
    put(rt, frame.at(0x38u), G[31]);
    const u32 object = G[4];
    const u32 argument = G[5];
    G[16] = argument;
    G[17] = object;
    const u32 first = word(rt, object);
    if (first != 0u) {
        G[3] = word(rt, first);
        G[4] = first;
        call_here(rt, ctx, word(rt, G[3] + 4u));
    }
    const u32 spare = word(rt, object + 8u);
    if (spare != 0u) {
        G[4] = spare;
        call_here(rt, ctx, 0x08B61FC0u);
    }
    put(rt, object + 4u, 1u);
    put(rt, object + 8u, 0u);
    put(rt, frame.at(4u), object);
    for (u32 offset = 8u; offset <= 0x20u; offset += 4u) put(rt, frame.at(offset), 0u);
    G[4] = frame.at(0x18u);
    G[5] = 0x64u;
    call_here(rt, ctx, 0x08C4F32Cu);
    G[4] = frame.at(4u);
    G[5] = argument;
    call_here(rt, ctx, 0x08B38568u);
    put(rt, object, G[2]);
    if (G[2] != 0u) {
        const u32 count = word(rt, object + 4u);
        G[4] = count << 3;
        call_here(rt, ctx, 0x08B6461Cu);
        const u32 table = G[2];
        for (u32 i = 0; i < count; ++i) {
            put(rt, table + 8u * i, 0xFFFFFFFFu);
            put(rt, table + 8u * i + 4u, 0xFFFFFFFFu);
        }
        put(rt, object + 8u, table);
    }
    const u32 pre = word(rt, object) != 0u ? 1u : 0u;
    G[4] = word(rt, frame.at(0x18u));
    G[5] = word(rt, frame.at(0x1Cu));
    G[6] = frame.at(0u);
    call_here(rt, ctx, 0x08C4F218u);
    if (word(rt, frame.at(0x18u)) != 0u) {
        G[4] = word(rt, frame.at(0x18u));
        call_here(rt, ctx, 0x08B35254u);
    }
    G[2] = pre;
}
// 0x08B1EDE8 (a0 = the state block): regenerates the 624-word table in place (227 words, then 396, then the last one).
// Each new word is the one 397 ahead, xored with its high bit joined to the next word's low 31 bits shifted right, and with
// the seed picked by that value's low bit; the two seeds sit in the frame, and v0 is left at the seed slot last used.
static u32 mt_twist(u32 upper, u32 lower, u32 far, u32 seed0, u32 seed1) {
    const u32 y = (upper & 0x80000000u) | (lower & 0x7FFFFFFFu);
    const u32 mag = (y & 1u) ? seed1 : seed0;
    return far ^ (y >> 1) ^ mag;
}
void func_08B1EDE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 seed0 = word(rt, 0x08C93344u);
    const u32 seed1 = word(rt, 0x08C93348u);
    put(rt, frame.at(0u), seed0);
    put(rt, frame.at(4u), seed1);
    const u32 state = G[4];
    for (u32 k = 0; k < 0xE3u; ++k) {
        const u32 at = state + 4u * k;
        put(rt, at, mt_twist(word(rt, at), word(rt, at + 4u), word(rt, at + 0x634u), seed0, seed1));
    }
    for (u32 k = 0; k < 0x18Cu; ++k) {
        const u32 at = state + 0x38Cu + 4u * k;
        put(rt, at, mt_twist(word(rt, at), word(rt, at + 4u), word(rt, state + 4u * k), seed0, seed1));
    }
    const u32 upper = word(rt, state + 0x9BCu);
    const u32 lower = word(rt, state);
    put(rt, state + 0x9BCu, mt_twist(upper, lower, word(rt, state + 0x630u), seed0, seed1));
    put(rt, state + 0x9C0u, 0u);
    G[2] = frame.at(0u) + ((((upper & 0x80000000u) | (lower & 0x7FFFFFFFu)) & 1u) << 2);
}
// 0x08BD344C (a0 = the output block, a1..a2 = a range of halfwords, a3 = a block of the context): for each halfword in the
// range, 0x089063A8 (a0 = the block's +0xC, a1 = its +0x8) decides; when it answers non-zero, 0x08BD32A8 gets the halfword,
// 0x08906304 gets a pointer computed from the halfword (+0x30 of the block, 60 times the halfword, plus 4) and 0x08AF10C4
// follows. The output block gets the context words and returns as the output pointer.
void func_08BD344C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    auto &F = ctx.fpr;
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0x40u), G[30]);
    put(rt, frame.at(0x38u), G[22]);
    put(rt, frame.at(0x34u), G[21]);
    put(rt, frame.at(0x2Cu), G[19]);
    put(rt, frame.at(0x3Cu), G[23]);
    put(rt, frame.at(0x30u), G[20]);
    put(rt, frame.at(0x28u), G[18]);
    put(rt, frame.at(0x44u), G[31]);
    put(rt, frame.at(0x24u), G[17]);
    put(rt, frame.at(0x20u), G[16]);
    const u32 first_word = word(rt, G[7]);
    put(rt, frame.at(0x10u), first_word);
    const u32 fp = word(rt, G[7] + 0x10u);
    const u32 context_c = word(rt, G[7] + 0xCu);
    const u32 context_4 = word(rt, G[7] + 0x4u);
    const u32 context_8 = word(rt, G[7] + 0x8u);
    const u32 out = G[4];
    const u32 end = G[6];
    u32 cursor = G[5];
    while (cursor != end) {
        const u32 index = load16(cursor);
        G[4] = context_c;
        G[5] = context_8;
        G[6] = index;
        call_here(rt, ctx, 0x089063A8u);
        cursor += 2u;
        if (G[2] == 0u) continue;
        store16(frame.at(0x0u), index);
        G[4] = context_4;
        G[5] = frame.at(0x0u);
        call_here(rt, ctx, 0x08BD32A8u);
        const u32 slot = G[2];
        const u32 block = word(rt, context_c + 0x30u) + ((index << 6) - (index << 4)) + 4u;
        G[4] = fp;
        G[5] = block;
        call_here(rt, ctx, 0x08906304u);
        F[12] = F[0];
        G[4] = first_word;
        G[5] = slot;
        call_here(rt, ctx, 0x08AF10C4u);
    }
    G[2] = out;
    G[3] = first_word;
    put(rt, out + 0x10u, fp);
    put(rt, out + 0x4u, context_4);
    put(rt, out + 0x8u, context_8);
    put(rt, out, first_word);
    put(rt, out + 0xCu, context_c);
    G[31] = word(rt, frame.at(0x44u));
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_278
} // namespace gt::game

#define HOT278(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_278::name, gt::ReturnKind::kind)
HOT278(0x08894B70u, func_08894B70, Word);
HOT278(0x08B3EBFCu, func_08B3EBFC, Word);
HOT278(0x08B43A38u, func_08B43A38, Word);
HOT278(0x08B7807Cu, func_08B7807C, Word);
HOT278(0x08806628u, func_08806628, Word);
// HOT278(0x0884FE7Cu, func_0884FE7C, Word);  // no comparable synthetic case yet
// HOT278(0x0885046Cu, func_0885046C, Word);  // no comparable synthetic case yet
HOT278(0x0887C3ACu, func_0887C3AC, Word);
HOT278(0x08881E10u, func_08881E10, Word);
HOT278(0x0889A19Cu, func_0889A19C, Word);
HOT278(0x088F6DFCu, func_088F6DFC, Word);
HOT278(0x08902554u, func_08902554, Word);
HOT278(0x0892B7E8u, func_0892B7E8, Word);
HOT278(0x089DB454u, func_089DB454, Word);
HOT278(0x08A02110u, func_08A02110, Word);
HOT278(0x08A4094Cu, func_08A4094C, Word);
HOT278(0x08B1EB50u, func_08B1EB50, Word);
HOT278(0x08B1EDE8u, func_08B1EDE8, Word);
HOT278(0x08BD344Cu, func_08BD344C, Word);
