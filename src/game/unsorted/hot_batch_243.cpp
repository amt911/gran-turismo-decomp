// Hot batch 243: sixty-one-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (property getters and setters through temporary handles).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_243 {
namespace {

using namespace gt::game::hot;

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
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

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// 0x089C0538 (a0 = the destination, a1 = the source, a2 = the count, a3 = the holder of the object): with a positive count the holder's
// object (0x08CA5E6C text when null) answers a bool through its slot 0x3C, which goes with the source to 0x089BEE4C into the frame; the
// frame's object gets that bool as its byte at +0x260 (0x08CA5EB4 text when null) and is released by 0x08A5B9EC. Otherwise 0x089BEE4C fills
// the frame and the object's byte at +0x260 (0x08CA5EB4 text when null), as a bool, goes to 0x08A85B1C in the frame's text; that text is copied
// into the destination by 0x08A5BAD8 when different, and both texts are released by 0x08A5B9EC.
void func_089C0538(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); G[17] = G[5]; put(rt, frame.at(0x10u), G[16]); G[16] = G[4]; put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); if (static_cast<std::int32_t>(G[6]) > 0) { G[16] = word(rt, G[7]); if (G[16] == 0u) { G[4] = 0x08CA5E6Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0x3Cu); G[18] = frame.at(8u); call_here(rt, ctx, G[2]); G[5] = G[17]; G[4] = G[18]; G[17] = G[2] != 0u ? 1u : 0u; call_here(rt, ctx, 0x089BEE4Cu); G[16] = word(rt, frame.at(8u)); if (G[16] == 0u) { G[4] = 0x08CA5EB4u; call_here(rt, ctx, 0x08A5BB7Cu); } store8(G[16] + 0x260u, G[17]); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[4] = frame.at(0u); call_here(rt, ctx, 0x089BEE4Cu); G[17] = word(rt, frame.at(0u)); if (G[17] == 0u) { G[4] = 0x08CA5EB4u; call_here(rt, ctx, 0x08A5BB7Cu); } G[5] = load8(G[17] + 0x260u); G[17] = frame.at(4u); G[4] = G[17]; G[5] = G[5] != 0u ? 1u : 0u; call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, frame.at(4u)); if (G[16] != G[17]) { G[4] = G[16]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_089ECE50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { G[2] = 0x08CCFA30u; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x14u), G[17]); G[17] = G[4]; put(rt, frame.at(0x10u), G[16]); G[16] = G[4] + 0x14u; put(rt, frame.at(0x18u), G[18]); put(rt, G[4], G[2]); call_here(rt, ctx, 0x089EC798u); G[6] = frame.at(2u); G[5] = word(rt, G[16] + 4u); G[4] = word(rt, G[17] + 0x14u); call_here(rt, ctx, 0x08C0A850u); G[2] = word(rt, G[17] + 0x14u); G[5] = word(rt, G[16] + 8u); G[6] = 4u; G[4] = G[2]; G[5] -= G[2]; G[5] = sra(G[5], 2); G[5] <<= 2; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BC54u); G[4] = G[17] + 0x10u; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, G[17] + 8u); G[2] = 0x08D70000u; G[18] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[18]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(1u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = word(rt, G[17] + 4u); G[5] = 0xFFFFFFFFu; G[16] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[18] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[17]; call_here(rt, ctx, 0x08B64654u); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// 0x08A08A38 (a0 = the object): stores its vtable (0x08CBC288) and the vtable of the sub-object at +0x38 (0x08CBC4C0), calls 0x089F9B74 on
// the sub-object at +0x10C, passes the word at +0x100 (and +0x104) to 0x08C12060 and, when the word at +0x100 is not null, to 0x08B35254,
// copies the lists at +0xF4 and +0xE8 with 0x08BEEA84 and 0x08A5BC54 (as 0x08BEF6F4 does), then returns 0x0896BC0C(object).
void func_08A08A38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { G[2] = 0x08CBC288u; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[18] = G[4] + 0xE8u; put(rt, frame.at(0x14u), G[17]); G[17] = G[4] + 0xF4u; put(rt, frame.at(0x10u), G[16]); G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CBC4C0u; put(rt, G[16] + 0x38u, G[2]); G[4] += 0x10Cu; call_here(rt, ctx, 0x089F9B74u); G[4] = word(rt, G[16] + 0x100u); G[5] = word(rt, G[16] + 0x104u); G[6] = frame.at(2u); call_here(rt, ctx, 0x08C12060u); G[2] = word(rt, G[16] + 0x100u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B35254u); G[4] = word(rt, G[16] + 0xF4u); G[5] = word(rt, G[17] + 4u); G[6] = frame.at(1u); call_here(rt, ctx, 0x08BEEA84u); G[2] = word(rt, G[16] + 0xF4u); G[5] = word(rt, G[17] + 8u); G[6] = 4u; G[4] = G[2]; G[5] -= G[2]; G[5] = sra(G[5], 2); G[5] <<= 2; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BC54u); G[4] = word(rt, G[16] + 0xE8u); G[5] = word(rt, G[18] + 4u); G[6] = frame.at(0u); call_here(rt, ctx, 0x08BEEA84u); G[2] = word(rt, G[16] + 0xE8u); G[5] = word(rt, G[18] + 8u); G[6] = 4u; G[4] = G[2]; G[5] -= G[2]; G[5] = sra(G[5], 2); G[5] <<= 2; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BC54u); G[4] = G[16]; call_here(rt, ctx, 0x0896BC0Cu); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// 0x08A7531C (a0 = the destination, a1 = a record): builds a text from the record's fields with 0x08AABA8C (appends), 0x08A5D454 (a field's
// text) and 0x08AAB540, then stores it into the destination with 0x08B88F44. The text is released by 0x08B60804 and 0x08B8542C unless it is
// the empty sentinel 0x08D74FD0. Returns the destination.
void func_08A7531C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), G[16]); G[16] = frame.at(4u); put(rt, frame.at(0x18u), G[18]); G[18] = G[4]; G[4] = G[16]; put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x14u), G[17]); G[17] = G[5]; call_here(rt, ctx, 0x08AAB5DCu); G[4] = G[16]; G[5] = 0x08CB0D5Cu; call_here(rt, ctx, 0x08AABA8Cu); G[4] = G[17]; call_here(rt, ctx, 0x08A5D454u); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08AABA8Cu); G[4] = G[2]; G[5] = 0x08CB0D70u; call_here(rt, ctx, 0x08AABA8Cu); G[4] = G[16]; G[5] = 0x08CB0D74u; call_here(rt, ctx, 0x08AABA8Cu); G[3] = word(rt, G[17] + 0x14u); G[4] = G[2]; G[5] = word(rt, G[3] + 4u); call_here(rt, ctx, 0x08AABA8Cu); G[5] = 0x08CB0D78u; G[4] = G[2]; call_here(rt, ctx, 0x08AABA8Cu); G[4] = G[16]; call_here(rt, ctx, 0x08AAB540u); G[5] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08B88F44u); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = G[18]; G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_08BE81A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x70u); put(rt, frame.at(0x68u), G[18]); G[18] = G[4] + 0xA8u; put(rt, frame.at(0x60u), G[16]); G[16] = G[4]; G[4] = frame.at(0u); put(rt, frame.at(0x64u), G[17]); put(rt, frame.at(0x6Cu), G[31]); G[17] = G[5]; call_here(rt, ctx, 0x089D76A8u); G[2] = 0xAAAA0000u; G[4] = word(rt, G[16] + 0xA8u); G[9] = word(rt, G[18] + 4u); G[2] = 0xAAAAAAABu; G[5] = G[17] << 7; G[3] = G[9] - G[4]; G[3] = sra(G[3], 5); { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int32_t>(G[2]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[16] = 0x08CD0000u; G[2] = G[17] << 5; G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); G[5] -= G[2]; G[10] = ctx.lo; G[3] = 0xFFFFFFFFu; G[2] = 0x08CCFF88u; G[8] = G[17] < G[10] ? 1u : 0u; G[5] = G[4] + G[5]; G[6] = G[9]; G[4] = G[18]; G[7] = frame.at(0u); put(rt, frame.at(0u), G[2]); put_float(rt, frame.at(0x40u), ctx.fpr[0]); put(rt, frame.at(0x50u), G[3]); put_float(rt, frame.at(0x2Cu), ctx.fpr[0]); put_float(rt, frame.at(0x28u), ctx.fpr[0]); put_float(rt, frame.at(0x24u), ctx.fpr[0]); put_float(rt, frame.at(0x20u), ctx.fpr[0]); put(rt, frame.at(0x30u), G[3]); put_float(rt, frame.at(0x4Cu), ctx.fpr[0]); put_float(rt, frame.at(0x48u), ctx.fpr[0]); put_float(rt, frame.at(0x44u), ctx.fpr[0]); if (G[8] != 0u) { call_here(rt, ctx, 0x08BE6244u); } else { G[6] = G[17] - G[10]; G[4] = G[18]; G[5] = G[9]; call_here(rt, ctx, 0x08BE7DCCu); } G[2] = 0x08CCFF88u; G[4] = frame.at(0u); put(rt, frame.at(0u), G[2]); call_here(rt, ctx, 0x089D6684u); G[18] = word(rt, frame.at(0x68u)); G[17] = word(rt, frame.at(0x64u)); G[16] = word(rt, frame.at(0x60u)); } } }
void func_08BED6FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { G[9] = word(rt, G[4]); G[2] = 0xAAAAAAABu; G[3] = G[5] - G[9]; G[3] = sra(G[3], 4); { GuestFrame frame(ctx, 0x10u); { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int32_t>(G[2]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } put(rt, frame.at(4u), G[17]); put(rt, frame.at(0u), G[16]); G[17] = ctx.lo; put(rt, frame.at(8u), G[31]); G[8] = word(rt, G[4] + 4u); G[7] = word(rt, G[4] + 8u); G[16] = G[4]; if (G[8] != G[7] && G[5] == G[8]) { G[2] = G[8] + 0x30u; if (G[8] != 0u) { G[2] = word(rt, G[6] + 4u); ctx.fpr[0] = float_at(rt, G[6] + 0xCu); ctx.fpr[1] = float_at(rt, G[6] + 0x10u); G[3] = word(rt, G[6] + 8u); ctx.fpr[2] = float_at(rt, G[6] + 0x14u); ctx.fpr[3] = float_at(rt, G[6] + 0x18u); ctx.fpr[4] = float_at(rt, G[6] + 0x1Cu); put(rt, G[8] + 4u, G[2]); G[2] = 0x08CCDE00u; put(rt, G[8] + 8u, G[3]); put_float(rt, G[8] + 0xCu, ctx.fpr[0]); put_float(rt, G[8] + 0x10u, ctx.fpr[1]); put_float(rt, G[8] + 0x14u, ctx.fpr[2]); put_float(rt, G[8] + 0x18u, ctx.fpr[3]); put_float(rt, G[8] + 0x1Cu, ctx.fpr[4]); put(rt, G[8], G[2]); ctx.fpr[0] = float_at(rt, G[6] + 0x20u); put_float(rt, G[8] + 0x20u, ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[6] + 0x24u); put_float(rt, G[8] + 0x24u, ctx.fpr[1]); ctx.fpr[0] = float_at(rt, G[6] + 0x28u); put_float(rt, G[8] + 0x28u, ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[6] + 0x2Cu); put_float(rt, G[8] + 0x2Cu, ctx.fpr[1]); G[8] = word(rt, G[4] + 4u); G[9] = word(rt, G[4]); G[2] = G[8] + 0x30u; } put(rt, G[16] + 4u, G[2]); } else { call_here(rt, ctx, 0x08BED390u); G[9] = word(rt, G[16]); } G[2] = G[17] << 6; G[3] = G[17] << 4; G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); G[2] -= G[3]; G[2] = G[9] + G[2]; } } }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_243
} // namespace gt::game

#define HOT243(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_243::name, gt::ReturnKind::kind)
// HOT243(0x089C0538u, func_089C0538, Word);  // no comparable synthetic case yet
// HOT243(0x089ECE50u, func_089ECE50, Word);  // no comparable synthetic case yet
// HOT243(0x08A08A38u, func_08A08A38, Word);  // no comparable synthetic case yet
// HOT243(0x08A7531Cu, func_08A7531C, Word);  // no comparable synthetic case yet
// HOT243(0x08BE81A0u, func_08BE81A0, Word);  // no comparable synthetic case yet
// HOT243(0x08BED6FCu, func_08BED6FC, Word);  // no comparable synthetic case yet
