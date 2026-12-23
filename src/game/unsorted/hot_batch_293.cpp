// Hot batch 293: seventy-five and seventy-six-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (a keyed insert, a slot sweep, a state copy and a wrapped list cursor).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_293 {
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

// 0x08C34990 (a0 = the owner, a1 = a flag, a2 = a node, a3 = a text holder; v0 = the 0x1C-byte object): the mark starts at 1 (flag set, the node being the
// owner's +4 list head, or the node's word +0x14 below the holder's word +4, comparing unsigned) and falls to 0 when the holder's word +4 is below it, or, with
// both equal, when 0x08B36170(the holder's text head, the node's +0x10 head, the shorter length) — or the difference of the lengths when it answers zero — is
// not below zero. 0x08A5BC20(0x1C, 4) makes a 0x1C-byte object whose +0x10 part takes the text (0x08B88F44(part, holder)) and the holder's words +4 / +8 go
// to the part's; the object goes to 0x08B5F2B8(mark, object, node, owner + 4) and the owner's word +0x14 counts it.
void func_08C34990(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4], flag = ctx.gpr[5], node = ctx.gpr[6], holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame,
                         {{22u, 0x28u}, {21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {31u, 0x2Cu}, {17u, 0x14u}, {16u, 0x10u}});
    ctx.gpr[22] = 1u;
    const u32 link = self + 0x4u;
    ctx.gpr[21] = link;
    ctx.gpr[20] = node;
    ctx.gpr[19] = self;
    ctx.gpr[18] = holder;
    if (flag == 0u && node != link) {
        const u32 other = word(rt, holder + 0x4u);
        const u32 own = word(rt, node + 0x14u);
        if (!(other < own)) {
            if (own < other) {
                ctx.gpr[22] = 0u;
            } else {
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
                if (!(static_cast<s32>(verdict) < 0)) ctx.gpr[22] = 0u;
            }
        }
    }
    const u32 made = call_set(rt, ctx, 0x08A5BC20u, {0x1Cu, 4u});
    const u32 part = made + 0x10u;
    ctx.gpr[16] = part;
    ctx.gpr[17] = made;
    if (part != 0u) {
        call_set(rt, ctx, 0x08B88F44u, {part, holder});
        put(rt, part + 0x4u, word(rt, holder + 0x4u));
        put(rt, part + 0x8u, word(rt, holder + 0x8u));
    }
    call_set(rt, ctx, 0x08B5F2B8u, {ctx.gpr[22], made, node, link});
    put(rt, self + 0x14u, word(rt, self + 0x14u) + 1u);
    ctx.gpr[2] = made;
}
// 0x0881B820 (a0 = the owner, a1 = a table: its row count at +0 and 0x22-byte rows from +0x30, a2 = a limit byte): for each row and each
// of its 32 entries whose flag nibble (byte +2 of the entry) is set, 0x0892C810 is asked first, with the row's key (the half at the row
// start); a zero answer then goes to 0x0881A8C0, and a not-positive answer counts the entry, with a zero limit also sending it to
// 0x0881B758. A nonzero answer from 0x0892C810 ends the row. Returns the count.
void func_0881B820(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 table = ctx.gpr[5];
    const u32 limit = ctx.gpr[6] & 0xFFu;
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame,
                         {{21u, 0x24u}, {20u, 0x20u}, {31u, 0x34u}, {30u, 0x30u}, {23u, 0x2Cu}, {22u, 0x28u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    ctx.gpr[21] = self;
    ctx.gpr[20] = table;
    ctx.gpr[6] = limit;
    const u32 rows = word(rt, table);
    put(rt, frame.at(0x0u), rows);
    u32 counter = 0u;
    put(rt, frame.at(0x4u), counter);
    put(rt, frame.at(0x8u), limit);
    if (static_cast<s32>(rows) > 0) {
        ctx.gpr[22] = high_half(0x08C98F20u);
        ctx.gpr[23] = 0x20u;
        u32 row = 0u;
        u32 offset = 0u;
        do {
            ctx.gpr[30] = row;
            ctx.gpr[19] = offset;
            u32 entry = 0u;
            do {
                ctx.gpr[18] = entry;
                const u32 base = word(rt, table + 0x30u) + offset;
                const u32 flags = static_cast<u32>(load8(base + entry + 0x2u)) & 0xFu;
                if (static_cast<s32>(flags) > 0) {
                    const u32 key = static_cast<u32>(load16(base));
                    ctx.gpr[16] = key;
                    ctx.gpr[17] = 0u;
                    const u32 answer = call_set(rt, ctx, 0x0892C810u, {0x08C98F20u, base, key, 0u});
                    if (answer != 0u) break;
                    const u32 verdict = call_set(rt, ctx, 0x0881A8C0u, {self, base, key, 0u, entry});
                    if (static_cast<s32>(verdict) <= 0) {
                        counter += 1u;
                        put(rt, frame.at(0x4u), counter);
                        if (word(rt, frame.at(0x8u)) == 0u) call_set(rt, ctx, 0x0881B758u, {self, base, key, 0u, entry});
                    }
                }
                ++entry;
            } while (entry != 0x20u);
            ++row;
            offset += 0x22u;
        } while (row != rows);
    }
    ctx.gpr[2] = counter;
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_293
} // namespace gt::game

#define HOT293(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_293::name, gt::ReturnKind::kind)
HOT293(0x08C34990u, func_08C34990, Word);
HOT293(0x0881B820u, func_0881B820, Word);
