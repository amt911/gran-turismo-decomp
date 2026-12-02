// Hot batch 226: sixty-four- to one-hundred-and-four-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_226 {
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
    if (!(value >= -2267483648.0f && value < 2267483648.0f)) return 0x7FFFFFFF;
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

// 0x08A5F0A4 (a0 = the owner): calls the owner's virtual +0x108 on a scratch word at sp+4 (after 0x08B85EB8 fills it), then the same
// virtual is called again with the scratch as its argument; the word it leaves is checked against the 0x08D74FD0 sentinel (the cleanup
// 0x08B60804 / 0x08B8542C runs when it is not). Then 0x08A76A94 yields a pointer that 0x08A5BA08 is given, the owner's word +0x38 is
// replaced, 0x08B8850C / 0x08B8A004 / 0x08B878E8 run on the owner, a 0x138-byte table is copied into the frame, and the 0xC-byte entries of
// the frame table are passed to 0x08C1F298 until the sentinel word 0x08CF6FDC.
void func_08A5F0A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x160u); put(rt, frame.at(0x150u), G[31]); put(rt, frame.at(0x148u), G[18]); put(rt, frame.at(0x140u), G[16]); put(rt, frame.at(0x14Cu), G[19]); put(rt, frame.at(0x144u), G[17]); G[5] = 0x08CB00E8u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[4] = G[18]; G[5] = G[16]; call_here(rt, ctx, G[17]); G[4] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; G[4] -= 4u; if (G[16] != G[2]) { G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; if (static_cast<std::int32_t>(G[2]) <= 0) { G[5] = frame.at(0u); call_here(rt, ctx, 0x08B8542Cu); } } call_here(rt, ctx, 0x08A76A94u); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[4] = word(rt, G[18] + 0x38u); if (G[4] != 0u) call_here(rt, ctx, 0x08A5B930u); G[5] = 0x08CF6F14u; G[6] = 0x08A5E0C8u; G[4] = G[18]; put(rt, G[18] + 0x38u, G[16]); call_here(rt, ctx, 0x08B8850Cu); G[4] = G[18]; G[5] = 0x08CF6F24u; G[6] = 0x08A5DD38u; call_here(rt, ctx, 0x08B8A004u); G[6] = 0x08A5D8E0u; G[7] = G[6]; G[4] = G[18]; G[5] = 0x08CB00F0u; call_here(rt, ctx, 0x08B878E8u); G[7] = 0x08C8EA94u; G[6] = frame.at(8u); G[8] = G[6]; G[9] = G[7] + 0x130u; do { G[2] = word(rt, G[7]); G[3] = word(rt, G[7] + 4u); G[4] = word(rt, G[7] + 8u); G[5] = word(rt, G[7] + 0xCu); put(rt, G[8], G[2]); G[7] += 0x10u; G[8] += 0x10u; put(rt, G[8] - 0xCu, G[3]); put(rt, G[8] - 8u, G[4]); put(rt, G[8] - 4u, G[5]); } while (G[7] != G[9]); G[2] = word(rt, G[7] + 4u); G[3] = word(rt, G[7]); G[19] = 0x08CF0000u; put(rt, G[8] + 4u, G[2]); put(rt, G[8], G[3]); G[5] = word(rt, frame.at(8u)); G[3] = word(rt, 0x08CF6FDCu); G[2] = word(rt, G[5]); G[16] = G[6] + 4u; if (G[2] != G[3]) { G[17] = frame.at(0x14u); do { G[6] = G[16]; G[4] = G[18]; call_here(rt, ctx, 0x08C1F298u); G[5] = word(rt, G[17]); G[3] = word(rt, 0x08CF6FDCu); G[16] += 0xCu; G[2] = word(rt, G[5]); G[17] += 0xCu; } while (G[2] != G[3]); } G[18] = word(rt, frame.at(0x148u)); G[16] = word(rt, frame.at(0x140u)); G[19] = word(rt, frame.at(0x14Cu)); G[17] = word(rt, frame.at(0x144u)); } }
// 0x08BE9C90 (a0 = the owner, a1 = a flag, a2 = a node, a3 = a text holder; v0 = the 0x18-byte object): with the flag clear and the node
// not the owner's list head +4, the texts at [a3] and [node +0x10] (their headers 0xC bytes back) are compared by 0x08B36170 (the shorter
// length as the limit), and the difference of the lengths decides the mark (below zero marks 1). An object of 0x18 bytes is made; its +0x10
// part takes the text (0x08B88F44(part, a3), then the holder's word +4 copied to part +4); 0x08B5F2B8(mark, object, node, owner + 4) and the
// owner's word +0x14 counts it.
void func_08BE9C90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4], flag = ctx.gpr[5], node = ctx.gpr[6], holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {31u, 0x2Cu}, {22u, 0x28u}, {17u, 0x14u}, {16u, 0x10u}});
    const u32 link = owner + 0x4u;
    ctx.gpr[21] = node;
    ctx.gpr[20] = link;
    ctx.gpr[19] = holder;
    ctx.gpr[18] = owner;
    bool mark = true;
    if (flag == 0u) {
        ctx.gpr[22] = 0u;
        if (node != link) {
            const u32 first_head = word(rt, holder);
            const u32 second_head = word(rt, node + 0x10u);
            const u32 first_length = word(rt, first_head - 0xCu);
            const u32 second_length = word(rt, second_head - 0xCu);
            ctx.gpr[16] = first_length;
            put(rt, frame.at(0x0u), first_length);
            put(rt, frame.at(0x4u), second_length);
            const u32 difference = first_length - second_length;
            const u32 shorter = second_length < first_length ? second_length : first_length;
            const u32 compared = call_set(rt, ctx, 0x08B36170u, {first_head, second_head, shorter});
            const u32 verdict = compared != 0u ? compared : difference;
            ctx.gpr[16] = verdict;
            if (static_cast<s32>(verdict) >= 0) mark = false;
        }
    }
    if (mark) ctx.gpr[22] = 1u;
    const u32 made = call_set(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    const u32 part = made + 0x10u;
    ctx.gpr[17] = made;
    ctx.gpr[16] = part;
    if (part != 0u) {
        call_set(rt, ctx, 0x08B88F44u, {part, holder});
        put(rt, part + 0x4u, word(rt, holder + 0x4u));
    }
    call_set(rt, ctx, 0x08B5F2B8u, {ctx.gpr[22], made, node, link});
    put(rt, owner + 0x14u, word(rt, owner + 0x14u) + 1u);
    ctx.gpr[2] = made;
}
// 0x0897A8BC (a0 = the owner, a2 > 0, a3 = a holder word): the first item comes from 0x089C9C34 into sp+8 (0x08CA3268 is reported
// when it is missing), the holder's item is read at [a3] (0x08CA2F84 when it is missing) and its virtual +0xC fills sp+4; 0x089C677C
// and 0x08A85B1C carry the result on, 0x08A5BAD8 runs on the owner unless the item is the owner's, and 0x08A5B9EC releases the item.
// When the word at sp+4 is not the 0x08D74FD0 sentinel, 0x08B60804 / 0x08B8542C run as in 0x08A5F0A4; 0x08A5B9EC is called on sp+8 last.
void func_0897A8BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x1Cu}, {16u, 0x10u}, {31u, 0x24u}, {20u, 0x20u}, {18u, 0x18u}, {17u, 0x14u}});
    ctx.gpr[19] = owner;
    ctx.gpr[16] = holder;
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        const u32 first_out = frame.at(0x8u);
        const u32 buffer = frame.at(0x4u);
        const u32 slot = frame.at(0xCu);
        ctx.gpr[20] = first_out;
        ctx.gpr[4] = first_out;
        call_here(rt, ctx, 0x089C9C34u);
        const u32 head = word(rt, first_out);
        ctx.gpr[18] = head;
        if (head == 0u) {
            ctx.gpr[4] = 0x08CA3268u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const u32 item = word(rt, holder);
        ctx.gpr[17] = item;
        if (item == 0u) {
            ctx.gpr[4] = 0x08CA2F84u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.gpr[2] = word(rt, item);
        const u32 method = word(rt, ctx.gpr[2] + 0xCu);
        ctx.gpr[3] = method;
        ctx.gpr[16] = buffer;
        ctx.gpr[4] = buffer;
        ctx.gpr[5] = item;
        ctx.gpr[17] = slot;
        call_here(rt, ctx, method);

        ctx.gpr[4] = head;
        ctx.gpr[5] = buffer;
        call_here(rt, ctx, 0x089C677Cu);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = slot;
        ctx.gpr[17] = slot;
        call_here(rt, ctx, 0x08A85B1Cu);
        const u32 slot_word = word(rt, slot);
        ctx.gpr[5] = slot_word;
        if (owner != slot) {
            ctx.gpr[4] = owner;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);

        u32 a1 = slot_word;
        const u32 result = word(rt, buffer);
        const u32 back = result - 0xCu;
        ctx.gpr[16] = back;
        if (back != 0x08D74FD0u) {
            ctx.gpr[4] = result - 0x4u;
            ctx.gpr[5] = 0xFFFFFFFFu;
            call_here(rt, ctx, 0x08B60804u);
            a1 = 0xFFFFFFFFu;
            if (static_cast<s32>(ctx.gpr[2]) <= 0) {
                ctx.gpr[4] = back;
                ctx.gpr[5] = frame.at(0x0u);
                call_here(rt, ctx, 0x08B8542Cu);
                a1 = frame.at(0x0u);
            }
        }
        ctx.gpr[4] = first_out;
        ctx.gpr[5] = a1;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// 0x08A6C6B0 (a0 = the owner, a1 = the word holding an object, a2 = a mode, a3 = a holder; no result): mode 0 takes the object at [a1]
// (0x08CB06B8 is reported when it is missing), calls its virtual +0x34 for a value and passes that to 0x08A960C0 with the owner's
// item; 0x08A5BAD8 runs on the owner unless the item is the owner's, then 0x08A5B9EC releases the item. Mode 1 does the same through
// 0x08A6C410 and the virtuals +0x3C and 0x08A6C188, and releases the frame's item last.
void func_08A6C6B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[17] = G[4]; G[16] = G[7]; if (G[6] == 0u) { G[16] = word(rt, G[5]); if (G[16] == 0u) { G[4] = 0x08CB06B8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0x34u); G[16] = frame.at(8u); call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08A960C0u); G[5] = word(rt, frame.at(8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[4] = frame.at(0u); call_here(rt, ctx, 0x08A6C410u); G[18] = word(rt, frame.at(0u)); if (G[18] == 0u) { G[4] = 0x08CB0754u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[16]); if (G[16] == 0u) { G[4] = 0x08CB06B8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0x3Cu); G[16] = frame.at(4u); call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A6C188u); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08A960C0u); G[5] = word(rt, frame.at(4u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x18u)); } }
// 0x08BC97C8 (a0 = an object; its +0x10 part goes to 0x08B34888, and the object gets the vtable 0x08CBF488 at the end): with the count
// +0x2C at zero, the pending pair at +0x34 / +0x38 is released (its +4 piece's first virtual runs on the old +0x34 word, which is then cleared;
// 0x08B28BE0 and 0x08B64654 run on the part); otherwise the count drops by one and, at zero, the pending pair is taken and the flag byte
// +0x30 releases through 0x08B34C1C. Then 0x08B34B24 runs on the part, and the taken pair's virtuals +8 (on the first piece) and +0 (on
// the second, with the first as argument) run.
void func_08BC97C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x0u), G[16]); G[2] = 0x08CC5240u; G[17] = G[4]; G[16] = word(rt, G[4] + 0x10u); put(rt, G[4], G[2]); G[4] = G[16]; call_here(rt, ctx, 0x08B34888u); G[2] = word(rt, G[16] + 0x2Cu); G[4] = G[16]; if (G[2] == 0u) { G[18] = G[16] + 0x34u; call_here(rt, ctx, 0x08B34B24u); G[4] = word(rt, G[18] + 4u); if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x34u); call_here(rt, ctx, G[2]); put(rt, G[18] + 4u, 0u); put(rt, G[16] + 0x34u, 0u); } G[4] = G[16]; call_here(rt, ctx, 0x08B28BE0u); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } else { G[2] = word(rt, G[16] + 0x2Cu); G[19] = 0u; G[18] = 0u; G[2] -= 1u; put(rt, G[16] + 0x2Cu, G[2]); G[3] = word(rt, G[16] + 0x2Cu); if (G[3] == 0u) { G[2] = word(rt, G[16] + 0x34u); if (G[2] != 0u) { G[19] = word(rt, G[16] + 0x38u); G[18] = G[2]; put(rt, G[16] + 0x34u, 0u); put(rt, G[16] + 0x38u, 0u); } G[2] = load8(G[16] + 0x30u); if (G[2] != 0u) { G[4] = G[16]; call_here(rt, ctx, 0x08B34C1Cu); } } G[4] = G[16]; call_here(rt, ctx, 0x08B34B24u); if (G[18] != 0u) { G[3] = word(rt, G[18]); G[2] = word(rt, G[3] + 8u); G[4] = G[18]; call_here(rt, ctx, G[2]); } G[4] = G[19]; if (G[19] != 0u) { G[3] = word(rt, G[19]); G[2] = word(rt, G[3]); G[5] = G[18]; call_here(rt, ctx, G[2]); } } G[2] = 0x08CBF488u; put(rt, G[17], G[2]); G[17] = word(rt, frame.at(0x4u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[16] = word(rt, frame.at(0x0u)); } }
// 0x08A608E4 (a0 = the owner): calls the owner's virtual +0x108 on a scratch word at sp+4 (after 0x08B85EB8 fills it), then the same
// virtual is called again with the scratch as its argument; the word it leaves is checked against the 0x08D74FD0 sentinel (the cleanup
// 0x08B60804 / 0x08B8542C runs when it is not). Then 0x08A76A94 yields a pointer that 0x08A5BA08 is given, the owner's word +0x38 is
// replaced, 0x08B8850C / 0x08B8A004 / 0x08B878E8 run on the owner, a 0x138-byte table is copied into the frame, and the 0xC-byte entries of
// the frame table are passed to 0x08C1F4C8 until the sentinel word 0x08CF6FDC.
void func_08A608E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x160u); put(rt, frame.at(0x150u), G[31]); put(rt, frame.at(0x148u), G[18]); put(rt, frame.at(0x140u), G[16]); put(rt, frame.at(0x14Cu), G[19]); put(rt, frame.at(0x144u), G[17]); G[5] = 0x08CB0160u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[4] = G[18]; G[5] = G[16]; call_here(rt, ctx, G[17]); G[4] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; G[4] -= 4u; if (G[16] != G[2]) { G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; if (static_cast<std::int32_t>(G[2]) <= 0) { G[5] = frame.at(0u); call_here(rt, ctx, 0x08B8542Cu); } } call_here(rt, ctx, 0x08A76A94u); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[4] = word(rt, G[18] + 0x38u); if (G[4] != 0u) call_here(rt, ctx, 0x08A5B930u); G[5] = 0x08CF6F14u; G[6] = 0x08A5FC4Cu; G[4] = G[18]; put(rt, G[18] + 0x38u, G[16]); call_here(rt, ctx, 0x08B8850Cu); G[4] = G[18]; G[5] = 0x08CF6F24u; G[6] = 0x08A5F8F0u; call_here(rt, ctx, 0x08B8A004u); G[6] = 0x08A5F50Cu; G[7] = G[6]; G[4] = G[18]; G[5] = 0x08CB0168u; call_here(rt, ctx, 0x08B878E8u); G[7] = 0x08C8EBE8u; G[6] = frame.at(8u); G[8] = G[6]; G[9] = G[7] + 0x130u; do { G[2] = word(rt, G[7]); G[3] = word(rt, G[7] + 4u); G[4] = word(rt, G[7] + 8u); G[5] = word(rt, G[7] + 0xCu); put(rt, G[8], G[2]); G[7] += 0x10u; G[8] += 0x10u; put(rt, G[8] - 0xCu, G[3]); put(rt, G[8] - 8u, G[4]); put(rt, G[8] - 4u, G[5]); } while (G[7] != G[9]); G[2] = word(rt, G[7] + 4u); G[3] = word(rt, G[7]); G[19] = 0x08CF0000u; put(rt, G[8] + 4u, G[2]); put(rt, G[8], G[3]); G[5] = word(rt, frame.at(8u)); G[3] = word(rt, 0x08CF6FDCu); G[2] = word(rt, G[5]); G[16] = G[6] + 4u; if (G[2] != G[3]) { G[17] = frame.at(0x14u); do { G[6] = G[16]; G[4] = G[18]; call_here(rt, ctx, 0x08C1F4C8u); G[5] = word(rt, G[17]); G[3] = word(rt, 0x08CF6FDCu); G[16] += 0xCu; G[2] = word(rt, G[5]); G[17] += 0xCu; } while (G[2] != G[3]); } G[18] = word(rt, frame.at(0x148u)); G[16] = word(rt, frame.at(0x140u)); G[19] = word(rt, frame.at(0x14Cu)); G[17] = word(rt, frame.at(0x144u)); } }
// 0x08A7414C (a0 = the owner): calls the owner's virtual +0x108 on a scratch word at sp+4 (after 0x08B85EB8 fills it), then the same
// virtual is called again with the scratch as its argument; the word it leaves is checked against the 0x08D74FD0 sentinel (the cleanup
// 0x08B60804 / 0x08B8542C runs when it is not). Then 0x08A76A94 yields a pointer that 0x08A5BA08 is given, the owner's word +0x38 is
// replaced, 0x08B8850C / 0x08B8A004 / 0x08B878E8 run on the owner, a 0x138-byte table is copied into the frame, and the 0xC-byte entries of
// the frame table are passed to 0x08C24E6C until the sentinel word 0x08CF6FDC.
void func_08A7414C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x160u); put(rt, frame.at(0x150u), G[31]); put(rt, frame.at(0x148u), G[18]); put(rt, frame.at(0x140u), G[16]); put(rt, frame.at(0x14Cu), G[19]); put(rt, frame.at(0x144u), G[17]); G[5] = 0x08CB0C10u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[4] = G[18]; G[5] = G[16]; call_here(rt, ctx, G[17]); G[4] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; G[4] -= 4u; if (G[16] != G[2]) { G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; if (static_cast<std::int32_t>(G[2]) <= 0) { G[5] = frame.at(0u); call_here(rt, ctx, 0x08B8542Cu); } } call_here(rt, ctx, 0x08A76A94u); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[4] = word(rt, G[18] + 0x38u); if (G[4] != 0u) call_here(rt, ctx, 0x08A5B930u); G[5] = 0x08CF6F14u; G[6] = 0x08A7350Cu; G[4] = G[18]; put(rt, G[18] + 0x38u, G[16]); call_here(rt, ctx, 0x08B8850Cu); G[4] = G[18]; G[5] = 0x08CF6F24u; G[6] = 0x08A73208u; call_here(rt, ctx, 0x08B8A004u); G[6] = 0x08A72E4Cu; G[7] = G[6]; G[4] = G[18]; G[5] = 0x08CB0C18u; call_here(rt, ctx, 0x08B878E8u); G[7] = 0x08C8EEC4u; G[6] = frame.at(8u); G[8] = G[6]; G[9] = G[7] + 0x130u; do { G[2] = word(rt, G[7]); G[3] = word(rt, G[7] + 4u); G[4] = word(rt, G[7] + 8u); G[5] = word(rt, G[7] + 0xCu); put(rt, G[8], G[2]); G[7] += 0x10u; G[8] += 0x10u; put(rt, G[8] - 0xCu, G[3]); put(rt, G[8] - 8u, G[4]); put(rt, G[8] - 4u, G[5]); } while (G[7] != G[9]); G[2] = word(rt, G[7] + 4u); G[3] = word(rt, G[7]); G[19] = 0x08CF0000u; put(rt, G[8] + 4u, G[2]); put(rt, G[8], G[3]); G[5] = word(rt, frame.at(8u)); G[3] = word(rt, 0x08CF6FDCu); G[2] = word(rt, G[5]); G[16] = G[6] + 4u; if (G[2] != G[3]) { G[17] = frame.at(0x14u); do { G[6] = G[16]; G[4] = G[18]; call_here(rt, ctx, 0x08C24E6Cu); G[5] = word(rt, G[17]); G[3] = word(rt, 0x08CF6FDCu); G[16] += 0xCu; G[2] = word(rt, G[5]); G[17] += 0xCu; } while (G[2] != G[3]); } G[18] = word(rt, frame.at(0x148u)); G[16] = word(rt, frame.at(0x140u)); G[19] = word(rt, frame.at(0x14Cu)); G[17] = word(rt, frame.at(0x144u)); } }
// 0x08A841F4 (a0 = the owner): calls the owner's virtual +0x108 on a scratch word at sp+4 (after 0x08B85EB8 fills it), then the same
// virtual is called again with the scratch as its argument; the word it leaves is checked against the 0x08D74FD0 sentinel (the cleanup
// 0x08B60804 / 0x08B8542C runs when it is not). Then 0x08A76A94 yields a pointer that 0x08A5BA08 is given, the owner's word +0x38 is
// replaced, 0x08B8850C / 0x08B8A004 / 0x08B878E8 run on the owner, a 0x138-byte table is copied into the frame, and the 0xC-byte entries of
// the frame table are passed to 0x08C29AD8 until the sentinel word 0x08CF6FDC.
void func_08A841F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x160u); put(rt, frame.at(0x150u), G[31]); put(rt, frame.at(0x148u), G[18]); put(rt, frame.at(0x140u), G[16]); put(rt, frame.at(0x14Cu), G[19]); put(rt, frame.at(0x144u), G[17]); G[5] = 0x08CB16F4u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[4] = G[18]; G[5] = G[16]; call_here(rt, ctx, G[17]); G[4] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; G[4] -= 4u; if (G[16] != G[2]) { G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; if (static_cast<std::int32_t>(G[2]) <= 0) { G[5] = frame.at(0u); call_here(rt, ctx, 0x08B8542Cu); } } call_here(rt, ctx, 0x08A76A94u); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[4] = word(rt, G[18] + 0x38u); if (G[4] != 0u) call_here(rt, ctx, 0x08A5B930u); G[5] = 0x08CF6F14u; G[6] = 0x08A83340u; G[4] = G[18]; put(rt, G[18] + 0x38u, G[16]); call_here(rt, ctx, 0x08B8850Cu); G[4] = G[18]; G[5] = 0x08CF6F24u; G[6] = 0x08A82FB0u; call_here(rt, ctx, 0x08B8A004u); G[6] = 0x08A82C30u; G[7] = G[6]; G[4] = G[18]; G[5] = 0x08CB16FCu; call_here(rt, ctx, 0x08B878E8u); G[7] = 0x08C8F1F8u; G[6] = frame.at(8u); G[8] = G[6]; G[9] = G[7] + 0x130u; do { G[2] = word(rt, G[7]); G[3] = word(rt, G[7] + 4u); G[4] = word(rt, G[7] + 8u); G[5] = word(rt, G[7] + 0xCu); put(rt, G[8], G[2]); G[7] += 0x10u; G[8] += 0x10u; put(rt, G[8] - 0xCu, G[3]); put(rt, G[8] - 8u, G[4]); put(rt, G[8] - 4u, G[5]); } while (G[7] != G[9]); G[2] = word(rt, G[7] + 4u); G[3] = word(rt, G[7]); G[19] = 0x08CF0000u; put(rt, G[8] + 4u, G[2]); put(rt, G[8], G[3]); G[5] = word(rt, frame.at(8u)); G[3] = word(rt, 0x08CF6FDCu); G[2] = word(rt, G[5]); G[16] = G[6] + 4u; if (G[2] != G[3]) { G[17] = frame.at(0x14u); do { G[6] = G[16]; G[4] = G[18]; call_here(rt, ctx, 0x08C29AD8u); G[5] = word(rt, G[17]); G[3] = word(rt, 0x08CF6FDCu); G[16] += 0xCu; G[2] = word(rt, G[5]); G[17] += 0xCu; } while (G[2] != G[3]); } G[18] = word(rt, frame.at(0x148u)); G[16] = word(rt, frame.at(0x140u)); G[19] = word(rt, frame.at(0x14Cu)); G[17] = word(rt, frame.at(0x144u)); } }
// 0x08A86910 (a0 = the owner): calls the owner's virtual +0x108 on a scratch word at sp+4 (after 0x08B85EB8 fills it), then the same
// virtual is called again with the scratch as its argument; the word it leaves is checked against the 0x08D74FD0 sentinel (the cleanup
// 0x08B60804 / 0x08B8542C runs when it is not). Then 0x08A76A94 yields a pointer that 0x08A5BA08 is given, the owner's word +0x38 is
// replaced, 0x08B8850C / 0x08B8A004 / 0x08B878E8 run on the owner, a 0x138-byte table is copied into the frame, and the 0xC-byte entries of
// the frame table are passed to 0x08C2A294 until the sentinel word 0x08CF6FDC.
void func_08A86910(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x160u); put(rt, frame.at(0x150u), G[31]); put(rt, frame.at(0x148u), G[18]); put(rt, frame.at(0x140u), G[16]); put(rt, frame.at(0x14Cu), G[19]); put(rt, frame.at(0x144u), G[17]); G[5] = 0x08CB1884u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[4] = G[18]; G[5] = G[16]; call_here(rt, ctx, G[17]); G[4] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; G[4] -= 4u; if (G[16] != G[2]) { G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; if (static_cast<std::int32_t>(G[2]) <= 0) { G[5] = frame.at(0u); call_here(rt, ctx, 0x08B8542Cu); } } call_here(rt, ctx, 0x08A76A94u); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[4] = word(rt, G[18] + 0x38u); if (G[4] != 0u) call_here(rt, ctx, 0x08A5B930u); G[5] = 0x08CF6F14u; G[6] = 0x08A85CDCu; G[4] = G[18]; put(rt, G[18] + 0x38u, G[16]); call_here(rt, ctx, 0x08B8850Cu); G[4] = G[18]; G[5] = 0x08CF6F24u; G[6] = 0x08A85980u; call_here(rt, ctx, 0x08B8A004u); G[6] = 0x08A855E0u; G[7] = G[6]; G[4] = G[18]; G[5] = 0x08CB1888u; call_here(rt, ctx, 0x08B878E8u); G[7] = 0x08C8F394u; G[6] = frame.at(8u); G[8] = G[6]; G[9] = G[7] + 0x130u; do { G[2] = word(rt, G[7]); G[3] = word(rt, G[7] + 4u); G[4] = word(rt, G[7] + 8u); G[5] = word(rt, G[7] + 0xCu); put(rt, G[8], G[2]); G[7] += 0x10u; G[8] += 0x10u; put(rt, G[8] - 0xCu, G[3]); put(rt, G[8] - 8u, G[4]); put(rt, G[8] - 4u, G[5]); } while (G[7] != G[9]); G[2] = word(rt, G[7] + 4u); G[3] = word(rt, G[7]); G[19] = 0x08CF0000u; put(rt, G[8] + 4u, G[2]); put(rt, G[8], G[3]); G[5] = word(rt, frame.at(8u)); G[3] = word(rt, 0x08CF6FDCu); G[2] = word(rt, G[5]); G[16] = G[6] + 4u; if (G[2] != G[3]) { G[17] = frame.at(0x14u); do { G[6] = G[16]; G[4] = G[18]; call_here(rt, ctx, 0x08C2A294u); G[5] = word(rt, G[17]); G[3] = word(rt, 0x08CF6FDCu); G[16] += 0xCu; G[2] = word(rt, G[5]); G[17] += 0xCu; } while (G[2] != G[3]); } G[18] = word(rt, frame.at(0x148u)); G[16] = word(rt, frame.at(0x140u)); G[19] = word(rt, frame.at(0x14Cu)); G[17] = word(rt, frame.at(0x144u)); } }
// 0x08A96EC0 (a0 = the owner): calls the owner's virtual +0x108 on a scratch word at sp+4 (after 0x08B85EB8 fills it), then the same
// virtual is called again with the scratch as its argument; the word it leaves is checked against the 0x08D74FD0 sentinel (the cleanup
// 0x08B60804 / 0x08B8542C runs when it is not). Then 0x08A76A94 yields a pointer that 0x08A5BA08 is given, the owner's word +0x38 is
// replaced, 0x08B8850C / 0x08B8A004 / 0x08B878E8 run on the owner, a 0x138-byte table is copied into the frame, and the 0xC-byte entries of
// the frame table are passed to 0x08C2D750 until the sentinel word 0x08CF6FDC.
void func_08A96EC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x160u); put(rt, frame.at(0x150u), G[31]); put(rt, frame.at(0x148u), G[18]); put(rt, frame.at(0x140u), G[16]); put(rt, frame.at(0x14Cu), G[19]); put(rt, frame.at(0x144u), G[17]); G[5] = 0x08CB2250u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[4] = G[18]; G[5] = G[16]; call_here(rt, ctx, G[17]); G[4] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; G[4] -= 4u; if (G[16] != G[2]) { G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; if (static_cast<std::int32_t>(G[2]) <= 0) { G[5] = frame.at(0u); call_here(rt, ctx, 0x08B8542Cu); } } call_here(rt, ctx, 0x08A76A94u); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[4] = word(rt, G[18] + 0x38u); if (G[4] != 0u) call_here(rt, ctx, 0x08A5B930u); G[5] = 0x08CF6F14u; G[6] = 0x08A96280u; G[4] = G[18]; put(rt, G[18] + 0x38u, G[16]); call_here(rt, ctx, 0x08B8850Cu); G[4] = G[18]; G[5] = 0x08CF6F24u; G[6] = 0x08A95F7Cu; call_here(rt, ctx, 0x08B8A004u); G[6] = 0x08A95BC0u; G[7] = G[6]; G[4] = G[18]; G[5] = 0x08CB2258u; call_here(rt, ctx, 0x08B878E8u); G[7] = 0x08C8F830u; G[6] = frame.at(8u); G[8] = G[6]; G[9] = G[7] + 0x130u; do { G[2] = word(rt, G[7]); G[3] = word(rt, G[7] + 4u); G[4] = word(rt, G[7] + 8u); G[5] = word(rt, G[7] + 0xCu); put(rt, G[8], G[2]); G[7] += 0x10u; G[8] += 0x10u; put(rt, G[8] - 0xCu, G[3]); put(rt, G[8] - 8u, G[4]); put(rt, G[8] - 4u, G[5]); } while (G[7] != G[9]); G[2] = word(rt, G[7] + 4u); G[3] = word(rt, G[7]); G[19] = 0x08CF0000u; put(rt, G[8] + 4u, G[2]); put(rt, G[8], G[3]); G[5] = word(rt, frame.at(8u)); G[3] = word(rt, 0x08CF6FDCu); G[2] = word(rt, G[5]); G[16] = G[6] + 4u; if (G[2] != G[3]) { G[17] = frame.at(0x14u); do { G[6] = G[16]; G[4] = G[18]; call_here(rt, ctx, 0x08C2D750u); G[5] = word(rt, G[17]); G[3] = word(rt, 0x08CF6FDCu); G[16] += 0xCu; G[2] = word(rt, G[5]); G[17] += 0xCu; } while (G[2] != G[3]); } G[18] = word(rt, frame.at(0x148u)); G[16] = word(rt, frame.at(0x140u)); G[19] = word(rt, frame.at(0x14Cu)); G[17] = word(rt, frame.at(0x144u)); } }
// 0x08AB102C (a0 = the owner): calls the owner's virtual +0x108 on a scratch word at sp+4 (after 0x08B85EB8 fills it), then the same
// virtual is called again with the scratch as its argument; the word it leaves is checked against the 0x08D74FD0 sentinel (the cleanup
// 0x08B60804 / 0x08B8542C runs when it is not). Then 0x08A76A94 yields a pointer that 0x08A5BA08 is given, the owner's word +0x38 is
// replaced, 0x08B8850C / 0x08B8A004 / 0x08B878E8 run on the owner, a 0x138-byte table is copied into the frame, and the 0xC-byte entries of
// the frame table are passed to 0x08C377C8 until the sentinel word 0x08CF6FDC.
void func_08AB102C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x160u); put(rt, frame.at(0x150u), G[31]); put(rt, frame.at(0x148u), G[18]); put(rt, frame.at(0x140u), G[16]); put(rt, frame.at(0x14Cu), G[19]); put(rt, frame.at(0x144u), G[17]); G[5] = 0x08CB3AE0u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[4] = G[18]; G[5] = G[16]; call_here(rt, ctx, G[17]); G[4] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; G[4] -= 4u; if (G[16] != G[2]) { G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; if (static_cast<std::int32_t>(G[2]) <= 0) { G[5] = frame.at(0u); call_here(rt, ctx, 0x08B8542Cu); } } call_here(rt, ctx, 0x08A76A94u); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[4] = word(rt, G[18] + 0x38u); if (G[4] != 0u) call_here(rt, ctx, 0x08A5B930u); G[5] = 0x08CF6F14u; G[6] = 0x08AB03ECu; G[4] = G[18]; put(rt, G[18] + 0x38u, G[16]); call_here(rt, ctx, 0x08B8850Cu); G[4] = G[18]; G[5] = 0x08CF6F24u; G[6] = 0x08AB00E8u; call_here(rt, ctx, 0x08B8A004u); G[6] = 0x08AAFD0Cu; G[7] = G[6]; G[4] = G[18]; G[5] = 0x08CB3AE8u; call_here(rt, ctx, 0x08B878E8u); G[7] = 0x08C90018u; G[6] = frame.at(8u); G[8] = G[6]; G[9] = G[7] + 0x130u; do { G[2] = word(rt, G[7]); G[3] = word(rt, G[7] + 4u); G[4] = word(rt, G[7] + 8u); G[5] = word(rt, G[7] + 0xCu); put(rt, G[8], G[2]); G[7] += 0x10u; G[8] += 0x10u; put(rt, G[8] - 0xCu, G[3]); put(rt, G[8] - 8u, G[4]); put(rt, G[8] - 4u, G[5]); } while (G[7] != G[9]); G[2] = word(rt, G[7] + 4u); G[3] = word(rt, G[7]); G[19] = 0x08CF0000u; put(rt, G[8] + 4u, G[2]); put(rt, G[8], G[3]); G[5] = word(rt, frame.at(8u)); G[3] = word(rt, 0x08CF6FDCu); G[2] = word(rt, G[5]); G[16] = G[6] + 4u; if (G[2] != G[3]) { G[17] = frame.at(0x14u); do { G[6] = G[16]; G[4] = G[18]; call_here(rt, ctx, 0x08C377C8u); G[5] = word(rt, G[17]); G[3] = word(rt, 0x08CF6FDCu); G[16] += 0xCu; G[2] = word(rt, G[5]); G[17] += 0xCu; } while (G[2] != G[3]); } G[18] = word(rt, frame.at(0x148u)); G[16] = word(rt, frame.at(0x140u)); G[19] = word(rt, frame.at(0x14Cu)); G[17] = word(rt, frame.at(0x144u)); } }
// 0x08AB27D8 (a0 = the owner): calls the owner's virtual +0x108 on a scratch word at sp+4 (after 0x08B85EB8 fills it), then the same
// virtual is called again with the scratch as its argument; the word it leaves is checked against the 0x08D74FD0 sentinel (the cleanup
// 0x08B60804 / 0x08B8542C runs when it is not). Then 0x08A76A94 yields a pointer that 0x08A5BA08 is given, the owner's word +0x38 is
// replaced, 0x08B8850C / 0x08B8A004 / 0x08B878E8 run on the owner, a 0x138-byte table is copied into the frame, and the 0xC-byte entries of
// the frame table are passed to 0x08C379F8 until the sentinel word 0x08CF6FDC.
void func_08AB27D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x160u); put(rt, frame.at(0x150u), G[31]); put(rt, frame.at(0x148u), G[18]); put(rt, frame.at(0x140u), G[16]); put(rt, frame.at(0x14Cu), G[19]); put(rt, frame.at(0x144u), G[17]); G[5] = 0x08CB3B58u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[4] = G[18]; G[5] = G[16]; call_here(rt, ctx, G[17]); G[4] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; G[4] -= 4u; if (G[16] != G[2]) { G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; if (static_cast<std::int32_t>(G[2]) <= 0) { G[5] = frame.at(0u); call_here(rt, ctx, 0x08B8542Cu); } } call_here(rt, ctx, 0x08A76A94u); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[4] = word(rt, G[18] + 0x38u); if (G[4] != 0u) call_here(rt, ctx, 0x08A5B930u); G[5] = 0x08CF6F14u; G[6] = 0x08AB1B70u; G[4] = G[18]; put(rt, G[18] + 0x38u, G[16]); call_here(rt, ctx, 0x08B8850Cu); G[4] = G[18]; G[5] = 0x08CF6F24u; G[6] = 0x08AB186Cu; call_here(rt, ctx, 0x08B8A004u); G[6] = 0x08AB1490u; G[7] = G[6]; G[4] = G[18]; G[5] = 0x08CB3B60u; call_here(rt, ctx, 0x08B878E8u); G[7] = 0x08C9016Cu; G[6] = frame.at(8u); G[8] = G[6]; G[9] = G[7] + 0x130u; do { G[2] = word(rt, G[7]); G[3] = word(rt, G[7] + 4u); G[4] = word(rt, G[7] + 8u); G[5] = word(rt, G[7] + 0xCu); put(rt, G[8], G[2]); G[7] += 0x10u; G[8] += 0x10u; put(rt, G[8] - 0xCu, G[3]); put(rt, G[8] - 8u, G[4]); put(rt, G[8] - 4u, G[5]); } while (G[7] != G[9]); G[2] = word(rt, G[7] + 4u); G[3] = word(rt, G[7]); G[19] = 0x08CF0000u; put(rt, G[8] + 4u, G[2]); put(rt, G[8], G[3]); G[5] = word(rt, frame.at(8u)); G[3] = word(rt, 0x08CF6FDCu); G[2] = word(rt, G[5]); G[16] = G[6] + 4u; if (G[2] != G[3]) { G[17] = frame.at(0x14u); do { G[6] = G[16]; G[4] = G[18]; call_here(rt, ctx, 0x08C379F8u); G[5] = word(rt, G[17]); G[3] = word(rt, 0x08CF6FDCu); G[16] += 0xCu; G[2] = word(rt, G[5]); G[17] += 0xCu; } while (G[2] != G[3]); } G[18] = word(rt, frame.at(0x148u)); G[16] = word(rt, frame.at(0x140u)); G[19] = word(rt, frame.at(0x14Cu)); G[17] = word(rt, frame.at(0x144u)); } }
// 0x08C0DDF8 (a0 = the owner, a1 = a flag, a2 = a node, a3 = a text holder): the same text-list pattern as 0x08BE9C90 (see there for the steps).
void func_08C0DDF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4], flag = ctx.gpr[5], node = ctx.gpr[6], holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {31u, 0x2Cu}, {22u, 0x28u}, {17u, 0x14u}, {16u, 0x10u}});
    const u32 link = owner + 0x4u;
    ctx.gpr[21] = node;
    ctx.gpr[20] = link;
    ctx.gpr[19] = holder;
    ctx.gpr[18] = owner;
    bool mark = true;
    if (flag == 0u) {
        ctx.gpr[22] = 0u;
        if (node != link) {
            const u32 first_head = word(rt, holder);
            const u32 second_head = word(rt, node + 0x10u);
            const u32 first_length = word(rt, first_head - 0xCu);
            const u32 second_length = word(rt, second_head - 0xCu);
            ctx.gpr[16] = first_length;
            put(rt, frame.at(0x0u), first_length);
            put(rt, frame.at(0x4u), second_length);
            const u32 difference = first_length - second_length;
            const u32 shorter = second_length < first_length ? second_length : first_length;
            const u32 compared = call_set(rt, ctx, 0x08B36170u, {first_head, second_head, shorter});
            const u32 verdict = compared != 0u ? compared : difference;
            ctx.gpr[16] = verdict;
            if (static_cast<s32>(verdict) >= 0) mark = false;
        }
    }
    if (mark) ctx.gpr[22] = 1u;
    const u32 made = call_set(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    const u32 part = made + 0x10u;
    ctx.gpr[17] = made;
    ctx.gpr[16] = part;
    if (part != 0u) {
        call_set(rt, ctx, 0x08B88F44u, {part, holder});
        put(rt, part + 0x4u, word(rt, holder + 0x4u));
    }
    call_set(rt, ctx, 0x08B5F2B8u, {ctx.gpr[22], made, node, link});
    put(rt, owner + 0x14u, word(rt, owner + 0x14u) + 1u);
    ctx.gpr[2] = made;
}
// 0x08C2FC7C (a0 = the owner, a1 = a flag, a2 = a node, a3 = a text holder): the same text-list pattern as 0x08BE9C90 (see there for the steps).
void func_08C2FC7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4], flag = ctx.gpr[5], node = ctx.gpr[6], holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {31u, 0x2Cu}, {22u, 0x28u}, {17u, 0x14u}, {16u, 0x10u}});
    const u32 link = owner + 0x4u;
    ctx.gpr[21] = node;
    ctx.gpr[20] = link;
    ctx.gpr[19] = holder;
    ctx.gpr[18] = owner;
    bool mark = true;
    if (flag == 0u) {
        ctx.gpr[22] = 0u;
        if (node != link) {
            const u32 first_head = word(rt, holder);
            const u32 second_head = word(rt, node + 0x10u);
            const u32 first_length = word(rt, first_head - 0xCu);
            const u32 second_length = word(rt, second_head - 0xCu);
            ctx.gpr[16] = first_length;
            put(rt, frame.at(0x0u), first_length);
            put(rt, frame.at(0x4u), second_length);
            const u32 difference = first_length - second_length;
            const u32 shorter = second_length < first_length ? second_length : first_length;
            const u32 compared = call_set(rt, ctx, 0x08B36170u, {first_head, second_head, shorter});
            const u32 verdict = compared != 0u ? compared : difference;
            ctx.gpr[16] = verdict;
            if (static_cast<s32>(verdict) >= 0) mark = false;
        }
    }
    if (mark) ctx.gpr[22] = 1u;
    const u32 made = call_set(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    const u32 part = made + 0x10u;
    ctx.gpr[17] = made;
    ctx.gpr[16] = part;
    if (part != 0u) {
        call_set(rt, ctx, 0x08B88F44u, {part, holder});
        put(rt, part + 0x4u, word(rt, holder + 0x4u));
    }
    call_set(rt, ctx, 0x08B5F2B8u, {ctx.gpr[22], made, node, link});
    put(rt, owner + 0x14u, word(rt, owner + 0x14u) + 1u);
    ctx.gpr[2] = made;
}
// 0x08C333A0 (a0 = the owner, a1 = a flag, a2 = a node, a3 = a text holder; v0 = the 0x18-byte object): with the flag clear and the node not the owner's
// +4 list head, the texts at [a3] and [node +0x10] (their headers 0xC bytes back) are compared by 0x08B36170(head 1, head 2, the shorter of the two lengths);
// its answer, or the difference of the lengths when it is zero, decides the mark: below zero marks (1), not below leaves the mark clear. 0x08A5BC20(0x18, 4)
// makes a 0x18-byte object whose +0x10 part takes the text (0x08B88F44(part, a3), then the holder's word +4 copied to the part's +4); the object goes to
// 0x08B5F2B8(mark, object, node, owner + 4) and the owner's word +0x14 counts it.
void func_08C333A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4], flag = ctx.gpr[5], node = ctx.gpr[6], holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {31u, 0x2Cu}, {22u, 0x28u}, {17u, 0x14u}, {16u, 0x10u}});
    const u32 link = owner + 0x4u;
    ctx.gpr[21] = node;
    ctx.gpr[20] = link;
    ctx.gpr[19] = holder;
    ctx.gpr[18] = owner;
    bool mark = true;
    if (flag == 0u) {
        ctx.gpr[22] = 0u;
        if (node != link) {
            const u32 first_head = word(rt, holder);
            const u32 second_head = word(rt, node + 0x10u);
            const u32 first_length = word(rt, first_head - 0xCu);
            const u32 second_length = word(rt, second_head - 0xCu);
            ctx.gpr[16] = first_length;
            put(rt, frame.at(0x0u), first_length);
            put(rt, frame.at(0x4u), second_length);
            const u32 difference = first_length - second_length;
            const u32 shorter = second_length < first_length ? second_length : first_length;
            const u32 compared = call_set(rt, ctx, 0x08B36170u, {first_head, second_head, shorter});
            const u32 verdict = compared != 0u ? compared : difference;
            ctx.gpr[16] = verdict;
            if (static_cast<s32>(verdict) >= 0) mark = false;
        }
    }
    if (mark) ctx.gpr[22] = 1u;
    const u32 made = call_set(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    const u32 part = made + 0x10u;
    ctx.gpr[17] = made;
    ctx.gpr[16] = part;
    if (part != 0u) {
        call_set(rt, ctx, 0x08B88F44u, {part, holder});
        put(rt, part + 0x4u, word(rt, holder + 0x4u));
    }
    call_set(rt, ctx, 0x08B5F2B8u, {ctx.gpr[22], made, node, link});
    put(rt, owner + 0x14u, word(rt, owner + 0x14u) + 1u);
    ctx.gpr[2] = made;
}
// 0x08C339E8 (a0 = the owner, a1 = a flag, a2 = a node, a3 = a text holder): the same text-list pattern as 0x08BE9C90 (see there for the steps).
void func_08C339E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4], flag = ctx.gpr[5], node = ctx.gpr[6], holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {31u, 0x2Cu}, {22u, 0x28u}, {17u, 0x14u}, {16u, 0x10u}});
    const u32 link = owner + 0x4u;
    ctx.gpr[21] = node;
    ctx.gpr[20] = link;
    ctx.gpr[19] = holder;
    ctx.gpr[18] = owner;
    bool mark = true;
    if (flag == 0u) {
        ctx.gpr[22] = 0u;
        if (node != link) {
            const u32 first_head = word(rt, holder);
            const u32 second_head = word(rt, node + 0x10u);
            const u32 first_length = word(rt, first_head - 0xCu);
            const u32 second_length = word(rt, second_head - 0xCu);
            ctx.gpr[16] = first_length;
            put(rt, frame.at(0x0u), first_length);
            put(rt, frame.at(0x4u), second_length);
            const u32 difference = first_length - second_length;
            const u32 shorter = second_length < first_length ? second_length : first_length;
            const u32 compared = call_set(rt, ctx, 0x08B36170u, {first_head, second_head, shorter});
            const u32 verdict = compared != 0u ? compared : difference;
            ctx.gpr[16] = verdict;
            if (static_cast<s32>(verdict) >= 0) mark = false;
        }
    }
    if (mark) ctx.gpr[22] = 1u;
    const u32 made = call_set(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    const u32 part = made + 0x10u;
    ctx.gpr[17] = made;
    ctx.gpr[16] = part;
    if (part != 0u) {
        call_set(rt, ctx, 0x08B88F44u, {part, holder});
        put(rt, part + 0x4u, word(rt, holder + 0x4u));
    }
    call_set(rt, ctx, 0x08B5F2B8u, {ctx.gpr[22], made, node, link});
    put(rt, owner + 0x14u, word(rt, owner + 0x14u) + 1u);
    ctx.gpr[2] = made;
}
// 0x089A43E8 (a0 = the owner, a2 > 0, a3 = a holder word): the count-family pattern of 0x0897A8BC (first item, holder item and carry calls as its constants say); see 0x0897A8BC for the steps.
void func_089A43E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x1Cu}, {16u, 0x10u}, {31u, 0x24u}, {20u, 0x20u}, {18u, 0x18u}, {17u, 0x14u}});
    ctx.gpr[19] = owner;
    ctx.gpr[16] = holder;
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        const u32 first_out = frame.at(0x8u);
        const u32 buffer = frame.at(0x4u);
        const u32 slot = frame.at(0xCu);
        ctx.gpr[20] = first_out;
        ctx.gpr[4] = first_out;
        call_here(rt, ctx, 0x089A354Cu);
        const u32 head = word(rt, first_out);
        ctx.gpr[18] = head;
        if (head == 0u) {
            ctx.gpr[4] = 0x08CA4D28u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const u32 item = word(rt, holder);
        ctx.gpr[17] = item;
        if (item == 0u) {
            ctx.gpr[4] = 0x08CA4BF4u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.gpr[2] = word(rt, item);
        const u32 method = word(rt, ctx.gpr[2] + 0xCu);
        ctx.gpr[3] = method;
        ctx.gpr[16] = buffer;
        ctx.gpr[4] = buffer;
        ctx.gpr[5] = item;
        ctx.gpr[17] = slot;
        call_here(rt, ctx, method);

        ctx.gpr[4] = head;
        ctx.gpr[5] = buffer;
        call_here(rt, ctx, 0x089A32C4u);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = slot;
        ctx.gpr[17] = slot;
        call_here(rt, ctx, 0x08A97A6Cu);
        const u32 slot_word = word(rt, slot);
        ctx.gpr[5] = slot_word;
        if (owner != slot) {
            ctx.gpr[4] = owner;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);

        u32 a1 = slot_word;
        const u32 result = word(rt, buffer);
        const u32 back = result - 0xCu;
        ctx.gpr[16] = back;
        if (back != 0x08D74FD0u) {
            ctx.gpr[4] = result - 0x4u;
            ctx.gpr[5] = 0xFFFFFFFFu;
            call_here(rt, ctx, 0x08B60804u);
            a1 = 0xFFFFFFFFu;
            if (static_cast<s32>(ctx.gpr[2]) <= 0) {
                ctx.gpr[4] = back;
                ctx.gpr[5] = frame.at(0x0u);
                call_here(rt, ctx, 0x08B8542Cu);
                a1 = frame.at(0x0u);
            }
        }
        ctx.gpr[4] = first_out;
        ctx.gpr[5] = a1;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// 0x089AEBE4 (a0 = the owner, a2 > 0, a3 = a holder word): the count-family pattern of 0x0897A8BC (first item, holder item and carry calls as its constants say); see 0x0897A8BC for the steps.
void func_089AEBE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x1Cu}, {16u, 0x10u}, {31u, 0x24u}, {20u, 0x20u}, {18u, 0x18u}, {17u, 0x14u}});
    ctx.gpr[19] = owner;
    ctx.gpr[16] = holder;
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        const u32 first_out = frame.at(0x8u);
        const u32 buffer = frame.at(0x4u);
        const u32 slot = frame.at(0xCu);
        ctx.gpr[20] = first_out;
        ctx.gpr[4] = first_out;
        call_here(rt, ctx, 0x089C9C34u);
        const u32 head = word(rt, first_out);
        ctx.gpr[18] = head;
        if (head == 0u) {
            ctx.gpr[4] = 0x08CA518Cu;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const u32 item = word(rt, holder);
        ctx.gpr[17] = item;
        if (item == 0u) {
            ctx.gpr[4] = 0x08CA50BCu;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.gpr[2] = word(rt, item);
        const u32 method = word(rt, ctx.gpr[2] + 0xCu);
        ctx.gpr[3] = method;
        ctx.gpr[16] = buffer;
        ctx.gpr[4] = buffer;
        ctx.gpr[5] = item;
        ctx.gpr[17] = slot;
        call_here(rt, ctx, method);

        ctx.gpr[4] = head;
        ctx.gpr[5] = buffer;
        call_here(rt, ctx, 0x089C677Cu);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = slot;
        ctx.gpr[17] = slot;
        call_here(rt, ctx, 0x08A85B1Cu);
        const u32 slot_word = word(rt, slot);
        ctx.gpr[5] = slot_word;
        if (owner != slot) {
            ctx.gpr[4] = owner;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);

        u32 a1 = slot_word;
        const u32 result = word(rt, buffer);
        const u32 back = result - 0xCu;
        ctx.gpr[16] = back;
        if (back != 0x08D74FD0u) {
            ctx.gpr[4] = result - 0x4u;
            ctx.gpr[5] = 0xFFFFFFFFu;
            call_here(rt, ctx, 0x08B60804u);
            a1 = 0xFFFFFFFFu;
            if (static_cast<s32>(ctx.gpr[2]) <= 0) {
                ctx.gpr[4] = back;
                ctx.gpr[5] = frame.at(0x0u);
                call_here(rt, ctx, 0x08B8542Cu);
                a1 = frame.at(0x0u);
            }
        }
        ctx.gpr[4] = first_out;
        ctx.gpr[5] = a1;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// 0x089C7508 (a0 = the owner, a2 > 0, a3 = a holder word): the count-family pattern of 0x0897A8BC (first item, holder item and carry calls as its constants say); see 0x0897A8BC for the steps.
void func_089C7508(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x1Cu}, {16u, 0x10u}, {31u, 0x24u}, {20u, 0x20u}, {18u, 0x18u}, {17u, 0x14u}});
    ctx.gpr[19] = owner;
    ctx.gpr[16] = holder;
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        const u32 first_out = frame.at(0x8u);
        const u32 buffer = frame.at(0x4u);
        const u32 slot = frame.at(0xCu);
        ctx.gpr[20] = first_out;
        ctx.gpr[4] = first_out;
        call_here(rt, ctx, 0x089C5850u);
        const u32 head = word(rt, first_out);
        ctx.gpr[18] = head;
        if (head == 0u) {
            ctx.gpr[4] = 0x08CA63A0u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const u32 item = word(rt, holder);
        ctx.gpr[17] = item;
        if (item == 0u) {
            ctx.gpr[4] = 0x08CA6304u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.gpr[2] = word(rt, item);
        const u32 method = word(rt, ctx.gpr[2] + 0xCu);
        ctx.gpr[3] = method;
        ctx.gpr[16] = buffer;
        ctx.gpr[4] = buffer;
        ctx.gpr[5] = item;
        ctx.gpr[17] = slot;
        call_here(rt, ctx, method);

        ctx.gpr[4] = head;
        ctx.gpr[5] = buffer;
        call_here(rt, ctx, 0x089C677Cu);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = slot;
        ctx.gpr[17] = slot;
        call_here(rt, ctx, 0x08A85B1Cu);
        const u32 slot_word = word(rt, slot);
        ctx.gpr[5] = slot_word;
        if (owner != slot) {
            ctx.gpr[4] = owner;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);

        u32 a1 = slot_word;
        const u32 result = word(rt, buffer);
        const u32 back = result - 0xCu;
        ctx.gpr[16] = back;
        if (back != 0x08D74FD0u) {
            ctx.gpr[4] = result - 0x4u;
            ctx.gpr[5] = 0xFFFFFFFFu;
            call_here(rt, ctx, 0x08B60804u);
            a1 = 0xFFFFFFFFu;
            if (static_cast<s32>(ctx.gpr[2]) <= 0) {
                ctx.gpr[4] = back;
                ctx.gpr[5] = frame.at(0x0u);
                call_here(rt, ctx, 0x08B8542Cu);
                a1 = frame.at(0x0u);
            }
        }
        ctx.gpr[4] = first_out;
        ctx.gpr[5] = a1;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// 0x08A41BA8 (a0 = the owner, a2 > 0, a3 = a holder word): the count-family pattern of 0x0897A8BC (first item, holder item and carry calls as its constants say); see 0x0897A8BC for the steps.
void func_08A41BA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x1Cu}, {16u, 0x10u}, {31u, 0x24u}, {20u, 0x20u}, {18u, 0x18u}, {17u, 0x14u}});
    ctx.gpr[19] = owner;
    ctx.gpr[16] = holder;
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        const u32 first_out = frame.at(0x8u);
        const u32 buffer = frame.at(0x4u);
        const u32 slot = frame.at(0xCu);
        ctx.gpr[20] = first_out;
        ctx.gpr[4] = first_out;
        call_here(rt, ctx, 0x08A40E90u);
        const u32 head = word(rt, first_out);
        ctx.gpr[18] = head;
        if (head == 0u) {
            ctx.gpr[4] = 0x08CADBFCu;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const u32 item = word(rt, holder);
        ctx.gpr[17] = item;
        if (item == 0u) {
            ctx.gpr[4] = 0x08CADB98u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.gpr[2] = word(rt, item);
        const u32 method = word(rt, ctx.gpr[2] + 0xCu);
        ctx.gpr[3] = method;
        ctx.gpr[16] = buffer;
        ctx.gpr[4] = buffer;
        ctx.gpr[5] = item;
        ctx.gpr[17] = slot;
        call_here(rt, ctx, method);

        ctx.gpr[4] = head;
        ctx.gpr[5] = buffer;
        call_here(rt, ctx, 0x08A40F7Cu);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = slot;
        ctx.gpr[17] = slot;
        call_here(rt, ctx, 0x08A85B1Cu);
        const u32 slot_word = word(rt, slot);
        ctx.gpr[5] = slot_word;
        if (owner != slot) {
            ctx.gpr[4] = owner;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);

        u32 a1 = slot_word;
        const u32 result = word(rt, buffer);
        const u32 back = result - 0xCu;
        ctx.gpr[16] = back;
        if (back != 0x08D74FD0u) {
            ctx.gpr[4] = result - 0x4u;
            ctx.gpr[5] = 0xFFFFFFFFu;
            call_here(rt, ctx, 0x08B60804u);
            a1 = 0xFFFFFFFFu;
            if (static_cast<s32>(ctx.gpr[2]) <= 0) {
                ctx.gpr[4] = back;
                ctx.gpr[5] = frame.at(0x0u);
                call_here(rt, ctx, 0x08B8542Cu);
                a1 = frame.at(0x0u);
            }
        }
        ctx.gpr[4] = first_out;
        ctx.gpr[5] = a1;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// 0x08A6C7D0 (a0 = the owner, a1 = the word holding an object, a2 = a mode, a3 = a holder; no result): the same mode pattern as 0x08A6C6B0, with the virtual +0x44 for mode 0 and the calls 0x08AB19B0 / 0x08A6C1B0 for the carry steps (see 0x08A6C6B0).
void func_08A6C7D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[17] = G[4]; G[16] = G[7]; if (G[6] == 0u) { G[16] = word(rt, G[5]); if (G[16] == 0u) { G[4] = 0x08CB06B8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0x44u); G[16] = frame.at(8u); call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08AB19B0u); G[5] = word(rt, frame.at(8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[4] = frame.at(0u); call_here(rt, ctx, 0x08A6C410u); G[18] = word(rt, frame.at(0u)); if (G[18] == 0u) { G[4] = 0x08CB0754u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[16]); if (G[16] == 0u) { G[4] = 0x08CB06B8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0x3Cu); G[16] = frame.at(4u); call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A6C1B0u); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08AB19B0u); G[5] = word(rt, frame.at(4u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x18u)); } }
// The failure call of the original (0x08A5BB7C) with the address of a message in a0, taken when a pointer it needs is null.
void fail_with(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 message) {
    ctx.gpr[4] = message;
    call_here(rt, ctx, 0x08A5BB7Cu);
}

