// Hot batch 192: twenty-seven-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_192 {
namespace {

using namespace gt::game::hot;

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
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
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// Under the lock at `lock`: acquire `value` (0x08A5BA08 when set), release the previous holder of `slot` (0x08A5B930) and store it;
// the caller tail-calls the unlock (0x08B3457C). v0 is the previous holder (or its release result).
void replace_holder(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 lock, u32 slot, u32 value) {
    call(rt, ctx, 0x08B344E0u, {lock});
    if (value != 0u) call(rt, ctx, 0x08A5BA08u, {value});
    const u32 old = word(rt, slot);
    ctx.gpr[2] = old;
    if (old != 0u) call(rt, ctx, 0x08A5B930u, {old});
    put(rt, slot, value);
}
// Under the lock at self + 0x2B0: 1 when the object at +0x264 exists and its virtual at `slot` answers non-zero.
void locked_query(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 slot) {
    const u32 self = ctx.gpr[4];
    const u32 lock = self + 0x2B0u;
    call(rt, ctx, 0x08B344E0u, {lock});
    const u32 object = word(rt, self + 0x264u);
    u32 result = 1u;
    if (object == 0u) result = 0u;
    else if (call_indirect(rt, ctx, word(rt, word(rt, object) + slot), {object}) == 0u) result = 0u;
    call(rt, ctx, 0x08B3457Cu, {lock});
    ctx.gpr[2] = result;
}
// Under the lock at a1 + `lock_offset`: read and clear the flag byte at a1 + `flag_offset`; true when it was set.
bool take_flag(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 lock_offset, u32 flag_offset) {
    const u32 object = ctx.gpr[5];
    call(rt, ctx, 0x08B344E0u, {object + lock_offset});
    const u32 flag = rt.memory().load8(object + flag_offset);
    rt.memory().store8(object + flag_offset, 0u);
    call(rt, ctx, 0x08B3457Cu, {object + lock_offset});
    return flag != 0u;
}
// Destructor body: vtable, 0x08B6534C(self, 0), 0x08B653DC(self), the member at +0x68 released unless it is the inline one at +0x24.
void destroy_with_member(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08CDC1B8u);
    call(rt, ctx, 0x08B6534Cu, {self, 0u});
    call(rt, ctx, 0x08B653DCu, {self});
    const u32 member = word(rt, self + 0x68u);
    ctx.gpr[2] = self + 0x24u;
    if (member != self + 0x24u) {
        if (member != 0u) call(rt, ctx, 0x08B61FC0u, {member});
        put(rt, self + 0x68u, 0u);
    }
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

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_0880A048(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CB9C78u; G[17] = G[4] + 0x118u; G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CB9ED0u; put(rt, G[4] + 0x38u, G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x118u); call_here(rt, ctx, G[2]); put(rt, G[17] + 0x4u, 0u); put(rt, G[16] + 0x118u, 0u); } G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08A0298Cu); }
void func_0880AEC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBA3A0u; G[17] = G[4] + 0xE8u; G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CBA5D8u; put(rt, G[4] + 0x38u, G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0xE8u); call_here(rt, ctx, G[2]); put(rt, G[17] + 0x4u, 0u); put(rt, G[16] + 0xE8u, 0u); } G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x0896BC0Cu); }
void func_0880BDC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBA148u; G[17] = G[4] + 0xE8u; G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CBA380u; put(rt, G[4] + 0x38u, G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0xE8u); call_here(rt, ctx, G[2]); put(rt, G[17] + 0x4u, 0u); put(rt, G[16] + 0xE8u, 0u); } G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x0896BC0Cu); }
void func_0897E8DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); G[18] = G[7]; G[17] = G[6]; call_here(rt, ctx, 0x0897E844u); G[4] = 0x08CA3400u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16] + 0xF0u; G[5] = G[17]; G[6] = G[18]; call_here(rt, ctx, 0x089833D0u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08989764(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); G[18] = G[7]; G[17] = G[6]; call_here(rt, ctx, 0x089896CCu); G[4] = 0x08CA39F0u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16] + 0xF0u; G[5] = G[17]; G[6] = G[18]; call_here(rt, ctx, 0x08983A18u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08989824(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); G[18] = G[7]; G[17] = G[6]; call_here(rt, ctx, 0x089896CCu); G[4] = 0x08CA39F0u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16] + 0xF0u; G[5] = G[17]; G[6] = G[18]; call_here(rt, ctx, 0x089833D0u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08BC1170(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; std::uint32_t target = 0u; { GuestFrame frame(ctx, 0x10u); G[3] = word(rt, G[6]); G[16] = G[5]; G[4] = G[3]; G[5] = 0u; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3] + 0xCu); call_here(rt, ctx, G[2]); G[5] = G[2]; } G[2] = word(rt, G[16]); put(rt, G[16], G[5]); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[25] = word(rt, G[2] + 4u); target = G[25]; } } G[16] = s0; if (target != 0u) jump(ctx, target); }
// Replaces the holder at a1 with the value its virtual +0xC returns for the object at *a2 (0 when none). When the old holder is set, its virtual +4 is tail-called with a0 = the old holder.
void func_08BC1240(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; std::uint32_t target = 0u; { GuestFrame frame(ctx, 0x10u); G[3] = word(rt, G[6]); G[16] = G[5]; G[4] = G[3]; G[5] = 0u; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3] + 0xCu); call_here(rt, ctx, G[2]); G[5] = G[2]; } G[2] = word(rt, G[16]); put(rt, G[16], G[5]); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[25] = word(rt, G[2] + 4u); target = G[25]; } } G[16] = s0; if (target != 0u) jump(ctx, target); }
// Locks the word at a0 + 8 (0x08B344E0 / 0x08B3457C), calls 0x088619A8(a0 = word +4 of a0, a1 = record +0x7C, a2 = +0x80, a3 = +0x84, t0 = +0x88 when the byte at +0x19 is set) with the record at *a0, then unlocks. v0 = the call's result.
void func_0885BDA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 8u; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B344E0u); G[3] = word(rt, G[16]); G[2] = load8(G[3] + 0x19u); G[8] = 0u; if (G[2] != 0u) G[8] = word(rt, G[3] + 0x88u); G[4] = word(rt, G[16] + 4u); G[7] = word(rt, G[3] + 0x84u); G[5] = word(rt, G[3] + 0x7Cu); G[6] = word(rt, G[3] + 0x80u); call_here(rt, ctx, 0x088619A8u); G[16] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[16]; } G[16] = s0; G[17] = s1; }
// Calls 0x08890AC0(a0) and then 0x0888F548(a0). v0 is the byte-swapped word at +8 of the first result, plus the word at a0 when the byte-swapped word at +4 of the second result is 0.
void func_08890C5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; call_here(rt, ctx, 0x08890AC0u); G[4] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x0888F548u); G[3] = word(rt, G[2] + 4u); G[3] = __builtin_bswap32(G[3]); G[2] = word(rt, G[16] + 8u); if (G[3] != 0u) put(rt, frame.at(0u), G[2]); else { G[3] = word(rt, G[17]); G[2] = __builtin_bswap32(G[2]); G[2] += G[3]; G[2] = __builtin_bswap32(G[2]); put(rt, frame.at(0u), G[2]); } G[2] = word(rt, frame.at(0u)); G[2] = __builtin_bswap32(G[2]); } G[16] = s0; G[17] = s1; }
// 0x088DC718 (a0 = the object): through 0x088E4AA8 on the object's word +0x640; then the 16-bit field at +0xA of the record at +0x130
// is cleared, or takes the 16-bit field at +0x10 when that call returned non-zero. A non-zero +0x640 is tail-called through
// 0x088E4360 with a1 = 0xB, a2 = 1, a3 = 0; a zero one returns with v0 = 0.
void func_088DC718(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = word(rt, G[4] + 0x640u); call_here(rt, ctx, 0x088E4AA8u); if (G[2] == 0u) { G[2] = word(rt, G[16] + 0x130u); store16(G[2] + 0xAu, 0u); } else { G[3] = word(rt, G[16] + 0x130u); G[2] = load16(G[3] + 0x10u); store16(G[3] + 0xAu, G[2]); } G[2] = word(rt, G[16] + 0x640u); G[5] = 0xBu; G[6] = 1u; G[7] = 0u; G[4] = G[2]; tail = G[2] != 0u; } G[16] = s0; if (tail) jump(ctx, 0x088E4360u); }
// 0x088E0B78 (a0 = the object, a1 = a value kept as is): unless the object's word +0x5D0 is zero and +0x5D4 is zero, the record at
// +0x5E8 is released through 0x08B344E0 and 0x08B3457C. Then the object's +0x5D4 word is the result, tail-called through 0x088F9E38 as a0.
void func_088E0B78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[4] + 0x5E8u; G[16] = G[4]; G[2] = word(rt, G[4] + 0x5D0u); G[4] = G[17]; bool skip = false; if (G[2] != 0u) { G[2] = word(rt, G[16] + 0x5D4u); G[5] = G[18]; skip = G[2] != 0u; } if (!skip) { call_here(rt, ctx, 0x08B344E0u); G[4] = G[17]; call_here(rt, ctx, 0x08B3457Cu); G[2] = word(rt, G[16] + 0x5D4u); G[5] = G[18]; } G[4] = G[2]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x088F9E38u); }
// 0x088E66C0 (a0 = a pointer to the object's part): under the lock at the part's +0xEC (0x08B344E0, released by 0x08B3457C), the
// object's virtual +0x50 is called with -1; a non-zero answer gets its byte +7 set to 1. Then 0x088E511C(self) gives the result,
// returned as 0 or 1 (inverted).
void func_088E66C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = word(rt, G[4]) + 0xECu; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[16]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x50u); G[5] = 0xFFFFFFFFu; call_here(rt, ctx, G[2]); G[3] = G[2]; if (G[2] != 0u) { G[2] = 1u; store8(G[3] + 7u, G[2]); } G[4] = word(rt, G[16]) + 0xECu; call_here(rt, ctx, 0x08B3457Cu); G[4] = G[16]; call_here(rt, ctx, 0x088E511Cu); G[2] = (G[2] ^ 1u) % 0x100u; } G[16] = s0; }
// 0x088EABC8 (a0 = the object, a1 = a value whose low byte is used): virtual +0xA0 of the part at +0x538, called with the byte, decides;
// when it answers zero, virtual +0x38 of the same part is called with a1 = the word +0xA8. A non-zero answer clears the word at +0x560
// and returns 2; otherwise 0.
void func_088EABC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[4] = word(rt, G[4] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xA0u); G[16] = G[5] % 0x100u; call_here(rt, ctx, G[2]); G[6] = G[16]; bool hit = G[2] != 0u; if (!hit) { G[4] = word(rt, G[17] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x38u); G[5] = word(rt, G[17] + 0xA8u); call_here(rt, ctx, G[2]); G[3] = 0u; hit = G[2] != 0u; } if (hit) { put(rt, G[17] + 0x560u, 0u); G[3] = 2u; } G[2] = G[3]; } G[16] = s0; G[17] = s1; }
// 0x088EC13C (a0 = the object): virtual +0xA4 of the object runs first. Then virtual +0x44 of the object's part at +0x538 decides:
// non-zero clears the word at +0x56C and returns 5; zero calls the object's virtual +0x10 and returns 0.
void func_088EC13C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[4]); G[3] = word(rt, G[2] + 0xA4u); G[16] = G[4]; call_here(rt, ctx, G[3]); G[4] = word(rt, G[16] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x44u); call_here(rt, ctx, G[2]); G[4] = G[16]; G[3] = 5u; if (G[2] != 0u) put(rt, G[16] + 0x56Cu, 0u); else { G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 0x10u); call_here(rt, ctx, G[3]); G[3] = 0u; } G[2] = G[3]; } G[16] = s0; }
// 0x089176EC (a0 = the object, a1 = a holder): when the holder's word +4 is a source object, the source's virtual +0x58 fills three
// floats in the frame (a1 = the frame), and the object's three floats (+0, +4, +8) get them. Otherwise the three words are zeroed.
// Returns the object.
void func_089176EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[2] = word(rt, G[5] + 4u); G[5] = frame.at(0u); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 0x58u); call_here(rt, ctx, G[3]); ctx.fpr[1] = float_at(rt, frame.at(4u)); ctx.fpr[2] = float_at(rt, frame.at(8u)); ctx.fpr[0] = float_at(rt, frame.at(0u)); put_float(rt, G[16] + 4u, ctx.fpr[1]); put_float(rt, G[16], ctx.fpr[0]); put_float(rt, G[16] + 8u, ctx.fpr[2]); } else { put(rt, G[16], 0u); put(rt, G[16] + 4u, 0u); put(rt, G[16] + 8u, 0u); } G[2] = G[16]; } G[16] = s0; }
// 0x089C66F4 (a0 = the object, a1 and a2 = values): 0x089C6610 runs on (a1, a2, the frame's words 0 and 4 as out-pointers). With its
// result 0: 0x08A44960(object, 0x08CF6ED8). Otherwise 0x08A44D9C(object, result, the frame's word 4, the frame's byte 0). Returns the object.
void func_089C66F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[7] = frame.at(4u); G[16] = G[4]; G[4] = G[5]; G[5] = G[6]; G[6] = frame.at(0u); call_here(rt, ctx, 0x089C6610u); G[5] = 0x08CF6ED8u; G[4] = G[16]; if (G[2] == 0u) call_here(rt, ctx, 0x08A44960u); else { G[6] = word(rt, frame.at(4u)); G[7] = load8(frame.at(0u)); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08A44D9Cu); } G[2] = G[16]; } G[16] = s0; }
// 0x089C6AB4 (a0 = the object): stores the vtable 0x08CCD338 at the object. The sub-object at +0x240, when set, has its virtual
// (word of its first word, slot 0) called on itself. Then 0x08B22AF0 runs on the part at +0x208 and 0x08978B04 on the object; the
// tail call goes to 0x08A5BC54 with a0 = the object, a1 = 0x4D0, a2 = 4.
void func_089C6AB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CCD338u; G[3] = G[4] + 0x240u; G[5] = G[4] + 0x4D0u; G[16] = G[4]; put(rt, G[4], G[2]); if (G[3] != 0u) { G[4] = G[3]; if (G[3] != G[5]) { G[2] = word(rt, G[16] + 0x240u); G[3] = word(rt, G[2]); call_here(rt, ctx, G[3]); } } G[4] = G[16] + 0x208u; call_here(rt, ctx, 0x08B22AF0u); G[4] = G[16]; call_here(rt, ctx, 0x08978B04u); G[4] = G[16]; G[5] = 0x4D0u; G[6] = 4u; } G[16] = s0; jump(ctx, 0x08A5BC54u); }
// 0x08A9C70C (a0 = the object, a1 = a key): under the object's lock at +0x4C, 0x08C2FA50 looks the key up in the container at
// +0xC; unless it answers the container's own +0x10 node, v0 is that node's +0x14, and 0 otherwise.
void func_08A9C70C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x4Cu; G[17] = G[5]; G[16] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16] + 0xCu; G[5] = G[17]; call_here(rt, ctx, 0x08C2FA50u); G[16] += 0x10u; G[4] = G[18]; G[17] = 0u; if (G[16] != G[2]) G[17] = word(rt, G[2] + 0x14u); call_here(rt, ctx, 0x08B3457Cu); G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08AA5E24 (a0 = the object, a2 / a3 = the low / high words): the eight bytes at sp hold (a3 << 32 | a2), the bit index running
// 0x0 to 0x38 in steps of 8; an index at or above 0x20 takes a3's logical shift instead of the ORed (a3 << 1) term, whose bits the
// byte store drops anyway. Then 0x08AA5D2C(object, sp, 8).
void func_08AA5E24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); G[8] = G[6]; G[9] = G[7]; G[13] = G[4]; G[10] = 0u; G[11] = G[7] << 1; G[12] = 8u; do { G[5] = G[10] << 3; G[4] = ~G[5]; G[4] = G[11] << (G[4] % 32u); G[2] = G[8] >> (G[5] % 32u); G[6] = G[5] % 0x40u / 0x20u * 0x20u; G[2] |= G[4]; G[3] = G[9] >> (G[5] % 32u); G[7] = G[10] + frame.at(0u); if (G[6] != 0u) G[2] = G[3]; G[10] += 1u; store8(G[7], G[2]); } while (G[10] != G[12]); G[5] = frame.at(0u); G[4] = G[13]; G[6] = 8u; call_here(rt, ctx, 0x08AA5D2Cu); } }
// 0x08ACB548 (a0 = the object, a1 = stored at +0x94): the lock at +0x60 is taken, 0x08ACB484 runs on the object, +0x94 takes a1
// and +0x90 is cleared, the object's virtual +0x1C is called, its byte +0x8C is set to 1 and the lock released (tail call
// 0x08B34B24).
void func_08ACB548(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x60u; G[16] = G[4]; G[4] = G[18]; G[17] = G[5]; call_here(rt, ctx, 0x08B34888u); G[4] = G[16]; call_here(rt, ctx, 0x08ACB484u); G[3] = word(rt, G[16]); put(rt, G[16] + 0x94u, G[17]); put(rt, G[16] + 0x90u, 0u); G[2] = word(rt, G[3] + 0x1Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = 1u; store8(G[16] + 0x8Cu, G[3]); G[4] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B34B24u); }
// 0x08AD2108 (a0 = a tree): from the node at a0 + 0x2A4, while the node is non-zero its +0x58 / +0x59 byte pair is rotated left
// by one bit (the byte store drops the bit shifted out of +0x59); a negative signed half at +0xE ends the walk, otherwise the next
// node is a0 + 0x2A4 + 124 * that half + 0xC.
void func_08AD2108(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[9] = G[4] + 0x2A4u; G[3] = sext(load16(G[9] + 6u), 16u); if (static_cast<std::int32_t>(G[3]) < 0) return; G[2] = G[3] << 7; G[3] <<= 2; G[2] -= G[3]; G[2] += G[9]; G[8] = G[2] + 0xCu; while (G[8] != 0u) { G[6] = sext(load16(G[8] + 0xEu), 16u); G[4] = load8(G[8] + 0x59u); G[5] = load8(G[8] + 0x58u); G[3] = G[6] << 7; G[2] = G[6] << 2; G[7] = G[4] % 2u; G[3] -= G[2]; G[4] <<= 1; G[3] += G[9]; G[4] |= G[7]; G[5] <<= 1; store8(G[8] + 0x58u, G[5]); store8(G[8] + 0x59u, G[4]); G[8] = G[3] + 0xCu; if (static_cast<std::int32_t>(G[6]) < 0) break; } }
// 0x08AEC1A4: when the word at 0x08D41AD0 + 0x494 is set, an id at +0x49C that is not negative is handed to 0x08C7A9E0 (and set to
// -1), 0x08B84698 runs, and a non-zero object at +0x4B0 is released by 0x08AD85C8 and cleared.
void func_08AEC1A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = 0x08D41AD0u; G[3] = word(rt, G[16] + 0x494u); if (G[3] != 0u) { G[2] = word(rt, G[16] + 0x49Cu); G[4] = G[2]; if (static_cast<std::int32_t>(G[2]) >= 0) { call_here(rt, ctx, 0x08C7A9E0u); G[3] = 0xFFFFFFFFu; put(rt, G[16] + 0x49Cu, G[3]); } call_here(rt, ctx, 0x08B84698u); G[3] = word(rt, G[16] + 0x4B0u); G[4] = G[3]; if (G[3] != 0u) { call_here(rt, ctx, 0x08AD85C8u); put(rt, G[16] + 0x4B0u, 0u); } } } G[16] = s0; }
// Calls 0x08C7AEE8 when the word at 0x08CE0C84 is not negative, 0x08C7AEF0 on a frame word, 0x08C7AED8 when that call's
// result is not negative and the frame word is not zero; then 0x08B323E4(self + 0x18) and 0x08C7AE40. Sets self + 4 to 0.
void func_08B32460(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; put(rt, G[4] + 4u, 0u); G[3] = word(rt, 0x08CE0C84u); G[4] = G[3]; if (static_cast<std::int32_t>(G[3]) >= 0) call_here(rt, ctx, 0x08C7AEE8u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08C7AEF0u); const bool neg = static_cast<std::int32_t>(G[2]) < 0; G[2] = word(rt, frame.at(0u)); if (!neg && G[2] != 0u) call_here(rt, ctx, 0x08C7AED8u); G[4] = G[16] + 0x18u; call_here(rt, ctx, 0x08B323E4u); call_here(rt, ctx, 0x08C7AE40u); } G[16] = s0; }
// When the flag byte at 0x08D6916C is set: 0x08B324CC(self), 0x08B322A0(self), 0x08B2EE2C(0x08D690FC), 0x08B2EE2C(0x08D69110),
// then a tail jump to 0x08B2EE2C with a0 = 0x08D69124.
void func_08B3252C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[3] = load8(0x08D6916Cu); G[16] = G[4]; if (G[3] != 0u) { call_here(rt, ctx, 0x08B324CCu); G[4] = G[16]; call_here(rt, ctx, 0x08B322A0u); G[4] = 0x08D690FCu; call_here(rt, ctx, 0x08B2EE2Cu); G[4] = 0x08D69110u; call_here(rt, ctx, 0x08B2EE2Cu); G[4] = 0x08D69124u; tail = true; } } G[16] = s0; if (tail) jump(ctx, 0x08B2EE2Cu); }
// Copies 0x20-byte records from a0 up to a1 into the buffer at a2: seven words and the byte at +0x1C each, skipping the
// copy when the destination is null. v0 = the destination after the last record.
void func_08BAC354(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[10] = G[4]; G[11] = G[5]; G[9] = G[6]; if (G[4] != G[5]) for (;;) { if (G[9] != 0u) { G[2] = word(rt, G[10]); G[3] = word(rt, G[10] + 4u); G[4] = word(rt, G[10] + 8u); G[5] = word(rt, G[10] + 0xCu); G[6] = word(rt, G[10] + 0x10u); G[7] = word(rt, G[10] + 0x14u); G[8] = word(rt, G[10] + 0x18u); put(rt, G[9], G[2]); put(rt, G[9] + 4u, G[3]); put(rt, G[9] + 8u, G[4]); put(rt, G[9] + 0xCu, G[5]); put(rt, G[9] + 0x10u, G[6]); put(rt, G[9] + 0x14u, G[7]); put(rt, G[9] + 0x18u, G[8]); G[2] = load8(G[10] + 0x1Cu); store8(G[9] + 0x1Cu, G[2]); } G[10] += 0x20u; if (G[11] == G[10]) { G[9] += 0x20u; break; } G[9] += 0x20u; } G[2] = G[9]; }
// Copies 0x70-byte records from a0 up to a1 (step 0x70) to the block at a2, 16 bytes at a time (loads, then stores), and
// returns the advanced destination in v0. a2 = 0 skips the copy but the source still advances; a0 == a1 copies nothing (v0 = a2).
void func_08C4B0D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[11] = G[5]; G[9] = G[6]; if (G[4] != G[5]) { G[8] = G[4]; for (;;) { if (G[9] != 0u) { G[6] = G[4]; G[7] = G[9]; G[10] = G[4] + 0x70u; do { G[2] = word(rt, G[6]); G[3] = word(rt, G[6] + 4u); G[4] = word(rt, G[6] + 8u); G[5] = word(rt, G[6] + 0xCu); put(rt, G[7], G[2]); G[6] += 0x10u; G[7] += 0x10u; put(rt, G[7] - 0xCu, G[3]); put(rt, G[7] - 8u, G[4]); put(rt, G[7] - 4u, G[5]); } while (G[6] != G[10]); } G[8] += 0x70u; if (G[8] == G[11]) { G[9] += 0x70u; break; } G[9] += 0x70u; G[4] = G[8]; } } G[2] = G[9]; }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_192
} // namespace gt::game

