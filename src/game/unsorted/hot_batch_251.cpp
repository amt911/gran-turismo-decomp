// Hot batch 251: sixty-seven- and sixty-eight-instruction functions no route reaches, written by hand from `tools.disasm` and
// verified by synthetic cases (variable-length reads, stream reads, destructors and handle-guarded calls).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_251 {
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

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// 0x08918FB0 (a0 = the object, a1 = a limit, f12 = a float; f0 = the wrapped value): 0x08907AA0(object's word +0x1F8) gives a count that caps the limit at
// least 0; the index is count + (limit - count + 1) % count - 1 when count + 1 is below the limit, else the limit. The value is index * the block's float at
// +0x14 plus f12. When it is below the table at the block's +0x24 plus 4 and above the block's +0x18 it is pulled back by 0x08907AA0(block)'s answer times
// the block's +0x14 (re-reading the block), and when it is then still below the table's +4 it grows by the block's +0x14 — the same below-and-above test
// without the first comparison leaves the value alone.
void func_08918FB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4], limit = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {52u, 0x10u}, {31u, 0x8u}});
    ctx.gpr[17] = self;
    u32 index = static_cast<s32>(limit) > 0 ? limit : 0u;
    ctx.gpr[16] = index;
    ctx.fpr[20] = ctx.fpr[12];
    u32 count = call_set(rt, ctx, 0x08907AA0u, {word(rt, self + 0x1F8u)});
    if (count + 1u < index) {
        divide(ctx, index - count + 1u, count);
        index = count + ctx.hi - 1u;
        ctx.gpr[16] = index;
    }
    u32 block = word(rt, self + 0x1F8u);
    float value = psp_mul(static_cast<float>(static_cast<s32>(index)), float_at(rt, block + 0x14u)) + ctx.fpr[20];
    u32 table = word(rt, block + 0x24u);
    auto wrap = [&] {
        const u32 now = call_set(rt, ctx, 0x08907AA0u, {block});
        block = word(rt, self + 0x1F8u);
        value -= psp_mul(static_cast<float>(static_cast<s32>(now)), float_at(rt, block + 0x14u));
        table = word(rt, block + 0x24u);
    };
    bool check = false;
    if (value < float_at(rt, table + 0x4u)) {
        if (float_at(rt, block + 0x18u) < value) wrap();
        check = true;
    } else if (float_at(rt, block + 0x18u) < value) {
        wrap();
        check = true;
    }
    if (check && value < float_at(rt, table + 0x4u)) value += float_at(rt, block + 0x14u);
    ctx.fpr[0] = value;
}
// 0x08A4484C (a0 = the object, a1 = a slot holding the owner): the owner's virtual +0xD8 gives a key. When the key differs from the object's +0x18,
// the old value at +0x14 is released by 0x08B35254 (when its flag at +0x1C is set) and replaced by 0x08B2B5E0 of the key, and the key is stored at +0x18.
// Then the owner's virtual +0xDC gives a value; when value and key are both non-zero, 0x08B79A88 takes the object's +0x14, the value and the key.
void func_08A4484C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4], slot = ctx.gpr[5];
    u32 tail_a0 = 0u, tail_a1 = 0u, tail_a2 = 0u;
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
        ctx.gpr[19] = slot;
        ctx.gpr[17] = self;
        ctx.gpr[16] = word(rt, slot);
        if (ctx.gpr[16] == 0u) {
            ctx.gpr[4] = 0x08CADDF4u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const u32 owner = ctx.gpr[16];
        ctx.gpr[4] = owner;
        call_here(rt, ctx, word(rt, word(rt, owner) + 0xD8u));
        const u32 key = ctx.gpr[2];
        ctx.gpr[18] = key;
        if (key != word(rt, self + 0x18u)) {
            if (load8(self + 0x1Cu) != 0u && word(rt, self + 0x14u) != 0u) {
                ctx.gpr[4] = word(rt, self + 0x14u);
                call_here(rt, ctx, 0x08B35254u);
            }
            put(rt, self + 0x14u, 0u);
            if (key != 0u) {
                ctx.gpr[4] = key;
                call_here(rt, ctx, 0x08B2B5E0u);
                put(rt, self + 0x14u, ctx.gpr[2]);
                store8(self + 0x1Cu, 1u);
            }
            put(rt, self + 0x18u, key);
        }
        ctx.gpr[16] = word(rt, slot);
        if (ctx.gpr[16] == 0u) {
            ctx.gpr[4] = 0x08CADDF4u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const u32 owner2 = ctx.gpr[16];
        ctx.gpr[4] = owner2;
        ctx.gpr[5] = 0u;
        call_here(rt, ctx, word(rt, word(rt, owner2) + 0xDCu));
        const u32 value = ctx.gpr[2];
        if (value != 0u && key != 0u) {
            tail_a0 = word(rt, self + 0x14u);
            tail_a1 = value;
            tail_a2 = key;
            tail = true;
        }
    }
    if (tail) {
        ctx.gpr[4] = tail_a0;
        ctx.gpr[5] = tail_a1;
        ctx.gpr[6] = tail_a2;
        jump(ctx, 0x08B79A88u);
    }
}
// 0x08AE2714 (a0 = the object): clears the object's id at +0x98 to -1. When the signed half at +0x22 is non-negative, 0x08AE69F4 gives an id (stored
// at +0x98 on success) and 0x08AE2668 runs on the object; then 0x08AE85E8 gets a stack block built from the object's words at +0x14, +0x18 and +0x22
// and the call returns 1. Otherwise it returns 0 (and when the flag word 0x08CDFB3C has bit 0 set, 0x08AD83B8 reports the failure first).
void func_08AE2714(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x50u);
        SavedRegisters saved(rt, ctx, frame, {{17u, 0x44u}, {16u, 0x40u}, {31u, 0x48u}});
        ctx.gpr[17] = 0xFFFFFFFFu;
        ctx.gpr[5] = self;
        ctx.gpr[16] = self;
        put(rt, self + 0x98u, 0xFFFFFFFFu);
        if (static_cast<s32>(sext(load16(self + 0x22u), 16)) >= 0) {
            ctx.gpr[4] = 0u;
            call_here(rt, ctx, 0x08AE69F4u);
            const u32 id = ctx.gpr[2];
            ctx.gpr[17] = id;
            ctx.gpr[5] = id;
            ctx.gpr[4] = self;
            if (static_cast<s32>(id) >= 0) {
                call_here(rt, ctx, 0x08AE2668u);
                const u32 flags = word(rt, self + 0x14u);
                const u32 third = word(rt, self + 0x18u);
                const u32 kind = sext(load16(self + 0x22u), 16);
                const u32 low = flags & 0xFFFFu;
                const u32 high = sra(flags, 16);
                put(rt, frame.at(0x0u), 2u);
                put(rt, frame.at(0x4u), 0u);
                put(rt, frame.at(0x8u), high);
                put(rt, frame.at(0xCu), low);
                put(rt, frame.at(0x10u), third);
                put(rt, frame.at(0x14u), 0u);
                put(rt, frame.at(0x18u), 0u);
                put(rt, frame.at(0x1Cu), kind);
                put(rt, frame.at(0x20u), 0x1000u);
                put(rt, frame.at(0x24u), 0xFFFFFFFFu);
                put(rt, frame.at(0x28u), 0u);
                put(rt, frame.at(0x2Cu), 0u);
                put(rt, frame.at(0x30u), 0u);
                ctx.gpr[4] = id;
                ctx.gpr[5] = frame.at(0x0u);
                ctx.gpr[6] = low;
                ctx.gpr[7] = third;
                ctx.gpr[8] = kind;
                call_here(rt, ctx, 0x08AE85E8u);
                put(rt, self + 0x98u, id);
                result = 1u;
            }
        } else {
            ctx.gpr[5] = 0x08C91428u;
            ctx.gpr[7] = 0x08C91438u;
            ctx.gpr[6] = 0x73u;
            if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
                ctx.gpr[4] = word(rt, 0x08CDFB40u);
                ctx.gpr[8] = word(rt, self + 0x8u);
                call_here(rt, ctx, 0x08AD83B8u);
            }
        }
    }
    ctx.gpr[2] = result;
}
void func_08B01F0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x50u); G[2] = G[6] ^ 2u; put(rt, frame.at(0x20u), G[16]); G[3] = G[6] ^ 1u; G[16] = G[6]; G[12] = static_cast<std::int32_t>(G[7]) < static_cast<std::int32_t>(G[11]) ? 1u : 0u; put(rt, frame.at(0x40u), G[30]); if (G[2] != 0u) G[16] = G[3]; put(rt, frame.at(0x3Cu), G[23]); G[23] = G[10]; put(rt, frame.at(0x38u), G[22]); G[22] = G[9]; put(rt, frame.at(0x34u), G[21]); G[21] = G[8]; put(rt, frame.at(0x30u), G[20]); G[20] = G[7]; put(rt, frame.at(0x2Cu), G[19]); G[19] = G[11]; put(rt, frame.at(0x28u), G[18]); G[18] = G[5]; put(rt, frame.at(0x24u), G[17]); G[17] = G[4]; put(rt, frame.at(0x44u), G[31]); G[30] = word(rt, frame.at(0x50u)); G[2] = word(rt, frame.at(0x5Cu)); if (G[12] != 0u) { G[3] = word(rt, frame.at(0x54u)); put(rt, frame.at(0u), G[30]); put(rt, frame.at(4u), G[3]); G[3] = word(rt, frame.at(0x58u)); put(rt, frame.at(0xCu), G[2]); put(rt, frame.at(8u), G[3]); call_here(rt, ctx, 0x08B01D1Cu); goto out; } G[4] = G[2]; call_here(rt, ctx, 0x08C46D64u); G[5] = G[2]; G[4] = frame.at(0x14u); put(rt, frame.at(0x10u), G[2]); call_here(rt, ctx, 0x08BAE364u); G[2] = frame.at(0x14u); G[9] = word(rt, frame.at(0x54u)); G[10] = word(rt, frame.at(0x58u)); G[4] = G[17]; G[5] = G[18]; G[6] = G[16]; G[7] = G[19]; G[8] = G[30]; G[11] = G[20]; put(rt, frame.at(0u), G[21]); put(rt, frame.at(4u), G[22]); put(rt, frame.at(8u), G[23]); put(rt, frame.at(0xCu), G[2]); call_here(rt, ctx, 0x08B01D1Cu); out: G[30] = word(rt, frame.at(0x40u)); G[23] = word(rt, frame.at(0x3Cu)); G[22] = word(rt, frame.at(0x38u)); G[21] = word(rt, frame.at(0x34u)); G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); } } }
// 0x08C557CC (a0 = the object, a1 = a source stream; v0 = the object): the object's words +0 and +4 become -1 and +8..+0x1C zero; the source's
// sub-object (a1 + word(word(a1) - 0xC)) must have none of bits 0 and 2 set at +0x14, else the object is returned as it is. Otherwise its stream at
// +0x78 is asked (virtual +0x10) for eight words into sp + 0x20 with (itself, 0, 0, 1, 8) and the eight words go to the object's +0..+0x1C and to sp.
void func_08C557CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x44u}, {16u, 0x40u}, {31u, 0x48u}});
    ctx.gpr[17] = source;
    ctx.gpr[16] = object;
    put(rt, object, 0xFFFFFFFFu);
    put(rt, object + 0x4u, 0xFFFFFFFFu);
    for (u32 offset = 0x8u; offset <= 0x1Cu; offset += 0x4u) put(rt, object + offset, 0u);
    const u32 sub = source + word(rt, word(rt, source) - 0xCu);
    if ((word(rt, sub + 0x14u) & 0x5u) != 0u) {
        ctx.gpr[2] = object;
        return;
    }
    const u32 stream = word(rt, sub + 0x78u);
    call_set(rt, ctx, word(rt, word(rt, stream) + 0x10u), {frame.at(0x20u), stream, 0u, 0u, 0x1u, 0x8u});
    for (u32 index = 0; index < 8u; ++index) {
        const u32 value = word(rt, frame.at(0x20u + 0x4u * index));
        put(rt, object + 0x4u * index, value);
        put(rt, frame.at(0x4u * index), value);
    }
    ctx.gpr[2] = object;
}
// 0x08B32DA0 (a0 = a selector, a1 = a value): selector 1 with value -1 calls 0x08B32A98 and 0x08B218D4, relinks the list head at 0x08D773F0 to
// the block at 0x08D691AC and tail-calls 0x08B20BE0. Selector 0 with value -1 calls 0x08B20BF8 and 0x08B218E8, then tail-calls the virtual +0 of
// the block at 0x08D69198. Every other input returns (v0 = 1, or -1 for selector 0).
void func_08B32DA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 selector = ctx.gpr[4], argument = ctx.gpr[5];
    u32 target = 0u;
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        ctx.gpr[2] = 1u;
        ctx.gpr[3] = argument;
        if (selector == 1u) {
            ctx.gpr[16] = 0x08D70000u;
            ctx.gpr[17] = 0x08D70000u;
            ctx.gpr[2] = 0xFFFFu;
            ctx.gpr[4] = 0x08D69198u;
            ctx.gpr[5] = 0x08D691B4u;
            if (argument == 0xFFFFu) {
                call_here(rt, ctx, 0x08B32A98u);
                ctx.gpr[2] = 0x08CE0000u;
                ctx.gpr[5] = word(rt, 0x08CE0C8Cu);
                ctx.gpr[6] = 0x08D69198u;
                ctx.gpr[4] = 0x08D691ACu;
                call_here(rt, ctx, 0x08B218D4u);
                ctx.gpr[8] = 0x08D70000u;
                const u32 old = word(rt, 0x08D773F0u);
                ctx.gpr[10] = old;
                ctx.gpr[2] = 0x08D70000u;
                ctx.gpr[3] = 0x08D691A4u;
                ctx.gpr[9] = 0x08D691ACu;
                put(rt, 0x08D773F0u, 0x08D691A4u);
                put(rt, 0x08D691A4u, old);
                put(rt, 0x08D691A8u, 0x08D691ACu);
                ctx.gpr[4] = 0x08D6918Cu;
                ctx.gpr[5] = 0x08B32A3Cu;
                ctx.gpr[6] = 0x08B32A54u;
                ctx.gpr[7] = 0x08B32A6Cu;
                target = 0x08B20BE0u;
                tail = true;
            }
        } else {
            ctx.gpr[4] = 0x08D70000u;
            if (selector == 0u) {
                ctx.gpr[2] = 0xFFFFu;
                if (argument == 0xFFFFu) {
                    ctx.gpr[4] = 0x08D6918Cu;
                    call_here(rt, ctx, 0x08B20BF8u);
                    ctx.gpr[4] = 0x08D691ACu;
                    call_here(rt, ctx, 0x08B218E8u);
                    ctx.gpr[4] = 0x08D69198u;
                    ctx.gpr[2] = word(rt, 0x08D69198u);
                    target = word(rt, ctx.gpr[2]);
                    tail = true;
                }
            }
        }
    }
    if (tail) jump(ctx, target);
}
// 0x08B42204 (a0 = the object): n = the object's virtual +0x90 result; the product of n and the half at +0x934 gives s4 = product (the result is s4 + 1).
// The flag bytes at +0x454 + 0x400 + k are scanned for k below the word at +0x454 + 0x480. With no count the result is the product. Otherwise the
// first k with a set flag selects the list at table[k]: each item with a non-zero word has its vtable +0x90 result compared with its signed half at
// +0x16, and on a match the largest signed half at +0 becomes s4. The result is s4 + 1.
void func_08B42204(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 obj = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{20u, 0x10u}, {19u, 0xCu}, {31u, 0x14u}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    ctx.gpr[19] = obj;
    ctx.gpr[4] = obj;
    call_here(rt, ctx, word(rt, word(rt, obj) + 0x90u));
    const u32 n = ctx.gpr[2];
    const u32 stride = load16(obj + 0x934u);
    const u32 table = obj + 0x454u;
    const u32 count = word(rt, table + 0x480u);
    ctx.gpr[5] = table;
    ctx.gpr[6] = count;
    s32 best = static_cast<s32>(n * stride) - 1;
    if (count != 0u) {
        u32 index = 0u;
        bool found = false;
        for (; index != count; ++index) {
            if (load8(table + 0x400u + index) != 0u) {
                found = true;
                break;
            }
        }
        if (found) {
            ctx.gpr[7] = index;
            u32 item_list = word(rt, table + 4u * index);
            while (item_list != 0u) {
                const u32 item = word(rt, item_list);
                if (item != 0u) {
                    const u32 want = sext(load16(item + 0x16u), 16);
                    ctx.gpr[4] = obj;
                    call_here(rt, ctx, word(rt, word(rt, obj) + 0x90u));
                    if (want == ctx.gpr[2]) {
                        const s32 half = static_cast<s32>(sext(load16(item), 16));
                        if (half > best) best = half;
                    }
                }
                item_list = word(rt, item_list + 0x8u);
            }
        }
    }
    ctx.gpr[2] = static_cast<u32>(best + 1);
}
// 0x08C70444 (a0 = the object, a1 = a source stream; v0 = the object): the object's words +0 and +4 become -1 and +8..+0x1C zero; the source's
// sub-object (a1 + word(word(a1) - 0xC)) must have none of bits 0 and 2 set at +0x14, else the object is returned as it is. Otherwise its stream at
// +0x78 is asked (virtual +0x10) for eight words into sp + 0x20 with (itself, 0, 0, 1, 0x10) and the eight words go to the object's +0..+0x1C and to sp.
void func_08C70444(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x44u}, {16u, 0x40u}, {31u, 0x48u}});
    ctx.gpr[17] = source;
    ctx.gpr[16] = object;
    put(rt, object, 0xFFFFFFFFu);
    put(rt, object + 0x4u, 0xFFFFFFFFu);
    for (u32 offset = 0x8u; offset <= 0x1Cu; offset += 0x4u) put(rt, object + offset, 0u);
    const u32 sub = source + word(rt, word(rt, source) - 0xCu);
    if ((word(rt, sub + 0x14u) & 0x5u) != 0u) {
        ctx.gpr[2] = object;
        return;
    }
    const u32 stream = word(rt, sub + 0x78u);
    call_set(rt, ctx, word(rt, word(rt, stream) + 0x10u), {frame.at(0x20u), stream, 0u, 0u, 0x1u, 0x10u});
    for (u32 index = 0; index < 8u; ++index) {
        const u32 value = word(rt, frame.at(0x20u + 0x4u * index));
        put(rt, object + 0x4u * index, value);
        put(rt, frame.at(0x4u * index), value);
    }
    ctx.gpr[2] = object;
}
// 0x0881CEF4 (a0 = a destination, a2 = a count, a3 = a source; no-op when the count is not positive): 0x0881BD98 fills a slot (sp+8) whose
// owner goes through 0x0881B068 (asserted non-zero first) and is released by 0x08A5B9EC; 0x0881BF5C fills two words (sp+0x10, sp+0x14). When either
// is not -1, the owner's 0x0881B9B4 result is written through 0x08A97A6C into sp and the destination is released by 0x08A5BAD8 (unless it is sp itself) and
// 0x08A5B9EC. When both are -1, the pair at sp+4 goes through 0x08A97A6C and the same releases.
void func_0881CEF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 dest = ctx.gpr[4], count = ctx.gpr[6], source = ctx.gpr[7];
    if (static_cast<s32>(count) <= 0) return;
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x2Cu}, {18u, 0x28u}, {17u, 0x24u}, {31u, 0x34u}, {20u, 0x30u}, {16u, 0x20u}});
    ctx.gpr[19] = source;
    ctx.gpr[18] = dest;
    ctx.gpr[17] = count;
    const u32 temp = frame.at(0x8u);
    ctx.gpr[20] = temp;
    ctx.gpr[4] = temp;
    call_here(rt, ctx, 0x0881BD98u);
    ctx.gpr[16] = word(rt, temp);
    if (ctx.gpr[16] == 0u) {
        ctx.gpr[4] = 0x08C98F48u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[4] = ctx.gpr[16];
    call_here(rt, ctx, 0x0881B068u);
    const u32 owner = ctx.gpr[2];
    ctx.gpr[16] = owner;
    ctx.gpr[4] = temp;
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = owner;
    ctx.gpr[5] = count;
    ctx.gpr[6] = source;
    ctx.gpr[7] = frame.at(0x10u);
    ctx.gpr[8] = frame.at(0xCu);
    call_here(rt, ctx, 0x0881BF5Cu);
    const u32 r0 = word(rt, frame.at(0x10u));
    const u32 r1 = word(rt, frame.at(0x14u));
    if (r0 != 0xFFFFFFFFu || r1 != 0xFFFFFFFFu) {
        ctx.gpr[4] = owner;
        ctx.gpr[6] = r0;
        ctx.gpr[7] = r1;
        ctx.gpr[8] = word(rt, frame.at(0xCu));
        call_here(rt, ctx, 0x0881B9B4u);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = frame.at(0x0u);
        call_here(rt, ctx, 0x08A97A6Cu);
        ctx.gpr[5] = word(rt, frame.at(0x0u));
        if (dest != frame.at(0x0u)) {
            ctx.gpr[4] = dest;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = frame.at(0x0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        const u32 pair = frame.at(0x4u);
        ctx.gpr[16] = pair;
        ctx.gpr[4] = pair;
        ctx.gpr[5] = 0u;
        call_here(rt, ctx, 0x08A97A6Cu);
        ctx.gpr[5] = word(rt, frame.at(0x4u));
        if (dest != pair) {
            ctx.gpr[4] = dest;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = pair;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// 0x088279A4 (a0 = a holder, a2 = a count, a3 = a target; no-op when the count is not positive): 0x088248E4 fills a slot (sp+8) whose owner
// (asserted non-zero) gives its word at +0x14 as the lens. The target's word goes through its virtual +0x3C to a value, 0x0885C2C0 and 0x0885C1AC
// turn the lens and value into an index; an index of -1 runs 0x08A76AA0 on sp and the holder is released by 0x08A5BAD8 (unless it is sp); otherwise
// 0x08857EE4 fills sp+4 from the item, which is released the same way (with 0x08A5B9EC).
void func_088279A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[4], count = ctx.gpr[6], target = ctx.gpr[7];
    if (static_cast<s32>(count) <= 0) return;
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x1Cu}, {18u, 0x18u}, {31u, 0x20u}, {17u, 0x14u}, {16u, 0x10u}});
    const u32 slot = frame.at(0x8u);
    ctx.gpr[19] = holder;
    ctx.gpr[18] = target;
    ctx.gpr[17] = slot;
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x088248E4u);
    const u32 owner = word(rt, frame.at(0x8u));
    ctx.gpr[16] = owner;
    if (owner == 0u) {
        ctx.gpr[4] = 0x08C99B4Cu;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08A5B9ECu);
    const u32 lens = word(rt, owner + 0x14u);
    ctx.gpr[17] = lens;
    const u32 obj = word(rt, target);
    if (obj == 0u) {
        ctx.gpr[4] = 0x08C99B24u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[16] = obj;
    ctx.gpr[4] = obj;
    call_here(rt, ctx, word(rt, word(rt, obj) + 0x3Cu));
    const u32 value = ctx.gpr[2];
    ctx.gpr[5] = value;
    ctx.gpr[4] = lens;
    call_here(rt, ctx, 0x0885C2C0u);
    const u32 index = ctx.gpr[2];
    ctx.gpr[5] = index;
    if (index == 0xFFFFFFFFu) {
        ctx.gpr[4] = frame.at(0x0u);
        call_here(rt, ctx, 0x08A76AA0u);
        ctx.gpr[5] = word(rt, frame.at(0x0u));
        if (holder != frame.at(0x0u)) {
            ctx.gpr[4] = holder;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = frame.at(0x0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        ctx.gpr[4] = lens;
        call_here(rt, ctx, 0x0885C1ACu);
        const u32 item = ctx.gpr[2];
        const u32 out = frame.at(0x4u);
        ctx.gpr[16] = out;
        ctx.gpr[4] = out;
        ctx.gpr[5] = item;
        ctx.gpr[6] = 0u;
        call_here(rt, ctx, 0x08857EE4u);
        ctx.gpr[5] = word(rt, frame.at(0x4u));
        if (holder != out) {
            ctx.gpr[4] = holder;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = out;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// 0x0884AD3C (a0 = a destination, a2 = a count, a3 = a source): 0x08847008 fills a slot (sp+4) whose owner (asserted non-zero) goes through
// 0x08846E50 to a first value, which is released by 0x08A5B9EC; 0x088D5D54 then fills sp+8, sp+0xA, sp+0xC. A non-positive count releases the
// destination through 0x08A85B1C (its half at sp+8) and 0x08A5BAD8 / 0x08A5B9EC. A positive count takes the source's item (asserted non-zero)
// through its virtual +0x3C, masks it to 16 bits, stores it at sp+8 and passes it with the first value and the halves at sp+0xA/+0xC to 0x088D5AC8.
void func_0884AD3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); G[19] = frame.at(4u); put(rt, frame.at(0x24u), G[21]); G[21] = G[4]; G[4] = G[19]; put(rt, frame.at(0x20u), G[20]); G[20] = G[7]; put(rt, frame.at(0x18u), G[18]); G[18] = G[6]; put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x28u), G[31]); put(rt, frame.at(0x14u), G[17]); call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08C9CBBCu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[17] = G[2]; G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; G[6] = frame.at(0xAu); G[7] = frame.at(0xCu); G[5] = frame.at(8u); call_here(rt, ctx, 0x088D5D54u); G[4] = frame.at(0u); if (static_cast<std::int32_t>(G[18]) > 0) { G[16] = word(rt, G[20]); G[4] = 0x08C9CB80u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = load16(frame.at(0xAu)); G[7] = load16(frame.at(0xCu)); G[2] &= 0xFFFFu; G[4] = G[17]; G[5] = G[2]; store16(frame.at(8u), G[2]); call_here(rt, ctx, 0x088D5AC8u); } else { G[5] = load16(frame.at(8u)); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[21]; if (G[21] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// 0x0881E5B0 (a0 = a destination, a2 = a count, a3 = a source; no-op when the count is not positive): 0x0881BD98 fills a slot (sp+8) whose
// owner goes through 0x0881B068 (asserted non-zero first) and is released by 0x08A5B9EC; 0x0881BF5C fills two words (sp+0x10, sp+0x14). When either
// is not -1, the owner's 0x0881AE5C result is written through 0x08A97A6C into sp and the destination is released by 0x08A5BAD8 (unless it is sp itself) and
// 0x08A5B9EC. When both are -1, the pair at sp+4 goes through 0x08A97A6C and the same releases.
void func_0881E5B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 dest = ctx.gpr[4], count = ctx.gpr[6], source = ctx.gpr[7];
    if (static_cast<s32>(count) <= 0) return;
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x2Cu}, {18u, 0x28u}, {17u, 0x24u}, {31u, 0x34u}, {20u, 0x30u}, {16u, 0x20u}});
    ctx.gpr[19] = source;
    ctx.gpr[18] = dest;
    ctx.gpr[17] = count;
    const u32 temp = frame.at(0x8u);
    ctx.gpr[20] = temp;
    ctx.gpr[4] = temp;
    call_here(rt, ctx, 0x0881BD98u);
    ctx.gpr[16] = word(rt, temp);
    if (ctx.gpr[16] == 0u) {
        ctx.gpr[4] = 0x08C98F48u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[4] = ctx.gpr[16];
    call_here(rt, ctx, 0x0881B068u);
    const u32 owner = ctx.gpr[2];
    ctx.gpr[16] = owner;
    ctx.gpr[4] = temp;
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = owner;
    ctx.gpr[5] = count;
    ctx.gpr[6] = source;
    ctx.gpr[7] = frame.at(0x10u);
    ctx.gpr[8] = frame.at(0xCu);
    call_here(rt, ctx, 0x0881BF5Cu);
    const u32 r0 = word(rt, frame.at(0x10u));
    const u32 r1 = word(rt, frame.at(0x14u));
    if (r0 != 0xFFFFFFFFu || r1 != 0xFFFFFFFFu) {
        // 0x0881AE5C hands a1..a3 and t0 on to 0x0881AD9C: the two result words and the third one go with it.
        ctx.gpr[4] = owner;
        ctx.gpr[6] = r0;
        ctx.gpr[7] = r1;
        ctx.gpr[8] = word(rt, frame.at(0xCu));
        call_here(rt, ctx, 0x0881AE5Cu);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = frame.at(0x0u);
        call_here(rt, ctx, 0x08A97A6Cu);
        ctx.gpr[5] = word(rt, frame.at(0x0u));
        if (dest != frame.at(0x0u)) {
            ctx.gpr[4] = dest;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = frame.at(0x0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        const u32 pair = frame.at(0x4u);
        ctx.gpr[16] = pair;
        ctx.gpr[4] = pair;
        ctx.gpr[5] = 0u;
        call_here(rt, ctx, 0x08A97A6Cu);
        ctx.gpr[5] = word(rt, frame.at(0x4u));
        if (dest != pair) {
            ctx.gpr[4] = dest;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = pair;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
void func_0884AE4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); G[19] = frame.at(4u); put(rt, frame.at(0x24u), G[21]); G[21] = G[4]; G[4] = G[19]; put(rt, frame.at(0x20u), G[20]); G[20] = G[7]; put(rt, frame.at(0x18u), G[18]); G[18] = G[6]; put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x28u), G[31]); put(rt, frame.at(0x14u), G[17]); call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08C9CBBCu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[17] = G[2]; G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; G[6] = frame.at(0xAu); G[7] = frame.at(0xCu); G[5] = frame.at(8u); call_here(rt, ctx, 0x088D5D54u); G[4] = frame.at(0u); if (static_cast<std::int32_t>(G[18]) > 0) { G[16] = word(rt, G[20]); G[4] = 0x08C9CB80u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = load16(frame.at(8u)); G[7] = load16(frame.at(0xCu)); G[2] &= 0xFFFFu; G[4] = G[17]; G[6] = G[2]; store16(frame.at(0xAu), G[2]); call_here(rt, ctx, 0x088D5AC8u); } else { G[5] = load16(frame.at(0xAu)); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[21]; if (G[21] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_0884AF5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); G[19] = frame.at(4u); put(rt, frame.at(0x24u), G[21]); G[21] = G[4]; G[4] = G[19]; put(rt, frame.at(0x20u), G[20]); G[20] = G[7]; put(rt, frame.at(0x18u), G[18]); G[18] = G[6]; put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x28u), G[31]); put(rt, frame.at(0x14u), G[17]); call_here(rt, ctx, 0x08847008u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08C9CBBCu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08846E50u); G[17] = G[2]; G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; G[6] = frame.at(0xAu); G[7] = frame.at(0xCu); G[5] = frame.at(8u); call_here(rt, ctx, 0x088D5D54u); G[4] = frame.at(0u); if (static_cast<std::int32_t>(G[18]) > 0) { G[16] = word(rt, G[20]); G[4] = 0x08C9CB80u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = load16(frame.at(8u)); G[6] = load16(frame.at(0xAu)); G[2] &= 0xFFFFu; G[4] = G[17]; G[7] = G[2]; store16(frame.at(0xCu), G[2]); call_here(rt, ctx, 0x088D5AC8u); } else { G[5] = load16(frame.at(0xCu)); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[21]; if (G[21] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// 0x08878B68 (a0 = the object): 0x08AB85F0 and 0x08AB856C fill the handle at sp+4; 0x08B77BF4 and 0x08B71EC8 turn it into a float (f20). Unless the
// word at sp+0xC is positive and f20 is not negative, f20 becomes 0. 0x0886B2E0 gives a count of the object's entries; each entry goes through
// 0x0886BC5C, then (when non-zero) 0x0886A9A0 and (when that is non-zero) 0x0886F89C with f20. Last, the handle is released by 0x08B60804 and
// 0x08B93554, unless its block is the fixed one at 0x08D75298.
void func_08878B68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x20u}, {18u, 0x28u}, {31u, 0x2Cu}, {52u, 0x30u}, {17u, 0x24u}});
    const u32 handle = frame.at(4u);
    ctx.gpr[16] = handle;
    ctx.gpr[18] = self;
    ctx.gpr[4] = handle;
    call_here(rt, ctx, 0x08AB85F0u);
    ctx.gpr[4] = handle;
    call_here(rt, ctx, 0x08AB856Cu);
    ctx.gpr[4] = ctx.gpr[2];
    call_here(rt, ctx, 0x08B77BF4u);
    ctx.gpr[4] = ctx.gpr[2];
    ctx.gpr[5] = ctx.gpr[3];
    call_here(rt, ctx, 0x08B71EC8u);
    ctx.fpr[20] = ctx.fpr[0];
    if (static_cast<s32>(word(rt, frame.at(0xCu))) <= 0) {
        ctx.fpr[20] = 0.0f;
    } else if (ctx.fpr[20] < 0.0f) {
        ctx.fpr[20] = 0.0f;
    }
    ctx.gpr[4] = word(rt, self);
    call_here(rt, ctx, 0x0886B2E0u);
    const s32 count = static_cast<s32>(ctx.gpr[2]);
    ctx.gpr[17] = ctx.gpr[2];
    if (count > 0) {
        ctx.gpr[16] = 0u;
        ctx.gpr[4] = word(rt, self);
        for (;;) {
            ctx.gpr[5] = ctx.gpr[16];
            ctx.gpr[16] += 1u;
            call_here(rt, ctx, 0x0886BC5Cu);
            ctx.gpr[4] = ctx.gpr[2];
            ctx.gpr[5] = 5u;
            if (ctx.gpr[2] != 0u) {
                call_here(rt, ctx, 0x0886A9A0u);
                ctx.gpr[4] = ctx.gpr[2];
                ctx.fpr[12] = ctx.fpr[20];
                if (ctx.gpr[2] != 0u) call_here(rt, ctx, 0x0886F89Cu);
            }
            if (ctx.gpr[17] == ctx.gpr[16]) break;
            ctx.gpr[4] = word(rt, self);
        }
    }
    const u32 held = word(rt, frame.at(4u));
    const u32 block = held - 0xCu;
    ctx.gpr[2] = 0x08D75298u;
    if (block != 0x08D75298u) {
        ctx.gpr[4] = held - 4u;
        ctx.gpr[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08B60804u);
        if (static_cast<s32>(ctx.gpr[2]) <= 0) {
            ctx.gpr[4] = block;
            ctx.gpr[5] = frame.at(0u);
            call_here(rt, ctx, 0x08B93554u);
        }
    }
}
// 0x0888233C (a0 = the object, its floats at +0/+4/+8; a1 = a table, a2 = an index, a3 = a flag): 0x08BA5174 runs on the entry at
// table + 36 * index (argument table + 36 * index + 0x46C). The float at entry + 0x1C0 (of the entry at table + 184 * index) is halved, negated
// when the flag is set, and sent with the floats at +0x458/+0x45C/+0x460 of the row to 0x08B4CA94; 0x08B4BAF8 then turns the stack block into a
// vector, which is added to the object's three floats.
void func_0888233C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4], table = ctx.gpr[5];
    const u32 index = ctx.gpr[6], flag = ctx.gpr[7] & 0xFFu;
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x24u}, {16u, 0x20u}, {19u, 0x2Cu}, {18u, 0x28u}, {22u, 0x38u}, {21u, 0x34u}, {20u, 0x30u}, {31u, 0x3Cu}});
    ctx.gpr[17] = index << 2;
    ctx.gpr[16] = index << 5;
    ctx.gpr[19] = table;
    ctx.gpr[18] = index;
    ctx.gpr[22] = frame.at(0x10u);
    ctx.gpr[21] = self;
    ctx.gpr[20] = flag;
    const u32 entry = (index << 2) + (index << 5) + table;
    ctx.gpr[5] = entry + 0x46Cu;
    ctx.gpr[17] = entry;
    ctx.gpr[4] = self;
    call_here(rt, ctx, 0x08BA5174u);
    u32 row = index << 5;
    row -= index << 3;
    row -= index;
    row <<= 3;
    row += table;
    ctx.gpr[16] = row;
    ctx.gpr[4] = ctx.gpr[22];
    ctx.gpr[1] = 0xBF000000u;
    ctx.fpr[1] = std::bit_cast<float>(ctx.gpr[1]);
    ctx.fpr[0] = float_at(rt, row + 0x1C0u);
    if (flag == 0u) {
        ctx.gpr[1] = 0x3F000000u;
        ctx.fpr[1] = std::bit_cast<float>(ctx.gpr[1]);
    }
    ctx.fpr[0] = psp_mul(ctx.fpr[1], ctx.fpr[0]);
    ctx.fpr[14] = float_at(rt, entry + 0x45Cu);
    ctx.fpr[12] = float_at(rt, entry + 0x458u);
    ctx.fpr[13] = float_at(rt, entry + 0x460u);
    put_float(rt, frame.at(0u), ctx.fpr[0]);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    call_here(rt, ctx, 0x08B4CA94u);
    ctx.gpr[4] = ctx.gpr[22];
    ctx.gpr[5] = frame.at(0u);
    call_here(rt, ctx, 0x08B4BAF8u);
    ctx.fpr[0] = float_at(rt, frame.at(0u));
    ctx.fpr[3] = float_at(rt, self);
    ctx.fpr[1] = float_at(rt, frame.at(4u));
    ctx.fpr[4] = float_at(rt, self + 4u);
    ctx.fpr[2] = float_at(rt, self + 8u);
    ctx.fpr[3] = ctx.fpr[3] + ctx.fpr[0];
    ctx.fpr[0] = float_at(rt, frame.at(8u));
    ctx.fpr[4] = ctx.fpr[4] + ctx.fpr[1];
    ctx.fpr[2] = ctx.fpr[2] + ctx.fpr[0];
    put_float(rt, self, ctx.fpr[3]);
    put_float(rt, self + 8u, ctx.fpr[2]);
    put_float(rt, self + 4u, ctx.fpr[4]);
}
// 0x0892052C (a0 = a holder of an object at +8): the flag byte at 0x08CF2890 is set once (0x08B6441C tests it; 0x08B64494 stores 0x3F860A92 at
// 0x08CF2898). The object's virtual +8 runs twice (a1 = 8, then 16): f22 is 0, +1 times the stored float when the first result is non-zero, and
// -(that float) when the second is. Then f20 = -(stored float) and the virtual +0x10 result is f21 and the virtual +0x14 result is f15; the three
// floats (f21, f20, f22) and f15 are the arguments of the tail call to 0x089202A0.
void func_0892052C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); auto& F = ctx.fpr; put(rt, frame.at(8u), G[18]); G[2] = 0x08CF0000u; G[18] = 0x08CF0000u; put(rt, frame.at(4u), G[17]); G[17] = G[4]; put(rt, frame.at(0u), G[16]); G[16] = 0x08CF2890u; put(rt, frame.at(0xCu), G[31]); put_float(rt, frame.at(0x18u), F[22]); put_float(rt, frame.at(0x14u), F[21]); put_float(rt, frame.at(0x10u), F[20]); G[3] = sext(load8(0x08CF2890u), 8); G[4] = G[16]; if (G[3] == 0u) { call_here(rt, ctx, 0x08B6441Cu); G[4] = G[16]; if (G[2] != 0u) { G[1] = 0x3F860A92u; F[0] = std::bit_cast<float>(G[1]); put_float(rt, 0x08CF2898u, F[0]); call_here(rt, ctx, 0x08B64494u); } } G[4] = word(rt, G[17] + 8u); F[22] = 0.0f; call_here(rt, ctx, 0x089260ECu); G[3] = word(rt, G[2]); G[4] = G[2]; G[16] = G[2]; G[2] = word(rt, G[3] + 8u); G[5] = 8u; call_here(rt, ctx, G[2]); G[5] = 0x10u; G[4] = G[16]; if (G[2] != 0u) F[22] = float_at(rt, 0x08CF2898u); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[4] = G[16]; if (G[2] != 0u) { F[0] = float_at(rt, 0x08CF2898u); F[22] = -F[0]; } G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 0x10u); F[20] = float_at(rt, 0x08CF2898u); call_here(rt, ctx, G[3]); G[3] = word(rt, G[16]); F[21] = F[0]; F[20] = -F[20]; G[2] = word(rt, G[3] + 0x14u); G[4] = G[16]; call_here(rt, ctx, G[2]); F[15] = F[0]; F[12] = F[21]; F[13] = F[20]; F[14] = F[22]; G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); F[22] = float_at(rt, frame.at(0x18u)); F[21] = float_at(rt, frame.at(0x14u)); F[20] = float_at(rt, frame.at(0x10u)); } jump(ctx, 0x089202A0u); } }
// 0x0887EC04 (a0 = the object, a1 = a text): the object's bytes +0x50 and +0x51 start as 1 and 0 (v0 = 1; empty text returns). The text is read as
// words ended by a space, a comma or NUL, each at most 31 bytes: 0x08B7C830 copies the word into sp and 0x08B7B8C4 compares it with the string at
// 0x08CA0398 (equal clears +0x50) and with the string at 0x08CA039C (equal sets +0x51). A NUL ends the text (v0 = 0).
void func_0887EC04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 cursor = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x28u}, {31u, 0x44u}, {30u, 0x40u}, {23u, 0x3Cu}, {22u, 0x38u}, {21u, 0x34u}, {20u, 0x30u}, {19u, 0x2Cu}, {17u, 0x24u}, {16u, 0x20u}});
    ctx.gpr[18] = self;
    ctx.gpr[2] = 1u;
    store8(self + 0x50u, 1u);
    store8(self + 0x51u, 0u);
    if (cursor == 0u) return;
    for (;;) {
        u32 scan = 0u;
        for (;;) {
            const s32 c = static_cast<s32>(static_cast<std::int8_t>(load8(cursor + scan)));
            if (c == 0x20 || c == 0x2C || c == 0) break;
            ++scan;
        }
        const u32 terminator = cursor + scan;
        ctx.gpr[17] = terminator;
        const s32 length = static_cast<s32>(scan);
        if (length > 0) {
            const u32 len = static_cast<u32>(length < 0x1F ? length : 0x1F);
            ctx.gpr[4] = frame.at(0x0u);
            ctx.gpr[5] = cursor;
            ctx.gpr[6] = len;
            call_here(rt, ctx, 0x08B7C830u);
            store8(frame.at(0x0u) + len, 0u);
            ctx.gpr[4] = frame.at(0x0u);
            ctx.gpr[5] = 0x08CA0398u;
            call_here(rt, ctx, 0x08B7B8C4u);
            if (ctx.gpr[2] == 0u) store8(self + 0x50u, 0u);
            ctx.gpr[4] = frame.at(0x0u);
            ctx.gpr[5] = 0x08CA039Cu;
            call_here(rt, ctx, 0x08B7B8C4u);
            if (ctx.gpr[2] == 0u) store8(self + 0x51u, 1u);
        }
        const s32 end = static_cast<s32>(static_cast<std::int8_t>(load8(terminator)));
        ctx.gpr[5] = terminator + 1u;
        ctx.gpr[2] = static_cast<u32>(end);
        if (end == 0) break;
        cursor = terminator + 1u;
    }
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_251
} // namespace gt::game

