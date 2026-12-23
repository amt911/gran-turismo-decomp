// Hot batch 306: eighty-five and eighty-six-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (script bindings and property accessors, number formatting, qualified-name building,
// a sound-bank destructor, a table reset, a list compare and buffer concatenation).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_306 {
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

// 0x08918998 (a0 = object): sets the object's vtable to 0x08CC58E0; when its sub-object (+8) is set, fills the sub-object's vtables and
// function slots, calls 0x08925AE4, 0x08925B48, 0x0891C6B0, 0x0891A724, 0x08925FF8 (x5), 0x0891A344 (x2), 0x0891A5B8, 0x0891A4C4, 0x0891C588,
// 0x0891FDE8 and 0x08B64654 on its parts, and clears +8; then sets the object's vtable to 0x08CC5A98 and clears +0xC.
void func_08918998(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {31u, 0x8u}, {16u, 0x0u}});
    ctx.gpr[17] = object;
    put(rt, object, 0x08CC58E0u);
    const u32 sub = word(rt, object + 0x8u);
    ctx.gpr[16] = sub;
    if (sub != 0) {
        put(rt, sub + 0x2174u, 0x08CC5950u);
        put(rt, sub + 0x216Cu, 0x08CC2760u);
        put(rt, sub + 0x2164u, 0x08CC5978u);
        put(rt, sub + 0x2160u, 0x08CBF428u);
        put(rt, sub + 0x2010u, 0x08CC5990u);
        call_set(rt, ctx, 0x08925AE4u, {sub + 0x2010u});
        call_set(rt, ctx, 0x08925B48u, {sub + 0x1FD4u});
        call_set(rt, ctx, 0x0891C6B0u, {sub + 0x1D30u});
        call_set(rt, ctx, 0x0891A724u, {sub + 0x1B20u});
        put(rt, sub + 0x1920u, 0x08CC5B40u);
        call_set(rt, ctx, 0x08925FF8u, {sub + 0x1920u});
        put(rt, sub + 0x1720u, 0x08CC6020u);
        call_set(rt, ctx, 0x08925FF8u, {sub + 0x1720u});
        put(rt, sub + 0x1520u, 0x08CC59D0u);
        call_set(rt, ctx, 0x08925FF8u, {sub + 0x1520u});
        put(rt, sub + 0x1320u, 0x08CC5A28u);
        call_set(rt, ctx, 0x08925FF8u, {sub + 0x1320u});
        call_set(rt, ctx, 0x0891A344u, {sub + 0xF00u});
        put(rt, sub + 0xD00u, 0x08CC5D18u);
        call_set(rt, ctx, 0x08925FF8u, {sub + 0xD00u});
        call_set(rt, ctx, 0x0891A5B8u, {sub + 0xB00u});
        call_set(rt, ctx, 0x0891A4C4u, {sub + 0x900u});
        call_set(rt, ctx, 0x0891A344u, {sub + 0x4E0u});
        call_set(rt, ctx, 0x0891C588u, {sub + 0x290u});
        call_set(rt, ctx, 0x0891FDE8u, {sub});
        call_set(rt, ctx, 0x08B64654u, {sub});
        put(rt, object + 0x8u, 0u);
    }
    put(rt, object, 0x08CC5A98u);
    put(rt, object + 0x1Cu, 0x08CC5A80u);
    put(rt, object + 0xCu, 0u);
    ctx.gpr[2] = 0x08CC5A98u;
    ctx.gpr[3] = 0x08CC5A80u;
}
// 0x08805D9C (a0 = object): calls 0x08B36018(object, 0, 0x10488), then clears 90 blocks of 10 records (0x18 bytes) at object +0x5550
// and +0x10050 (word triples: 0x0C each), writing -1 and the flag 0x481907FF into them, and fills 102 pairs (-1, flag) at object +0xFD20.
// Returns the flag in v0 and 0x66 in v1.
void func_08805D9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    ctx.gpr[17] = object;
    call_set(rt, ctx, 0x08B36018u, {object, 0u, 0x00010488u});
    const u32 flag = 0x481907FFu;
    u32 cursor = object + 0x10050u;
    u32 record_base = 0u;
    u32 list_base = 0u;
    for (u32 block = 0; block < 0x5Au; ++block) {
        u32 cell = object + list_base;
        u32 row = object + record_base + 0x5550u;
        for (u32 k = 0; k < 10u; ++k) {
            put(rt, cell, 0xFFFFFFFFu);
            put(rt, cell + 0x4u, 0xFFFFFFFFu);
            put(rt, cell + 0x10u, 0u);
            put(rt, cell + 0x14u, 0u);
            put(rt, cell + 0x8u, flag);
            store8(cell + 0xCu, 0xFFu);
            store8(cell + 0xDu, 0xFFu);
            store8(cell + 0xEu, 0xFFu);
            store8(cell + 0xFu, 0xFFu);
            cell += 0x18u;
            put(rt, row - 0xE0u, 0u);
            put(rt, row - 0xDCu, 0u);
            put(rt, row + 0x10u, 0u);
            put(rt, row + 0x14u, 0u);
            put(rt, row - 0xF0u, 0xFFFFFFFFu);
            put(rt, row - 0xECu, 0xFFFFFFFFu);
            put(rt, row - 0xE8u, 0xFFFFFFFFu);
            store8(row - 0xE4u, 0xFFu);
            store8(row - 0xE3u, 0xFFu);
            store8(row - 0xE2u, 0xFFu);
            store8(row - 0xE1u, 0xFFu);
            put(rt, row, 0xFFFFFFFFu);
            put(rt, row + 0x4u, 0xFFFFFFFFu);
            put(rt, row + 0x8u, 0xFFFFFFFFu);
            store8(row + 0xCu, 0xFFu);
            store8(row + 0xDu, 0xFFu);
            store8(row + 0xEu, 0xFFu);
            store8(row + 0xFu, 0xFFu);
            row += 0x18u;
        }
        put(rt, cursor, 4u);
        list_base += 0xF0u;
        record_base += 0x1E0u;
        put(rt, cursor + 0x4u, 0u);
        put(rt, cursor + 0x8u, 0u);
        cursor += 0xCu;
    }
    u32 entry = object + 0xFD20u;
    for (u32 k = 0; k < 0x66u; ++k) {
        put(rt, entry, 0xFFFFFFFFu);
        put(rt, entry + 0x4u, flag);
        entry += 0x8u;
    }
    ctx.gpr[2] = flag;
    ctx.gpr[3] = 0x66u;
}
// 0x089185DC (a0 = object): the same as 0x08918998 (vtable, sub-object part, vtable and +0xC of the object), then the object is passed
// as the argument of the tail call 0x08B64654.
void func_089185DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {31u, 0x8u}, {16u, 0x0u}});
        ctx.gpr[17] = object;
        put(rt, object, 0x08CC58E0u);
        const u32 sub = word(rt, object + 0x8u);
        ctx.gpr[16] = sub;
        if (sub != 0) {
            put(rt, sub + 0x2174u, 0x08CC5950u);
            put(rt, sub + 0x216Cu, 0x08CC2760u);
            put(rt, sub + 0x2164u, 0x08CC5978u);
            put(rt, sub + 0x2160u, 0x08CBF428u);
            put(rt, sub + 0x2010u, 0x08CC5990u);
            call_set(rt, ctx, 0x08925AE4u, {sub + 0x2010u});
            call_set(rt, ctx, 0x08925B48u, {sub + 0x1FD4u});
            call_set(rt, ctx, 0x0891C6B0u, {sub + 0x1D30u});
            call_set(rt, ctx, 0x0891A724u, {sub + 0x1B20u});
            put(rt, sub + 0x1920u, 0x08CC5B40u);
            call_set(rt, ctx, 0x08925FF8u, {sub + 0x1920u});
            put(rt, sub + 0x1720u, 0x08CC6020u);
            call_set(rt, ctx, 0x08925FF8u, {sub + 0x1720u});
            put(rt, sub + 0x1520u, 0x08CC59D0u);
            call_set(rt, ctx, 0x08925FF8u, {sub + 0x1520u});
            put(rt, sub + 0x1320u, 0x08CC5A28u);
            call_set(rt, ctx, 0x08925FF8u, {sub + 0x1320u});
            call_set(rt, ctx, 0x0891A344u, {sub + 0xF00u});
            put(rt, sub + 0xD00u, 0x08CC5D18u);
            call_set(rt, ctx, 0x08925FF8u, {sub + 0xD00u});
            call_set(rt, ctx, 0x0891A5B8u, {sub + 0xB00u});
            call_set(rt, ctx, 0x0891A4C4u, {sub + 0x900u});
            call_set(rt, ctx, 0x0891A344u, {sub + 0x4E0u});
            call_set(rt, ctx, 0x0891C588u, {sub + 0x290u});
            call_set(rt, ctx, 0x0891FDE8u, {sub});
            call_set(rt, ctx, 0x08B64654u, {sub});
            put(rt, object + 0x8u, 0u);
        }
        put(rt, object + 0x1Cu, 0x08CC5A80u);
        put(rt, object, 0x08CC5A98u);
        put(rt, object + 0xCu, 0u);
    }
    tail_call(ctx, 0x08B64654u, {object});
}
void func_08A95220(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x28u), G[22]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x2Cu), G[31]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x14u), G[17]); G[22] = G[5]; G[20] = G[7]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xD8u); G[18] = G[4]; call_here(rt, ctx, G[2]); G[16] = word(rt, G[20]); G[19] = G[2]; if (G[16] == 0u) { G[4] = 0x08CB211Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xD8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[19] + G[2]; G[4] = frame.at(0u); G[21] = G[2]; call_here(rt, ctx, 0x08A951B8u); G[17] = word(rt, frame.at(0u)); if (G[17] == 0u) { G[4] = 0x08CB2180u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[18]); G[5] = word(rt, G[17]); G[4] = G[18]; G[2] = word(rt, G[3] + 0xDCu); G[16] = word(rt, G[5] + 0xE0u); G[5] = 0u; call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = G[17]; G[5] = 0u; G[7] = G[19]; call_here(rt, ctx, G[16]); G[17] = word(rt, frame.at(0u)); if (G[17] == 0u) { G[4] = 0x08CB2180u; call_here(rt, ctx, 0x08A5BB7Cu); } G[2] = word(rt, G[17]); G[16] = word(rt, G[20]); G[18] = word(rt, G[2] + 0xE0u); if (G[16] == 0u) { G[4] = 0x08CB211Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0xDCu); G[5] = 0u; call_here(rt, ctx, G[2]); G[6] = G[2]; G[4] = G[17]; G[5] = G[19]; G[7] = G[21]; call_here(rt, ctx, G[18]); G[5] = word(rt, frame.at(0u)); if (G[22] != frame.at(0u)) { G[4] = G[22]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[22] = word(rt, frame.at(0x28u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[21] = word(rt, frame.at(0x24u)); G[17] = word(rt, frame.at(0x14u)); }  } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_306
} // namespace gt::game

#define HOT306(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_306::name, gt::ReturnKind::kind)
HOT306(0x08918998u, func_08918998, Word);
HOT306(0x08805D9Cu, func_08805D9C, Word);
HOT306(0x089185DCu, func_089185DC, Word);
// HOT306(0x08A95220u, func_08A95220, Word);  // no comparable synthetic case yet