#define HOT192(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_192::name, gt::ReturnKind::kind)
// HOT192(0x0880A048u, func_0880A048, Word);  // no comparable synthetic case yet
// HOT192(0x0880AEC4u, func_0880AEC4, Word);  // no comparable synthetic case yet
// HOT192(0x0880BDC8u, func_0880BDC8, Word);  // no comparable synthetic case yet
// HOT192(0x0897E8DCu, func_0897E8DC, Word);  // no comparable synthetic case yet
// HOT192(0x08989764u, func_08989764, Word);  // no comparable synthetic case yet
// HOT192(0x08989824u, func_08989824, Word);  // no comparable synthetic case yet
// HOT192(0x08BC1170u, func_08BC1170, Word);  // no comparable synthetic case yet
// HOT192(0x08BC1240u, func_08BC1240, Word);  // no comparable synthetic case yet
// HOT192(0x0885BDA8u, func_0885BDA8, Word);  // no comparable synthetic case yet
// HOT192(0x08890C5Cu, func_08890C5C, Word);  // no comparable synthetic case yet
// HOT192(0x088DC718u, func_088DC718, Word);  // no comparable synthetic case yet
// HOT192(0x088E0B78u, func_088E0B78, Word);  // no comparable synthetic case yet
// HOT192(0x088E66C0u, func_088E66C0, Word);  // no comparable synthetic case yet
// HOT192(0x088EABC8u, func_088EABC8, Word);  // no comparable synthetic case yet
// HOT192(0x088EC13Cu, func_088EC13C, Word);  // no comparable synthetic case yet
// HOT192(0x089176ECu, func_089176EC, Word);  // no comparable synthetic case yet
// HOT192(0x089C66F4u, func_089C66F4, Word);  // no comparable synthetic case yet
// HOT192(0x089C6AB4u, func_089C6AB4, Word);  // no comparable synthetic case yet
// HOT192(0x08A9C70Cu, func_08A9C70C, Word);  // no comparable synthetic case yet
// HOT192(0x08AA5E24u, func_08AA5E24, Word);  // no comparable synthetic case yet
// HOT192(0x08ACB548u, func_08ACB548, Word);  // no comparable synthetic case yet
// HOT192(0x08AD2108u, func_08AD2108, Word);  // no comparable synthetic case yet
// HOT192(0x08AEC1A4u, func_08AEC1A4, Word);  // no comparable synthetic case yet
// HOT192(0x08B32460u, func_08B32460, Word);  // no comparable synthetic case yet
// HOT192(0x08B3252Cu, func_08B3252C, Word);  // no comparable synthetic case yet
// HOT192(0x08BAC354u, func_08BAC354, Word);  // no comparable synthetic case yet
// HOT192(0x08C4B0D0u, func_08C4B0D0, Word);  // no comparable synthetic case yet
