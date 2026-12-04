// Hot batch 196: thirty-one-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_196 {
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
    if (!(value >= -2147483648.0f && value < 2147483648.0f)) return 0x7FFFFFFF;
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
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The 64-bit total of the virtual `slot` of every object on the list at 0x08D7734C (node: next at +0, object at +4); v0 = low, v1 = high.
void total_over_list(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 slot) {
    GuestFrame frame(ctx, 0x10u);
    u32 low_total = 0u;
    u32 high_total = 0u;
    for (u32 node = word(rt, 0x08D7734Cu); node != 0u;) {
        const u32 object = word(rt, node + 4u);
        const u32 target = word(rt, word(rt, object) + slot);
        const u32 low = call_indirect(rt, ctx, target, {object});
        const u32 high = ctx.gpr[3];
        node = word(rt, node);
        const u32 sum = low_total + low;
        high_total = high_total + high + (sum < low_total ? 1u : 0u);
        low_total = sum;
    }
    ctx.gpr[2] = low_total;
    ctx.gpr[3] = high_total;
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

// Sets the vtable word at self to 0x08CDAE40. The node behind self (link word at +4, less 0xC) is unlinked when it is not the
// list head 0x08D77498: 0x08B60804(link - 4, -1) runs and, when it returns <= 0, 0x08C74884(node, out). Then 0x08B640F4(self)
// and 0x08B64654(self) run.
void func_08B5B3E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = G[4];
    const u32 link = word(rt, self + 4u);
    const u32 node = link - 0xCu;
    put(rt, self, 0x08CDAE40u);
    if (node != 0x08D77498u) {
        G[4] = link - 4u;
        G[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08B60804u);
        if (static_cast<s32>(G[2]) <= 0) {
            G[4] = node;
            G[5] = frame.at(0u);
            call_here(rt, ctx, 0x08C74884u);
        }
    }
    G[4] = self;
    call_here(rt, ctx, 0x08B640F4u);
    G[4] = self;
    call_here(rt, ctx, 0x08B64654u);
}
// Sets the vtable word at self to 0x08CDAEE0. The node behind self (link word at +4, less 0xC) is unlinked when it is not the
// list head 0x08D77498: 0x08B60804(link - 4, -1) runs and, when it returns <= 0, 0x08C74884(node, out). Then 0x08B640F4(self)
// and 0x08B64654(self) run.
void func_08B5E950(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = G[4];
    const u32 link = word(rt, self + 4u);
    const u32 node = link - 0xCu;
    put(rt, self, 0x08CDAEE0u);
    if (node != 0x08D77498u) {
        G[4] = link - 4u;
        G[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08B60804u);
        if (static_cast<s32>(G[2]) <= 0) {
            G[4] = node;
            G[5] = frame.at(0u);
            call_here(rt, ctx, 0x08C74884u);
        }
    }
    G[4] = self;
    call_here(rt, ctx, 0x08B640F4u);
    G[4] = self;
    call_here(rt, ctx, 0x08B64654u);
}
// Sets the vtable word at self to 0x08CDAEC8. The node behind self (link word at +4, less 0xC) is unlinked when it is not the
// list head 0x08D77498: 0x08B60804(link - 4, -1) runs and, when it returns <= 0, 0x08C74884(node, out). Then 0x08B640F4(self)
// and 0x08B64654(self) run.
void func_08B5ED58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = G[4];
    const u32 link = word(rt, self + 4u);
    const u32 node = link - 0xCu;
    put(rt, self, 0x08CDAEC8u);
    if (node != 0x08D77498u) {
        G[4] = link - 4u;
        G[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08B60804u);
        if (static_cast<s32>(G[2]) <= 0) {
            G[4] = node;
            G[5] = frame.at(0u);
            call_here(rt, ctx, 0x08C74884u);
        }
    }
    G[4] = self;
    call_here(rt, ctx, 0x08B640F4u);
    G[4] = self;
    call_here(rt, ctx, 0x08B64654u);
}
// Sets the vtable word at self to 0x08CCD860. The node behind the link word at self+0x18 (less 0xC) is unlinked when it is not
// the list head 0x08D74FD0: 0x08B60804(link - 4, -1) runs and, when it returns <= 0, 0x08B8542C(node, out). Then 0x08A5B9EC(self + 0x14)
// and 0x08A780B0(self) run.
void func_08A709CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = G[4];
    G[5] = 0xFFFFFFFFu;
    const u32 link = word(rt, self + 0x18u);
    const u32 node = link - 0xCu;
    put(rt, self, 0x08CCD860u);
    if (node != 0x08D74FD0u) {
        G[4] = link - 4u;
        call_here(rt, ctx, 0x08B60804u);
        G[4] = node;
        G[5] = frame.at(0u);
        if (static_cast<s32>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    G[4] = self + 0x14u;
    call_here(rt, ctx, 0x08A5B9ECu);
    G[4] = self;
    call_here(rt, ctx, 0x08A780B0u);
}
// Sets the vtable word at self to 0x08CCD860. The node behind the link word at self+0x18 (less 0xC) is unlinked when it is not
// the list head 0x08D74FD0: 0x08B60804(link - 4, -1) runs and, when it returns <= 0, 0x08B8542C(node, out). Then 0x08A5B9EC(self + 0x14)
// and 0x08A780B0(self) run.
void func_08A70A48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CCD860u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x18u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x08A780B0u); } G[16] = s0; G[17] = s1; }
// Sets the vtable word at self to 0x08CD4A58. The node behind the link word at self+0x24 (less 0xC) is unlinked when it is not
// the list head 0x08D74FD0: 0x08B60804(link - 4, -1) runs and, when it returns <= 0, 0x08B8542C(node, out). Then 0x08B1E9F0(self + 0x14)
// and 0x08A780B0(self) run.
void func_08AB4724(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CD4A58u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x24u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08B1E9F0u); G[4] = G[16]; call_here(rt, ctx, 0x08A780B0u); } G[16] = s0; G[17] = s1; }
// Copies a1 = count 12-byte records from the source a2 to the records at a0 (+12 each): for each record that is not null, calls
// 0x08A6972C(record, source), stores source+4 at record+4 and calls 0x08A76ABC(record+8, source+8).
void func_08C2C2F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 count = G[5];
    const u32 source = G[6];
    if (count != 0u) {
        u32 record = G[4];
        u32 index = 0u;
        do {
            ++index;
            if (record != 0u) {
                G[4] = record;
                G[5] = source;
                call_here(rt, ctx, 0x08A6972Cu);
                const u32 value = word(rt, source + 4u);
                G[4] = record + 8u;
                G[5] = source + 8u;
                put(rt, record + 4u, value);
                call_here(rt, ctx, 0x08A76ABCu);
            }
            record += 0xCu;
        } while (count != index);
    }
}
// Copies a1 = count 12-byte records from the source a2 to the records at a0 (+12 each): for each record that is not null, calls
// 0x08A6972C(record, source), stores source+4 at record+4 and calls 0x08A76ABC(record+8, source+8).
void func_08C2C3F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 count = G[5];
    const u32 source = G[6];
    if (count != 0u) {
        u32 record = G[4];
        u32 index = 0u;
        do {
            ++index;
            if (record != 0u) {
                G[4] = record;
                G[5] = source;
                call_here(rt, ctx, 0x08A6972Cu);
                const u32 value = word(rt, source + 4u);
                G[4] = record + 8u;
                G[5] = source + 8u;
                put(rt, record + 4u, value);
                call_here(rt, ctx, 0x08A76ABCu);
            }
            record += 0xCu;
        } while (count != index);
    }
}
// Walks the list from a1 (next at +8, child at +0xC): for each node, recurses into its child with a0 = self, then calls
// 0x08A5B9EC(node + 0x14), 0x08A69D68(node + 0x10) and 0x08A5BC54(node, 0x18, 4). The next node is read before 0x08A5B9EC.
void func_08BFEDA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = G[4];
    u32 node = G[5];
    while (node != 0u) {
        G[4] = self;
        G[5] = word(rt, node + 0xCu);
        call_here(rt, ctx, 0x08BFEDA4u);
        G[4] = node + 0x14u;
        const u32 next = word(rt, node + 8u);
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = node + 0x10u;
        call_here(rt, ctx, 0x08A69D68u);
        G[4] = node;
        G[5] = 0x18u;
        G[6] = 4u;
        call_here(rt, ctx, 0x08A5BC54u);
        node = next;
    }
}
// Walks the list from a1 (next at +8, child at +0xC): for each node, recurses into its child with a0 = self, then calls
// 0x08A5B9EC(node + 0x14), 0x08A69D68(node + 0x10) and 0x08A5BC54(node, 0x18, 4). The next node is read before 0x08A5B9EC.
void func_08C2AE10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = G[4];
    u32 node = G[5];
    while (node != 0u) {
        G[4] = self;
        G[5] = word(rt, node + 0xCu);
        call_here(rt, ctx, 0x08C2AE10u);
        G[4] = node + 0x14u;
        const u32 next = word(rt, node + 8u);
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = node + 0x10u;
        call_here(rt, ctx, 0x08A69D68u);
        G[4] = node;
        G[5] = 0x18u;
        G[6] = 4u;
        call_here(rt, ctx, 0x08A5BC54u);
        node = next;
    }
}
// Drops one count on the object at a1 (count at +4; the new count is v0 and v1 = -1 when it does not reach -1). At -1 the node behind
// the link word (less 0xC) is unlinked when it is not the list head 0x08D77498: 0x08B60804(link - 4, -1) and, when that returns <= 0,
// 0x08C74884(node, out). Then 0x08B64654(object) runs.
void func_08BBD8CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = G[5];
    const u32 refs = word(rt, self + 4u) - 1u;
    put(rt, self + 4u, refs);
    if (refs != 0xFFFFFFFFu) {
        G[2] = refs;
        G[3] = 0xFFFFFFFFu;
        return;
    }
    const u32 link = word(rt, self);
    const u32 node = link - 0xCu;
    G[5] = 0xFFFFFFFFu;
    if (node != 0x08D77498u) {
        G[4] = link - 4u;
        call_here(rt, ctx, 0x08B60804u);
        G[4] = node;
        G[5] = frame.at(0u);
        if (static_cast<s32>(G[2]) <= 0) call_here(rt, ctx, 0x08C74884u);
    }
    G[4] = self;
    call_here(rt, ctx, 0x08B64654u);
}
// Drops one count on the object at a1 (count at +4; the new count is v0 and v1 = -1 when it does not reach -1). At -1 the node behind
// the link word (less 0xC) is unlinked when it is not the list head 0x08D75298: 0x08B60804(link - 4, -1) and, when that returns <= 0,
// 0x08B93554(node, out). Then 0x08B64654(object) runs.
void func_08BBEB68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = G[5];
    const u32 refs = word(rt, self + 4u) - 1u;
    put(rt, self + 4u, refs);
    if (refs != 0xFFFFFFFFu) {
        G[2] = refs;
        G[3] = 0xFFFFFFFFu;
        return;
    }
    const u32 link = word(rt, self);
    const u32 node = link - 0xCu;
    G[5] = 0xFFFFFFFFu;
    if (node != 0x08D75298u) {
        G[4] = link - 4u;
        call_here(rt, ctx, 0x08B60804u);
        G[4] = node;
        G[5] = frame.at(0u);
        if (static_cast<s32>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u);
    }
    G[4] = self;
    call_here(rt, ctx, 0x08B64654u);
}
// Calls the slot +0x4C method of the object at *a1 (a null object first runs 0x08A5BB7C(0x08C97BA4)) with a0 = object, then tail-jumps to
// word(*self + 0x88) with a0 = self, a1 = the method's result and a2 kept.
void func_08B85948(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[6]; G[17] = G[4]; G[2] = word(rt, G[4]); G[16] = word(rt, G[5]); G[4] = 0x08C97BA4u; G[19] = word(rt, G[2] + 0x88u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[17]; G[6] = G[18]; G[25] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, G[25]); }
// Calls the slot +0x4C method of the object at *a1 (a null object first runs 0x08A5BB7C(0x08C98D34)) with a0 = object, then tail-jumps to
// word(*self + 0x88) with a0 = self, a1 = the method's result and a2 kept.
void func_08B89BB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[6]; G[17] = G[4]; G[2] = word(rt, G[4]); G[16] = word(rt, G[5]); G[4] = 0x08C98D34u; G[19] = word(rt, G[2] + 0x88u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[17]; G[6] = G[18]; G[25] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, G[25]); }
// Puts the byte a0 into the stream at a1 (buffer at +0, room at +8, limit at +0x18). When room - 1 >= 0 the byte is stored, the buffer
// advances and the byte is returned. Below the limit 0x08B80324 is tail-called. Otherwise the byte is stored, and that byte
// is compared with 0xA: equal tail-calls 0x08B80324 with a0 = 0xA, else the byte is returned and the buffer advances.
void func_08B7878C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 ch = G[4];
    const u32 stream = G[5];
    const u32 room = word(rt, stream + 8u) - 1u;
    put(rt, stream + 8u, room);
    G[7] = ch;
    if (static_cast<s32>(room) >= 0) {
        const u32 cursor = word(rt, stream);
        store8(cursor, ch);
        const u32 byte = load8(cursor);
        put(rt, stream, cursor + 1u);
        G[2] = byte;
        G[3] = cursor;
        G[7] = byte;
        return;
    }
    const u32 limit = word(rt, stream + 0x18u);
    if (static_cast<s32>(room) < static_cast<s32>(limit)) {
        G[2] = 1u;
        G[3] = room;
        jump(ctx, 0x08B80324u);
        return;
    }
    store8(word(rt, stream), ch);
    G[4] = 0xAu;
    const u32 cursor = word(rt, stream);
    const u32 byte = load8(cursor);
    G[3] = byte;
    G[7] = byte;
    G[2] = 0xAu;
    if (byte == 0xAu) {
        jump(ctx, 0x08B80324u);
        return;
    }
    put(rt, stream, cursor + 1u);
    G[2] = byte;
}
// Puts the byte a0 into the stream at a1 (buffer at +0, room at +8, limit at +0x18). When room - 1 >= 0 the byte is stored, the buffer
// advances and the byte is returned. Below the limit 0x08B80324 is tail-called. Otherwise the byte is stored, and that byte
// is compared with 0xA: equal tail-calls 0x08B80324 with a0 = 0xA, else the byte is returned and the buffer advances.
void func_08B7A340(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 ch = G[4];
    const u32 stream = G[5];
    const u32 room = word(rt, stream + 8u) - 1u;
    put(rt, stream + 8u, room);
    G[7] = ch;
    if (static_cast<s32>(room) >= 0) {
        const u32 cursor = word(rt, stream);
        store8(cursor, ch);
        const u32 byte = load8(cursor);
        put(rt, stream, cursor + 1u);
        G[2] = byte;
        G[3] = cursor;
        G[7] = byte;
        return;
    }
    const u32 limit = word(rt, stream + 0x18u);
    if (static_cast<s32>(room) < static_cast<s32>(limit)) {
        G[2] = 1u;
        G[3] = room;
        jump(ctx, 0x08B80324u);
        return;
    }
    store8(word(rt, stream), ch);
    G[4] = 0xAu;
    const u32 cursor = word(rt, stream);
    const u32 byte = load8(cursor);
    G[3] = byte;
    G[7] = byte;
    G[2] = 0xAu;
    if (byte == 0xAu) {
        jump(ctx, 0x08B80324u);
        return;
    }
    put(rt, stream, cursor + 1u);
    G[2] = byte;
}
// Calls 0x08B0E0CC(temp, a1) and 0x08B0EA48(temp, a0), temp = the 0x110-byte frame at sp; the object it gives is kept (none: 0). The byte
// a1 & 0xFF picks the kind word stored at object+0x7C: 8 when it is 0, else 9. With an object, 0x08B0DE3C(object)
// runs, then 0x08B0EA58(object) with the word at +0xA8 read first; that word is the result (0x15 without an object). Last, 0x08B0DDF0(temp).
void func_08B0F06C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x110u);
    const u32 source = G[4];
    const u32 flag = G[5] % 0x100u;
    G[4] = frame.at(0u);
    call_here(rt, ctx, 0x08B0E0CCu);
    G[4] = frame.at(0u);
    G[5] = source;
    call_here(rt, ctx, 0x08B0EA48u);
    const u32 object = G[2];
    const u32 kind = flag == 0u ? 8u : 9u;
    u32 result = 0x15u;
    G[4] = object;
    if (object != 0u) {
        put(rt, object + 0x7Cu, kind);
        call_here(rt, ctx, 0x08B0DE3Cu);
        G[4] = object;
        result = word(rt, object + 0xA8u);
        call_here(rt, ctx, 0x08B0EA58u);
    }
    G[4] = frame.at(0u);
    call_here(rt, ctx, 0x08B0DDF0u);
    G[2] = result;
}
// Calls 0x08B0E0CC(temp, a1) and 0x08B0EA48(temp, a0), temp = the 0x110-byte frame at sp; the object it gives is kept (none: 0). The byte
// a1 & 0xFF picks the kind word stored at object+0x7C: 0xA when it is 0, else 0xB. With an object, 0x08B0DE3C(object)
// runs, then 0x08B0EA58(object) with the word at +0xA8 read first; that word is the result (0x15 without an object). Last, 0x08B0DDF0(temp).
// Fills a 0x110-byte frame: 0x08B0E0CC(frame, a1 & 0xFF), then obj = 0x08B0EA48(frame, self). When obj is set it stores the kind
// (0x0A if a1 & 0xFF is 0, else 0x0B) at obj+0x7C, calls 0x08B0DE3C(obj), reads obj+0xA8 and calls 0x08B0EA58(obj). Then
// 0x08B0DDF0(frame). Returns the word read from obj+0xA8, or 0x15 when obj is null.
void func_08B0F0E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x110u); G[16] = G[4]; G[4] = frame.at(0u); G[17] = G[5] % 0x100u; call_here(rt, ctx, 0x08B0E0CCu); G[4] = frame.at(0u); G[5] = G[16]; call_here(rt, ctx, 0x08B0EA48u); G[16] = G[2]; G[3] = 0xBu; G[2] = 0xAu; if (G[17] == 0u) G[3] = G[2]; G[4] = G[16]; G[17] = 0x15u; if (G[16] != 0u) { put(rt, G[16] + 0x7Cu, G[3]); call_here(rt, ctx, 0x08B0DE3Cu); G[4] = G[16]; G[17] = word(rt, G[16] + 0xA8u); call_here(rt, ctx, 0x08B0EA58u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08B0DDF0u); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
void func_08B0D580(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    total_over_list(rt, ctx, 0x48u);
}
void func_08B0D5FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    total_over_list(rt, ctx, 0x4Cu);
}
// Calls 0x088057CC, 0x08805B1C and then, in order, 0x08805774, 0x08805B88, 0x08805B90, 0x08AC2BD8, 0x088057A8, 0x08805578, 0x088057F8
// and 0x08ABCE2C, all with the entry's a0 and a1 (no register is set between them); tail-jumps to 0x08AC4398.
void func_088056F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x088057CCu); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08805B1Cu); for (std::uint32_t fn : {0x08805774u, 0x08805B88u, 0x08805B90u, 0x08AC2BD8u, 0x088057A8u, 0x08805578u, 0x088057F8u, 0x08ABCE2Cu}) call_here(rt, ctx, fn); } G[16] = s0; G[17] = s1; jump(ctx, 0x08AC4398u); }
// Sets the vtable word at self to 0x08CBA3A0 and the word at +0x38 to 0x08CBA5D8. The object at self+0xEC, when there is one, gets its
// slot-0 method called with a0 = object and a1 = the word at self+0xE8, and both words are cleared. Then 0x0896BC0C(self) runs and the
// tail call 0x08A5BC54(self, 0xF0, 4) is made.
void func_0880AF30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBA3A0u; G[17] = G[4] + 0xE8u; G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CBA5D8u; put(rt, G[4] + 0x38u, G[2]); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0xE8u); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0xE8u, 0u); } G[4] = G[16]; call_here(rt, ctx, 0x0896BC0Cu); G[4] = G[16]; G[5] = 0xF0u; G[6] = 4u; } G[16] = s0; G[17] = s1; jump(ctx, 0x08A5BC54u); }
// Sets the flag byte at +0x3FDB of the object behind *a0, calls 08860080 on that object (a1 = a3 & 0xFF), then calls 088D7DFC on the
// object's +0x5AC table (a2 = a2 & 0xFF, a3 = *a0 + 0x3E7C) and clears the flag again.
void func_08860500(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[2] = 1u; G[19] = G[5]; G[5] = G[7] % 0x100u; G[18] = G[6] % 0x100u; G[17] = G[4]; G[3] = word(rt, G[4]); store8(G[3] + 0x3FDBu, G[2]); G[4] = word(rt, G[4]); G[16] = word(rt, G[3] + 0x5ACu); call_here(rt, ctx, 0x08860080u); G[7] = word(rt, G[17]); G[4] = G[16]; G[5] = G[19]; G[6] = G[18]; G[7] += 0x3E7Cu; call_here(rt, ctx, 0x088D7DFCu); G[3] = word(rt, G[17]); store8(G[3] + 0x3FDBu, 0u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Calls 08B4E648 on the field at +0x130 of the object in a0 (a1 is the owner). When bit 1 of the word at +0x100 is set, calls 0886CBE8
// with (owner, field, word at +0x104); a nonzero result tail-calls 08B507B8 on the field. Otherwise v0 is 0.
void func_088723F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t self = G[4];
        const std::uint32_t owner = G[5];
        const std::uint32_t field = self + 0x130u;
        G[17] = self;
        G[16] = owner;
        G[18] = field;
        G[4] = field;
        call_here(rt, ctx, 0x08B4E648u);
        const std::uint32_t flag = (word(rt, self + 0x100u) >> 1) & 1u;
        G[2] = flag;
        if (flag != 0u) {
            G[4] = owner;
            G[5] = field;
            G[6] = word(rt, self + 0x104u);
            call_here(rt, ctx, 0x0886CBE8u);
            tail = G[2] != 0u;
            if (tail) G[4] = field;
        }
    }
    G[16] = s0; G[17] = s1; G[18] = s2;
    if (tail) jump(ctx, 0x08B507B8u);
}
// Calls the virtual slot +0xC of *a1 with a0 = the frame's local at +0x40, calls 08B4E734 on a0 + 0x80 with (a0 = a0 + 0x80, a1 = the local),
// calls the virtual slot +0x8 of *a1 with a0 = frame+0 and a1 = a1, calls 08B4E734 on a0 + 0xC0 with a1 = frame+0, and sets the byte +0x74 of a0 to 1. Returns v0 = 1.
void func_08872834(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18];
    {
        GuestFrame frame(ctx, 0x90u);
        const std::uint32_t self = G[4];
        const std::uint32_t arg = G[5];
        const std::uint32_t local = frame.at(0x40u);
        G[18] = self;
        G[17] = local;
        G[16] = arg;
        G[4] = local;
        call_here(rt, ctx, word(rt, word(rt, arg) + 0xCu));
        G[4] = self + 0x80u;
        G[5] = local;
        call_here(rt, ctx, 0x08B4E734u);
        G[5] = G[16];
        G[4] = frame.at(0u);
        call_here(rt, ctx, word(rt, word(rt, G[16]) + 8u));
        G[4] = self + 0xC0u;
        G[5] = frame.at(0u);
        call_here(rt, ctx, 0x08B4E734u);
        G[2] = 1u;
        store8(self + 0x74u, G[2]);
    }
    G[16] = s0; G[17] = s1; G[18] = s2;
}
// For a1 pointing at a nonzero byte: calls 0886C798 on a frame slot with a1 = *a0, then 08876850 on the slot's value (a0 = a0), then
// unless the slot value minus 0xC equals 0x08D75298, calls 08B60804 on the slot minus 4 with a1 = -1 and, when its result is not positive,
// 08B93554 on the same object with a1 = the frame's base.
void func_08879D98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    {
        GuestFrame frame(ctx, 0x20u);
        const std::uint32_t self = G[4];
        const std::uint32_t arg = G[5];
        G[16] = self;
        G[6] = arg;
        G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(load8(arg))));
        if (G[2] != 0u) {
            G[4] = frame.at(4u);
            G[5] = word(rt, self);
            call_here(rt, ctx, 0x0886C798u);
            G[5] = word(rt, frame.at(4u));
            G[4] = self;
            call_here(rt, ctx, 0x08876850u);
            const std::uint32_t slot = word(rt, frame.at(4u));
            G[16] = slot - 0xCu;
            G[5] = 0xFFFFFFFFu;
            G[4] = slot - 4u;
            if (G[16] != 0x08D75298u) {
                call_here(rt, ctx, 0x08B60804u);
                if (static_cast<std::int32_t>(G[2]) <= 0) {
                    G[4] = G[16];
                    G[5] = frame.at(0u);
                    call_here(rt, ctx, 0x08B93554u);
                }
            }
        }
    }
    G[16] = s0;
}
// Runs 08B9AB4C on frame+4, 08B9A958 on a0+0x10 with frame+4, 08B8ED98 on frame+0x10, then 08B8FE44 on (word frame+4, word frame+8,
// frame+0). A nonzero word frame+4 goes to 08B35254. Finally 0896275C runs on a0 and the words +0x30 and +0x2C of a0 are cleared.
void func_0887B060(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[16] = frame.at(4u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08B9AB4Cu); G[5] = G[16]; G[4] = G[17] + 0x10u; call_here(rt, ctx, 0x08B9A958u); G[4] = frame.at(0x10u); call_here(rt, ctx, 0x08B8ED98u); G[4] = word(rt, frame.at(4u)); G[5] = word(rt, frame.at(8u)); G[6] = frame.at(0u); call_here(rt, ctx, 0x08B8FE44u); G[2] = word(rt, frame.at(4u)); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B35254u); G[4] = G[17]; call_here(rt, ctx, 0x0896275Cu); put(rt, G[17] + 0x30u, 0u); put(rt, G[17] + 0x2Cu, 0u); } G[16] = s0; G[17] = s1; }
// Calls 0886B120 (then 0886BAEC) on a1 while bit 2 of the word at +0x16EC of a0 is set; both must return 0, and then the bit is cleared.
// Returns v0 = 1 when the word at +0x16F0 is not negative, 0 when a call blocked.
void func_088819D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17];
    std::uint32_t result = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t self = G[4];
        const std::uint32_t arg = G[5];
        G[16] = self;
        G[17] = arg;
        bool blocked = false;
        if (((word(rt, self + 0x16ECu) >> 2) & 1u) != 0u) {
            G[4] = arg;
            call_here(rt, ctx, 0x0886B120u);
            if (G[2] != 0u) {
                blocked = true;
            } else {
                G[4] = arg;
                call_here(rt, ctx, 0x0886BAECu);
                if (G[2] != 0u) blocked = true;
                else put(rt, self + 0x16ECu, word(rt, self + 0x16ECu) & ~(1u << 2));
            }
        }
        if (!blocked) result = (static_cast<std::int32_t>(word(rt, self + 0x16F0u)) >= 0) ? 1u : 0u;
    }
    G[2] = result;
    G[16] = s0; G[17] = s1;
}
// The 16-byte record at a1 gets the four words at +0x30..+0x3C of the object returned by the virtual call (slot +0x34 of *(a0 + 0x48)) with
// the table entry a2 (a signed half-word at a0 + 0x7C + 2 * a2) as argument, when 0 <= a2 < the half-word at a0 + 0x7A. Returns v0 = 1 if it
// filled the record, 0 otherwise.
void func_088854DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = G[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        const u32 record = G[5];
        const s32 index = static_cast<s32>(G[6]);
        G[7] = 0u;
        G[16] = record;
        if (index >= 0 && index < static_cast<s32>(signed_half(rt, self + 0x7Au))) {
            const u32 object = word(rt, self + 0x48u);
            G[4] = object;
            G[5] = signed_half(rt, self + 0x7Cu + (static_cast<u32>(index) << 1));
            call_indirect(rt, ctx, word(rt, word(rt, object) + 0x34u), {});
            const u32 source = G[2];
            put(rt, record, word(rt, source + 0x30u));
            put(rt, record + 4u, word(rt, source + 0x34u));
            put(rt, record + 8u, word(rt, source + 0x38u));
            put(rt, record + 0xCu, word(rt, source + 0x3Cu));
            G[7] = 1u;
        }
        G[2] = G[7];
    }
    G[16] = saved_s0;
}
// Calls the virtual slot +0x24 of the object in a1 with a0 = a1 (s1 and s2 are the words at +4 and +8 of a0). When both are nonzero and
// the result is nonzero, tail-calls 0888619C with a0 = the word at +0xC of a0, a1 = the result, a2 = s2 and a3 = s1.
void func_0888654C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t self = G[4];
        const std::uint32_t arg = G[5];
        G[16] = self;
        G[18] = word(rt, self + 8u);
        G[17] = word(rt, self + 4u);
        const std::uint32_t target = word(rt, word(rt, arg) + 0x24u);
        G[4] = arg;
        call_here(rt, ctx, target);
        if (G[18] != 0u && G[17] != 0u) {
            G[5] = G[2];
            G[6] = G[18];
            G[7] = G[17];
            if (G[2] != 0u) {
                G[4] = word(rt, self + 0xCu);
                tail = true;
            }
        }
    }
    G[16] = s0; G[17] = s1; G[18] = s2;
    if (tail) jump(ctx, 0x0888619Cu);
}
// When the function pointer at +0x2C of a0 is set, calls it with a0 = a1, a1 = a2 and a2 = the word at +0x30. Then calls 088936A4 with
// a0 = the word at +0x18 of a0, a1 = the frame's first slot (which holds 0x1D, with a1, a2, a3 of the entry in the next three words).
// Runs the optional hook at self+0x2C (when set: a0 = a1, a1 = a2, a2 = self+0x30), then 0x088936A4(self+0x18, frame, ...)
// with the frame words {0x1D, a1, a2, a3} at sp+0, +8, +0xC, +0x10 (a2 as the hook left it).
void func_0888C03C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0xC0u); G[19] = G[7]; G[18] = G[5]; G[17] = G[6]; G[16] = G[4]; G[2] = word(rt, G[4] + 0x2Cu); G[4] = G[5]; G[5] = G[6]; if (G[2] != 0u) { G[6] = word(rt, G[16] + 0x30u); call_here(rt, ctx, G[2]); } G[4] = word(rt, G[16] + 0x18u); G[5] = frame.at(0u); G[2] = 0x1Du; put(rt, frame.at(8u), G[18]); put(rt, frame.at(0xCu), G[17]); put(rt, frame.at(0x10u), G[19]); put(rt, frame.at(0u), G[2]); call_here(rt, ctx, 0x088936A4u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Initialises the object at a0 from a1: stores a1 and a2 in its first words, clears the sub-objects, calls 0892B440 on the object at +0x1C
// and on that object's +0x20, sets the pointers at +0x28 and +0x2C of a0 to a1 + 0x20 and clears the flag bytes. Returns v0 = a0 + 0x28.
void func_08895B80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18];
    std::uint32_t slot = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t self = G[4];
        const std::uint32_t arg = G[5];
        const std::uint32_t sub = arg + 0x20u;
        const std::uint32_t obj = word(rt, self + 0x1Cu);
        G[16] = self;
        G[17] = sub;
        G[18] = obj;
        put(rt, self + 4u, G[6]);
        put(rt, self, arg);
        put(rt, self + 8u, 0u);
        put(rt, self + 0xCu, 0u);
        G[4] = obj;
        call_here(rt, ctx, 0x0892B440u);
        G[4] = obj + 0x20u;
        call_here(rt, ctx, 0x0892B440u);
        put(rt, obj + 0x40u, 0u);
        put(rt, self + 0x24u, 0u);
        store8(self + 0x18u, 0u);
        put(rt, self + 0x28u, sub);
        slot = self + 0x28u;
        put(rt, slot + 4u, sub);
        put(rt, slot + 0xCu, 0u);
        store8(slot + 8u, 0u);
    }
    G[2] = slot;
    G[16] = s0; G[17] = s1; G[18] = s2;
}
// Calls 088F8D58 on the word at +0xC of a0; with its result p (the object) it calls the virtual slot at +0x78 with a0 = p, a1 = frame+4 and a2 =
// frame+0. When that is nonzero, calls 089518F4 (a0 = a2, a1 = the word at frame+4) and 08951904 (a0 = a2, a1 = the byte at frame+0). Returns v0 = that result or 0.
void func_0889947C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = G[16];
    const u32 saved_s1 = G[17];
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        G[17] = G[6];
        G[4] = word(rt, G[4] + 0xCu);
        call_here(rt, ctx, 0x088F8D58u);
        const u32 object = G[2];
        G[4] = object;
        G[5] = frame.at(4u);
        G[6] = frame.at(0u);
        if (object != 0u) {
            call_indirect(rt, ctx, word(rt, word(rt, object) + 0x78u), {});
            result = G[2];
            G[16] = result;
            if (result != 0u) {
                G[4] = G[17];
                G[5] = word(rt, frame.at(4u));
                call_here(rt, ctx, 0x089518F4u);
                G[4] = G[17];
                G[5] = load8(frame.at(0u));
                call_here(rt, ctx, 0x08951904u);
            }
        }
    }
    G[2] = result;
    G[3] = result;
    G[16] = saved_s0;
    G[17] = saved_s1;
}
// Calls 08B344E0 on a0 + 4. When the count at +0x38 is positive, calls 088A1004 count times with a0 = (the word at +0x3C) + offset, where the
// offset steps by 0x7C per call. Then tail-calls 08B3457C on a0 + 4.
void func_088A117C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[4] + 4u; G[16] = G[4]; G[4] = G[19]; call_here(rt, ctx, 0x08B344E0u); G[2] = word(rt, G[16] + 0x38u); if (static_cast<std::int32_t>(G[2]) > 0) { G[18] = 0u; G[17] = 0u; do { G[4] = word(rt, G[16] + 0x3Cu); G[18] += 1u; G[4] += G[17]; call_here(rt, ctx, 0x088A1004u); G[2] = word(rt, G[16] + 0x38u); G[2] = static_cast<std::int32_t>(G[18]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[17] += 0x7Cu; } while (G[2] != 0u); } G[4] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B3457Cu); }
// Calls 088A6608 on (a0, a1) and takes its result as the object. Each of the words at +0, +4, +8 of the record a1 that is non-negative is
// stored as a byte at +0x161, +0x162, +0x163 of the object. When the word at +0xC is non-negative, a byte at +0x14E gets 0 (if it is 0) or (0xB - it) & 0xFF.
// The word at +0x10 is loaded into a1 and stored as a byte at +0x126 when non-negative.
void func_088A6628(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t record = G[5];
        G[16] = record;
        call_here(rt, ctx, 0x088A6608u);
        const std::uint32_t obj = G[2];
        G[4] = obj;
        const std::uint32_t w0 = word(rt, record);
        if (static_cast<std::int32_t>(w0) >= 0) store8(obj + 0x161u, w0);
        const std::uint32_t w1 = word(rt, record + 4u);
        if (static_cast<std::int32_t>(w1) >= 0) store8(obj + 0x162u, w1);
        const std::uint32_t w2 = word(rt, record + 8u);
        if (static_cast<std::int32_t>(w2) >= 0) store8(obj + 0x163u, w2);
        const std::int32_t count = static_cast<std::int32_t>(word(rt, record + 0xCu));
        G[2] = w2;
        if (count >= 0) {
            G[2] = count == 0 ? 0u : ((0xBu - static_cast<std::uint32_t>(count)) & 0xFFu);
            store8(obj + 0x14Eu, G[2]);
        }
        G[5] = word(rt, record + 0x10u);
        if (static_cast<std::int32_t>(G[5]) >= 0) store8(obj + 0x126u, G[5]);
    }
    G[16] = s0;
}
// Calls 088DB5C4 on the word at a0 (f12 is kept in f20). f0 is 0.0; when the result is nonzero, calls 088DB5C4 on the word at a0 again, then
// 088FAC80 with a0 = frame, a1 = that result, a2 = a1 of the entry and f12 = f20. f0 = the float at frame+4, or 0.0 when it is negative.
void func_088D2C8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; G[16] = G[4]; put(rt, frame.at(0x20u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; G[4] = word(rt, G[4]); call_here(rt, ctx, 0x088DB5C4u); ctx.fpr[0] = 0.0f; if (G[2] != 0u) { G[4] = word(rt, G[16]); call_here(rt, ctx, 0x088DB5C4u); ctx.fpr[12] = ctx.fpr[20]; G[4] = frame.at(0u); G[5] = G[2]; G[6] = G[17]; call_here(rt, ctx, 0x088FAC80u); ctx.fpr[0] = float_at(rt, frame.at(4u)); ctx.fpr[1] = 0.0f; if (ctx.fpr[0] < ctx.fpr[1]) ctx.fpr[0] = ctx.fpr[1]; } } G[16] = s0; G[17] = s1; ctx.fpr[20] = f20; }
// Calls 088D9F80 on (a0, a1). When it returns nonzero: calls 088E89E4 with a0 = the word at +0xC0 plus a1 * 760, then 088F8D58 on the word
// at +0x14C with a1; a nonzero result is tail-called to 088F8924 as its a0.
void func_088DA964(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t self = G[4];
        const std::uint32_t index = G[5];
        G[17] = self;
        G[16] = index;
        call_here(rt, ctx, 0x088D9F80u);
        if (G[2] != 0u) {
            G[4] = word(rt, self + 0xC0u) + index * 760u;
            call_here(rt, ctx, 0x088E89E4u);
            G[4] = word(rt, self + 0x14Cu);
            G[5] = index;
            call_here(rt, ctx, 0x088F8D58u);
            if (G[2] != 0u) {
                G[4] = G[2];
                tail = true;
            }
        }
    }
    G[16] = s0; G[17] = s1;
    if (tail) jump(ctx, 0x088F8924u);
}
// Calls the virtual slot +0x1C of the object at *a0 with (a1, a2). Then, when the word at +4 of a0 is nonzero, tail-calls its slot +0x1C with
// the object as a0 and the same a1 and a2. Otherwise v0 = 0.
void func_088E43D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; std::uint32_t target = 0u; { GuestFrame frame(ctx, 0x10u); G[18] = G[6]; G[16] = G[4]; G[4] = word(rt, G[4]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x1Cu); G[17] = G[5]; call_here(rt, ctx, G[2]); G[2] = word(rt, G[16] + 4u); G[5] = G[17]; G[6] = G[18]; G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[25] = word(rt, G[2] + 0x1Cu); target = G[25]; } } G[16] = s0; G[17] = s1; G[18] = s2; if (target != 0u) jump(ctx, target); }
// Returns 1 when the word at +0x548 of the object at *a0 is not -1 and equals the word at +0x54C. Then calls the virtual slot +0x38 of the object
// (a1 = the +0x548 word, a2 = 0); when that is nonzero, calls its slot +0x34 (a0 = the object, a2 = 0). Returns v0 = a2 = 1 when that second call is nonzero, else 0.
void func_088E5300(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t self = G[4];
        G[16] = self;
        G[6] = 0u;
        const std::uint32_t obj = word(rt, self);
        const std::uint32_t field = word(rt, obj + 0x548u);
        std::uint32_t result = 0u;
        if (field != 0xFFFFFFFFu && field == word(rt, obj + 0x54Cu)) {
            G[4] = obj;
            G[5] = field;
            call_here(rt, ctx, word(rt, word(rt, obj) + 0x38u));
            if (G[2] != 0u) {
                G[6] = 0u;
                G[4] = word(rt, self);
                call_here(rt, ctx, word(rt, word(rt, G[4]) + 0x34u));
                result = G[2] != 0u ? 1u : 0u;
            }
        }
        G[6] = result;
        G[2] = result;
    }
    G[16] = s0;
}
// When the signed byte at +0x52D of the object at *a0 is 1: calls 08B344E0 on the object's +0xEC, then the object's virtual slot +0x50 with
// a1 = -1; a nonzero result gets its byte +6 cleared and the object's byte +0x52D cleared; then tail-calls 08B3457C on the object's +0xEC.
// Otherwise returns with v0 = the object and a0 = its +0xEC.
void func_088E6B84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t self = G[4];
        G[16] = self;
        const std::uint32_t obj = word(rt, self);
        G[2] = obj;
        G[4] = obj + 0xECu;
        if (signed_byte(rt, obj + 0x52Du) == 1u) {
            call_here(rt, ctx, 0x08B344E0u);
            G[4] = word(rt, self);
            G[5] = 0xFFFFFFFFu;
            call_here(rt, ctx, word(rt, word(rt, G[4]) + 0x50u));
            const std::uint32_t result = G[2];
            if (result != 0u) {
                store8(result + 6u, 0u);
                G[2] = word(rt, self);
                store8(G[2] + 0x52Du, 0u);
            }
            G[4] = word(rt, self) + 0xECu;
            tail = true;
        }
    }
    G[16] = s0;
    if (tail) jump(ctx, 0x08B3457Cu);
}
// Reads the record at a0 as big-endian: when the byte-reversed first word is 0x47636966 and the index a1 is below the count returned by
// 088FDA60, returns the byte-reversed word at index a1 of the table at the byte-reversed word +4 of 088FD9AC's result; otherwise 0.
void func_088FDA84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17];
    std::uint32_t result = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t self = G[4];
        const std::uint32_t index = G[5];
        G[16] = self;
        G[17] = index;
        if (__builtin_bswap32(word(rt, self)) == 0x47636966u) {
            call_here(rt, ctx, 0x088FDA60u);
            if (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(G[2])) {
                G[4] = self;
                call_here(rt, ctx, 0x088FD9ACu);
                const std::uint32_t table = __builtin_bswap32(word(rt, G[2] + 4u));
                result = __builtin_bswap32(word(rt, table + (index << 2)));
            }
        }
    }
    G[2] = result;
    G[16] = s0; G[17] = s1;
}
// Calls 08B344E0 on a0 + 0x10, then clears the byte +0xB of a0 and calls 088FE6BC on a0, 088FE308 on a0, 08B3457C and 08B28DC4 on a0 + 0x10.
// When the word at +4 is nonzero, calls its virtual slot 0 (a0 = that object, a1 = the word at +0), then clears the words at +0 and +4.
void func_088FE99C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4] + 0x10u; G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[17]; store8(G[17] + 0xBu, 0u); call_here(rt, ctx, 0x088FE6BCu); G[4] = G[17]; call_here(rt, ctx, 0x088FE308u); G[4] = G[16]; call_here(rt, ctx, 0x08B3457Cu); G[4] = G[16]; call_here(rt, ctx, 0x08B28DC4u); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[17]); call_here(rt, ctx, G[2]); put(rt, G[17], 0u); } put(rt, G[17] + 4u, 0u); } G[16] = s0; G[17] = s1; }
// Calls func_08BD2D48 on the words at +4..+0x18 of the object, then func_08BD2C50 on +0x50 and +0x54. Returns the word at
// +0x84 in v0; when it is set, tail-jumps to func_08AF75A0 with it as a0.
void func_08905A18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 object = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        const u32 self = ctx.gpr[4];
        for (u32 offset = 4u; offset <= 0x18u; offset += 4u) {
            ctx.gpr[4] = word(rt, self + offset);
            call_here(rt, ctx, 0x08BD2D48u);
        }
        ctx.gpr[4] = word(rt, self + 0x50u);
        call_here(rt, ctx, 0x08BD2C50u);
        ctx.gpr[4] = word(rt, self + 0x54u);
        call_here(rt, ctx, 0x08BD2C50u);
        object = word(rt, self + 0x84u);
    }
    ctx.gpr[2] = object;
    ctx.gpr[4] = object;
    if (object != 0u) jump(ctx, 0x08AF75A0u);
}
// Calls func_08905E90 on the words at +4, +8, +0xC and +0x10 of the object, each with the same f12 and a1; then
// tail-jumps to func_08905E90 on the word at +0x14.
void func_08905EB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {52u, 0x10u}});
        const u32 self = ctx.gpr[4];
        const u32 second = ctx.gpr[5];
        const float value = ctx.fpr[12];
        for (u32 offset = 4u; offset <= 0x10u; offset += 4u) {
            ctx.fpr[12] = value;
            ctx.gpr[4] = word(rt, self + offset);
            ctx.gpr[5] = second;
            call_here(rt, ctx, 0x08905E90u);
        }
        ctx.fpr[12] = value;
        ctx.gpr[4] = word(rt, self + 0x14u);
        ctx.gpr[5] = second;
    }
    jump(ctx, 0x08905E90u);
}
// Smallest squared distance from the point in a1 to the `count` points (12 bytes each, count = halfword +2 of the object in
// a0, points from the word at +0xC). The largest float when there are none. Returns it in f0.
void func_08908DD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 count = load16(ctx.gpr[4] + 2u);
    ctx.gpr[6] = count;
    ctx.gpr[1] = 0x7F7FFFFFu;
    float best = std::bit_cast<float>(0x7F7FFFFFu);
    u32 cursor = word(rt, ctx.gpr[4] + 0xCu);
    if (static_cast<s32>(count) > 0) {
        const float qx = float_at(rt, ctx.gpr[5] + 0u);
        const float qy = float_at(rt, ctx.gpr[5] + 4u);
        const float qz = float_at(rt, ctx.gpr[5] + 8u);
        u32 index = 0u;
        do {
            const float dx = qx - float_at(rt, cursor);
            const float dy = qy - float_at(rt, cursor + 4u);
            const float dz = qz - float_at(rt, cursor + 8u);
            const float d2 = dx * dx + dy * dy + dz * dz;
            if (d2 < best) best = d2;
            cursor += 0xCu;
            index += 1u;
            ctx.gpr[3] = index;
        } while (index != count);
    }
    ctx.gpr[2] = cursor;
    ctx.fpr[0] = best;
    ctx.fpr[6] = best;
}
// Calls func_08915E94(entry, a1, a2 & 0xFF) for each entry of the list at a0 (word 0 = count, entries from +4).
// Calls 0x08915E94(entry, a1, a2 & 0xFF) for each pointer in the array at self+4 (count = word at self, read again after every
// call). Returns the last loop test (0 after a loop; the count when the loop does not run).
void func_0891601C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = G[4];
    const u32 a1 = G[5];
    const u32 code = G[6] % 0x100u;
    u32 result = word(rt, self);
    if (static_cast<s32>(result) > 0) {
        u32 slot = self;
        u32 index = 0u;
        bool again = true;
        while (again) {
            G[4] = word(rt, slot + 4u);
            G[5] = a1;
            G[6] = code;
            call_here(rt, ctx, 0x08915E94u);
            index += 1u;
            result = static_cast<s32>(index) < static_cast<s32>(word(rt, self)) ? 1u : 0u;
            again = result != 0u;
            slot += 4u;
        }
    }
    G[2] = result;
}
// Stores a1 at +0x1FC of the object. Positive a1: tail-jumps to func_0891A7CC on the word at +0x1F8 with f12 = 1.0 and
// f13 = 5.0. Otherwise calls func_0891A7CC on the word at +0x1F8, then func_0891A698 on it again (f12 = its result,
// f13 = 0), and tail-jumps to func_0891A6A0.
void func_0891A7D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        const u32 self = ctx.gpr[4];
        ctx.fpr[13] = std::bit_cast<float>(0x41C80000u);
        ctx.fpr[12] = std::bit_cast<float>(0x40400000u);
        put(rt, self + 0x1FCu, ctx.gpr[5]);
        if (static_cast<s32>(ctx.gpr[5]) > 0) {
            ctx.gpr[4] = word(rt, self + 0x1F8u);
            ctx.fpr[12] = std::bit_cast<float>(0x3F800000u);
            ctx.fpr[13] = std::bit_cast<float>(0x40A00000u);
            target = 0x0891A7CCu;
        } else {
            ctx.gpr[4] = word(rt, self + 0x1F8u);
            call_here(rt, ctx, 0x0891A7CCu);
            const u32 inner = word(rt, self + 0x1F8u);
            ctx.gpr[4] = inner;
            call_here(rt, ctx, 0x0891A698u);
            ctx.fpr[12] = ctx.fpr[0];
            ctx.fpr[13] = 0.0f;
            ctx.gpr[4] = inner;
            target = 0x0891A6A0u;
        }
    }
    jump(ctx, target);
}
void func_0891C7C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = G[4];
    const u32 a = G[6];
    const u32 b = G[7];
    const float scale = ctx.fpr[12];
    float lo = 0.0f;
    float hi = 0.0f;
    float prod = 0.0f;
    for (u32 offset = 0u; offset < 0xCu; offset += 4u) {
        const float a_lo = float_at(rt, a + offset);
        prod = psp_mul(scale, float_at(rt, b + offset) - a_lo);
        lo = a_lo + prod;
        put_float(rt, out + offset, lo);
        const float a_hi = float_at(rt, a + offset + 0xCu);
        prod = psp_mul(scale, float_at(rt, b + offset + 0xCu) - a_hi);
        hi = a_hi + prod;
        put_float(rt, out + offset + 0xCu, hi);
    }
    ctx.fpr[2] = lo;
    ctx.fpr[1] = hi;
    ctx.fpr[0] = prod;
    const float a6 = float_at(rt, a + 0x18u);
    const float prod6 = psp_mul(float_at(rt, b + 0x18u) - a6, scale);
    const float out6 = a6 + prod6;
    put_float(rt, out + 0x18u, out6);
    ctx.fpr[1] = out6;
    ctx.fpr[0] = prod6;
    G[2] = out;
    G[3] = out + 8u;
    G[4] = a + 8u;
    G[5] = b + 8u;
}
// Calls the object's virtual slot +0x44 (the word at the vtable +0x44), then sets its fields: float -90 at +0x200, 360 at
// +0x20C, 10 at +0x218, and zero words at +0x1F8, +0x1FC, +0x204, +0x208, +0x210, +0x214, +0x238 and +0x23C.
void func_0891C8A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    const u32 self = ctx.gpr[4];
    const u32 vtable = word(rt, self);
    const u32 method = word(rt, vtable + 0x44u);
    ctx.gpr[4] = self;
    call_here(rt, ctx, method);
    const u32 a = self + 0x1F8u;
    const u32 b = self + 0x204u;
    const u32 c = self + 0x210u;
    put_float(rt, a + 8u, -90.0f);
    put(rt, a + 4u, 0u);
    put_float(rt, b + 8u, 360.0f);
    put(rt, b + 4u, 0u);
    put_float(rt, c + 8u, 10.0f);
    put(rt, c + 4u, 0u);
    put(rt, self + 0x1F8u, 0u);
    put(rt, self + 0x204u, 0u);
    put(rt, self + 0x23Cu, 0u);
    put(rt, self + 0x210u, 0u);
    put(rt, self + 0x238u, 0u);
    ctx.gpr[2] = a;
}
void func_08927A0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; call_here(rt, ctx, 0x08927120u); G[3] = word(rt, G[2]); G[4] = G[2]; G[2] = word(rt, G[3] + 0x24u); call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08B4E734u); G[2] = load8(G[17] + 0x2107u); G[1] = 0x3FC90FDBu; ctx.fpr[12] = std::bit_cast<float>(G[1]); G[4] = G[16]; tail = G[2] != 0u; } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08B4F47Cu); }
void func_0893641C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr u32 kTable = 0x08CDDDACu;
    const u32 first_key = word(rt, kTable);
    const u32 fallback = word(rt, kTable + 4u);
    G[4] = first_key;
    G[3] = fallback;
    G[2] = fallback;
    if (first_key == 0xFFFFFFFFu) return;
    G[7] = 0u;
    if (first_key != G[5]) {
        for (u32 pair = 1u;; ++pair) {
            const u32 key = word(rt, kTable + 8u * pair);
            G[4] = key;
            G[7] = pair;
            if (key == 0xFFFFFFFFu) {
                G[2] = fallback;
                return;
            }
            if (key == G[5]) break;
        }
    }
    G[3] = word(rt, kTable + (G[7] << 3) + 4u);
    G[2] = G[3];
}
void func_08939178(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = G[16];
    {
        GuestFrame frame(ctx, 0x90u);
        G[16] = frame.at(0x40u);
        G[6] = 1u;
        G[4] = G[16];
        call_here(rt, ctx, 0x08B10204u);
        G[6] = frame.at(0u);
        G[7] = frame.at(0x70u);
        do {
            for (u32 w = 0u; w < 0x10u; w += 4u) put(rt, G[6] + w, word(rt, G[16] + w));
            G[16] += 0x10u;
            G[6] += 0x10u;
        } while (G[16] != G[7]);
        G[2] = word(rt, G[16] + 8u);
        G[3] = word(rt, G[16]);
        G[4] = word(rt, G[16] + 4u);
        put(rt, G[6] + 8u, G[2]);
        put(rt, G[6], G[3]);
        put(rt, G[6] + 4u, G[4]);
        G[2] = word(rt, frame.at(0x20u));
    }
    G[16] = saved_s0;
}
// Four channels of 0..255 values to floats: a0 = t0 * 0.01, a1 = t1 * 5 * 9.8, a2 = t2 * 0.01, a3 = t3 * 5 * 9.8.
// The four inputs are masked to a byte first, as the asm does.
void func_089416D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[9] &= 0xFFu;
    ctx.gpr[11] &= 0xFFu;
    ctx.gpr[8] &= 0xFFu;
    ctx.gpr[10] &= 0xFFu;
    const float t0 = static_cast<float>(static_cast<s32>(ctx.gpr[8]));
    const float t1 = static_cast<float>(static_cast<s32>(ctx.gpr[9]));
    const float t2 = static_cast<float>(static_cast<s32>(ctx.gpr[10]));
    const float t3 = static_cast<float>(static_cast<s32>(ctx.gpr[11]));
    put_float(rt, ctx.gpr[4], t0 * 0.01f);
    put_float(rt, ctx.gpr[5], (t1 * 5.0f) * 9.8f);
    put_float(rt, ctx.gpr[6], t2 * 0.01f);
    put_float(rt, ctx.gpr[7], (t3 * 5.0f) * 9.8f);
}
// first = func_08947B98(self); then func_08947B50(self) with f12 = x; sum = first + x is capped at the float at 0x08CF2EC4
// (the excess is taken from x); func_08947B44(self) with f12 = the capped sum last. Returns the (possibly reduced) x in f0.
void func_08947C74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}, {52u, 0x10u}, {53u, 0x14u}});
    const u32 self = ctx.gpr[4];
    const float x = ctx.fpr[12];
    ctx.gpr[4] = self;
    call_here(rt, ctx, 0x08947B98u);
    const float first = ctx.fpr[0];
    ctx.fpr[12] = x;
    ctx.gpr[4] = self;
    call_here(rt, ctx, 0x08947B50u);
    float sum = first + x;
    float rest = x;
    ctx.gpr[2] = 0x08CF0000u;
    const float limit = float_at(rt, 0x08CF2EC4u);
    if (limit < sum) {
        rest = x - (sum - limit);
        sum = limit;
    }
    ctx.fpr[12] = sum;
    ctx.gpr[4] = self;
    call_here(rt, ctx, 0x08947B44u);
    ctx.fpr[0] = rest;
}
// Only for a0 = 1 and a1 = 0xFFFF: calls func_08A92114 with its tables, then tail-jumps to func_08B2095C. Other
// arguments return at once (v0 = 1 or 0xFFFF, v1 = a1).
void func_089776D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
        ctx.gpr[2] = 1u;
        ctx.gpr[3] = ctx.gpr[5];
        if (ctx.gpr[4] == 1u) {
            ctx.gpr[2] = 0xFFFFu;
            ctx.gpr[4] = 0x08CF404Cu;
            ctx.gpr[5] = 0x08CA2F48u;
            ctx.gpr[6] = 0x210u;
            ctx.gpr[7] = 0x08977228u;
            ctx.gpr[8] = 0x0897A238u;
            ctx.gpr[9] = 0x0897724Cu;
            if (ctx.gpr[3] == ctx.gpr[2]) {
                call_here(rt, ctx, 0x08A92114u);
                ctx.gpr[4] = 0x08CF4068u;
                ctx.gpr[5] = 0x08C8BDACu;
                ctx.gpr[6] = 2u;
                tail = true;
            }
        }
    }
    if (tail) jump(ctx, 0x08B2095Cu);
}
// Sets the vtable 0x08CCE1A8 at +0 of the object. Unless the entry before the head of the list at +0x30 is the sentinel
// 0x08D74FD0, calls func_08B60804(head - 4, -1) and, when it returns <= 0, func_08B8542C(entry, frame). Then func_089ECC78
// and func_08B64654 on the object.
void func_08986058(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CCE1A8u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x30u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x089ECC78u); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; }
// Calls func_089B9EA4 on the object, sets its vtable 0x08CBCAB0 and the word +0x20 = a2; calls func_08A5BA08 on a2 when it is
// set; calls func_08A76ABC on +0x24 with a3; then tail-jumps to func_08A983E8 on +0x28 with t0 as a1.
void func_0899C900(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        const u32 self = ctx.gpr[4];
        const u32 extra = ctx.gpr[6];
        const u32 third = ctx.gpr[7];
        const u32 fourth = ctx.gpr[8];
        call_here(rt, ctx, 0x089B9EA4u);
        put(rt, self, 0x08CBCAB0u);
        put(rt, self + 0x20u, extra);
        if (extra != 0u) {
            ctx.gpr[4] = extra;
            call_here(rt, ctx, 0x08A5BA08u);
        }
        ctx.gpr[4] = self + 0x24u;
        ctx.gpr[5] = third;
        call_here(rt, ctx, 0x08A76ABCu);
        ctx.gpr[4] = self + 0x28u;
        ctx.gpr[5] = fourth;
    }
    jump(ctx, 0x08A983E8u);
}
// Calls func_089BA708 on the object pair (a0, a1), then walks the child lists at +0x44 of both in step: for each
// pair of sub-lists (+0xC heads, +0x54 links) calls itself on every matched pair; the lists advance by +0x18.
void func_089BA9E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    call_here(rt, ctx, 0x089BA708u);
    ctx.gpr[4] = self;
    ctx.gpr[5] = other;
    u32 list = word(rt, self + 0x44u);
    u32 otherList = word(rt, other + 0x44u);
    while (list != 0u) {
        u32 a = word(rt, list + 0xCu);
        u32 b = word(rt, otherList + 0xCu);
        while (a != 0u) {
            ctx.gpr[4] = a;
            ctx.gpr[5] = b;
            call_here(rt, ctx, 0x089BA9E4u);
            a = word(rt, a + 0x54u);
            b = word(rt, b + 0x54u);
        }
        list = word(rt, list + 0x18u);
        otherList = word(rt, otherList + 0x18u);
    }
}
void func_089C4590(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = G[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        G[16] = self;
        call_here(rt, ctx, 0x089B0EACu);
        put(rt, self, 0x08CCD190u);
        put(rt, self + 0x180u, 0xFFFFFFFFu);
        G[4] = self + 0x188u;
        put(rt, self + 0x184u, 2u);
        call_here(rt, ctx, 0x08AFB4B4u);
        put(rt, self + 0x25Cu, 0u);
        // Two floats at 0x08CDE760 / 0x08CDE764 truncated to whole numbers (trunc.w.s), converted back and stored at +0xC and +8 of the
        // object at the word 0x08CF68E8 (cvt.s.w goes through the integers).
        ctx.fpr[2] = float_at(rt, 0x08CDE760u);
        ctx.fpr[3] = float_at(rt, 0x08CDE764u);
        ctx.fpr[0] = std::bit_cast<float>(trunc_w_s(ctx.fpr[2]));
        ctx.fpr[1] = std::bit_cast<float>(trunc_w_s(ctx.fpr[3]));
        ctx.fpr[2] = static_cast<float>(trunc_w_s(ctx.fpr[2]));
        ctx.fpr[3] = static_cast<float>(trunc_w_s(ctx.fpr[3]));
        G[2] = high_half(0x08CF68E8u);
        G[3] = word(rt, 0x08CF68E8u);
        put_float(rt, G[3] + 0xCu, ctx.fpr[2]);
        put_float(rt, G[3] + 8u, ctx.fpr[3]);
    }
    G[16] = saved_s0;
}
void func_089E7020(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = G[16];
    const u32 saved_s1 = G[17];
    const u32 saved_s2 = G[18];
    const u32 saved_s3 = G[19];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 self = G[4];
        const u32 index = G[5];
        const u32 value = G[6];
        G[17] = self;
        G[16] = index;
        G[18] = value;
        G[4] = 0x08CF575Cu;
        call_here(rt, ctx, 0x08B344E0u);
        G[4] = self;
        if (static_cast<s32>(index) >= 0) {
            call_here(rt, ctx, 0x089E6B00u);
            G[2] = static_cast<s32>(index) < static_cast<s32>(G[2]) ? 1u : 0u;
            G[4] = self;
            G[5] = index;
            if (G[2] != 0u) {
                call_here(rt, ctx, 0x089E5814u);
                store16(G[2] + 0x20u, value);
            }
        }
        G[4] = 0x08CF575Cu;
    }
    G[16] = saved_s0;
    G[17] = saved_s1;
    G[18] = saved_s2;
    G[19] = saved_s3;
    jump(ctx, 0x08B3457Cu);
}
// Calls every object of the list at +0xF4 of a0 (each through its vtable slot +0x22C with f12 and f13 as on entry, then
// func_08968A38 gives the next one), then tail-jumps to func_0896ABF4 with a0 and the entry f12 and f13.
void func_08A004F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const float entryX = ctx.fpr[12];
    const float entryY = ctx.fpr[13];
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {52u, 0x10u}, {53u, 0x14u}});
        u32 object = word(rt, self + 0xF4u);
        while (object != 0u) {
            const u32 vtable = word(rt, object);
            const u32 method = word(rt, vtable + 0x22Cu);
            ctx.fpr[12] = entryX;
            ctx.fpr[13] = entryY;
            ctx.gpr[4] = object;
            call_here(rt, ctx, method);
            ctx.gpr[4] = object;
            call_here(rt, ctx, 0x08968A38u);
            object = ctx.gpr[2];
        }
        ctx.fpr[12] = entryX;
        ctx.fpr[13] = entryY;
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x0896ABF4u);
}
void func_08A014DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 saved_s0 = G[16];
    const u32 saved_s1 = G[17];
    {
        GuestFrame frame(ctx, 0x20u);
        G[4] = frame.at(0u);
        G[17] = frame.at(4u);
        G[16] = G[7];
        if (static_cast<s32>(G[6]) > 0) {
            call_here(rt, ctx, 0x08A01338u);
            G[5] = G[16];
            G[4] = G[17];
            call_here(rt, ctx, 0x08969244u);
            G[16] = word(rt, frame.at(0u));
            G[4] = 0x08CA8B14u;
            if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
            G[5] = word(rt, frame.at(4u));
            G[4] = G[16];
            call_here(rt, ctx, 0x08A003F8u);
            G[4] = G[17];
            call_here(rt, ctx, 0x08A5B9ECu);
            G[4] = frame.at(0u);
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
    G[16] = saved_s0;
    G[17] = saved_s1;
}
// 0x08A1FF94 (a0 = ?, a1 = a count, a2 = a holder): when the count is positive, 0x08AC32A4(a0) gives a value kept in s1 and the word at
// a2 becomes s0 (a null one reported by 0x08A5BB7C with 0x08CAA6B4); the object's virtual +0x54 then takes s0 and its f0 goes to f12 for
// the tail call 0x08AC337C(s1). Nothing happens when the count is not positive.
void func_08A1FF94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        ctx.gpr[16] = ctx.gpr[6];
        if (static_cast<s32>(ctx.gpr[5]) > 0) {
            call_here(rt, ctx, 0x08AC32A4u);
            const u32 object = word(rt, ctx.gpr[16]);
            const u32 kept = ctx.gpr[2];
            ctx.gpr[16] = object;
            ctx.gpr[4] = 0x08CAA6B4u;
            ctx.gpr[17] = kept;
            if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
            ctx.gpr[3] = word(rt, object);
            ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x54u);
            ctx.gpr[4] = object;
            call_here(rt, ctx, ctx.gpr[2]);
            ctx.fpr[12] = ctx.fpr[0];
            ctx.gpr[4] = kept;
            tail = true;
        }
    }
    if (tail) jump(ctx, 0x08AC337Cu);
}
// 0x08A2E7C4 (a0 = an object): stores the vtable 0x08CBE590 at its start, then, when the global 0x08CF6648 is set and its byte
// 0x08CF664C is set too, releases it (0x08B097AC then 0x08B64654) and clears both; tail-calls 0x08A780B0(a0).
void func_08A2E7C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
        ctx.gpr[2] = 0x08CBE590u;
        put(rt, ctx.gpr[4], ctx.gpr[2]);
        const u32 self = ctx.gpr[4];
        const u32 held = word(rt, 0x08CF6648u);
        ctx.gpr[16] = held;
        ctx.gpr[17] = self;
        if (held != 0u) {
            ctx.gpr[2] = load8(0x08CF664Cu);
            ctx.gpr[4] = held;
            if (ctx.gpr[2] != 0u) {
                call_here(rt, ctx, 0x08B097ACu);
                ctx.gpr[4] = held;
                call_here(rt, ctx, 0x08B64654u);
                put(rt, 0x08CF6648u, 0u);
                store8(0x08CF664Cu, 0u);
            }
        }
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x08A780B0u);
}
// 0x08A40A54 (a0 = ?, a1 = ?, a2 = a count, a3 = ?): when the count is positive, 0x08A3F76C(sp) runs, 0x08A6C410(sp + 4, a3) fills the
// second slot, the word at sp (a null one reported by 0x08A5BB7C with 0x08CADA50) is handed to 0x08A4094C(object, sp + 4) and both
// slots are dropped by 0x08A5B9EC.
void func_08A40A54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 first = frame.at(0u);
    const u32 second = frame.at(4u);
    ctx.gpr[4] = first;
    ctx.gpr[17] = second;
    ctx.gpr[16] = ctx.gpr[7];
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        call_here(rt, ctx, 0x08A3F76Cu);
        ctx.gpr[5] = ctx.gpr[16];
        ctx.gpr[4] = second;
        call_here(rt, ctx, 0x08A6C410u);
        const u32 object = word(rt, first);
        ctx.gpr[16] = object;
        ctx.gpr[4] = 0x08CADA50u;
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[4] = object;
        ctx.gpr[5] = second;
        call_here(rt, ctx, 0x08A4094Cu);
        ctx.gpr[4] = second;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = first;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// 0x08A4D308 (a0 = an object): releases the member at +0x98 (0x08B61FC0 when set), has 0x08A5058C drop the one at +0x78, frees that
