// Hot batch 305: eighty-three to eighty-five-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (visitor-name copies, script bindings, number formatting, a bounded counter,
// paired object setup, field lookups, lazy children and a virtual dispatcher).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_305 {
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

// Releases a reference to a temporary string: 0x08B60804(data - 4, -1) drops one and, when the count reaches zero,
// 0x08B8542C(header, scratch) frees the buffer. The empty header 0x08D74FD0 is left alone. v0 is the caller's (the asm
// does not load it in every block) and stays so when nothing is freed.
void release_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    ctx.gpr[16] = header;
    if (header == 0x08D74FD0u) return;
    const u32 count = call_set(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
    if (static_cast<s32>(count) > 0) return;
    call_set(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// 0x089E3AC0 (a0, a1 = the object; v0 = the last release's): 0x089ECF44 fills sp + 4 from (object, sp + 8) and the
// object's virtual +8 formats sp + 8 through the descriptor at sp + 0xC; sp + 4 then goes to the object's +0x1AC
// (0x08B855E0) and the three temporaries (sp + 0xC, sp + 4, sp + 8) are released.
void func_089E3AC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x34u}, {20u, 0x30u}, {19u, 0x2Cu}, {18u, 0x28u}, {17u, 0x24u}, {16u, 0x20u}, {31u, 0x38u}});
    const u32 first = frame.at(0x4u);
    const u32 second = frame.at(0x8u);
    const u32 target = ctx.gpr[4] + 0x1ACu;
    ctx.gpr[21] = first;
    ctx.gpr[20] = second;
    ctx.gpr[19] = target;
    ctx.gpr[17] = object;
    put(rt, frame.at(0x14u), 0xFFFFFFFFu);
    const u32 empty_header = 0x08D74FD0u + 0xCu;  // v1 holds it when the virtual is called
    put(rt, frame.at(0x10u), empty_header);
    put(rt, frame.at(0x8u), empty_header);
    ctx.gpr[3] = empty_header;
    put(rt, frame.at(0xCu), 0x08CCD9D8u);
    put(rt, frame.at(0x18u), second);
    const u32 vtable = word(rt, object);
    ctx.gpr[6] = vtable;
    call_set(rt, ctx, word(rt, vtable + 0x8u), {object, frame.at(0xCu)});
    ctx.gpr[2] = 0x08CCD990u;
    put(rt, frame.at(0xCu), 0x08CCD990u);
    release_string(rt, ctx, word(rt, frame.at(0x10u)), frame.at(0x2u));
    call_set(rt, ctx, 0x089ECF44u, {first, object, second});
    call_set(rt, ctx, 0x08B855E0u, {target, first});
    release_string(rt, ctx, word(rt, frame.at(0x4u)), frame.at(0x1u));
    const u32 last = word(rt, frame.at(0x8u));
    ctx.gpr[2] = last;
    release_string(rt, ctx, last, frame.at(0x0u));
}
// 0x089E3C0C: the same as 0x089E3AC0 with the object's +0x1A8 (0x08B855E0) as the target of the formatted text.
void func_089E3C0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x34u}, {20u, 0x30u}, {19u, 0x2Cu}, {18u, 0x28u}, {17u, 0x24u}, {16u, 0x20u}, {31u, 0x38u}});
    const u32 first = frame.at(0x4u);
    const u32 second = frame.at(0x8u);
    const u32 target = ctx.gpr[4] + 0x1A8u;
    ctx.gpr[21] = first;
    ctx.gpr[20] = second;
    ctx.gpr[19] = target;
    ctx.gpr[17] = object;
    put(rt, frame.at(0x14u), 0xFFFFFFFFu);
    const u32 empty_header = 0x08D74FD0u + 0xCu;  // v1 holds it when the virtual is called
    put(rt, frame.at(0x10u), empty_header);
    put(rt, frame.at(0x8u), empty_header);
    ctx.gpr[3] = empty_header;
    put(rt, frame.at(0xCu), 0x08CCD9D8u);
    put(rt, frame.at(0x18u), second);
    const u32 vtable = word(rt, object);
    ctx.gpr[6] = vtable;
    call_set(rt, ctx, word(rt, vtable + 0x8u), {object, frame.at(0xCu)});
    ctx.gpr[2] = 0x08CCD990u;
    put(rt, frame.at(0xCu), 0x08CCD990u);
    release_string(rt, ctx, word(rt, frame.at(0x10u)), frame.at(0x2u));
    call_set(rt, ctx, 0x089ECF44u, {first, object, second});
    call_set(rt, ctx, 0x08B855E0u, {target, first});
    release_string(rt, ctx, word(rt, frame.at(0x4u)), frame.at(0x1u));
    const u32 last = word(rt, frame.at(0x8u));
    ctx.gpr[2] = last;
    release_string(rt, ctx, last, frame.at(0x0u));
}
// 0x089F0304: the same as 0x089E3AC0, with the first argument itself receiving the formatted text (0x089F0054).
void func_089F0304(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x34u), G[21]); put(rt, frame.at(0x30u), G[20]); put(rt, frame.at(0x2Cu), G[19]); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x38u), G[31]); G[2] = 0x08D70000u; G[21] = frame.at(4u); G[20] = frame.at(8u); G[19] = G[4]; G[4] = G[5]; G[18] = 0x08D74FD0u; G[2] = 0xFFFFFFFFu; G[3] = G[18] + 0xCu; G[17] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0x14u), G[2]); G[2] = 0x08CCD9D8u; put(rt, frame.at(0x10u), G[3]); put(rt, frame.at(8u), G[3]); put(rt, frame.at(0xCu), G[2]); put(rt, frame.at(0x18u), G[20]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0xCu); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0x10u)); G[2] = 0x08CCD990u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0xCu), G[2]); G[4] = G[3] - 4u; if (G[16] != G[18]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(2u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[6] = G[20]; G[5] = G[17]; G[4] = G[21]; call_here(rt, ctx, 0x089ECF44u); G[4] = G[19]; G[5] = G[21]; call_here(rt, ctx, 0x089F0054u); G[2] = word(rt, frame.at(0x4u)); G[5] = 0xFFFFFFFFu; G[16] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[18] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0x1u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = word(rt, frame.at(0x8u)); G[5] = 0xFFFFFFFFu; G[16] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[18] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0x0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); }  G[21] = word(rt, frame.at(0x34u)); G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); }  } }
// 0x089F0450: the same as 0x089F0304 with 0x089EFEB4 taking the first argument and the formatted text.
void func_089F0450(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x34u}, {20u, 0x30u}, {19u, 0x2Cu}, {18u, 0x28u}, {17u, 0x24u}, {16u, 0x20u}, {31u, 0x38u}});
    const u32 first = frame.at(0x4u);
    const u32 second = frame.at(0x8u);
    const u32 target = ctx.gpr[4];
    ctx.gpr[21] = first;
    ctx.gpr[20] = second;
    ctx.gpr[19] = target;
    ctx.gpr[17] = object;
    put(rt, frame.at(0x14u), 0xFFFFFFFFu);
    const u32 empty_header = 0x08D74FD0u + 0xCu;  // v1 holds it when the virtual is called
    put(rt, frame.at(0x10u), empty_header);
    put(rt, frame.at(0x8u), empty_header);
    ctx.gpr[3] = empty_header;
    put(rt, frame.at(0xCu), 0x08CCD9D8u);
    put(rt, frame.at(0x18u), second);
    const u32 vtable = word(rt, object);
    ctx.gpr[6] = vtable;
    call_set(rt, ctx, word(rt, vtable + 0x8u), {object, frame.at(0xCu)});
    ctx.gpr[2] = 0x08CCD990u;
    put(rt, frame.at(0xCu), 0x08CCD990u);
    release_string(rt, ctx, word(rt, frame.at(0x10u)), frame.at(0x2u));
    call_set(rt, ctx, 0x089ECF44u, {first, object, second});
    call_set(rt, ctx, 0x089EFEB4u, {target, first});
    release_string(rt, ctx, word(rt, frame.at(0x4u)), frame.at(0x1u));
    const u32 last = word(rt, frame.at(0x8u));
    ctx.gpr[2] = last;
    release_string(rt, ctx, last, frame.at(0x0u));
}
// 0x08A03354: the same as 0x089E3AC0 with the formatted text going to the first argument's +0x104 (0x08B855E0).
void func_08A03354(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x34u}, {20u, 0x30u}, {19u, 0x2Cu}, {18u, 0x28u}, {17u, 0x24u}, {16u, 0x20u}, {31u, 0x38u}});
    const u32 first = frame.at(0x4u);
    const u32 second = frame.at(0x8u);
    const u32 target = ctx.gpr[4] + 0x104u;
    ctx.gpr[21] = first;
    ctx.gpr[20] = second;
    ctx.gpr[19] = target;
    ctx.gpr[17] = object;
    put(rt, frame.at(0x14u), 0xFFFFFFFFu);
    const u32 empty_header = 0x08D74FD0u + 0xCu;  // v1 holds it when the virtual is called
    put(rt, frame.at(0x10u), empty_header);
    put(rt, frame.at(0x8u), empty_header);
    ctx.gpr[3] = empty_header;
    put(rt, frame.at(0xCu), 0x08CCD9D8u);
    put(rt, frame.at(0x18u), second);
    const u32 vtable = word(rt, object);
    ctx.gpr[6] = vtable;
    call_set(rt, ctx, word(rt, vtable + 0x8u), {object, frame.at(0xCu)});
    ctx.gpr[2] = 0x08CCD990u;
    put(rt, frame.at(0xCu), 0x08CCD990u);
    release_string(rt, ctx, word(rt, frame.at(0x10u)), frame.at(0x2u));
    call_set(rt, ctx, 0x089ECF44u, {first, object, second});
    call_set(rt, ctx, 0x08B855E0u, {target, first});
    release_string(rt, ctx, word(rt, frame.at(0x4u)), frame.at(0x1u));
    const u32 last = word(rt, frame.at(0x8u));
    ctx.gpr[2] = last;
    release_string(rt, ctx, last, frame.at(0x0u));
}
// 0x08A1FBA0 (a0 = object, a1 = count, a2 = holder; v0 = the last release's): with count <= 0 nothing happens.
// Otherwise the holder's first word is looked up (0x08A82A5C, 0x08A76F20) and the object's virtual +0x40 (found) or
// +0x3C (not found) answers it; that answer with its sign in a1 — or the v1 the +0x40 path leaves — is formatted into
// sp + 0xC (0x80 bytes, 0x08ABE8B8), 0x08B85EB8 / 0x08A6D2D4 turn it into sp + 8, and sp + 0xC, sp + 8 and sp + 4
// are released.
void func_08A1FBA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 holder = ctx.gpr[6];
    GuestFrame frame(ctx, 0xA0u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x98u}, {16u, 0x90u}, {31u, 0x9Cu}, {17u, 0x94u}});
    ctx.gpr[18] = object;
    ctx.gpr[16] = holder;
    if (static_cast<s32>(count) <= 0) return;
    const u32 text = word(rt, holder);
    ctx.gpr[17] = text;
    if (text == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAA480u});
    const u32 key = call_set(rt, ctx, 0x08A82A5Cu, {});
    const u32 found = call_set(rt, ctx, 0x08A76F20u, {text, key});
    const u32 node = word(rt, holder);
    ctx.gpr[16] = node;
    if (node == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAA480u});
    u32 value = 0u;
    u32 high = 0u;
    if (found != 0u) {
        const u32 vtable = word(rt, node);
        ctx.gpr[3] = vtable;  // the v1 a virtual that sets none leaves: the high word
        ctx.gpr[17] = frame.at(0xCu);
        value = call_set(rt, ctx, word(rt, vtable + 0x40u), {node});
        high = ctx.gpr[3];
    } else {
        value = call_set(rt, ctx, word(rt, word(rt, node) + 0x3Cu), {node});
        high = sra(value, 31);
    }
    ctx.gpr[17] = frame.at(0xCu);
    ctx.gpr[16] = frame.at(0x4u);
    call_set(rt, ctx, 0x08ABE8B8u, {value, high, frame.at(0xCu), 0x80u});
    ctx.gpr[17] = frame.at(0x8u);
    call_set(rt, ctx, 0x08B85EB8u, {frame.at(0x4u), frame.at(0xCu), frame.at(0x1u)});
    call_set(rt, ctx, 0x08A6D2D4u, {frame.at(0x8u), frame.at(0x4u)});
    if (object != frame.at(0x8u)) call_set(rt, ctx, 0x08A5BAD8u, {object, word(rt, frame.at(0x8u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x8u)});
    ctx.gpr[2] = 0x08D74FD0u;
    release_string(rt, ctx, word(rt, frame.at(0x4u)), frame.at(0x0u));
}
// 0x08806408 (a0 = object, a1 = text, a2 = count, a3 = holder): with count <= 0 nothing happens. Otherwise the
// holder's object answers virtual +0x3C (its amount) and 0x08A57854 turns (sp + 4, text) into a node whose +0x1C —
// or, when that is zero, its +0x18's +0xC — is the state; the state's counter (+4) grows by the amount, is capped at
// 100 (which clears the level at +0) and the level then follows 60 / 30 / 15. sp is released last.
void func_08806408(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 text = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{20u, 0x20u}, {17u, 0x14u}, {31u, 0x24u}, {19u, 0x1Cu}, {18u, 0x18u}, {16u, 0x10u}});
    ctx.gpr[20] = object;
    ctx.gpr[17] = text;
    if (static_cast<s32>(count) <= 0) return;
    const u32 source = word(rt, holder);
    ctx.gpr[16] = source;
    if (source == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C97DA8u});
    const u32 amount = call_set(rt, ctx, word(rt, word(rt, source) + 0x3Cu), {source});
    ctx.gpr[18] = frame.at(0x4u);
    ctx.gpr[19] = amount;
    call_set(rt, ctx, 0x08A57854u, {frame.at(0x4u), text});
    const u32 node = word(rt, frame.at(0x4u));
    ctx.gpr[16] = node;
    if (node == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C97DD8u});
    u32 state = word(rt, node + 0x1Cu);
    if (state == 0u) {
        const u32 inner = word(rt, node + 0x18u);
        ctx.gpr[16] = inner;
        if (inner == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C97DBCu});
        state = word(rt, inner + 0xCu);
    }
    ctx.gpr[17] = state;
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x4u)});
    const u32 level = word(rt, state);
    u32 leftover = word(rt, state + 0x4u);  // a1, which the original leaves at the counter or the sum
    if (level != 0u) {
        const u32 total = amount + leftover;
        leftover = total;
        put(rt, state + 0x4u, total);
        if (static_cast<s32>(total) >= 100) {
            leftover = 100u;
            put(rt, state + 0x4u, 100u);
            put(rt, state, 0u);
        } else if (static_cast<s32>(total) >= 60) {
            put(rt, state, 1u);
        } else if (static_cast<s32>(total) >= 30) {
            put(rt, state, 2u);
        } else if (static_cast<s32>(total) >= 15) {
            put(rt, state, 3u);
        }
    }
    call_set(rt, ctx, 0x08A85B1Cu, {frame.at(0x0u), leftover});
    if (object != frame.at(0x0u)) call_set(rt, ctx, 0x08A5BAD8u, {object, word(rt, frame.at(0x0u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x0u)});
}
// 0x08826E68 (a0 = object, a1, a2 = kind, a3 = holder; v0 = the last release's): with kind < 3 nothing happens.
// Otherwise 0x088248E4 gives a temporary (sp + 8) whose +0x14 is kept, the holder's first and second objects answer
// virtual +0x3C, 0x0884D660 turns (sp + 4, holder + 8) into a node that 0x0884D3D8 reads, and 0x0885C1D0 gets all
// four; sp + 8, sp + 4 and sp are released.
void func_08826E68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 kind = ctx.gpr[6];
    const u32 holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x24u}, {17u, 0x14u}, {31u, 0x2Cu}, {22u, 0x28u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {16u, 0x10u}});
    ctx.gpr[21] = object;
    ctx.gpr[17] = holder;
    if (static_cast<s32>(kind) < 3) return;
    const u32 temporary = frame.at(0x8u);
    call_set(rt, ctx, 0x088248E4u, {temporary, ctx.gpr[5]});
    const u32 made = word(rt, temporary);
    ctx.gpr[16] = made;
    if (made == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C99B4Cu});
    const u32 kept = word(rt, made + 0x14u);
    ctx.gpr[22] = kept;
    call_set(rt, ctx, 0x08A5B9ECu, {temporary});
    const u32 first_object = word(rt, holder);
    ctx.gpr[16] = first_object;
    if (first_object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C99B24u});
    const u32 first_value = call_set(rt, ctx, word(rt, word(rt, first_object) + 0x3Cu), {first_object});
    ctx.gpr[20] = first_value;
    const u32 second_object = word(rt, holder + 0x4u);
    ctx.gpr[16] = second_object;
    if (second_object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C99B24u});
    ctx.gpr[19] = frame.at(0x4u);
    const u32 second_value = call_set(rt, ctx, word(rt, word(rt, second_object) + 0x3Cu), {second_object});
    ctx.gpr[18] = second_value;
    call_set(rt, ctx, 0x0884D660u, {frame.at(0x4u), holder + 0x8u});
    const u32 node = word(rt, frame.at(0x4u));
    if (node == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A194u});
    const u32 value = call_set(rt, ctx, 0x0884D3D8u, {node});
    ctx.gpr[16] = value;
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x4u)});
    call_set(rt, ctx, 0x0885C1D0u, {kept, first_value, second_value, value});
    call_set(rt, ctx, 0x08A85B1Cu, {frame.at(0x0u), 0u});
    if (object != frame.at(0x0u)) call_set(rt, ctx, 0x08A5BAD8u, {object, word(rt, frame.at(0x0u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x0u)});
}
// 0x089D64B8 (a0 = the object; v0 = the last call's): the object's virtual +0x108 is called with (object, text) after 0x08B85EB8(text, 0x08CA6E2C, sp + 1)
// formats the text on the frame (+4); the text is released (unless it is the empty header 0x08D74FD0 its count 0x08B60804(data - 4, -1) drops and, with none
// left, 0x08B8542C(header, sp) frees it). 0x08965418() gives a handle: it is released again (0x08A5BA08), the old one at +0x38 is released (0x08A5B930) and the
// new one is stored there. Then the registrations: 0x08B8A004(object, 0x08CF6F24, 0x089D5E94), 0x08B8D51C(object, 0x08CA6E38, 0x089D60F4, 0),
// 0x08B878E8(object, 0x08CA6E44, 0x089D6190, 0x089D6190), 0x08B878E8(object, 0x08CA6E4C, 0x089D6284, 0x089D6284) and 0x08B8D51C(object, 0x08CA6E54, 0x089D6070, 0).
void func_089D64B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x1Cu}, {18u, 0x18u}, {16u, 0x10u}, {17u, 0x14u}});
    const u32 text = frame.at(0x4u);
    ctx.gpr[18] = object;
    ctx.gpr[16] = text;
    const u32 virtual_call = word(rt, word(rt, object) + 0x108u);
    ctx.gpr[17] = virtual_call;
    call_set(rt, ctx, 0x08B85EB8u, {text, 0x08CA6E2Cu, frame.at(0x1u)});
    call_set(rt, ctx, virtual_call, {object, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    ctx.gpr[16] = header;
    if (header != 0x08D74FD0u) {
        const u32 count = call_set(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 handle = call_set(rt, ctx, 0x08965418u, {});
    ctx.gpr[16] = handle;
    if (handle != 0u) call_set(rt, ctx, 0x08A5BA08u, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call_set(rt, ctx, 0x08A5B930u, {old});
    put(rt, object + 0x38u, handle);
    call_set(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x089D5E94u});
    call_set(rt, ctx, 0x08B8D51Cu, {object, 0x08CA6E38u, 0x089D60F4u, 0u});
    call_set(rt, ctx, 0x08B878E8u, {object, 0x08CA6E44u, 0x089D6190u, 0x089D6190u});
    call_set(rt, ctx, 0x08B878E8u, {object, 0x08CA6E4Cu, 0x089D6284u, 0x089D6284u});
    call_set(rt, ctx, 0x08B8D51Cu, {object, 0x08CA6E54u, 0x089D6070u, 0u});
}
// 0x08A0DDC0 (a0 = the object; v0 = the last call's): the object's virtual +0x108 is called with (object, text) after 0x08B85EB8(text, 0x08CA9574, sp + 1)
// formats the text on the frame (+4); the text is released (unless it is the empty header 0x08D74FD0 its count 0x08B60804(data - 4, -1) drops and, with none
// left, 0x08B8542C(header, sp) frees it). 0x08A003B4() gives a handle: it is released again (0x08A5BA08), the old one at +0x38 is released (0x08A5B930) and the
// new one is stored there. Then the registrations: 0x08B8850C(object, 0x08CF6F14, 0x08A0DA0C) and 0x08B878E8(object, name, handler, handler) with the names
// 0x08CA9494 / 0x08A0DA4C, 0x08CA94A4 / 0x08A0DB48, 0x08CA94B4 / 0x08A0DC44 and 0x08CA94C4 / 0x08A0D870.
void func_08A0DDC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x1Cu}, {18u, 0x18u}, {16u, 0x10u}, {17u, 0x14u}});
    const u32 text = frame.at(0x4u);
    ctx.gpr[18] = object;
    ctx.gpr[16] = text;
    const u32 virtual_call = word(rt, word(rt, object) + 0x108u);
    ctx.gpr[17] = virtual_call;
    call_set(rt, ctx, 0x08B85EB8u, {text, 0x08CA9574u, frame.at(0x1u)});
    call_set(rt, ctx, virtual_call, {object, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    ctx.gpr[16] = header;
    if (header != 0x08D74FD0u) {
        const u32 count = call_set(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 handle = call_set(rt, ctx, 0x08A003B4u, {});
    ctx.gpr[16] = handle;
    if (handle != 0u) call_set(rt, ctx, 0x08A5BA08u, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call_set(rt, ctx, 0x08A5B930u, {old});
    put(rt, object + 0x38u, handle);
    call_set(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08A0DA0Cu});
    call_set(rt, ctx, 0x08B878E8u, {object, 0x08CA9494u, 0x08A0DA4Cu, 0x08A0DA4Cu});
    call_set(rt, ctx, 0x08B878E8u, {object, 0x08CA94A4u, 0x08A0DB48u, 0x08A0DB48u});
    call_set(rt, ctx, 0x08B878E8u, {object, 0x08CA94B4u, 0x08A0DC44u, 0x08A0DC44u});
    call_set(rt, ctx, 0x08B878E8u, {object, 0x08CA94C4u, 0x08A0D870u, 0x08A0D870u});
}
// 0x088E3FB8 (v0 = the wrapper made, or 0): 0x08B092F0 and 0x08B09308 answer two kinds, and when the first is 0 the
// second serves for both and is remembered. Kind 0x10 makes a 0x5C0-byte object with 0x088EB088, kind 0x100 one with
// 0x088EAA7C; each gets its kind at +0x534 (the first only when it came from the first answer). With a first object,
// 0x08B62344(8) / 0x088E4114(first, second) make the wrapper that is returned.
void func_088E3FB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x14u}, {20u, 0x10u}, {17u, 0x4u}, {16u, 0x0u}, {19u, 0xCu}, {18u, 0x8u}});
    ctx.gpr[20] = 0u;
    const u32 first_kind = call_set(rt, ctx, 0x08B092F0u, {});
    const u32 second_kind = call_set(rt, ctx, 0x08B09308u, {});
    u32 kind_a = first_kind;
    u32 kind_b = second_kind;
    bool from_first = false;
    if (kind_a == 0u) {
        kind_a = kind_b;
        kind_b = 0u;
        from_first = true;
        ctx.gpr[20] = 1u;
    }
    u32 object_a = 0u;
    if (kind_a == 0x10u) {
        const u32 made = call_set(rt, ctx, 0x08B62344u, {0x5C0u});
        ctx.gpr[16] = made;
        call_set(rt, ctx, 0x088EB088u, {made, 1u});
        object_a = made;
    } else if (kind_a == 0x100u) {
        const u32 made = call_set(rt, ctx, 0x08B62344u, {0x5C0u});
        ctx.gpr[16] = made;
        call_set(rt, ctx, 0x088EAA7Cu, {made});
        object_a = made;
    }
    ctx.gpr[19] = object_a;
    u32 object_b = 0u;
    if (kind_b == 0x10u) {
        const u32 made = call_set(rt, ctx, 0x08B62344u, {0x5C0u});
        ctx.gpr[16] = made;
        call_set(rt, ctx, 0x088EB088u, {made, 1u});
        object_b = made;
    } else if (kind_b == 0x100u) {
        const u32 made = call_set(rt, ctx, 0x08B62344u, {0x5C0u});
        ctx.gpr[16] = made;
        call_set(rt, ctx, 0x088EAA7Cu, {made});
        object_b = made;
    }
    ctx.gpr[18] = object_b;
    if (object_a != 0u && from_first) put(rt, object_a + 0x534u, 1u);
    if (object_b != 0u) put(rt, object_b + 0x534u, 2u);
    u32 wrapper = 0u;
    if (object_a != 0u) {
        wrapper = call_set(rt, ctx, 0x08B62344u, {0x8u});
        ctx.gpr[16] = wrapper;
        call_set(rt, ctx, 0x088E4114u, {wrapper, object_a, object_b});
    }
    ctx.gpr[2] = wrapper;
}
// 0x089CF584 (a0 = object, a1, a2, a3 = flag; v0 = a0): 0x089CE09C(a1, a2) makes a handle that 0x08969188 looks up;
// with one, the text 0x089CE1F4(a1, a2) holds is released into a0 and, with the flag set and a0's first word still
// empty, 0x089CD49C / 0x08A77444 / 0x08969244 build the text and 0x089CF330(a1, a2, flag, a0) is called. The three
// temporaries are released and a0 is answered.
void func_089CF584(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 flag = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {20u, 0x20u}, {19u, 0x1Cu}, {16u, 0x10u}, {31u, 0x28u}, {21u, 0x24u}});
    ctx.gpr[18] = first;
    ctx.gpr[17] = object;
    ctx.gpr[20] = flag;
    ctx.gpr[19] = second;
    const u32 made = call_set(rt, ctx, 0x089CE09Cu, {first, second});
    ctx.gpr[16] = made;
    call_set(rt, ctx, 0x08969188u, {object, 0x08CF6ED8u});
    if (made == 0u) {
        ctx.gpr[2] = object;
        return;
    }
    call_set(rt, ctx, 0x08B344E0u, {0x08CF5134u});
    const u32 text = call_set(rt, ctx, 0x089CE1F4u, {first, second});
    if (object != text + 0xCu) call_set(rt, ctx, 0x08A5BAD8u, {object, word(rt, text + 0xCu)});
    call_set(rt, ctx, 0x08B3457Cu, {0x08CF5134u});
    if (flag != 0u && word(rt, object) == 0u) {
        const u32 slot = frame.at(0x0u);
        call_set(rt, ctx, 0x089CD49Cu, {slot, first});
        const u32 node = word(rt, slot);
        ctx.gpr[16] = node;
        const u32 text_slot = frame.at(0x4u);
        ctx.gpr[21] = text_slot;
        if (node == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA6984u});
        call_set(rt, ctx, 0x08A77444u, {text_slot, node});
        const u32 out = frame.at(0x8u);
        ctx.gpr[16] = out;
        call_set(rt, ctx, 0x08969244u, {out, text_slot});
        if (object != out) call_set(rt, ctx, 0x08A5BAD8u, {object, word(rt, out)});
        call_set(rt, ctx, 0x08A5B9ECu, {out});
        call_set(rt, ctx, 0x08A5B9ECu, {text_slot});
        call_set(rt, ctx, 0x08A5B9ECu, {slot});
        call_set(rt, ctx, 0x089CF330u, {first, second, flag, object});
    }
    ctx.gpr[2] = object;
}
// 0x0882736C: the same shape as 0x08826E68 — a temporary's +0x14, two virtual +0x3C answers and a node from
// 0x0884D660 / 0x0884D3D8 — but 0x0885C250 builds the value and 0x08A97A6C(sp, value) produces what is released.
void func_0882736C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 kind = ctx.gpr[6];
    const u32 holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x24u}, {17u, 0x14u}, {31u, 0x2Cu}, {22u, 0x28u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {16u, 0x10u}});
    ctx.gpr[21] = object;
    ctx.gpr[17] = holder;
    if (static_cast<s32>(kind) < 3) return;
    const u32 temporary = frame.at(0x8u);
    call_set(rt, ctx, 0x088248E4u, {temporary, ctx.gpr[5]});
    const u32 made = word(rt, temporary);
    ctx.gpr[16] = made;
    if (made == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C99B4Cu});
    const u32 kept = word(rt, made + 0x14u);
    ctx.gpr[22] = kept;
    call_set(rt, ctx, 0x08A5B9ECu, {temporary});
    const u32 first_object = word(rt, holder);
    ctx.gpr[16] = first_object;
    if (first_object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C99B24u});
    const u32 first_value = call_set(rt, ctx, word(rt, word(rt, first_object) + 0x3Cu), {first_object});
    ctx.gpr[20] = first_value;
    const u32 second_object = word(rt, holder + 0x4u);
    ctx.gpr[16] = second_object;
    if (second_object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C99B24u});
    ctx.gpr[19] = frame.at(0x4u);
    const u32 second_value = call_set(rt, ctx, word(rt, word(rt, second_object) + 0x3Cu), {second_object});
    ctx.gpr[18] = second_value;
    call_set(rt, ctx, 0x0884D660u, {frame.at(0x4u), holder + 0x8u});
    const u32 node = word(rt, frame.at(0x4u));
    if (node == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9A194u});
    const u32 value = call_set(rt, ctx, 0x0884D3D8u, {node});
    ctx.gpr[16] = value;
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x4u)});
    const u32 built = call_set(rt, ctx, 0x0885C250u, {kept, first_value, second_value, value});
    call_set(rt, ctx, 0x08A97A6Cu, {frame.at(0x0u), built});
    if (object != frame.at(0x0u)) call_set(rt, ctx, 0x08A5BAD8u, {object, word(rt, frame.at(0x0u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x0u)});
}
void func_0880B184(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x30u), G[20]); put(rt, frame.at(0x34u), G[31]); put(rt, frame.at(0x2Cu), G[19]); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x20u), G[16]); G[2] = G[4]; G[20] = G[4]; G[5] = G[6]; G[3] = 0u; G[4] = 4u; do { G[3] += 1u; put(rt, G[2] + 0xCu, 0u); G[2] += 4u; } while (G[3] != G[4]); G[16] = frame.at(0xCu); G[4] = G[16]; call_here(rt, ctx, 0x08969244u); G[17] = word(rt, frame.at(0xCu)); G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[18] = frame.at(8u); G[16] = frame.at(0x10u); put(rt, G[20] + 0xCu, G[17]); G[5] = 0x08C98400u; G[4] = G[18]; call_here(rt, ctx, 0x08A69B3Cu); G[4] = G[16]; call_here(rt, ctx, 0x08969160u); G[6] = G[18]; G[5] = G[16]; G[4] = G[17]; call_here(rt, ctx, 0x08A7BFD0u); G[17] = word(rt, frame.at(0x10u)); G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); put(rt, G[20] + 0x10u, G[17]); G[4] = G[18]; call_here(rt, ctx, 0x08A69D68u); G[18] = frame.at(4u); G[19] = word(rt, G[20] + 0x10u); G[5] = 0x08C98408u; G[4] = G[18]; call_here(rt, ctx, 0x08A69B3Cu); G[4] = G[16]; call_here(rt, ctx, 0x08969160u); G[6] = G[18]; G[5] = G[16]; G[4] = G[19]; call_here(rt, ctx, 0x08A7BFD0u); G[17] = word(rt, frame.at(0x10u)); G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); put(rt, G[20] + 0x14u, G[17]); G[4] = G[18]; call_here(rt, ctx, 0x08A69D68u); G[5] = 0x08C98410u; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A69B3Cu); G[4] = G[16]; call_here(rt, ctx, 0x08969160u); G[6] = frame.at(0u); G[5] = G[16]; G[4] = G[19]; call_here(rt, ctx, 0x08A7BFD0u); G[17] = word(rt, frame.at(0x10u)); G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); put(rt, G[20] + 0x18u, G[17]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A69D68u); G[2] = 1u; store8(G[20] + 8u, G[2]); G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); }  } }
// 0x0887BB3C (a0 = self; v0 = the object at +4): when the flag at +0x24 has bit 30 clear, the fields +0x18/+0x1C/+0x20
// are copied to +0xC/+0x10/+0x14 and, with a positive count at +0xC, 0x0887B980 fills each 0x38-byte record at +0x2C and
// bit 30 is set. With a positive count and no object at +0, 0x08B62344(0x64) / 0x088A31B4 make one whose virtual +8 is
// called and whose virtual +0x68 gets (0, 0). Without an object at +4, one is made and set up (0x088982C4, 0x08898664)
// and the function ends in that object's virtual +0x14 (0, 0, 0) instead of returning.
void func_0887BB3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {31u, 0xCu}, {18u, 0x8u}, {16u, 0x0u}});
    ctx.gpr[17] = self;
    u32 count = 0u;
    bool proceed = true;
    if (((word(rt, self + 0x24u) >> 30) & 1u) == 0u) {
        const u32 low = word(rt, self + 0x1Cu);
        const u32 high = word(rt, self + 0x20u);
        count = word(rt, self + 0x18u);
        put(rt, self + 0x10u, low);
        put(rt, self + 0x14u, high);
        put(rt, self + 0xCu, count);
        if (static_cast<s32>(count) <= 0) {
            proceed = false;
        } else {
            u32 index = 0u;
            u32 slot = self + 0x2Cu;
            do {
                call_set(rt, ctx, 0x0887B980u, {slot, word(rt, self + 0x10u), word(rt, self + 0x14u)});
                ++index;
                slot += 0x38u;
            } while (static_cast<s32>(index) < static_cast<s32>(word(rt, self + 0xCu)));
            put(rt, self + 0x24u, word(rt, self + 0x24u) | 0x40000000u);
        }
    } else {
        count = word(rt, self + 0xCu);
    }
    if (proceed && static_cast<s32>(count) > 0 && word(rt, self) == 0u) {
        const u32 made = call_set(rt, ctx, 0x08B62344u, {0x64u});
        ctx.gpr[16] = made;
        call_set(rt, ctx, 0x088A31B4u, {made, word(rt, self + 0xCu)});
        put(rt, self, made);
        call_set(rt, ctx, word(rt, word(rt, made) + 0x8u), {made});
        const u32 owner = word(rt, self);
        call_set(rt, ctx, word(rt, word(rt, owner) + 0x68u), {owner, 0u, 0u});
    }
    const u32 pending = word(rt, self + 0x4u);
    if (pending != 0u) {
        ctx.gpr[2] = pending;
        return;
    }
    const u32 made = call_set(rt, ctx, 0x08B62344u, {0x44u});
    ctx.gpr[16] = made;
    call_set(rt, ctx, 0x088982C4u, {made});
    const u32 owner = word(rt, self);
    put(rt, self + 0x4u, made);
    call_set(rt, ctx, 0x08898664u, {made, word(rt, owner + 0x54u)});
    const u32 last = word(rt, self + 0x4u);
    const u32 target = word(rt, word(rt, last) + 0x14u);
    ctx.gpr[2] = word(rt, last);
    tail_call(ctx, target, {last, 0u, 0u, 0u});
}
// Forwards a call to the animation node held at the fifth argument's +0x134: with the second argument -1 it tail
// calls the node's virtual method at vtable + 0x1C with (node, first); with no third argument it tail calls the
// method at +0x24 with (node, first, second, 0); otherwise it asks 0x088DC90C (fifth, first, second, 1) and tail
// calls +0x20 with (node, first, second, fourth) when that answered zero, or 0x088D74DC (fifth, first, second, 0).
// A missing node returns untouched.
void func_088DCBD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4], second = ctx.gpr[5], third = ctx.gpr[6], fourth = ctx.gpr[7], fifth = ctx.gpr[8];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x14u}, {20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {31u, 0x18u}, {16u, 0x0u}});
    ctx.gpr[21] = fourth;
    ctx.gpr[20] = third;
    ctx.gpr[19] = fifth;
    ctx.gpr[18] = second;
    ctx.gpr[17] = first;
    const u32 node = word(rt, fifth + 0x134u);
    ctx.gpr[16] = node;
    if (node == 0u) return;
    if (second == 0xFFFFFFFFu) {
        tail_call(ctx, word(rt, word(rt, node) + 0x1Cu), {node, first});
        return;
    }
    const u32 flag = fourth != 0u ? 1u : 0u;
    if (third == 0u) {
        tail_call(ctx, word(rt, word(rt, node) + 0x24u), {node, first, second, flag});
        return;
    }
    const u32 checked = call_set(rt, ctx, 0x088DC90Cu, {fifth, first, second, flag});
    if (checked == 0u) {
        tail_call(ctx, word(rt, word(rt, node) + 0x20u), {node, first, second, fourth});
        return;
    }
    tail_call(ctx, 0x088D74DCu, {fifth, first, second, 0u});
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_305
} // namespace gt::game

#define HOT305(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_305::name, gt::ReturnKind::kind)
HOT305(0x089E3AC0u, func_089E3AC0, Word);
HOT305(0x089E3C0Cu, func_089E3C0C, Word);
HOT305(0x089F0304u, func_089F0304, Word);
HOT305(0x089F0450u, func_089F0450, Word);
HOT305(0x08A03354u, func_08A03354, Word);
HOT305(0x08A1FBA0u, func_08A1FBA0, Word);
HOT305(0x08806408u, func_08806408, Word);
HOT305(0x08826E68u, func_08826E68, Word);
HOT305(0x089D64B8u, func_089D64B8, Word);
HOT305(0x08A0DDC0u, func_08A0DDC0, Word);
HOT305(0x088E3FB8u, func_088E3FB8, Word);
HOT305(0x089CF584u, func_089CF584, Word);
HOT305(0x0882736Cu, func_0882736C, Word);
// HOT305(0x0880B184u, func_0880B184, Word);  // no comparable synthetic case yet
HOT305(0x0887BB3Cu, func_0887BB3C, Word);
HOT305(0x088DCBD4u, func_088DCBD4, Word);