// Shape of 0x08A6C8F0, 0x08A6CA10 and 0x08A6CC50. a2 picks the mode:
//   mode 0: the object at *a1 gets its method at vtable offset `method0_slot` called (a0 = object); `then0` takes the result (a1)
//           with the slot at sp+8 as a0; then 0x08A5BAD8 releases a0 (if it differs from the slot) and 0x08A5B9EC the slot.
//   mode 1: 0x08A6C410 fills the slot at sp+0 with a second object; the object at *a3 gets its method at `method1_slot` called
//           (slot at sp+4); `then1` takes that result with the second object as a0, `then1b` takes its result with the sp+4 slot;
//           then the same releases as mode 0, and 0x08A5B9EC on sp+0.
struct ObjectCall {
    u32 method0_slot;
    u32 then0;
    u32 method1_slot;
    u32 then1;
    u32 then1b;
};

void object_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, const ObjectCall &spec) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x14u), ctx.gpr[17]);
    put(rt, frame.at(0x10u), ctx.gpr[16]);
    put(rt, frame.at(0x1Cu), ctx.gpr[31]);
    put(rt, frame.at(0x18u), ctx.gpr[18]);
    const u32 out = ctx.gpr[4];
    const u32 mode = ctx.gpr[6];
    const u32 pointer = ctx.gpr[5];
    const u32 arg3 = ctx.gpr[7];
    ctx.gpr[17] = out;

    if (mode == 0u) {
        const u32 object = word(rt, pointer);
        if (object == 0u) fail_with(rt, ctx, 0x08CB06B8u);
        const u32 slot = frame.at(8u);
        const u32 method = word(rt, word(rt, object) + spec.method0_slot);
        ctx.gpr[4] = object;
        ctx.gpr[16] = slot;
        call_here(rt, ctx, method);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = slot;
        call_here(rt, ctx, spec.then0);
        ctx.gpr[5] = word(rt, slot);
        if (out != slot) {
            ctx.gpr[4] = out;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);
    } else if (mode == 1u) {
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A6C410u);
        const u32 second = word(rt, frame.at(0u));
        ctx.gpr[18] = second;
        if (second == 0u) fail_with(rt, ctx, 0x08CB0754u);
        const u32 object = word(rt, arg3);
        if (object == 0u) fail_with(rt, ctx, 0x08CB06B8u);
        const u32 slot = frame.at(4u);
        const u32 method = word(rt, word(rt, object) + spec.method1_slot);
        ctx.gpr[4] = object;
        ctx.gpr[16] = slot;
        call_here(rt, ctx, method);
        ctx.gpr[4] = second;
        ctx.gpr[5] = ctx.gpr[2];
        call_here(rt, ctx, spec.then1);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = slot;
        call_here(rt, ctx, spec.then1b);
        ctx.gpr[5] = word(rt, slot);
        if (out != slot) {
            ctx.gpr[4] = out;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }

    ctx.gpr[17] = word(rt, frame.at(0x14u));
    ctx.gpr[16] = word(rt, frame.at(0x10u));
    ctx.gpr[18] = word(rt, frame.at(0x18u));
}