// member (its +0x14 passed with its +8 word to 0x08C1CC2C, then 0x08B64654), clears +0x78 and has 0x08B2EE2C release 0x08CF68F0;
// tail-calls 0x08A50AB0(a0).
void func_08A4D308(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[2] = word(rt, G[4] + 0x98u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B61FC0u); G[4] = word(rt, G[17] + 0x78u); call_here(rt, ctx, 0x08A5058Cu); G[16] = word(rt, G[17] + 0x78u); G[4] = G[16] + 0x14u; if (G[16] != 0u) { G[5] = word(rt, G[4] + 8u); call_here(rt, ctx, 0x08C1CC2Cu); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[4] = 0x08CF68F0u; put(rt, G[17] + 0x78u, 0u); call_here(rt, ctx, 0x08B2EE2Cu); G[4] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08A50AB0u); }
// 0x08A619FC (a0 = a selector, a1 = a mode): only the pair (1, 0xFFFF) does anything — 0x08A92114(0x08CFF1E0, 0x08CB0214, 0x5C,
// 0x08A615E4) with t0 = 0x08A62170 and t1 = 0x08A61608, then the tail call 0x08B1A8E4(0x08CFF1FC, 0x08A61614, 0). v0 = 1 / 0xFFFF on the
// two early returns, v1 = a1.
void func_08A619FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
        ctx.gpr[2] = 1u;
        ctx.gpr[3] = ctx.gpr[5];
        if (ctx.gpr[4] != 1u) return;
        ctx.gpr[4] = 0x08CFF1E0u;
        ctx.gpr[5] = 0x08CB0214u;
        ctx.gpr[7] = 0x08A615E4u;
        ctx.gpr[8] = 0x08A62170u;
        ctx.gpr[9] = 0x08A61608u;
        ctx.gpr[2] = 0xFFFFu;
        ctx.gpr[6] = 0x5Cu;
        if (ctx.gpr[3] != 0xFFFFu) return;
        call_here(rt, ctx, 0x08A92114u);
        ctx.gpr[4] = 0x08CFF1FCu;
        ctx.gpr[5] = 0x08A61614u;
        ctx.gpr[6] = 0u;
    }
    jump(ctx, 0x08B1A8E4u);
}
// 0x08A75ED8 (a0 = a range with begin at +0, end at +4 and capacity at +8, 4-byte elements): when it holds exactly one element, a
// second one is appended — at capacity the range is grown by 0x08C25730(a0, end, begin), otherwise 0x08A6972C(end, begin) runs when end
// is set and end is advanced one element. v0 = the element count.
void func_08A75ED8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        const u32 self = ctx.gpr[4];
        const u32 begin = word(rt, self);
        const u32 end = word(rt, self + 4u);
        const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
        ctx.gpr[3] = 1u;
        ctx.gpr[2] = count;
        ctx.gpr[16] = self;
        if (count == 1u) {
            const u32 capacity = word(rt, self + 8u);
            ctx.gpr[2] = capacity;
            ctx.gpr[5] = end;
            ctx.gpr[6] = begin;
            if (end == capacity) {
                tail = true;
            } else {
                u32 next = end;
                ctx.gpr[4] = end;
                ctx.gpr[5] = begin;
                if (end != 0u) {
                    call_here(rt, ctx, 0x08A6972Cu);
                    next = word(rt, self + 4u);
                }
                next += 4u;
                put(rt, self + 4u, next);
            }
        }
    }
    if (tail) jump(ctx, 0x08C25730u);
}
// 0x08A7FCD0 (a0 = a container): 0x08A5BC20(0x38, 4) allocates an element initialised by 0x08A7E914(element, 0x08CF6FDC), stored in the
// frame slot at sp; 0x08A76AB4(sp + 4, sp) fills the temporary at sp + 4, the container takes it (0x08A5BAD8 when it differs from
// sp + 4) and the temporary is dropped by 0x08A5B9EC.
void func_08A7FCD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1C}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[17] = self;
    ctx.gpr[4] = 0x38u;
    ctx.gpr[5] = 4u;
    const u32 slot = frame.at(4u);
    ctx.gpr[18] = slot;
    call_here(rt, ctx, 0x08A5BC20u);
    const u32 element = ctx.gpr[2];
    ctx.gpr[16] = element;
    ctx.gpr[4] = element;
    ctx.gpr[5] = 0x08CF6FDCu;
    call_here(rt, ctx, 0x08A7E914u);
    ctx.gpr[4] = slot;
    ctx.gpr[5] = frame.at(0u);
    put(rt, frame.at(0u), element);
    call_here(rt, ctx, 0x08A76AB4u);
    ctx.gpr[4] = self;
    if (self != slot) {
        ctx.gpr[5] = word(rt, frame.at(4u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08A5B9ECu);
}
// 0x08A983F0 (a0 = a container, a1 = an object holding a range at +0x14): an empty range makes an empty value (0x08A76AA0); otherwise
// 0x08A76ABC(sp) builds the last element, end is stepped back one element and that element is dropped (0x08A5B9EC), the container takes
// the value (0x08A76ABC(container, sp)) and the temporary is dropped. v0 = the container.
void func_08A983F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[17] = self;
    const u32 range = ctx.gpr[5] + 0x14u;
    ctx.gpr[16] = range;
    const u32 begin = word(rt, ctx.gpr[5] + 0x14u);
    const u32 end = word(rt, range + 4u);
    ctx.gpr[3] = begin;
    ctx.gpr[2] = end;
    ctx.gpr[5] = end - 4u;
    if (begin == end) {
        call_here(rt, ctx, 0x08A76AA0u);
    } else {
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A76ABCu);
        const u32 stepped = word(rt, range + 4u) - 4u;
        ctx.gpr[4] = stepped;
        put(rt, range + 4u, stepped);
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = self;
        ctx.gpr[5] = frame.at(0u);
        call_here(rt, ctx, 0x08A76ABCu);
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
    ctx.gpr[2] = self;
}
// 0x08AAC6BC (a0 = a container, a2 = an object): takes the object at +0x1C or, when that is null, the one at +0x18 (a null one reported
// by 0x08A5BB7C with 0x08CB32D4) and its +0xC word, then 0x08A97A6C(sp, first byte != 0) builds a value the container takes
// (0x08A76ABC) and the temporary is dropped by 0x08A5B9EC. v0 = the container.
void func_08AAC6BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 self = ctx.gpr[4];
    const u32 object = ctx.gpr[6];
    ctx.gpr[3] = object;
    ctx.gpr[16] = self;
    u32 source = word(rt, object + 0x1Cu);
    ctx.gpr[2] = source;
    ctx.gpr[6] = source;
    if (source == 0u) {
        const u32 fallback = word(rt, object + 0x18u);
        ctx.gpr[17] = fallback;
        ctx.gpr[4] = 0x08CB32D4u;
        if (fallback == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        source = word(rt, fallback + 0xCu);
        ctx.gpr[6] = source;
    }
    const u32 byte = sext(load8(source), 8u);
    ctx.gpr[5] = byte;
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[5] = byte != 0u ? 1u : 0u;
    call_here(rt, ctx, 0x08A97A6Cu);
    ctx.gpr[4] = self;
    ctx.gpr[5] = frame.at(0u);
    call_here(rt, ctx, 0x08A76ABCu);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[2] = self;
}
// 0x08AB2B50 (a0 = an object): 0x08A7107C(a0) gives a code; when it is 0xD a second call gives another one and, unless that is 0xA,
// 0x08A70D40(a0, code, 0xA) runs; when the resulting code is 0xA the counter at +0x24 is incremented. v0 = the code (0xA after a 0xD).
void func_08AB2B50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    call_here(rt, ctx, 0x08A7107Cu);
    const u32 first = ctx.gpr[2];
    ctx.gpr[6] = first;
    ctx.gpr[2] = 0xDu;
    ctx.gpr[4] = self;
    u32 result = first;
    if (first == 0xDu) {
        call_here(rt, ctx, 0x08A7107Cu);
        const u32 second = ctx.gpr[2];
        ctx.gpr[3] = 0xAu;
        ctx.gpr[5] = second;
        ctx.gpr[4] = self;
        ctx.gpr[6] = 0xAu;
        result = 0xAu;
        if (second != 0xAu) {
            call_here(rt, ctx, 0x08A70D40u);
            ctx.gpr[6] = 0xAu;
        }
    }
    if (result == 0xAu) {
        const u32 count = word(rt, self + 0x24u) + 1u;
        ctx.gpr[2] = count;
        put(rt, self + 0x24u, count);
    }
    ctx.gpr[2] = result;
}
// 0x08ABF7EC (a0 = a list header with its node index at +0xC, a1 = the node array, 8-byte nodes): unlinks the node at that index in
// both directions — a null link at +0x18 / +0x1C means an end, so the header's +0x4 / +0x8 takes the other link — and then clears the
// node's own two links.
void func_08ABF7EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    // Unlinks the node at the list header's index (+0xC) from the 8-byte node array a1: its previous link (+0x18) or the header's
    // head (+4) takes its next link (+0x1C), then the next node's back link takes its previous one (or the header's tail, +8).
    const u32 header = G[4];
    const u32 nodes = G[5];
    u32 index = word(rt, header + 0xCu);
    u32 node = nodes + (index << 3);
    const u32 prev = word(rt, node + 0x18u);
    if (prev != 0u) {
        put(rt, (index << 3) + prev + 0x1Cu, word(rt, node + 0x1Cu));
        index = word(rt, header + 0xCu);
    } else {
        put(rt, header + 4u, word(rt, node + 0x1Cu));
    }
    node = nodes + (index << 3);
    const u32 next = word(rt, node + 0x1Cu);
    if (next != 0u) {
        put(rt, (index << 3) + next + 0x18u, word(rt, node + 0x18u));
        index = word(rt, header + 0xCu);
    } else {
        put(rt, header + 8u, word(rt, node + 0x18u));
    }
    G[7] = index;
    G[2] = (index << 3) + nodes;
    put(rt, G[2] + 0x18u, 0u);
    G[3] = (word(rt, header + 0xCu) << 3) + nodes;
    put(rt, G[3] + 0x1Cu, 0u);
}
// 0x08AC3FD4 (a0 = an object, a1 = an id): when 0x08B35F60(id) gives a value below 0x80, 0x08AC3030(a0 + 0xC94) runs, 0x08B7BB6C
// (a0 + 0xCAC, id) builds a name, and 0x08AC3DDC(a0 + 0x9DC, name) decides: v0 = 1 when it returns non-zero, 0 otherwise (and 0 when
// the id is not below 0x80).
void func_08AC3FD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 self = ctx.gpr[4];
    const u32 id = ctx.gpr[5];
    const u32 name = self + 0xCACu;
    ctx.gpr[18] = name;
    ctx.gpr[17] = id;
    ctx.gpr[16] = self;
    ctx.gpr[4] = id;
    call_here(rt, ctx, 0x08B35F60u);
    const bool below = ctx.gpr[2] < 0x80u;
    ctx.gpr[4] = self + 0xC94u;
    u32 result = 0u;
    ctx.gpr[3] = 0u;
    if (below) {
        call_here(rt, ctx, 0x08AC3030u);
        ctx.gpr[5] = id;
        ctx.gpr[4] = name;
        call_here(rt, ctx, 0x08B7BB6Cu);
        ctx.gpr[4] = self + 0x9DCu;
        ctx.gpr[5] = name;
        call_here(rt, ctx, 0x08AC3DDCu);
        result = ctx.gpr[2] != 0u ? 1u : 0u;
        ctx.gpr[3] = result;
    }
    ctx.gpr[2] = result;
}
// 0x08ACC070 (a0 = an object): when 0x08B319A4(0x08D69170) is set, or 0x08B327AC(0x08D69170, 1) is, runs 0x08ACB910(object, sp) and,
// when that gives non-zero, 0x08ACBC78(object, sp) with the word at sp + 0x30 cleared first. v0 = 0 on every path that does not reach
// 0x08ACBC78, its result otherwise.
void func_08ACC070(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x60u); G[17] = G[4]; G[4] = 0x08D69170u; call_here(rt, ctx, 0x08B319A4u); G[4] = 0x08D69170u; G[5] = 1u; bool go = G[2] != 0u; if (!go) { call_here(rt, ctx, 0x08B327ACu); go = G[2] != 0u; if (!go) G[2] = 0u; } if (go) { G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08ACB910u); G[4] = G[17]; G[5] = frame.at(0u); if (G[2] == 0u) G[2] = 0u; else { put(rt, frame.at(0x30u), 0u); call_here(rt, ctx, 0x08ACBC78u); } } } G[16] = s0; G[17] = s1; }
// 0x08AD1E98 (a0 = an object, a1 = a record): sets the record's byte +0x5B, and when its signed halfword at +0xA is clear, runs
// 0x08B344E0(a0 + 0x40B0) and 0x08C3DBEC(a0 + 0x2A4, record) before the tail call 0x08B3457C(a0 + 0x40B0). v0 = 1 when it does.
void func_08AD1E98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
        const u32 self = ctx.gpr[4];
        const u32 record = ctx.gpr[5];
        const u32 member = self + 0x40B0u;
        ctx.gpr[2] = 1u;
        ctx.gpr[18] = member;
        ctx.gpr[17] = self;
        ctx.gpr[4] = member;
        ctx.gpr[16] = record;
        const u32 count = sext(load16(record + 0xAu), 16u);
        ctx.gpr[3] = count;
        store8(record + 0x5Bu, 1u);
        if (count == 0u) {
            call_here(rt, ctx, 0x08B344E0u);
            ctx.gpr[4] = self + 0x2A4u;
            ctx.gpr[5] = record;
            call_here(rt, ctx, 0x08C3DBECu);
            ctx.gpr[4] = member;
            tail = true;
        }
    }
    if (tail) jump(ctx, 0x08B3457Cu);
}
// 0x08AE2434 (a0 = an object, a1 = a first value, a2 = a second one): clamps both to [-0x80, 0x80], converts them with 0x08ADFC5C
// (the first result kept in s0) and hands them to 0x08AE22E8(object, first, second).
void func_08AE2434(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 self = ctx.gpr[4];
    const s32 first = static_cast<s32>(ctx.gpr[5]);
    const s32 second = static_cast<s32>(ctx.gpr[6]);
    ctx.gpr[2] = 0x80u;
    ctx.gpr[3] = first < -0x80 ? 1u : 0u;
    ctx.gpr[18] = self;
    ctx.gpr[17] = second < 0x80 ? ctx.gpr[6] : 0x80u;
    if (second < -0x80) ctx.gpr[17] = 0xFFFFFF80u;
    ctx.gpr[5] = first < 0x80 ? ctx.gpr[5] : 0x80u;
    if (first < -0x80) ctx.gpr[5] = 0xFFFFFF80u;
    ctx.gpr[4] = ctx.gpr[5];
    call_here(rt, ctx, 0x08ADFC5Cu);
    ctx.gpr[4] = ctx.gpr[17];
    ctx.gpr[16] = ctx.gpr[2];
    call_here(rt, ctx, 0x08ADFC5Cu);
    ctx.gpr[6] = ctx.gpr[2];
    ctx.gpr[4] = self;
    ctx.gpr[5] = ctx.gpr[16];
    call_here(rt, ctx, 0x08AE22E8u);
}
// 0x08AE87F8 (a0 = a record of 12-byte entries starting at +0x1A, a1 = a float array, f12 = a scale): for the four entries (index 3
// down to 0) whose halfword at +6 is set, adds scale * (s16)+8 * 0x08CB6140 * 0x08CB6144 / (s16)+0xA to the float at a1 and stores its
// fractional part back; a1 advances one float per entry.
void func_08AE87F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    // Four 12-byte records at a0 + 0x1A (+6: enabled when nonzero, +8: numerator, +0xA: divisor) and four floats at a1. For each enabled record
    // the float gets scale (f12) * numerator * 0x08CB6140 * 0x08CB6144 / divisor added, and then only its fraction (x - trunc(x)) is kept.
    // v0 = the divisor of the last record when it is enabled, 0 otherwise; v1 = -1.
    const float scale = ctx.fpr[12];
    const float k1 = float_at(rt, 0x08CB6140u);
    const float k2 = float_at(rt, 0x08CB6144u);
    u32 record = G[4] + 0x1Au;
    u32 slot = G[5];
    G[3] = 0xFFFFFFFFu;
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 enable = signed_half(rt, record + 6u);
        G[2] = 0u;
        if (enable != 0u) {
            const float numerator = static_cast<float>(static_cast<s32>(signed_half(rt, record + 8u)));
            const u32 divisor = signed_half(rt, record + 0xAu);
            const float scaled = psp_mul(psp_mul(psp_mul(scale, numerator), k1), k2);
            const float term = scaled / static_cast<float>(static_cast<s32>(divisor));
            float x = float_at(rt, slot) + term;
            x = x - static_cast<float>(trunc_w_s(x));
            put_float(rt, slot, x);
            G[2] = divisor;
        }
        record += 0xCu;
        slot += 4u;
    }
    G[4] = record;
    G[5] = slot;
}
// 0x08AEDC78 (a0 = ?, v0 = a flag word): 0x08AEDA20(a0, 0) gives an object (none: 0). Its byte +0x38 must be set and its byte +0x3A clear (else 0);
// then the signed bytes +0x39, +0x3B, +0x3C and +0x3D build the answer: bit 0 always, bit 1 when +0x39 is set, bit 2 when +0x3B is set, bit 4 when
// +0x3C is set and +0x39 clear, bit 5 when +0x3D is set.
void func_08AEDC78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    const u32 found = call_set(rt, ctx, 0x08AEDA20u, {ctx.gpr[4], 0u});
    u32 flags = 0u;
    if (found != 0u && load8(found + 0x38u) != 0u) {
        if (load8(found + 0x3Au) != 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
        const u32 first = signed_byte(rt, found + 0x39u);
        flags = first != 0u ? 0x3u : 0x1u;
        if (signed_byte(rt, found + 0x3Bu) != 0u) flags |= 0x4u;
        if (signed_byte(rt, found + 0x3Cu) != 0u && first == 0u) flags |= 0x10u;
        if (signed_byte(rt, found + 0x3Du) != 0u) flags |= 0x20u;
    }
    ctx.gpr[2] = flags;
}
// 0x08AF1124 (a0 = a range with begin at +0 and end at +4, 8-byte elements): when it is not empty, 0x08C3EEE0(begin, end) runs with a2
// set to the exponent of two nearest the element count (2 * floor(log2(count)), 0 when count is 1), then the tail call
// 0x08C3E9B0(begin, end). v0 = end - begin.
void func_08AF1124(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = word(rt, G[4] + 4u); G[16] = word(rt, G[4]); G[2] = G[17] - G[16]; if (G[16] != G[17]) { G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 3); G[2] = 1u; G[6] = 0u; if (G[3] != G[2]) { do { G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[6] += 1u; } while (G[3] != G[2]); G[6] <<= 1; } G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08C3EEE0u); G[4] = G[16]; G[5] = G[17]; tail = true; } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08C3E9B0u); }
// 0x08AF4504 (a0 = a result, a1 = a source): fills the result from the source — +0x4 = 0x08B65F0C(1 / source[+0x14]) * 0x42E52EE0,
// +0x10 = source[+0x14] / source[0], +0x8 = 0x08AF49B4(source) and +0xC = 0x08AF49D0(source).
void func_08AF4504(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    ctx.gpr[17] = self;
    ctx.gpr[16] = source;
    ctx.fpr[12] = 1.0f / float_at(rt, source + 0x14u);
    call_here(rt, ctx, 0x08B65F0Cu);
    put_float(rt, self + 4u, ctx.fpr[0] * std::bit_cast<float>(0x42E52EE0u));
    ctx.gpr[4] = source;
    put_float(rt, self + 0x10u, float_at(rt, source + 0x14u) / float_at(rt, source));
    call_here(rt, ctx, 0x08AF49B4u);
    ctx.gpr[4] = source;
    put_float(rt, self + 8u, ctx.fpr[0]);
    call_here(rt, ctx, 0x08AF49D0u);
    put_float(rt, self + 0xCu, ctx.fpr[0]);
}
// 0x08AF5CE4 (a0 = a result, a1 = a source record, a2 = three floats): 0x08AF56D8(sp, source + 0x40, three floats + 0xC, byte
// source[+0xC]) fills four floats at sp, copied to the result; then the three floats follow at +0x10, +0x14 and +0x18 and the byte at
// +0x1C is cleared.
void func_08AF5CE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 offsets = ctx.gpr[6];
    ctx.gpr[17] = offsets;
    ctx.gpr[6] = offsets + 0xCu;
    ctx.gpr[16] = self;
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[7] = load8(source + 0xCu);
    ctx.gpr[5] = source + 0x40u;
    call_here(rt, ctx, 0x08AF56D8u);
    const float w = float_at(rt, frame.at(0u));
    const float x = float_at(rt, frame.at(4u));
    const float y = float_at(rt, frame.at(8u));
    const float z = float_at(rt, frame.at(0xCu));
    put_float(rt, self, w);
    put_float(rt, self + 4u, x);
    put_float(rt, self + 8u, y);
    put_float(rt, self + 0xCu, z);
    put_float(rt, self + 0x10u, float_at(rt, offsets));
    put_float(rt, self + 0x14u, float_at(rt, offsets + 4u));
    store8(self + 0x1Cu, 0u);
    put_float(rt, self + 0x18u, float_at(rt, offsets + 8u));
}
// 0x08AF802C (a0 = a record): when its signed halfword at +0x2E is not positive, recomputes it as 0x30 + 4 * (count at +0x1E + value at
// +0x20) + 4 * the largest (width + height) over the `count` 8-byte entries at +0x58 (0 when there are none). v0 = the new halfword,
// sign extended.
void func_08AF802C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 stored = load16(self + 0x2Eu);
    ctx.gpr[3] = stored;
    ctx.gpr[2] = sext(stored, 16u);
    ctx.gpr[9] = self;
    if (static_cast<s32>(ctx.gpr[2]) > 0) return;
    const u32 count = load16(self + 0x1Eu);
    ctx.gpr[8] = count;
    ctx.gpr[2] = (load16(self + 0x20u) + count) << 2;
    ctx.gpr[3] = 0u;
    const u32 base = ctx.gpr[2] + 0x30u;
    ctx.gpr[10] = base;
    u32 largest = 0u;
    if (count != 0u) {
        u32 entry = word(rt, self + 0x58u);
        ctx.gpr[5] = entry;
        u32 index = 0u;
        do {
            const u32 sum = load16(entry + 6u) + load16(entry + 4u);
            index += 1u;
            ctx.gpr[6] = index;
            largest = static_cast<s32>(largest) > static_cast<s32>(sum) ? largest : sum;
            ctx.gpr[7] = largest;
            entry += 8u;
            ctx.gpr[5] = entry;
        } while (index < count);
    }
    const u32 result = (largest << 2) + base;
    ctx.gpr[3] = result;
    store16(self + 0x2Eu, result);
    ctx.gpr[2] = sext(result, 16u);
}
void func_08AFA974(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 record = ctx.gpr[5];
    const u32 block = object + 0x2Cu;
    GuestFrame frame(ctx, 0x10u);
    call_set(rt, ctx, 0x08B52CE4u, {block, word(rt, object + 0x10u), word(rt, object + 0x14u), word(rt, object + 0x18u), word(rt, object + 0x1Cu)});
    put(rt, record, block);
    put(rt, record + 0x4u, word(rt, object + 0xD8u));
    put_float(rt, record + 0xCu, static_cast<float>(static_cast<s32>(word(rt, object + 0x4u))));
    put_float(rt, record + 0x10u, static_cast<float>(static_cast<s32>(word(rt, object + 0x8u))));
    put(rt, record + 0x8u, word(rt, object + 0xDCu));
}
// Fills the 4-word record at a1 from the object at a0: its block at +0x2C goes to 0x08B52CE4 as a0 with four fields as a1-t0;
// the record gets the block, the raw word at +0xD8, the float of the int at +4, the raw word at +0xDC and the float of the int at +8.
void func_08AFCED4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    // The record at a0 holds four words (+0xC, +0x10, +0x14, +0x18) read as integers. The first word of the record is an object p (0 returns 0):
    // a0 = p, a1..a3 and t0 get the truncated values d + a*f12, c + b*f13, a*f14 and b*f15, and p's slot +0x34 is tail-called.
    const u32 record = G[4];
    const u32 object = word(rt, record);
    G[3] = record;
    G[4] = object;
    G[2] = object;
    if (object == 0u) return;
    const float a = static_cast<float>(static_cast<s32>(word(rt, record + 0x14u)));
    const float b = static_cast<float>(static_cast<s32>(word(rt, record + 0x18u)));
    const float c = static_cast<float>(static_cast<s32>(word(rt, record + 0x10u)));
    const float d = static_cast<float>(static_cast<s32>(word(rt, record + 0xCu)));
    const float a12 = psp_mul(a, ctx.fpr[12]);
    const float b13 = psp_mul(b, ctx.fpr[13]);
    const float a14 = psp_mul(a, ctx.fpr[14]);
    const float b15 = psp_mul(b, ctx.fpr[15]);
    G[5] = static_cast<u32>(trunc_w_s(d + a12));
    G[6] = static_cast<u32>(trunc_w_s(c + b13));
    G[7] = static_cast<u32>(trunc_w_s(a14));
    G[8] = static_cast<u32>(trunc_w_s(b15));
    G[2] = word(rt, object);
    jump(ctx, word(rt, G[2] + 0x34u));
}
// Calls 0x08B344E0 and 0x08B3457C on the record at +0x48. Between them, the bytes of the 16-slot ring at +8 (stride 4) from
// the read index at +4 up to the write index at +0 are shifted into one word, which is the result (v0).
void func_08B0A13C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x48u; G[16] = G[4]; G[4] = G[18]; G[17] = 0u; call_here(rt, ctx, 0x08B344E0u); G[3] = word(rt, G[16] + 4u); G[5] = word(rt, G[16]); if (G[3] != G[5]) { do { G[2] = (G[3] << 2) + G[16]; G[4] = load8(G[2] + 8u); G[3] += 1u; G[2] = G[17] << 8; G[3] %= 0x10u; G[17] = G[2] | G[4]; } while (G[3] != G[5]); } G[4] = G[18]; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B10B38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[4] + 0x14u; G[18] = G[5] + 4u; G[17] = G[4]; G[4] = G[19]; G[16] = G[5]; call_here(rt, ctx, 0x08B34888u); G[4] = G[18]; call_here(rt, ctx, 0x08B34888u); G[5] = G[16] + 0x3Cu; G[4] = G[17] + 0x4Cu; call_here(rt, ctx, 0x08B1FCD4u); G[4] = G[18]; put(rt, G[16] + 0xA4u, 0u); call_here(rt, ctx, 0x08B34B24u); G[4] = G[17]; G[5] = G[16]; call_here(rt, ctx, 0x08B10A7Cu); G[4] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B34B24u); }
void func_08B1728C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x130u); G[16] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08B0CC04u); G[2] = 0xFFFFFFFFu; put(rt, G[16] + 0x19F8u, G[2]); G[4] = G[16] + 0x18D4u; put(rt, G[16] + 0x19E0u, frame.at(0u)); store8(G[16] + 0x19DCu, 0u); put(rt, G[16] + 0x19FCu, 0u); put(rt, G[16] + 0x19F0u, 0u); put(rt, G[16] + 0x19ECu, 0u); call_here(rt, ctx, 0x08B28C74u); for (std::uint32_t off : {0x1900u, 0x192Cu, 0x1958u, 0x1984u, 0x19B0u}) { G[4] = G[16] + off; call_here(rt, ctx, 0x08B28C74u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08B0C808u); } G[16] = s0; }
// Calls 0x08B2DEE4 and 0x08B2DF58 (both on the caller's arguments) and takes the 64-bit difference of their results, until two
// successive differences agree. Returns that difference: v0 the low word, v1 the high word.
void func_08B2DFB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = 0xFFFFFFFFu; G[18] = 0xFFFFFFFFu; for (;;) { call_here(rt, ctx, 0x08B2DEE4u); G[16] = G[2]; G[17] = G[3]; call_here(rt, ctx, 0x08B2DF58u); G[6] = G[16] - G[2]; G[4] = G[16] < G[6] ? 1u : 0u; G[7] = G[17] - G[3]; G[7] -= G[4]; if (G[18] == G[6]) { G[2] = G[18]; if (G[19] == G[7]) break; } G[18] = G[6]; G[19] = G[7]; } G[3] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// If the byte at +5 is set: clear the byte at +6, call 0x08B2E05C, then 0x08B6F518 on its result with 1000000 and 0. The
// 64-bit result is stored at +0x9638 and on the stack, and 0x08B308FC gets the object, the stack record, 8, 5, 1 and 1.
void func_08B30F84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    if (load8(self + 5u) == 0u) return;
    store8(self + 6u, 0u);
    call_here(rt, ctx, 0x08B2E05Cu);
    ctx.gpr[4] = ctx.gpr[2];
    ctx.gpr[5] = ctx.gpr[3];
    ctx.gpr[6] = 1000000u;
    ctx.gpr[7] = 0u;
    call_here(rt, ctx, 0x08B6F518u);
    const u32 low = ctx.gpr[2];
    const u32 high = ctx.gpr[3];
    const u32 base = self + 0x10000u;
    put(rt, base - 0x69C8u, low);
    put(rt, base - 0x69C4u, high);
    put(rt, frame.at(0u), low);
    put(rt, frame.at(4u), high);
    call_set(rt, ctx, 0x08B308FCu, {self, frame.at(0u), 8u, 5u, 1u, 1u});
}
// Calls 0x08B2E0B0 (on the out pointer a0), 0x08B35214, 0x08B344E0 (on the handle from 0x08B35214) and 0x08C7AF08. Then 0x08B318E4
// with a0 = 0x2C00 stores its result at the out pointer; 0x08B3457C gets the handle and 0x08B2E0A4 the first result. v0 = 0x08C7AF08's result.
void func_08B323E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; call_here(rt, ctx, 0x08B2E0B0u); G[19] = G[2]; call_here(rt, ctx, 0x08B35214u); G[4] = G[2]; G[16] = G[2]; call_here(rt, ctx, 0x08B344E0u); call_here(rt, ctx, 0x08C7AF08u); G[4] = 0x2C00u; G[17] = G[2]; call_here(rt, ctx, 0x08B318E4u); put(rt, G[18], G[2]); G[4] = G[16]; call_here(rt, ctx, 0x08B3457Cu); G[4] = G[19]; call_here(rt, ctx, 0x08B2E0A4u); G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Virtual calls on the object: slot 0x60, and if that returns 0, slot 0x58 with a1 = 2. If either returns nonzero, the flag at +4
// is checked: when it is clear it is set and 0x08C7AEC8 runs; a negative result clears it again. v0 = 1 only when that call's
// result is non-negative and the flag was clear, else 0.
// Returns 1 when vt[0x60](self) or else vt[0x58](self) is nonzero (a1 = 2 for both), unless self+4 is already 1: then it
// sets self+4 to 1 and calls 0x08C7AEC8(self), keeping 1 when the result is >= 0 and clearing self+4 (returning 0) when it is negative.
void func_08B325E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x60u); G[16] = G[4]; call_here(rt, ctx, G[2]); G[4] = G[16]; G[5] = 2u; bool go = G[2] != 0u; if (!go) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x58u); call_here(rt, ctx, G[2]); G[3] = 0u; go = G[2] != 0u; } if (go) { G[2] = word(rt, G[16] + 4u); G[3] = 1u; if (G[2] == G[3]) G[3] = 0u; else { put(rt, G[16] + 4u, G[3]); call_here(rt, ctx, 0x08C7AEC8u); G[3] = 1u; if (static_cast<std::int32_t>(G[2]) < 0) { G[3] = 0u; put(rt, G[16] + 4u, 0u); } } } G[2] = G[3]; } G[16] = s0; }
void func_08B40D54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    // Only when t0 == 12: calls 08B3EE8C on a0 + 0x8DC (a1 = the half-word at a3 + 0xA) and, when it returns an object, stores 1 at its +4,
    // calls 08B402AC on a0, and tail-calls the word at a0 + 0x14 (a0 = the half-word at a3 + 0xA, a1 = the word at a0 + 0x18) when that is
    // nonzero. Otherwise returns v0 = the call's result (0xC when 08B3EE8C was not reached).
    const u32 saved_s0 = G[16];
    const u32 saved_s1 = G[17];
    const u32 self = G[4];
    const u32 record = G[7];
    u32 tail_target = 0u;
    G[16] = self;
    G[17] = record;
    G[2] = 0xCu;
    if (G[8] == 0xCu) {
        GuestFrame frame(ctx, 0x10u);
        G[4] = self + 0x8DCu;
        G[5] = load16(record + 0xAu);
        call_here(rt, ctx, 0x08B3EE8Cu);
        const u32 object = G[2];
        G[3] = object;
        G[4] = self;
        if (object != 0u) {
            G[2] = 1u;
            store8(object + 4u, 1u);
            call_here(rt, ctx, 0x08B402ACu);
            const u32 target = word(rt, self + 0x14u);
            if (target != 0u) {
                G[4] = load16(record + 0xAu);
                G[5] = word(rt, self + 0x18u);
                tail_target = target;
            }
        }
    }
    G[16] = saved_s0;
    G[17] = saved_s1;
    if (tail_target != 0u) jump(ctx, tail_target);
}
// Looks up the key in a1 in the list at self+0x30 (node pointer at +0, next link at +8, key word at node+0): the result is
// the byte at node+0x32 of the first node whose key matches, or 0 when none does. The calls are vt[0x14](self) first and
// vt[0x18](self) last; the result is returned.
void func_08B464E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x14u); G[16] = G[5]; call_here(rt, ctx, G[2]); G[3] = word(rt, G[17] + 0x30u); if (G[3] == 0u) G[16] = 0u; else for (;;) { G[4] = word(rt, G[3]); G[2] = word(rt, G[4]); if (G[16] == G[2]) { G[16] = load8(G[4] + 0x32u); break; } G[3] = word(rt, G[3] + 8u); if (G[3] == 0u) { G[16] = 0u; break; } } G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0x18u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[2] = G[16]; } G[16] = s0; G[17] = s1; }
// Writes a byte-filled word at the write pointer (+0x5C; the byte a1 in the top byte), then four 16-byte blocks from a2, each
// word shifted right by 8 with the next byte in its top byte. The write pointer is stored back after the last block.
void func_08B59194(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    // Writes the word a1 << 24 at the output pointer (the word at a0 + 0x5C), then four 16-byte rows from the source a2: each word of a row
    // shifted right by 8 with the top byte (a1 + 1) << 24. The output pointer goes back to a0 + 0x5C after the last row.
    const u32 object = G[4];
    const u32 tag = G[5];
    u32 out = word(rt, object + 0x5Cu);
    put(rt, out, tag << 24);
    out += 4u;
    const u32 top = (tag + 1u) << 24;
    u32 src = G[6];
    for (u32 row = 0u; row < 4u; ++row) {
        const u32 r0 = (word(rt, src) >> 8) | top;
        const u32 r1 = (word(rt, src + 4u) >> 8) | top;
        const u32 r2 = (word(rt, src + 8u) >> 8) | top;
        const u32 r3 = (word(rt, src + 0xCu) >> 8) | top;
        put(rt, out, r0);
        put(rt, out + 4u, r1);
        put(rt, out + 8u, r2);
        put(rt, out + 0xCu, r3);
        G[2] = r0;
        G[3] = r1;
        G[4] = r2;
        G[5] = r3;
        src += 0x10u;
        out += 0x10u;
    }
    G[6] = src;
    G[7] = out;
    put(rt, object + 0x5Cu, out);
}
// Clears the 30 slots of 16 bytes from the object's start (byte +0x13 = 2..0x1F, byte +0x10 = 0), then sets the fixed bytes and
// halfwords of the object from its words at +0x20C and +0x210.
void func_08B59C14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    // Clears the 30 slots of 16 bytes from the object's start (byte +0x13 = 2..0x1F, byte +0x10 = 0), then sets the fixed bytes and
    // halfwords of the object from its words at +0x20C and +0x210.
    const u32 object = G[4];
    G[6] = object;
    for (u32 slot = 0u; slot < 30u; ++slot) {
        store8(object + slot * 0x10u + 0x13u, 2u + slot);
        store8(object + slot * 0x10u + 0x10u, 0u);
    }
    const u32 a1 = word(rt, object + 0x210u);
    const u32 v1 = word(rt, object + 0x20Cu);
    store8(object + 0x204u, 0xFFFFFFFFu);
    store8(object + 0x206u, 1u);
    put(rt, object + 8u, v1);
    store16(object + 0x208u, a1);
    store8(object + 0x1F0u, 0u);
    store8(object + 0x1F3u, 0xFFFFFFFFu);
    store8(object + 0x0u, 1u);
    store8(object + 0x2u, 0xFFFFFFFFu);
    store8(object + 0x3u, 0xFFFFFFFFu);
    store8(object + 0x4u, 0xFFFFFFFFu);
    store8(object + 0x5u, 0xFFFFFFFFu);
    store16(object + 0x6u, a1);
    store8(object + 0x201u, 0u);
    store8(object + 0x200u, 0u);
    store8(object + 0x203u, 0xFFFFFFFFu);
    store8(object + 0x202u, 0xFFFFFFFFu);
    store8(object + 0x205u, 0xFFFFFFFFu);
    G[2] = 0xFFFFFFFFu;
    G[3] = v1;
    G[4] = 1u;
    G[5] = a1;
}
void func_08B6F300(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    // Calls 08B71BD0 on (a0, a1) with a2 = a3 = 0. A non-negative result (v0) tail-calls 08B6F1B8 on (a0, a1); a negative one calls it
    // on (a0, a1 with its sign bit flipped) and returns the 64-bit negation of its result (v0 = low, v1 = high).
    const u32 saved_s0 = G[16];
    const u32 saved_s1 = G[17];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        G[6] = 0u;
        G[7] = 0u;
        G[17] = G[5];
        G[16] = G[4];
        call_here(rt, ctx, 0x08B71BD0u);
        G[4] = G[16];
        G[5] = G[17];
        if (static_cast<s32>(G[2]) >= 0) {
            tail = true;
        } else {
            G[2] = 0x80000000u;
            G[7] = G[17] ^ G[2];
            G[4] = G[16];
            G[5] = G[7];
            call_here(rt, ctx, 0x08B6F1B8u);
            G[2] = 0u - G[2];
            G[6] = G[2] != 0u ? 1u : 0u;
            G[3] = 0u - G[3];
            G[3] -= G[6];
        }
    }
    G[16] = saved_s0;
    G[17] = saved_s1;
    if (tail) jump(ctx, 0x08B6F1B8u);
}
void func_08B767D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    // When a0 is nonzero and the word at a0 is nonzero, links the record at a1 (+0xC = a0, +0x10 = 0x7F8, +0 = -1, +4 = a2, +8 = a3) in
    // front of the list head at 0x08D72CF8 and tail-calls 08C7A8A8 on 08C7A888's result (a0 = the object, a1 = -1 for that call).
    const u32 saved_s0 = G[16];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 record = G[5];
        G[16] = record;
        if (G[4] != 0u) {
            G[2] = word(rt, G[4]);
            G[5] = 0xFFFFFFFFu;
            G[3] = ((1u << 8) - 1u) << 3;  // ins of the byte -1 at bit 3
            if (G[2] != 0u) {
                put(rt, record + 0xCu, G[4]);
                put(rt, record + 0x10u, G[3]);
                put(rt, record, G[5]);
                put(rt, record + 4u, G[6]);
                put(rt, record + 8u, G[7]);
                call_here(rt, ctx, 0x08C7A888u);
                G[5] = high_half(0x08D72CF8u);
                G[3] = word(rt, 0x08D72CF8u);
                G[4] = G[2];
                put(rt, record + 0x14u, G[3]);
                G[3] = high_half(0x08D72CF8u);
                put(rt, 0x08D72CF8u, record);
                put(rt, 0x08D72CECu, G[2]);
                tail = true;
            }
        }
    }
    G[16] = saved_s0;
    if (tail) jump(ctx, 0x08C7A8A8u);
}
// Copies 16-byte entries from `source` to `source_end` into `out` (a0 .. a2 of the caller): words 0 and 2 as they are; words 1
// and 3, when nonzero, are pointers whose word at +4 is raised by one (ll/sc on one thread: a plain add). Entries with a null out
// pointer are skipped but still advance. Returns the out pointer after the last entry (v0).
static u32 copy_refcounted(psprecomp::Runtime &rt, u32 source, u32 source_end, u32 out) {
    for (; source != source_end; source += 0x10u) {
        if (out != 0u) {
            put(rt, out, word(rt, source));
            const u32 first = word(rt, source + 4u);
            put(rt, out + 4u, first);
            if (first != 0u) put(rt, first + 4u, word(rt, first + 4u) + 1u);
            put(rt, out + 8u, word(rt, source + 8u));
            const u32 second = word(rt, source + 0xCu);
            put(rt, out + 0xCu, second);
            if (second != 0u) put(rt, second + 4u, word(rt, second + 4u) + 1u);
        }
        out += 0x10u;
    }
    return out;
}
// Copies the entries of the range at a0..a1 to the out pointer a2 (see copy_refcounted). v0 = the end of the copy.
// Bumps the counter at block+4 as the asm's ll/sc loop does (a plain add here). Leaves reg = block+4 and v0 = 1, as the asm does.
void add_ref(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 block, unsigned reg) {
    ctx.gpr[reg] = block + 4u;
    ctx.gpr[2] = word(rt, ctx.gpr[reg]) + 1u;
    put(rt, ctx.gpr[reg], ctx.gpr[2]);
    ctx.gpr[2] = 1u;
}
// One 0x10-byte entry from src to dst: words 0 and 8 are copied; the pointers at 4 and 0xC are copied and each non-null one
// has its counter bumped (the second through register `second`, as the asm does).
void copy_entry(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 src, u32 dst, unsigned second) {
    put(rt, dst, word(rt, src));
    const u32 first = word(rt, src + 4u);
    put(rt, dst + 4u, first);
    if (first != 0u) add_ref(rt, ctx, first, 3u);
    put(rt, dst + 8u, word(rt, src + 8u));
    const u32 last = word(rt, src + 0xCu);
    put(rt, dst + 0xCu, last);
    if (last != 0u) add_ref(rt, ctx, last, second);
}
// Copies the 0x10-byte entries from [a0, a1) to the array at a2 (see copy_entry, second bump through a3). A null destination
// copies nothing but still steps. Leaves a2 = the last source, a0 = a1, v0 = a3 = the destination after the run.
void func_08B8F7A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = G[6]; if (G[4] != G[5]) { do { G[6] = G[4]; if (G[7] != 0u) { G[2] = word(rt, G[4]); put(rt, G[7], G[2]); G[2] = word(rt, G[4] + 4u); put(rt, G[7] + 4u, G[2]); if (G[2] != 0u) { G[3] = G[2] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[2] = word(rt, G[6] + 8u); put(rt, G[7] + 8u, G[2]); G[2] = word(rt, G[6] + 0xCu); put(rt, G[7] + 0xCu, G[2]); if (G[2] != 0u) { G[3] = G[2] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } } G[4] = G[6] + 0x10u; G[7] += 0x10u; } while (G[4] != G[5]); } G[2] = G[7]; }
// Copies the entries of the range at a0..a1 to the out pointer a2 (see copy_refcounted). v0 = the end of the copy.
// The same copy as func_08B8F7A0 with the second counter bump through a0 (register state as the asm leaves it).
void func_08B8FFA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = G[6]; if (G[4] != G[5]) { do { G[6] = G[4]; if (G[7] != 0u) { G[2] = word(rt, G[4]); put(rt, G[7], G[2]); G[2] = word(rt, G[4] + 4u); put(rt, G[7] + 4u, G[2]); if (G[2] != 0u) { G[3] = G[2] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[2] = word(rt, G[6] + 8u); put(rt, G[7] + 8u, G[2]); G[2] = word(rt, G[6] + 0xCu); put(rt, G[7] + 0xCu, G[2]); if (G[2] != 0u) { G[4] = G[2] + 4u; G[2] = word(rt, G[4]) + 1u; put(rt, G[4], G[2]); G[2] = 1u; } } G[4] = G[6] + 0x10u; G[7] += 0x10u; } while (G[4] != G[5]); } G[2] = G[7]; }
// Copies the entries of the range at a0..a1 to the out pointer a2 (see copy_refcounted). v0 = the end of the copy.
// The copy of func_08B8F7A0 without the source held in a2 (a2 is left alone); it runs at least one entry when a0 != a1.
void func_08B9045C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = G[6]; if (G[4] != G[5]) { for (;;) { if (G[7] != 0u) { G[2] = word(rt, G[4]); put(rt, G[7], G[2]); G[2] = word(rt, G[4] + 4u); put(rt, G[7] + 4u, G[2]); if (G[2] != 0u) { G[3] = G[2] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } G[2] = word(rt, G[4] + 8u); put(rt, G[7] + 8u, G[2]); G[2] = word(rt, G[4] + 0xCu); put(rt, G[7] + 0xCu, G[2]); if (G[2] != 0u) { G[3] = G[2] + 4u; G[2] = word(rt, G[3]) + 1u; put(rt, G[3], G[2]); G[2] = 1u; } } G[4] += 0x10u; G[7] += 0x10u; if (G[5] == G[4]) break; } } G[2] = G[7]; }
// Calls 0x08B62344 with 0x78 for a new block, stores the vtable word 0x08CC07F8 at its start, then copies the object's words
// from +4 up to +0x74 (the last word at +0x74 included) into the block. v0 = the block.
void func_08B9ECB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[4] = 0x78u;
    call_here(rt, ctx, 0x08B62344u);
    const u32 block = ctx.gpr[2];
    put(rt, block, 0x08CC07F8u);
    for (u32 offset = 4u; offset < 0x74u; offset += 4u) put(rt, block + offset, word(rt, self + offset));
    put(rt, block + 0x74u, word(rt, self + 0x74u));
    ctx.gpr[2] = block;
}
void func_08BE4008(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0xCu; G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[17] + 4u); while (G[4] != 0u) { G[16] = word(rt, G[4] + 8u); call_here(rt, ctx, 0x08B64654u); G[4] = G[16]; } G[4] = word(rt, G[17] + 8u); put(rt, G[17] + 4u, 0u); while (G[4] != 0u) { G[16] = word(rt, G[4] + 8u); call_here(rt, ctx, 0x08B64654u); G[4] = G[16]; } put(rt, G[17] + 8u, 0u); G[4] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B3457Cu); }
// Copies 48-byte records from the source (a2) to the destination (a0) while the destination is short of the stop (a1), 0x30 per record.
// Each record copies its words at +4 and +8 and its floats at +0xC..+0x2C (+0 is left alone). a3 ends at the stop, v0 / v1 / f0-f4 hold the last loads.
// One 0x30-byte record from src to dst, loads and stores in the asm's order: words 4 and 8, floats at 0xC..0x1C, then floats at
// 0x20..0x2C (0x24 and 0x2C read through the same bases the asm uses).
void copy_record(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 src, u32 dst) {
    ctx.fpr[0] = float_at(rt, src + 0xCu);
    ctx.fpr[1] = float_at(rt, src + 0x10u);
    ctx.gpr[2] = word(rt, src + 4u);
    ctx.gpr[3] = word(rt, src + 8u);
    ctx.fpr[2] = float_at(rt, src + 0x14u);
    ctx.fpr[3] = float_at(rt, src + 0x18u);
    ctx.fpr[4] = float_at(rt, src + 0x1Cu);
    put(rt, dst + 4u, ctx.gpr[2]);
    put(rt, dst + 8u, ctx.gpr[3]);
    put_float(rt, dst + 0xCu, ctx.fpr[0]);
    put_float(rt, dst + 0x10u, ctx.fpr[1]);
    put_float(rt, dst + 0x14u, ctx.fpr[2]);
    put_float(rt, dst + 0x18u, ctx.fpr[3]);
    put_float(rt, dst + 0x1Cu, ctx.fpr[4]);
    ctx.fpr[0] = float_at(rt, src + 0x20u);
    put_float(rt, dst + 0x20u, ctx.fpr[0]);
    ctx.fpr[1] = float_at(rt, src + 0x24u);
    put_float(rt, dst + 0x24u, ctx.fpr[1]);
    ctx.fpr[0] = float_at(rt, src + 0x28u);
    put_float(rt, dst + 0x28u, ctx.fpr[0]);
    ctx.fpr[1] = float_at(rt, src + 0x2Cu);
    put_float(rt, dst + 0x2Cu, ctx.fpr[1]);
}
// Fills the 0x30-byte records from a0 up to a1 (stride 0x30) with copies of the one record at a2 (the same source every time).
// Returns a3 = a0 = the end; when a0 == a1 nothing is written.
void func_08BE5F04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = G[4]; if (G[5] == G[4]) return; G[9] = G[6] + 0x20u; G[8] = G[6] + 0x28u; do { ctx.fpr[0] = float_at(rt, G[6] + 0xCu); ctx.fpr[1] = float_at(rt, G[6] + 0x10u); G[2] = word(rt, G[6] + 4u); G[3] = word(rt, G[6] + 8u); ctx.fpr[2] = float_at(rt, G[6] + 0x14u); ctx.fpr[3] = float_at(rt, G[6] + 0x18u); ctx.fpr[4] = float_at(rt, G[6] + 0x1Cu); put(rt, G[4] + 4u, G[2]); G[7] += 0x30u; put(rt, G[4] + 8u, G[3]); put_float(rt, G[4] + 0xCu, ctx.fpr[0]); put_float(rt, G[4] + 0x10u, ctx.fpr[1]); put_float(rt, G[4] + 0x14u, ctx.fpr[2]); put_float(rt, G[4] + 0x18u, ctx.fpr[3]); put_float(rt, G[4] + 0x1Cu, ctx.fpr[4]); ctx.fpr[0] = float_at(rt, G[6] + 0x20u); put_float(rt, G[4] + 0x20u, ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[9] + 4u); put_float(rt, G[4] + 0x24u, ctx.fpr[1]); ctx.fpr[0] = float_at(rt, G[6] + 0x28u); put_float(rt, G[4] + 0x28u, ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[8] + 4u); put_float(rt, G[4] + 0x2Cu, ctx.fpr[1]); G[4] = G[7]; } while (G[5] != G[7]); }
// Copies a run of 40-byte records from a0 up to a1 to the destination in a3 (a2 is the first source, a3 the first destination; a zero
// destination is skipped). Each copy writes the constant 0x08CCE6E0 (t0) at +0, the words at +4 / +8 and the floats of +0xC..+0x1C, +0x20 and +0x24
// (source's). v0 = a3 after the last record (on every exit path).
void func_08BE6BD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 destination = ctx.gpr[6];
    ctx.gpr[7] = destination;
    if (ctx.gpr[4] != ctx.gpr[5]) {
        const u32 stop = ctx.gpr[5];
        ctx.gpr[8] = 0x08CCE6E0u;
        u32 source = ctx.gpr[4];
        ctx.gpr[6] = source;
        u32 next = source;
        do {
            next = source + 0x28u;
            ctx.gpr[4] = next;
            if (destination != 0u) {
                ctx.gpr[2] = word(rt, source + 4u);
                ctx.gpr[3] = word(rt, source + 8u);
                ctx.fpr[0] = float_at(rt, source + 0xCu);
                ctx.fpr[1] = float_at(rt, source + 0x10u);
                ctx.fpr[2] = float_at(rt, source + 0x14u);
                ctx.fpr[3] = float_at(rt, source + 0x18u);
                ctx.fpr[4] = float_at(rt, source + 0x1Cu);
                put(rt, destination + 4u, ctx.gpr[2]);
                put(rt, destination + 8u, ctx.gpr[3]);
                put_float(rt, destination + 0xCu, ctx.fpr[0]);
                put_float(rt, destination + 0x10u, ctx.fpr[1]);
                put_float(rt, destination + 0x14u, ctx.fpr[2]);
                put_float(rt, destination + 0x18u, ctx.fpr[3]);
                put_float(rt, destination + 0x1Cu, ctx.fpr[4]);
                ctx.fpr[1] = float_at(rt, source + 0x24u);
                ctx.fpr[0] = float_at(rt, source + 0x20u);
                put(rt, destination, ctx.gpr[8]);
                put_float(rt, destination + 0x20u, ctx.fpr[0]);
                put_float(rt, destination + 0x24u, ctx.fpr[1]);
            }
            ctx.gpr[6] = next;
            source = next;
            destination += 0x28u;
        } while (next != stop);
    }
    ctx.gpr[7] = destination;
    ctx.gpr[2] = destination;
}
// Calls 0x08B88F44 and then 0x08AA2D50 (a0 = the entry a0) with a local word at sp+4 as the pointer. Then it reads that local back and,
// unless the object is 0x08D74FD0 + 0xC, calls 0x08B60804 with (object - 4, -1) and, when its result is <= 0, 0x08B8542C with (object - 0xC, sp).
// v0 = the entry a0 on every exit.
void func_08BE9EEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 entry = ctx.gpr[4];
    const u32 local = frame.at(4u);
    ctx.gpr[17] = entry;
    ctx.gpr[16] = local;
    ctx.gpr[4] = local;
    call_here(rt, ctx, 0x08B88F44u);
    ctx.gpr[5] = local;
    ctx.gpr[4] = entry;
    call_here(rt, ctx, 0x08AA2D50u);
    const u32 object = word(rt, frame.at(4u));
    const u32 node = object - 0xCu;
    ctx.gpr[3] = object;
    ctx.gpr[2] = 0x08D74FD0u;
    ctx.gpr[16] = node;
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = object - 4u;
    if (node != ctx.gpr[2]) {
        call_here(rt, ctx, 0x08B60804u);
        ctx.gpr[4] = node;
        ctx.gpr[5] = frame.at(0u);
        if (static_cast<s32>(ctx.gpr[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    ctx.gpr[2] = entry;
}
// Stores the count at +8 of the object (a0) into v1 and, when it is positive, calls 0x08A6159C with (a1, count) and reads the count
// again. A positive count then sets v0 = count + 1 (the asm spins v0 up to the count: a busy delay that only ends for odd counts;
// this keeps the emitter's result). Then 0x08A85B1C (sp, count), 0x08A61584 (a1, sp) and 0x08A5B9EC (sp) are called; ra is kept at +0x18.
void func_08C20AD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[5]; G[3] = word(rt, G[4] + 8u); G[16] = G[4]; if (static_cast<std::int32_t>(G[3]) > 0) { G[5] = G[3]; G[4] = G[17]; call_here(rt, ctx, 0x08A6159Cu); G[3] = word(rt, G[16] + 8u); G[5] = G[3]; if (static_cast<std::int32_t>(G[3]) > 0) { G[2] = G[3] + 1u; G[5] = G[3]; } } else G[5] = G[3]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A61584u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; }
// Moves the field at +4 of the object (a0) down by the delta (a2 - a1): calls 0x08B79BAC (a0 = a1, a1 = a2, a2 = word(+4) - a2), then
// 0x08C24A18 (a0 = that value + a1, a1 = word(+4), a2 = sp), then subtracts the delta from word(+4). v0 = a1.
void func_08C24A70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[18] = G[5]; G[17] = G[6] - G[18]; G[16] = word(rt, G[4] + 4u); G[4] = G[5]; G[5] = G[6]; G[16] -= G[6]; G[6] = G[16]; call_here(rt, ctx, 0x08B79BACu); G[5] = word(rt, G[19] + 4u); G[4] = G[16] + G[18]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08C24A18u); G[3] = word(rt, G[19] + 4u); G[2] = G[18]; G[3] -= G[17]; put(rt, G[19] + 4u, G[3]); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Copies `count` 12-byte records from the source (a0, stop a1) to the destination (a2). A non-null destination gets the word at +0, the
// byte at +8, and between them the call 0x08AAE214 (dst + 4, src + 4). v0 = the destination after the last record (a2 when a0 == a1).
// Copies the 0x0C-byte entries from [a0, a1) to the array at a2. For each entry with a non-null destination: word 0 is stored,
// then 0x08AAE214(dst+4, src+4) runs, then the byte at +8 is copied. The pointers step even for a null destination.
// Returns the destination after the run (v0).
void func_08C3564C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[5]; G[18] = G[4]; G[16] = G[6]; if (G[4] != G[5]) { G[17] = G[4]; do { G[4] = G[16] + 4u; G[5] = G[18] + 4u; G[17] += 0xCu; if (G[16] != 0u) { G[2] = word(rt, G[18]); put(rt, G[16], G[2]); call_here(rt, ctx, 0x08AAE214u); G[2] = load8(G[18] + 8u); store8(G[16] + 8u, G[2]); } G[18] = G[17]; G[16] += 0xCu; } while (G[19] != G[17]); } G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Sets the header of the object at a0 to 0x08CDBAD8. When the byte at +0x64 is set, the non-null pointers at +0x8, +0x14 and +0x1C go to
// 0x08B61FC0. Then 0x08B5C280 runs on the object, and the function tail-jumps to 0x08B64654 with a0 = the object.
void func_08C596A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        ctx.gpr[2] = 0x08CDBAD8u;
        ctx.gpr[16] = object;
        ctx.gpr[3] = load8(object + 0x64u);
        put(rt, object, ctx.gpr[2]);
        if (ctx.gpr[3] != 0u) {
            for (const u32 offset : {0x8u, 0x14u, 0x1Cu}) {
                ctx.gpr[2] = word(rt, object + offset);
                ctx.gpr[4] = ctx.gpr[2];
                if (ctx.gpr[2] != 0u) call_here(rt, ctx, 0x08B61FC0u);
            }
        }
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x08B5C280u);
        ctx.gpr[4] = object;
    }
    jump(ctx, 0x08B64654u);
}
// Sets up the object at a0: 0x08CDC454 at +0, 0x08CDC47C at +0xB0, and 0x08CDC468 at +8 (its address is a0 + 0xC for the first call).
// Calls 0x08C786B4 (a0 + 0xC), then 0x08C553B0 (object, 0x08CDC424), then sets +0xB0 to 0x08CDB088 and calls 0x08B6543C on +0xB0.
// The function tail-jumps to 0x08B64654 with a0 = the object.
// Sets the vtable words of self (0x08CDC454 at +0, 0x08CDC47C at +0xB0, 0x08CDC468 at +8), runs 0x08C786B4(self+0xC), then
// 0x08C553B0(self, 0x08CDC424), stores 0x08CDB088 at +0xB0 and calls 0x08B6543C(self+0xB0). Then tail-calls 0x08B64654(self).
void func_08C78744(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CDC454u; G[16] = G[4]; G[3] = 0x08CDC468u; put(rt, G[4], G[2]); G[2] = 0x08CDC47Cu; put(rt, G[16] + 0xB0u, G[2]); G[4] += 0xCu; put(rt, G[16] + 8u, G[3]); call_here(rt, ctx, 0x08C786B4u); G[5] = 0x08CDC424u; G[4] = G[16]; call_here(rt, ctx, 0x08C553B0u); G[2] = 0x08CDB088u; G[4] = G[16] + 0xB0u; put(rt, G[16] + 0xB0u, G[2]); call_here(rt, ctx, 0x08B6543Cu); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }
// Builds the object at a0: 0x08CDC314 at +0 and 0x08CDC328 at +0xAC, then calls 0x08C786B4 on a0 + 8. Then it reads the table at 0x08CDC2F8:
// p = word(+4), q = word(+8). p goes to +0, q to (object + word(p - 0xC)), +4 is cleared, and 0x08CDB088 goes to +0xAC. The function
// tail-jumps to 0x08B6543C with a0 = object + 0xAC.
void func_08C79828(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CDC314u; G[17] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CDC328u; put(rt, G[17] + 0xACu, G[2]); G[4] += 8u; call_here(rt, ctx, 0x08C786B4u); G[2] = 0x08CDC2F8u; G[4] = word(rt, G[2] + 4u); G[5] = word(rt, G[2] + 8u); G[2] = 0x08CDB088u; G[3] = word(rt, G[4] - 0xCu); put(rt, G[17], G[4]); G[3] = G[17] + G[3]; G[4] = G[17] + 0xACu; put(rt, G[3], G[5]); put(rt, G[17] + 4u, 0u); put(rt, G[17] + 0xACu, G[2]); } G[16] = s0; G[17] = s1; jump(ctx, 0x08B6543Cu); }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_196
} // namespace gt::game

