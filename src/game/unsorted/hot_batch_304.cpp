// Hot batch 304: eighty-one to eighty-three-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (script bridges and property accessors, a number parser, string ordering, an
// exception-table header reader, a double-to-unsigned conversion, a file loader and a child-object classifier).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_304 {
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

// 0x089E35AC (a0 = the owner, a2 = the mode, a3 = the slot of an object pointer): mode 0 takes a pointer from 0x089E1104 and
// releases it through 0x089DFA38, 0x08A6D2D4 and 0x08A5BAD8; mode 1 calls the object's virtual +0xC and then 0x089E3478, and
// frees the text the pointer names (0x08B60804 counts it, 0x08B8542C frees it). Other modes do nothing.
void func_089E35AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); G[17] = G[4]; G[16] = G[7]; if (G[6] == 0u) { G[18] = frame.at(0xCu); G[4] = G[18]; call_here(rt, ctx, 0x089E1104u); G[16] = word(rt, frame.at(0xCu)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08CA77A4u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x089DFA38u); G[16] = frame.at(0x8u); G[4] = G[16]; G[5] = G[2]; call_here(rt, ctx, 0x08A6D2D4u); G[5] = word(rt, frame.at(0x8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[19] = frame.at(0xCu); G[4] = G[19]; call_here(rt, ctx, 0x089E1104u); G[18] = word(rt, frame.at(0xCu)); if (G[18] == 0u) { G[4] = 0x08CA77A4u; call_here(rt, ctx, 0x08A5BB7Cu); } G[17] = word(rt, G[16]); if (G[17] == 0u) { G[4] = 0x08CA7770u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[17]); G[16] = frame.at(4u); G[4] = G[16]; G[2] = word(rt, G[3] + 0xCu); G[5] = G[17]; call_here(rt, ctx, G[2]); G[4] = G[18]; G[5] = G[16]; call_here(rt, ctx, 0x089E3478u); G[4] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; G[4] -= 4u; if (G[16] != G[2]) { G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; if (static_cast<std::int32_t>(G[2]) <= 0) { G[5] = frame.at(0u); call_here(rt, ctx, 0x08B8542Cu); } } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); }  } }
// 0x08A21AF8 (a0 = the object; v0 = the last call's): the object's virtual +0x108 is called with (object, text) after 0x08B85EB8(text, 0x08CAA91C, sp + 1)
// formats the text on the frame (+4); the text is released (unless it is the empty header 0x08D74FD0 its count 0x08B60804(data - 4, -1) drops and, with none
// left, 0x08B8542C(header, sp) frees it). 0x08A76A94() gives a handle: it is released again (0x08A5BA08), the old one at +0x38 is released (0x08A5B930) and the
// new one is stored there. Then four registrations on the object: 0x08B8850C(object, 0x08CF6F14, 0x08A218E8), 0x08B8A004(object, 0x08CF6F24, 0x08A21D5C),
// 0x08B87108(object, 0x08CAA944, 0x08A21C48), 0x08B878E8(object, 0x08CAA94C, 0x08A21928, 0x08A21928) and 0x08B87108(object, 0x08CAA95C, 0x08A21A04).
void func_08A21AF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x1Cu}, {18u, 0x18u}, {16u, 0x10u}, {17u, 0x14u}});
    const u32 text = frame.at(0x4u);
    ctx.gpr[18] = object;
    ctx.gpr[16] = text;
    const u32 virtual_call = word(rt, word(rt, object) + 0x108u);
    ctx.gpr[17] = virtual_call;
    call_set(rt, ctx, 0x08B85EB8u, {text, 0x08CAA91Cu, frame.at(0x1u)});
    call_set(rt, ctx, virtual_call, {object, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    ctx.gpr[16] = header;
    if (header != 0x08D74FD0u) {
        const u32 count = call_set(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 handle = call_set(rt, ctx, 0x08A76A94u, {});
    ctx.gpr[16] = handle;
    if (handle != 0u) call_set(rt, ctx, 0x08A5BA08u, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call_set(rt, ctx, 0x08A5B930u, {old});
    put(rt, object + 0x38u, handle);
    call_set(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08A218E8u});
    call_set(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x08A21D5Cu});
    call_set(rt, ctx, 0x08B87108u, {object, 0x08CAA944u, 0x08A21C48u});
    call_set(rt, ctx, 0x08B878E8u, {object, 0x08CAA94Cu, 0x08A21928u, 0x08A21928u});
    call_set(rt, ctx, 0x08B87108u, {object, 0x08CAA95Cu, 0x08A21A04u});
}
// 0x08A424A0 (a0 = the owner, a2 = count, a3 = the slot of an object pointer): for a positive count, 0x08A40CF8 fills a pointer,
// the object's virtual +0xC builds a text (0x08A42370), 0x08A6D2D4 stores it in the owner's slot, the owner's old texts are
// released (0x08B60804 counts, 0x08B8542C frees), and the temporaries go through 0x08A5B9EC.
void func_08A424A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 count = ctx.gpr[6];
    const u32 object_slot = ctx.gpr[7];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x2Cu}, {16u, 0x20u}, {20u, 0x30u}, {18u, 0x28u}, {17u, 0x24u}});
    if (static_cast<s32>(count) <= 0) return;
    const u32 pointer = frame.at(0x8u);
    call_set(rt, ctx, 0x08A40CF8u, {pointer});
    const u32 entry = word(rt, pointer);
    if (entry == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CADBCCu});
    const u32 object = word(rt, object_slot);
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CADB98u});
    const u32 text = frame.at(0x4u);
    call_set(rt, ctx, word(rt, word(rt, object) + 0xCu), {text, object});
    const u32 built = frame.at(0xCu);
    call_set(rt, ctx, 0x08A42370u, {built, entry, text, 0u});
    const u32 target = frame.at(0x10u);
    call_set(rt, ctx, 0x08A6D2D4u, {target, built});
    const u32 target_value = word(rt, target);
    ctx.gpr[5] = target_value;
    if (owner != target) call_set(rt, ctx, 0x08A5BAD8u, {owner, target_value});
    call_set(rt, ctx, 0x08A5B9ECu, {target});
    const auto release = [&](u32 slot, u32 scratch) {
        const u32 ptr = word(rt, slot);
        const u32 header = ptr - 0xCu;
        if (header == 0x08D74FD0u) return;
        const u32 left = call_set(rt, ctx, 0x08B60804u, {ptr - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(left) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, scratch});
    };
    release(frame.at(0xCu), frame.at(0x1u));
    release(frame.at(0x4u), frame.at(0x0u));
    call_set(rt, ctx, 0x08A5B9ECu, {pointer});
}
// 0x08A46F64 (a0 = the owner, a1 = count, a2 = the slot of a record pointer): for a positive count, the record's virtual +0xC
// builds a text header and 0x08B1E528 reads its result. A non-zero result is stored in the owner (0x08B85EB8, 0x08A6D2D4) and
// its old texts are released as in 0x08A424A0; a zero result goes through 0x08A76AA0. The owner's last text is released last.
void func_08A46F64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 record_slot = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x28u}, {17u, 0x24u}, {16u, 0x20u}});
    if (static_cast<s32>(count) <= 0) return;
    const auto release = [&](u32 slot, u32 scratch) {
        const u32 ptr = word(rt, slot);
        const u32 header = ptr - 0xCu;
        if (header == 0x08D74FD0u) return;
        const u32 left = call_set(rt, ctx, 0x08B60804u, {ptr - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(left) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, scratch});
    };
    const u32 record = word(rt, record_slot);
    if (record == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAEA9Cu});
    call_set(rt, ctx, word(rt, word(rt, record) + 0xCu), {frame.at(0x10u), record});
    const u32 result = call_set(rt, ctx, 0x08B1E528u, {word(rt, frame.at(0x10u))});
    const u32 dest = frame.at(0x8u);
    if (result != 0u) {
        const u32 target = frame.at(0xCu);
        call_set(rt, ctx, 0x08B85EB8u, {dest, result, frame.at(0x2u)});
        call_set(rt, ctx, 0x08A6D2D4u, {target, dest});
        const u32 value = word(rt, target);
        ctx.gpr[5] = value;
        if (owner != target) call_set(rt, ctx, 0x08A5BAD8u, {owner, value});
        call_set(rt, ctx, 0x08A5B9ECu, {target});
        release(frame.at(0x8u), frame.at(0x1u));
    } else {
        const u32 target = frame.at(0x4u);
        call_set(rt, ctx, 0x08A76AA0u, {target});
        const u32 value = word(rt, target);
        ctx.gpr[5] = value;
        if (owner != target) call_set(rt, ctx, 0x08A5BAD8u, {owner, value});
        call_set(rt, ctx, 0x08A5B9ECu, {target});
    }
    release(frame.at(0x10u), frame.at(0x0u));
}
void func_08A72364(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x14u), G[17]); G[5] = 0x08CB0AC8u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, G[17]); G[2] = 0x08D74FD0u; G[3] = word(rt, frame.at(0x4u)); G[5] = 0xFFFFFFFFu; G[16] = G[3] - 0xCu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0x0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } call_here(rt, ctx, 0x08A76A94u); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[2] = word(rt, G[18] + 0x38u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); put(rt, G[18] + 0x38u, G[16]); G[4] = G[18]; G[5] = 0x08CB0AD0u; G[6] = 0x08A71F70u; call_here(rt, ctx, 0x08B87108u); G[4] = G[18]; G[5] = 0x08CB0AD8u; G[6] = 0x08A7210Cu; call_here(rt, ctx, 0x08B87108u); G[4] = G[18]; G[5] = 0x08CB0AE0u; G[6] = 0x08A71EC8u; call_here(rt, ctx, 0x08B87108u); G[4] = G[18]; G[5] = 0x08CB0AE8u; G[6] = 0x08A71F1Cu; call_here(rt, ctx, 0x08B87108u); G[4] = G[18]; G[5] = 0x08CB0AF0u; G[6] = 0x08A724B4u; G[7] = 0u; call_here(rt, ctx, 0x08B8D51Cu); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); }  } }
void func_08ABAA00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { bool tail = false; { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x18u), G[22]); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0x4u), G[17]); G[22] = 0x08D00000u; G[21] = G[4] + 0x14u; G[19] = G[4]; G[4] = G[21]; G[16] = 0x08CFFA54u; call_here(rt, ctx, 0x08B34888u); G[2] = word(rt, G[16] + 0x18u); G[4] = word(rt, G[16] + 0x14u); G[4] = G[2] + G[4]; call_here(rt, ctx, 0x08B6461Cu); G[5] = G[2]; G[4] = G[16]; G[18] = G[2]; call_here(rt, ctx, 0x08B2B828u); G[2] = word(rt, G[16] + 0x14u); G[3] = word(rt, G[16] + 0x18u); G[2] += G[3]; if (G[2] != 0u) { G[20] = G[16]; G[17] = 0u; G[2] = G[18] + G[17]; do { G[3] = load8(G[2]); G[5] = G[17]; G[4] = 0x08CFFA54u; G[17] += 1u; if (G[3] == 0u) { G[2] = word(rt, G[19]); G[16] = word(rt, G[2] + 0x28u); call_here(rt, ctx, 0x08C3C3C8u); G[5] = G[2]; G[4] = G[19]; call_here(rt, ctx, G[16]); } G[2] = word(rt, G[20] + 0x14u); G[3] = word(rt, G[20] + 0x18u); G[2] += G[3]; G[2] = G[17] < G[2] ? 1u : 0u; bool more = G[2] != 0u; G[2] = G[18] + G[17]; if (!more) break; } while (true); } if (G[18] != 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B61FC0u); } G[4] = G[21]; call_here(rt, ctx, 0x08B34B24u); G[16] = word(rt, G[19] + 0x40u); put(rt, G[19] + 0x40u, 0u); if (G[16] != 0u) { G[4] = G[21]; store8(G[19] + 0x4Cu, 0u); call_here(rt, ctx, 0x08B28C74u); G[4] = G[16]; tail = true; } G[22] = word(rt, frame.at(0x18u)); G[21] = word(rt, frame.at(0x14u)); G[19] = word(rt, frame.at(0xCu)); G[16] = word(rt, frame.at(0x0u)); G[18] = word(rt, frame.at(0x8u)); G[20] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x4u)); } if (tail) jump(ctx, 0x08B1B99Cu); } } }
// 0x08AFBDB0 (a0 = the owner: a count of 12-byte records at +0x16 and a table pointer at +0x1C, a1 = the first flag, a2 = the
// second): for each record, 0x08B35FD8 may claim it when a2 is set; otherwise 0x08AFC8C8 and 0x08AFC8B8 make an entry, and
// 0x08AFC8C0 gives its flag bytes at +0xD and +0xE (0x55/0x56 or 0x69/0x6A, by a1). Returns 0 after a non-empty table.
void func_08AFBDB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 first_flag = ctx.gpr[5];
    const u32 second_flag = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{22u, 0x18u}, {21u, 0x14u}, {18u, 0x8u}, {20u, 0x10u}, {19u, 0xCu}, {17u, 0x4u}, {16u, 0x0u}});
    u32 count = static_cast<u32>(load16(owner + 0x16u));
    if (count != 0u) {
        u32 matched = 0u;
        u32 offset = 0u;
        do {
            const u32 record = word(rt, owner + 0x1Cu) + offset;
            bool skip = false;
            if (second_flag != 0u) {
                const u32 claimed = call_set(rt, ctx, 0x08B35FD8u, {word(rt, record), second_flag});
                if (claimed != 0u) skip = true;
            }
            if (!skip) {
                const u32 base_entry = call_set(rt, ctx, 0x08AFC8C8u, {owner, signed_half(rt, record + 0xAu)});
                const u32 entry = call_set(rt, ctx, 0x08AFC8B8u, {base_entry, 0x47u});
                if (entry != 0u) store8(entry + 0xDu, first_flag);
                if (first_flag != 0u) {
                    const u32 a = call_set(rt, ctx, 0x08AFC8C0u, {entry, 0x55u});
                    if (a != 0u) store16(a + 0xEu, 0x69u);
                    const u32 b = call_set(rt, ctx, 0x08AFC8C0u, {entry, 0x56u});
                    if (b != 0u) store16(b + 0xEu, 0x6Au);
                } else {
                    const u32 a = call_set(rt, ctx, 0x08AFC8C0u, {entry, 0x69u});
                    if (a != 0u) store16(a + 0xEu, 0x55u);
                    const u32 b = call_set(rt, ctx, 0x08AFC8C0u, {entry, 0x6Au});
                    if (b != 0u) store16(b + 0xEu, 0x56u);
                }
                count = static_cast<u32>(load16(owner + 0x16u));
            }
            matched += 1u;
            offset += 0xCu;
        } while (matched < (count & 0xFFFFu));
        ctx.gpr[2] = 0u;
    }
}
void func_08C2DF68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x38u), G[31]); put(rt, frame.at(0x34u), G[21]); put(rt, frame.at(0x30u), G[20]); put(rt, frame.at(0x2Cu), G[19]); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x20u), G[16]); G[16] = word(rt, G[5]); G[17] = G[6]; if (G[16] == 0u) { G[4] = 0x08CB2328u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0xCu); G[4] = frame.at(8u); call_here(rt, ctx, G[2]); G[16] = word(rt, G[17]); if (G[16] == 0u) { G[4] = 0x08CB2328u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0xCu); G[4] = frame.at(4u); call_here(rt, ctx, G[2]); G[19] = word(rt, frame.at(8u)); G[18] = word(rt, frame.at(4u)); G[2] = frame.at(0xCu); G[16] = word(rt, G[19] - 0xCu); G[7] = frame.at(0x10u); G[4] = G[19]; put(rt, frame.at(0xCu), G[16]); G[5] = G[18]; G[20] = G[18] - 0xCu; G[17] = word(rt, G[18] - 0xCu); G[3] = G[17] < G[16] ? 1u : 0u; if (G[3] == 0u) G[7] = G[2]; put(rt, frame.at(0x10u), G[17]); G[16] -= G[17]; G[6] = word(rt, G[7]); call_here(rt, ctx, 0x08B36170u); if (G[2] != 0u) G[16] = G[2]; G[2] = 0x08D70000u; G[21] = 0x08D74FD0u; G[16] >>= 31; if (G[20] != G[21]) { G[4] = G[18] - 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[20]; G[5] = frame.at(1u); call_here(rt, ctx, 0x08B8542Cu); } } G[19] = word(rt, frame.at(8u)); G[17] = G[19] - 0xCu; G[2] = G[16]; if (G[21] != G[17]) { G[4] = G[19] - 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B8542Cu); } G[2] = G[16]; } G[17] = word(rt, frame.at(0x24u)); G[21] = word(rt, frame.at(0x34u)); G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[16] = word(rt, frame.at(0x20u)); }  } }
// 0x08A2D610 (a0 = the object; v0 = the last call's): the object's virtual +0x108 is called with (object, text) after 0x08B85EB8(text, 0x08CAC2A8, sp + 1)
// formats the text on the frame (+4); the text is released (unless it is the empty header 0x08D74FD0 its count 0x08B60804(data - 4, -1) drops and, with none
// left, 0x08B8542C(header, sp) frees it). 0x08A76A94() gives a handle: it is released again (0x08A5BA08), the old one at +0x38 is released (0x08A5B930) and the
// new one is stored there. Then the registrations: 0x08B8850C(object, 0x08CF6F14, 0x08A2DAE8), 0x08B8A004(object, 0x08CF6F24, 0x08A2D154),
// 0x08B87108(object, 0x08CAC2E8, 0x08A2D378), 0x08B87108(object, 0x08CAC2F4, 0x08A2D434) and 0x08B878E8(object, 0x08CAC2FC, 0x08A2D840, 0x08A2D764).
void func_08A2D610(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x1Cu}, {18u, 0x18u}, {16u, 0x10u}, {17u, 0x14u}});
    const u32 text = frame.at(0x4u);
    ctx.gpr[18] = object;
    ctx.gpr[16] = text;
    const u32 virtual_call = word(rt, word(rt, object) + 0x108u);
    ctx.gpr[17] = virtual_call;
    call_set(rt, ctx, 0x08B85EB8u, {text, 0x08CAC2A8u, frame.at(0x1u)});
    call_set(rt, ctx, virtual_call, {object, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    ctx.gpr[16] = header;
    if (header != 0x08D74FD0u) {
        const u32 count = call_set(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 handle = call_set(rt, ctx, 0x08A76A94u, {});
    ctx.gpr[16] = handle;
    if (handle != 0u) call_set(rt, ctx, 0x08A5BA08u, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call_set(rt, ctx, 0x08A5B930u, {old});
    put(rt, object + 0x38u, handle);
    call_set(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08A2DAE8u});
    call_set(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x08A2D154u});
    call_set(rt, ctx, 0x08B87108u, {object, 0x08CAC2E8u, 0x08A2D378u});
    call_set(rt, ctx, 0x08B87108u, {object, 0x08CAC2F4u, 0x08A2D434u});
    call_set(rt, ctx, 0x08B878E8u, {object, 0x08CAC2FCu, 0x08A2D840u, 0x08A2D764u});
}
// 0x08A9FB90 (a0 = a string, a1 = the output of 0x08B7E4CC): 0 for a null string; 1 when the string does not start with the
// prefix at 0x08CB278C; 0 when it does not start with the prefix at 0x08CB2794; otherwise the number after the prefix is
// read by 0x08B7E4CC in the base the text gives (0x, 0X hex; 0b, 0B binary; a leading 0 octal; else decimal), and the result is
// whether that read succeeded.
void func_08A9FB90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 text = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}});
    u32 result = 0u;
    if (text != 0u) {
        if (call_set(rt, ctx, 0x08B7C6BCu, {text, 0x08CB278Cu, 4u}) == 0u) {
            result = 1u;
        } else if (call_set(rt, ctx, 0x08B7C6BCu, {text, 0x08CB2794u, 4u}) != 0u) {
            u32 base = 10u;
            u32 digits = text;
            if (signed_byte(rt, text) == 0x30u) {
                const u32 second = signed_byte(rt, text + 1u);
                digits = text + 1u;
                if (second == 0x78u || second == 0x58u) {
                    const u32 third = signed_byte(rt, text + 2u);
                    const bool hex_digit = (third - 0x30u) < 10u || (third - 0x41u) < 6u || (third - 0x61u) < 6u;
                    digits = hex_digit ? text + 2u : text;
                    if (hex_digit) base = 16u;
                } else if (second == 0x62u || second == 0x42u) {
                    const u32 third = signed_byte(rt, text + 2u);
                    if ((third - 0x30u) < 2u) {
                        digits = text + 2u;
                        base = 2u;
                    } else {
                        digits = text;
                    }
                } else if ((second - 0x30u) < 8u) {
                    base = 8u;
                } else {
                    digits = text;
                }
            }
            result = call_set(rt, ctx, 0x08B7E4CCu, {digits, out, base}) != 0u ? 1u : 0u;
        }
    }
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}
// 0x08B0A1F0 (a0 = the owner, a1 = the argument): the owner's kind at +4 picks the path. Kind 1 calls 0x08B0980C, and when the
// owner's text pointer at +0x14 is set and matches 0x08B089D4's result, 0x08B08D30 runs on it. Kind 2 calls 0x08B0980C and
// 0x08B08898 and, on success, 0x08B09A04, 0x08B089D4 and 0x08B30660 with the owner's fields. Then 0x08B09538 gets a 0x20-byte
// record (kind -1). Returns the last call's v0 (0 when a branch stops early).
void func_08B0A1F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    SavedRegisters saved(rt, ctx, frame, {{20u, 0x40u}, {16u, 0x30u}, {21u, 0x44u}, {19u, 0x3Cu}, {18u, 0x38u}, {17u, 0x34u}});
    const u32 kind = word(rt, owner + 0x4u);
    bool post = false;
    if (kind == 1u) {
        const u32 q = call_set(rt, ctx, 0x08B0980Cu, {arg});
        const u32 z = word(rt, owner + 0x14u);
        ctx.gpr[2] = z;
        if (z != 0u) {
            const u32 expected = word(rt, owner + 0x10u);
            const u32 r = call_set(rt, ctx, 0x08B089D4u, {q});
            if (expected == r) {
                ctx.gpr[5] = z;
                call_set(rt, ctx, 0x08B08D30u, {q});
                post = true;
            }
        }
    } else if (kind == 2u) {
        const u32 q = call_set(rt, ctx, 0x08B0980Cu, {arg});
        const u32 found = call_set(rt, ctx, 0x08B08898u, {q});
        if (found != 0u) {
            const u32 service = call_set(rt, ctx, 0x08B09A04u, {arg});  // kept in s0 by the next jal's delay slot
            const u32 f2 = word(rt, owner + 0x8u);
            const u32 f3 = word(rt, owner + 0xCu);
            const u32 f1 = word(rt, q);
            const u32 r = call_set(rt, ctx, 0x08B089D4u, {q});
            put(rt, frame.at(0x0u), 0u);
            put(rt, frame.at(0x4u), 0u);
            call_set(rt, ctx, 0x08B30660u, {service, arg, f2, f3, f1, r, 1u, 1u});
            post = true;
        }
    } else {
        post = true;
    }
    if (post) {
        put(rt, frame.at(0x20u), 0xFFFFFFFFu);
        put(rt, frame.at(0x24u), owner);
        put(rt, frame.at(0x10u), 0x20u);
        put(rt, frame.at(0x14u), 0u);
        put(rt, frame.at(0x18u), 0u);
        put(rt, frame.at(0x1Cu), 0xFFFFFFFFu);
        put(rt, frame.at(0x28u), 0u);
        put(rt, frame.at(0x2Cu), 0u);
        call_set(rt, ctx, 0x08B09538u, {frame.at(0x10u)});
    }
}
// 0x08B637DC (a0 = a text, a1 = the source bytes, a2 = the output record): writes the record's pointer (+0) from a0 through
// 0x08B726FC, reads the first byte of the source through 0x08B63574 and 0x08B636A0 (unless it is 0xFF), then stores the
// bytes at +0x14 and +0x15 and the pointers at +0xC and +0x10 through 0x08B63614 (the length goes to its out slot).
void func_08B637DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 text = ctx.gpr[4];
    const u32 src = ctx.gpr[5];
    const u32 dest = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    const u32 src_next = src + 1u;
    u32 first = 0u;
    if (text != 0u) first = call_set(rt, ctx, 0x08B726FCu, {text, src, 0u});
    put(rt, dest, first);
    const u32 lead = static_cast<u32>(load8(src));
    u32 pos = src_next;
    if (lead != 0xFFu) {
        const u32 mid = call_set(rt, ctx, 0x08B63574u, {lead, text, first});
        pos = call_set(rt, ctx, 0x08B636A0u, {lead, mid, src_next, dest + 4u});
    } else {
        put(rt, dest + 4u, first);
    }
    const u32 nb = static_cast<u32>(load8(pos));
    const u32 pos1 = pos + 1u;
    store8(dest + 0x14u, nb);
    u32 cursor = pos1;
    if (nb == 0xFFu) {
        put(rt, dest + 0xCu, 0u);
    } else {
        const u32 end = call_set(rt, ctx, 0x08B63614u, {pos1, frame.at(0u), pos1});
        cursor = end;
        put(rt, dest + 0xCu, end + word(rt, frame.at(0u)));
    }
    store8(dest + 0x15u, static_cast<u32>(load8(cursor)));
    const u32 last = call_set(rt, ctx, 0x08B63614u, {cursor + 1u, frame.at(0u), cursor});
    put(rt, dest + 0x10u, last + word(rt, frame.at(0u)));
}
// 0x08B6F1B8 (a0:a1 = a double, v0:v1 = its unsigned 64-bit value): the double to unsigned 64-bit split, through the
// soft-float pair helpers. y = func_08B71394 (multiply) of the double by 2^-32 (the pair at 0x08CB6918); z = func_08B6F110
// (the double to unsigned 32-bit conversion) of y; w = func_08B71CE0 (int to double) of z. When z's sign bit is set (the
// asm tests s0 = z with bltz), w = func_08B71328 (add) of w and 2^32 (the pair at 0x08CB6920) first. u = func_08B71394
// (multiply) of w and -2^32 (the pair at 0x08CB6928); t = func_08B71328 (add) of the double and u; v0 = func_08B6F110
// (the double to unsigned 32-bit conversion) of t, the remainder's word, and v1 = z, the quotient's word. The original
// ORs s2 = 0 into v0 and s3 = z into v1 (both no-ops: s2 is 0 and s3 = z).
void func_08B6F1B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 double_low = ctx.gpr[4];
    const u32 double_high = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x14u}, {21u, 0x10u}, {20u, 0xCu}, {19u, 0x8u}, {18u, 0x4u}, {16u, 0x0u}});
    ctx.gpr[21] = double_high;
    ctx.gpr[20] = double_low;
    ctx.gpr[18] = 0u;
    ctx.gpr[2] = high_half(0x08CB6918u);
    const u32 scaled_low = call_set(rt, ctx, 0x08B71394u, {double_low, double_high, word(rt, 0x08CB6918u), word(rt, 0x08CB691Cu)});
    const u32 scaled_high = ctx.gpr[3];
    const u32 quotient = call_set(rt, ctx, 0x08B6F110u, {scaled_low, scaled_high});
    ctx.gpr[16] = quotient;
    ctx.gpr[19] = quotient;
    const u32 shifted_low = call_set(rt, ctx, 0x08B71CE0u, {quotient});
    const u32 shifted_high = ctx.gpr[3];
    ctx.gpr[8] = shifted_low;
    ctx.gpr[9] = shifted_high;
    u32 base_low = shifted_low;
    u32 base_high = shifted_high;
    if (static_cast<s32>(quotient) < 0) {
        ctx.gpr[2] = high_half(0x08CB6920u);
        base_low = call_set(rt, ctx, 0x08B71328u, {base_low, base_high, word(rt, 0x08CB6920u), word(rt, 0x08CB6924u)});
        base_high = ctx.gpr[3];
        ctx.gpr[8] = base_low;
        ctx.gpr[9] = base_high;
    }
    ctx.gpr[2] = high_half(0x08CB6928u);
    const u32 product_low = call_set(rt, ctx, 0x08B71394u, {base_low, base_high, word(rt, 0x08CB6928u), word(rt, 0x08CB692Cu)});
    const u32 product_high = ctx.gpr[3];
    const u32 remainder_low = call_set(rt, ctx, 0x08B71328u, {double_low, double_high, product_low, product_high});
    const u32 remainder_high = ctx.gpr[3];
    const u32 result = call_set(rt, ctx, 0x08B6F110u, {remainder_low, remainder_high});
    ctx.gpr[5] = 0u;
    ctx.gpr[2] = result;
    ctx.gpr[3] = quotient;
}
// 0x08936748 (a0 = the owner, a3/a2 = arguments of 0x08936578, t0 = the out slot): 0x0893656C and 0x08936578 run first; when the
// first returns 0x23, 0x08939920 gives a value that is not -1 to 0x08938EF0, and a short sequence of calls follows on the
// owner's object at +0x2D0 (0x08B0CC04, 0x08B7BB6C, 0x08B7B9AC, 0x08B0C99C, then on success 0x08B0C5C0, 0x08937AF4, 0x08B0C650,
// 0x08B0C778, a store to the out slot) and 0x08B0C808 ends it. The result is the value of 0x08937AF4 on success, else 0.
void func_08936748(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 entry_a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    const u32 out = ctx.gpr[8];
    GuestFrame frame(ctx, 0x240u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x22Cu}, {17u, 0x224u}, {16u, 0x220u}, {21u, 0x234u}, {20u, 0x230u}, {18u, 0x228u}});
    const u32 sub = owner + 0x2D0u;
    const u32 first = call_set(rt, ctx, 0x0893656Cu, {owner});
    const u32 second = call_set(rt, ctx, 0x08936578u, {owner, entry_a1, a2, a3});
    u32 result = 0u;
    if (first == 0x23u) {
        const u32 v = call_set(rt, ctx, 0x08939920u, {sub, second});
        ctx.gpr[3] = 0xFFFFFFFFu;
        if (v != 0xFFFFFFFFu) {
            const u32 buf = frame.at(0x108u);
            const u32 r3 = call_set(rt, ctx, 0x08938EF0u, {sub, v});
            call_set(rt, ctx, 0x08B0CC04u, {buf});
            call_set(rt, ctx, 0x08B7BB6Cu, {frame.at(0x8u), owner + 0xCu});
            call_set(rt, ctx, 0x08B7B9ACu, {frame.at(0x8u), 0x08CA21B8u});
            const u32 r5 = call_set(rt, ctx, 0x08B0C99Cu, {buf, frame.at(0x8u), 0u, 0u});
            if (static_cast<s32>(r5) >= 0) {
                call_set(rt, ctx, 0x08B0C5C0u, {buf, 0u, word(rt, r3 + 0x4u), 0u});
                const u32 r4 = call_set(rt, ctx, 0x08937AF4u, {word(rt, r3 + 0x8u)});
                result = r4;
                put(rt, frame.at(0x4u), word(rt, r3 + 0x8u));
                put(rt, frame.at(0x0u), r4);
                call_set(rt, ctx, 0x08B0C650u, {buf, frame.at(0x0u)});
                call_set(rt, ctx, 0x08B0C778u, {buf});
                put(rt, out, word(rt, r3 + 0x8u));
            }
            call_set(rt, ctx, 0x08B0C808u, {buf});
        }
    }
    ctx.gpr[2] = result;
}
// 0x089928A0 (a0 = the owner with a count at +0xF4 and three slots at +0x120..+0x128, a1 = the stop value): clears the three
// slots, then walks the list at +0xF4 (0x08968A38 gives the next). Each entry that is not the stop value fills the first free
// slot after a 0x08994488 / 0x089ECF9C / 0x089767AC test and 0x08A76F20. Afterwards the filled slots are released with
// 0x08A0EE4C, 0x08994C00 or 0x08994574, 0x08993480 and 0x08A5B9EC.
void func_089928A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 stop = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    u32 node = word(rt, owner + 0xF4u);
    put(rt, owner + 0x120u, 0u);
    put(rt, owner + 0x124u, 0u);
    put(rt, owner + 0x128u, 0u);
    const auto claim = [&](u32 entry) {
        if (word(rt, owner + 0x120u) == 0u) {
            const u32 q = call_set(rt, ctx, 0x08994488u, {});
            if (call_set(rt, ctx, 0x08A76F20u, {entry, q}) != 0u) {
                put(rt, owner + 0x120u, entry);
                return;
            }
        }
        if (word(rt, owner + 0x124u) == 0u) {
            const u32 q = call_set(rt, ctx, 0x089ECF9Cu, {});
            if (call_set(rt, ctx, 0x08A76F20u, {entry, q}) != 0u) {
                put(rt, owner + 0x124u, entry);
                return;
            }
        }
        if (word(rt, owner + 0x128u) == 0u) {
            const u32 q = call_set(rt, ctx, 0x089767ACu, {});
            if (call_set(rt, ctx, 0x08A76F20u, {entry, q}) != 0u) put(rt, owner + 0x128u, entry);
        }
    };
    while (node != 0u) {
        if (node != stop) claim(node);
        node = call_set(rt, ctx, 0x08968A38u, {node});
    }
    ctx.gpr[2] = word(rt, owner + 0x120u);
    if (ctx.gpr[2] != 0u) {
        if (word(rt, owner + 0x124u) != 0u) {
            call_set(rt, ctx, 0x08A0EE4Cu, {frame.at(0u)});
            call_set(rt, ctx, 0x08994C00u, {word(rt, owner + 0x120u), word(rt, frame.at(0u))});
            call_set(rt, ctx, 0x08993480u, {word(rt, owner + 0x124u), word(rt, frame.at(0u))});
            call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
        }
        ctx.gpr[2] = word(rt, owner + 0x128u);
        if (ctx.gpr[2] != 0u) {
            call_set(rt, ctx, 0x08A0EE4Cu, {frame.at(0u)});
            call_set(rt, ctx, 0x08994574u, {word(rt, owner + 0x120u), word(rt, frame.at(0u))});
            call_set(rt, ctx, 0x08993480u, {word(rt, owner + 0x128u), word(rt, frame.at(0u))});
            call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
        }
    }
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_304
} // namespace gt::game

#define HOT304(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_304::name, gt::ReturnKind::kind)
HOT304(0x089E35ACu, func_089E35AC, Word);
HOT304(0x08A21AF8u, func_08A21AF8, Word);
HOT304(0x08A424A0u, func_08A424A0, Word);
HOT304(0x08A46F64u, func_08A46F64, Word);
// HOT304(0x08A72364u, func_08A72364, Word);  // no comparable synthetic case yet
// HOT304(0x08ABAA00u, func_08ABAA00, Word);  // no comparable synthetic case yet
HOT304(0x08AFBDB0u, func_08AFBDB0, Word);
// HOT304(0x08C2DF68u, func_08C2DF68, Word);  // no comparable synthetic case yet
HOT304(0x08A2D610u, func_08A2D610, Word);
HOT304(0x08A9FB90u, func_08A9FB90, Word);
HOT304(0x08B0A1F0u, func_08B0A1F0, Word);
HOT304(0x08B637DCu, func_08B637DC, Word);
HOT304(0x08B6F1B8u, func_08B6F1B8, Word);
HOT304(0x08936748u, func_08936748, Word);
HOT304(0x089928A0u, func_089928A0, Word);