// Shape of 0x08BD2378, 0x08BD5108, 0x08BE2D10 and 0x08BE38CC: *a0 becomes `vtable` (given), then the object at a0+0x10 (`obj`) is torn
// down. If its counter (+0x2C) is 0: 0x08B34B24 on it, then its pending pointer (+0x34, with the word at +0x38 as its own vtable
// argument) is released through the vtable, then 0x08B28BE0 and 0x08B64654 on it. Otherwise the counter is decremented, and when it
// reaches 0 the pending pointers are taken (and cleared), a flag byte at +0x30 may call 0x08B34C1C, and the pointers are released.
// Finally *a0 = 0x08CBF488.
void release_object(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x4u), ctx.gpr[17]);
    put(rt, frame.at(0x10u), ctx.gpr[31]);
    put(rt, frame.at(0xCu), ctx.gpr[19]);
    put(rt, frame.at(0x8u), ctx.gpr[18]);
    put(rt, frame.at(0x0u), ctx.gpr[16]);
    const u32 out = ctx.gpr[4];
    put(rt, out, vtable);
    ctx.gpr[17] = out;
    const u32 obj = word(rt, out + 0x10u);
    ctx.gpr[16] = obj;
    ctx.gpr[4] = obj;
    call_here(rt, ctx, 0x08B34888u);
    ctx.gpr[4] = obj;

    u32 pending = 0u;
    u32 pending_owner = 0u;
    if (word(rt, obj + 0x2Cu) == 0u) {
        const u32 slot = obj + 0x34u;
        call_here(rt, ctx, 0x08B34B24u);
        ctx.gpr[4] = word(rt, slot + 4u);
        if (ctx.gpr[4] != 0u) {
            const u32 method = word(rt, word(rt, ctx.gpr[4]));
            ctx.gpr[5] = word(rt, obj + 0x34u);
            call_here(rt, ctx, method);
            put(rt, slot + 4u, 0u);
            put(rt, obj + 0x34u, 0u);
        }
        ctx.gpr[4] = obj;
        call_here(rt, ctx, 0x08B28BE0u);
        ctx.gpr[4] = obj;
        call_here(rt, ctx, 0x08B64654u);
    } else {
        const u32 remaining = word(rt, obj + 0x2Cu) - 1u;
        put(rt, obj + 0x2Cu, remaining);
        if (remaining == 0u) {
            const u32 first = word(rt, obj + 0x34u);
            if (first != 0u) {
                pending_owner = word(rt, obj + 0x38u);
                pending = first;
                put(rt, obj + 0x34u, 0u);
                put(rt, obj + 0x38u, 0u);
            }
            if (load8(obj + 0x30u) != 0u) {
                ctx.gpr[4] = obj;
                call_here(rt, ctx, 0x08B34C1Cu);
            }
        }
        ctx.gpr[4] = obj;
        call_here(rt, ctx, 0x08B34B24u);
        if (pending != 0u) {
            ctx.gpr[4] = pending;
            call_here(rt, ctx, word(rt, word(rt, pending) + 8u));
        }
        if (pending_owner != 0u) {
            ctx.gpr[4] = pending_owner;
            ctx.gpr[5] = pending;
            call_here(rt, ctx, word(rt, word(rt, pending_owner)));
        }
    }

    ctx.gpr[2] = 0x08CBF488u;
    put(rt, out, ctx.gpr[2]);
    ctx.gpr[17] = word(rt, frame.at(0x4u));
    ctx.gpr[19] = word(rt, frame.at(0xCu));
    ctx.gpr[18] = word(rt, frame.at(0x8u));
    ctx.gpr[16] = word(rt, frame.at(0x0u));
}