#define HOT251(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_251::name, gt::ReturnKind::kind)
HOT251(0x08918FB0u, func_08918FB0, Float);
HOT251(0x08A4484Cu, func_08A4484C, Word);
HOT251(0x08AE2714u, func_08AE2714, Word);
// HOT251(0x08B01F0Cu, func_08B01F0C, Word);  // no comparable synthetic case yet
HOT251(0x08C557CCu, func_08C557CC, Word);
HOT251(0x08B32DA0u, func_08B32DA0, Word);
HOT251(0x08B42204u, func_08B42204, Word);
HOT251(0x08C70444u, func_08C70444, Word);
HOT251(0x0881CEF4u, func_0881CEF4, Word);
HOT251(0x088279A4u, func_088279A4, Word);
// HOT251(0x0884AD3Cu, func_0884AD3C, Word);  // no comparable synthetic case yet
HOT251(0x0881E5B0u, func_0881E5B0, Word);
// HOT251(0x0884AE4Cu, func_0884AE4C, Word);  // no comparable synthetic case yet
// HOT251(0x0884AF5Cu, func_0884AF5C, Word);  // no comparable synthetic case yet
HOT251(0x08878B68u, func_08878B68, Word);
HOT251(0x0888233Cu, func_0888233C, Word);
// HOT251(0x0892052Cu, func_0892052C, Word);  // no comparable synthetic case yet
HOT251(0x0887EC04u, func_0887EC04, Word);