#define HOT196(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_196::name, gt::ReturnKind::kind)
HOT196(0x08B5B3E4u, func_08B5B3E4, Word);
HOT196(0x08B5E950u, func_08B5E950, Word);
HOT196(0x08B5ED58u, func_08B5ED58, Word);
HOT196(0x08A709CCu, func_08A709CC, Word);
// HOT196(0x08A70A48u, func_08A70A48, Word);  // no comparable synthetic case yet
// HOT196(0x08AB4724u, func_08AB4724, Word);  // no comparable synthetic case yet
HOT196(0x08C2C2F0u, func_08C2C2F0, Word);
HOT196(0x08C2C3F0u, func_08C2C3F0, Word);
HOT196(0x08BFEDA4u, func_08BFEDA4, Word);
HOT196(0x08C2AE10u, func_08C2AE10, Word);
HOT196(0x08BBD8CCu, func_08BBD8CC, Word);
HOT196(0x08BBEB68u, func_08BBEB68, Word);
// HOT196(0x08B85948u, func_08B85948, Word);  // no comparable synthetic case yet
// HOT196(0x08B89BB0u, func_08B89BB0, Word);  // no comparable synthetic case yet
HOT196(0x08B7878Cu, func_08B7878C, Word);
HOT196(0x08B7A340u, func_08B7A340, Word);
HOT196(0x08B0F06Cu, func_08B0F06C, Word);
HOT196(0x08B0F0E8u, func_08B0F0E8, Word);
HOT196(0x08B0D580u, func_08B0D580, DoubleWord);
HOT196(0x08B0D5FCu, func_08B0D5FC, DoubleWord);
// HOT196(0x088056F8u, func_088056F8, Word);  // no comparable synthetic case yet
// HOT196(0x0880AF30u, func_0880AF30, Word);  // no comparable synthetic case yet
// HOT196(0x08860500u, func_08860500, Word);  // no comparable synthetic case yet
HOT196(0x088723F4u, func_088723F4, Word);
HOT196(0x08872834u, func_08872834, Word);
HOT196(0x08879D98u, func_08879D98, Word);
// HOT196(0x0887B060u, func_0887B060, Word);  // no comparable synthetic case yet
HOT196(0x088819D0u, func_088819D0, Word);
HOT196(0x088854DCu, func_088854DC, Word);
HOT196(0x0888654Cu, func_0888654C, Word);
HOT196(0x0888C03Cu, func_0888C03C, Word);
HOT196(0x08895B80u, func_08895B80, Word);
HOT196(0x0889947Cu, func_0889947C, Word);
// HOT196(0x088A117Cu, func_088A117C, Word);  // no comparable synthetic case yet
HOT196(0x088A6628u, func_088A6628, Word);
// HOT196(0x088D2C8Cu, func_088D2C8C, Word);  // no comparable synthetic case yet
HOT196(0x088DA964u, func_088DA964, Word);
// HOT196(0x088E43D0u, func_088E43D0, Word);  // no comparable synthetic case yet
HOT196(0x088E5300u, func_088E5300, Word);
HOT196(0x088E6B84u, func_088E6B84, Word);
HOT196(0x088FDA84u, func_088FDA84, Word);
// HOT196(0x088FE99Cu, func_088FE99C, Word);  // no comparable synthetic case yet
HOT196(0x08905A18u, func_08905A18, Word);
HOT196(0x08905EB4u, func_08905EB4, Word);
HOT196(0x08908DD0u, func_08908DD0, Float);
HOT196(0x0891601Cu, func_0891601C, Word);
HOT196(0x0891A7D8u, func_0891A7D8, Word);
HOT196(0x0891C7C4u, func_0891C7C4, Word);
HOT196(0x0891C8A4u, func_0891C8A4, Word);
// HOT196(0x08927A0Cu, func_08927A0C, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
HOT196(0x0893641Cu, func_0893641C, Word);
HOT196(0x08939178u, func_08939178, Word);
HOT196(0x089416D4u, func_089416D4, Word);
HOT196(0x08947C74u, func_08947C74, Float);
HOT196(0x089776D8u, func_089776D8, Word);
// HOT196(0x08986058u, func_08986058, Word);  // no comparable synthetic case yet
HOT196(0x0899C900u, func_0899C900, Word);
HOT196(0x089BA9E4u, func_089BA9E4, Word);
HOT196(0x089C4590u, func_089C4590, Word);
HOT196(0x089E7020u, func_089E7020, Word);
HOT196(0x08A004F8u, func_08A004F8, Word);
HOT196(0x08A014DCu, func_08A014DC, Word);
HOT196(0x08A1FF94u, func_08A1FF94, Word);
HOT196(0x08A2E7C4u, func_08A2E7C4, Word);
HOT196(0x08A40A54u, func_08A40A54, Word);
// HOT196(0x08A4D308u, func_08A4D308, Word);  // no comparable synthetic case yet
HOT196(0x08A619FCu, func_08A619FC, Word);
HOT196(0x08A75ED8u, func_08A75ED8, Word);
HOT196(0x08A7FCD0u, func_08A7FCD0, Word);
HOT196(0x08A983F0u, func_08A983F0, Word);
HOT196(0x08AAC6BCu, func_08AAC6BC, Word);
HOT196(0x08AB2B50u, func_08AB2B50, Word);
HOT196(0x08ABF7ECu, func_08ABF7EC, Word);
HOT196(0x08AC3FD4u, func_08AC3FD4, Word);
// HOT196(0x08ACC070u, func_08ACC070, Word);  // no comparable synthetic case yet
HOT196(0x08AD1E98u, func_08AD1E98, Word);
HOT196(0x08AE2434u, func_08AE2434, Word);
HOT196(0x08AE87F8u, func_08AE87F8, Word);
HOT196(0x08AEDC78u, func_08AEDC78, Word);
// HOT196(0x08AF1124u, func_08AF1124, Word);  // no comparable synthetic case yet
HOT196(0x08AF4504u, func_08AF4504, Word);
HOT196(0x08AF5CE4u, func_08AF5CE4, Word);
HOT196(0x08AF802Cu, func_08AF802C, Word);
HOT196(0x08AFA974u, func_08AFA974, Word);
HOT196(0x08AFCED4u, func_08AFCED4, Word);
// HOT196(0x08B0A13Cu, func_08B0A13C, Word);  // no comparable synthetic case yet
// HOT196(0x08B10B38u, func_08B10B38, Word);  // no comparable synthetic case yet
// HOT196(0x08B1728Cu, func_08B1728C, Word);  // no comparable synthetic case yet
// HOT196(0x08B2DFB4u, func_08B2DFB4, Word);  // no comparable synthetic case yet
HOT196(0x08B30F84u, func_08B30F84, Word);
// HOT196(0x08B323E4u, func_08B323E4, Word);  // no comparable synthetic case yet
HOT196(0x08B325E0u, func_08B325E0, Word);
HOT196(0x08B40D54u, func_08B40D54, Word);
HOT196(0x08B464E0u, func_08B464E0, Word);
HOT196(0x08B59194u, func_08B59194, Word);
HOT196(0x08B59C14u, func_08B59C14, Word);
HOT196(0x08B6F300u, func_08B6F300, DoubleWord);
HOT196(0x08B767D0u, func_08B767D0, Word);
HOT196(0x08B8F7A0u, func_08B8F7A0, Word);
HOT196(0x08B8FFA8u, func_08B8FFA8, Word);
HOT196(0x08B9045Cu, func_08B9045C, Word);
HOT196(0x08B9ECB4u, func_08B9ECB4, Word);
// HOT196(0x08BE4008u, func_08BE4008, Word);  // no comparable synthetic case yet
HOT196(0x08BE5F04u, func_08BE5F04, Word);
HOT196(0x08BE6BD4u, func_08BE6BD4, Word);
HOT196(0x08BE9EECu, func_08BE9EEC, Word);
// HOT196(0x08C20AD0u, func_08C20AD0, Word);  // no comparable synthetic case yet
// HOT196(0x08C24A70u, func_08C24A70, Word);  // no comparable synthetic case yet
HOT196(0x08C3564Cu, func_08C3564C, Word);
HOT196(0x08C596A4u, func_08C596A4, Word);
HOT196(0x08C78744u, func_08C78744, Word);
// HOT196(0x08C79828u, func_08C79828, Word);  // no comparable synthetic case yet