// Decompiled from `tools.disasm`: the object-call wrapper, method at +0x38 (mode 0) / +0x3C (mode 1) of the object's vtable.
void func_08A6C8F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[17] = G[4]; G[16] = G[7]; if (G[6] == 0u) { G[16] = word(rt, G[5]); if (G[16] == 0u) { G[4] = 0x08CB06B8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0x38u); G[16] = frame.at(8u); call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08A7334Cu); G[5] = word(rt, frame.at(8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[4] = frame.at(0u); call_here(rt, ctx, 0x08A6C410u); G[18] = word(rt, frame.at(0u)); if (G[18] == 0u) { G[4] = 0x08CB0754u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[16]); if (G[16] == 0u) { G[4] = 0x08CB06B8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0x3Cu); G[16] = frame.at(4u); call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A6C1D8u); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08A7334Cu); G[5] = word(rt, frame.at(4u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x18u)); } }
// Decompiled from `tools.disasm`: the object-call wrapper, method at +0x48 (mode 0) / +0x3C (mode 1) of the object's vtable.
void func_08A6CA10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[17] = G[4]; G[16] = G[7]; if (G[6] == 0u) { G[16] = word(rt, G[5]); if (G[16] == 0u) { G[4] = 0x08CB06B8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0x48u); G[16] = frame.at(8u); call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08AB022Cu); G[5] = word(rt, frame.at(8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[4] = frame.at(0u); call_here(rt, ctx, 0x08A6C410u); G[18] = word(rt, frame.at(0u)); if (G[18] == 0u) { G[4] = 0x08CB0754u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[16]); if (G[16] == 0u) { G[4] = 0x08CB06B8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0x3Cu); G[16] = frame.at(4u); call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A6C200u); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08AB022Cu); G[5] = word(rt, frame.at(4u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x18u)); } }
// Decompiled from `tools.disasm`: the object-call wrapper, method at +0x4C (mode 0) / +0x3C (mode 1) of the object's vtable.
void func_08A6CC50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[17] = G[4]; G[16] = G[7]; if (G[6] == 0u) { G[16] = word(rt, G[5]); if (G[16] == 0u) { G[4] = 0x08CB06B8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0x4Cu); G[16] = frame.at(8u); call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08A5FA8Cu); G[5] = word(rt, frame.at(8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[4] = frame.at(0u); call_here(rt, ctx, 0x08A6C410u); G[18] = word(rt, frame.at(0u)); if (G[18] == 0u) { G[4] = 0x08CB0754u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[16]); if (G[16] == 0u) { G[4] = 0x08CB06B8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 0x3Cu); G[16] = frame.at(4u); call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A6C238u); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08A5FA8Cu); G[5] = word(rt, frame.at(4u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x18u)); } }
// Decompiled from `tools.disasm`: sets *a0 to vtable 0x08CC53E0 and tears down the object at +0x10 (see release_object).
void func_08BD2378(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x0u), G[16]); G[2] = 0x08CC53E0u; G[17] = G[4]; G[16] = word(rt, G[4] + 0x10u); put(rt, G[4], G[2]); G[4] = G[16]; call_here(rt, ctx, 0x08B34888u); G[2] = word(rt, G[16] + 0x2Cu); G[4] = G[16]; if (G[2] == 0u) { G[18] = G[16] + 0x34u; call_here(rt, ctx, 0x08B34B24u); G[4] = word(rt, G[18] + 4u); if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x34u); call_here(rt, ctx, G[2]); put(rt, G[18] + 4u, 0u); put(rt, G[16] + 0x34u, 0u); } G[4] = G[16]; call_here(rt, ctx, 0x08B28BE0u); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } else { G[2] = word(rt, G[16] + 0x2Cu); G[19] = 0u; G[18] = 0u; G[2] -= 1u; put(rt, G[16] + 0x2Cu, G[2]); G[3] = word(rt, G[16] + 0x2Cu); if (G[3] == 0u) { G[2] = word(rt, G[16] + 0x34u); if (G[2] != 0u) { G[19] = word(rt, G[16] + 0x38u); G[18] = G[2]; put(rt, G[16] + 0x34u, 0u); put(rt, G[16] + 0x38u, 0u); } G[2] = load8(G[16] + 0x30u); if (G[2] != 0u) { G[4] = G[16]; call_here(rt, ctx, 0x08B34C1Cu); } } G[4] = G[16]; call_here(rt, ctx, 0x08B34B24u); if (G[18] != 0u) { G[3] = word(rt, G[18]); G[2] = word(rt, G[3] + 8u); G[4] = G[18]; call_here(rt, ctx, G[2]); } G[4] = G[19]; if (G[19] != 0u) { G[3] = word(rt, G[19]); G[2] = word(rt, G[3]); G[5] = G[18]; call_here(rt, ctx, G[2]); } } G[2] = 0x08CBF488u; put(rt, G[17], G[2]); G[17] = word(rt, frame.at(0x4u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[16] = word(rt, frame.at(0x0u)); } }
// Decompiled from `tools.disasm`: sets *a0 to vtable 0x08CC5570 and tears down the object at +0x10 (see release_object).
void func_08BD5108(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x0u), G[16]); G[2] = 0x08CC5570u; G[17] = G[4]; G[16] = word(rt, G[4] + 0x10u); put(rt, G[4], G[2]); G[4] = G[16]; call_here(rt, ctx, 0x08B34888u); G[2] = word(rt, G[16] + 0x2Cu); G[4] = G[16]; if (G[2] == 0u) { G[18] = G[16] + 0x34u; call_here(rt, ctx, 0x08B34B24u); G[4] = word(rt, G[18] + 4u); if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x34u); call_here(rt, ctx, G[2]); put(rt, G[18] + 4u, 0u); put(rt, G[16] + 0x34u, 0u); } G[4] = G[16]; call_here(rt, ctx, 0x08B28BE0u); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } else { G[2] = word(rt, G[16] + 0x2Cu); G[19] = 0u; G[18] = 0u; G[2] -= 1u; put(rt, G[16] + 0x2Cu, G[2]); G[3] = word(rt, G[16] + 0x2Cu); if (G[3] == 0u) { G[2] = word(rt, G[16] + 0x34u); if (G[2] != 0u) { G[19] = word(rt, G[16] + 0x38u); G[18] = G[2]; put(rt, G[16] + 0x34u, 0u); put(rt, G[16] + 0x38u, 0u); } G[2] = load8(G[16] + 0x30u); if (G[2] != 0u) { G[4] = G[16]; call_here(rt, ctx, 0x08B34C1Cu); } } G[4] = G[16]; call_here(rt, ctx, 0x08B34B24u); if (G[18] != 0u) { G[3] = word(rt, G[18]); G[2] = word(rt, G[3] + 8u); G[4] = G[18]; call_here(rt, ctx, G[2]); } G[4] = G[19]; if (G[19] != 0u) { G[3] = word(rt, G[19]); G[2] = word(rt, G[3]); G[5] = G[18]; call_here(rt, ctx, G[2]); } } G[2] = 0x08CBF488u; put(rt, G[17], G[2]); G[17] = word(rt, frame.at(0x4u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[16] = word(rt, frame.at(0x0u)); } }
// Decompiled from `tools.disasm`: sets *a0 to vtable 0x08CC6910 and tears down the object at +0x10 (see release_object).
void func_08BE2D10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    release_object(rt, ctx, 0x08CC6910u);
}
// Decompiled from `tools.disasm`: sets *a0 to vtable 0x08CC68A8 and tears down the object at +0x10 (see release_object).
void func_08BE38CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x0u), G[16]); G[2] = 0x08CC68A8u; G[17] = G[4]; G[16] = word(rt, G[4] + 0x10u); put(rt, G[4], G[2]); G[4] = G[16]; call_here(rt, ctx, 0x08B34888u); G[2] = word(rt, G[16] + 0x2Cu); G[4] = G[16]; if (G[2] == 0u) { G[18] = G[16] + 0x34u; call_here(rt, ctx, 0x08B34B24u); G[4] = word(rt, G[18] + 4u); if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x34u); call_here(rt, ctx, G[2]); put(rt, G[18] + 4u, 0u); put(rt, G[16] + 0x34u, 0u); } G[4] = G[16]; call_here(rt, ctx, 0x08B28BE0u); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } else { G[2] = word(rt, G[16] + 0x2Cu); G[19] = 0u; G[18] = 0u; G[2] -= 1u; put(rt, G[16] + 0x2Cu, G[2]); G[3] = word(rt, G[16] + 0x2Cu); if (G[3] == 0u) { G[2] = word(rt, G[16] + 0x34u); if (G[2] != 0u) { G[19] = word(rt, G[16] + 0x38u); G[18] = G[2]; put(rt, G[16] + 0x34u, 0u); put(rt, G[16] + 0x38u, 0u); } G[2] = load8(G[16] + 0x30u); if (G[2] != 0u) { G[4] = G[16]; call_here(rt, ctx, 0x08B34C1Cu); } } G[4] = G[16]; call_here(rt, ctx, 0x08B34B24u); if (G[18] != 0u) { G[3] = word(rt, G[18]); G[2] = word(rt, G[3] + 8u); G[4] = G[18]; call_here(rt, ctx, G[2]); } G[4] = G[19]; if (G[19] != 0u) { G[3] = word(rt, G[19]); G[2] = word(rt, G[3]); G[5] = G[18]; call_here(rt, ctx, G[2]); } } G[2] = 0x08CBF488u; put(rt, G[17], G[2]); G[17] = word(rt, frame.at(0x4u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[16] = word(rt, frame.at(0x0u)); } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_226
} // namespace gt::game

#define HOT226(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_226::name, gt::ReturnKind::kind)
HOT226(0x08A5F0A4u, func_08A5F0A4, Word);
HOT226(0x08BE9C90u, func_08BE9C90, Word);
HOT226(0x0897A8BCu, func_0897A8BC, Word);
HOT226(0x08A6C6B0u, func_08A6C6B0, Word);
// HOT226(0x08BC97C8u, func_08BC97C8, Word);  // no comparable synthetic case yet
HOT226(0x08A608E4u, func_08A608E4, Word);
HOT226(0x08A7414Cu, func_08A7414C, Word);
HOT226(0x08A841F4u, func_08A841F4, Word);
HOT226(0x08A86910u, func_08A86910, Word);
HOT226(0x08A96EC0u, func_08A96EC0, Word);
HOT226(0x08AB102Cu, func_08AB102C, Word);
HOT226(0x08AB27D8u, func_08AB27D8, Word);
HOT226(0x08C0DDF8u, func_08C0DDF8, Word);
HOT226(0x08C2FC7Cu, func_08C2FC7C, Word);
HOT226(0x08C333A0u, func_08C333A0, Word);
HOT226(0x08C339E8u, func_08C339E8, Word);
HOT226(0x089A43E8u, func_089A43E8, Word);
HOT226(0x089AEBE4u, func_089AEBE4, Word);
HOT226(0x089C7508u, func_089C7508, Word);
HOT226(0x08A41BA8u, func_08A41BA8, Word);
HOT226(0x08A6C7D0u, func_08A6C7D0, Word);
HOT226(0x08A6C8F0u, func_08A6C8F0, Word);
HOT226(0x08A6CA10u, func_08A6CA10, Word);
HOT226(0x08A6CC50u, func_08A6CC50, Word);
// HOT226(0x08BD2378u, func_08BD2378, Word);  // no comparable synthetic case yet
// HOT226(0x08BD5108u, func_08BD5108, Word);  // no comparable synthetic case yet
HOT226(0x08BE2D10u, func_08BE2D10, Word);
HOT226(0x08BE38CCu, func_08BE38CC, Word);
