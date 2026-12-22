// Hot batch 247: sixty-three- and sixty-four-instruction functions no route reaches, written by hand from `tools.disasm` and
// verified by synthetic cases (pointer-to-member calls, handle-guarded calls through temporaries and destructors).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_247 {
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

// Record walk: calls 0x08AA2920 on the record, a call through a field of the record's pointer, then `far`; the two
// callers differ only in `far`. Calls 0x08A5BAD8 when the second pointer changed, and 0x08A5B9EC twice.
void walk_record(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 far) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x1Cu), G[19]);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x20u), G[31]);

    const u32 record = G[4];
    const u32 link = G[5];
    const u32 slot = G[6];
    G[4] = G[8];
    call_here(rt, ctx, 0x08AA2920u);
    const u32 owner = G[2];

    const u32 slot_value = word(rt, slot);
    const u32 field14 = word(rt, record + 0x14u);
    const u32 flags = word(rt, record + 0x18u);
    const u32 addr = slot_value + sra(flags, 1);
    u32 target = field14;
    if ((flags & 1u) != 0u) target = word(rt, word(rt, addr) + field14);
    G[4] = addr;
    G[5] = flags;
    G[6] = field14;
    G[7] = target;
    call_here(rt, ctx, target);
    const u32 result = G[2];

    const u32 flags2 = word(rt, record + 0x20u);
    const u32 pointer = result + sra(flags2, 1);
    const u32 field1c = word(rt, record + 0x1Cu);
    const u32 fn = (flags2 & 1u) != 0u ? word(rt, word(rt, pointer) + field1c) : field1c;
    G[5] = pointer;
    G[6] = owner;
    G[4] = frame.at(0u);
    const u32 scratch = frame.at(4u);
    call_here(rt, ctx, fn);

    G[4] = scratch;
    G[5] = frame.at(0u);
    call_here(rt, ctx, far);

    G[4] = link;
    if (link != scratch) {
        G[5] = word(rt, frame.at(4u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    G[4] = scratch;
    call_here(rt, ctx, 0x08A5B9ECu);
    G[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}

// Table-entry walk for 08842604 (off 0x78) and 08842704 (off 0x88): a slot filled from a fresh buffer, a count read through
// a table, then the entry's field at `off`, byte-swapped, passed to 0x08A85B1C.
void walk_table_entry(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 off) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x20u), G[20]);
    put(rt, frame.at(0x1Cu), G[19]);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x24u), G[31]);

    const u32 link = G[4];
    const u32 a2 = G[6];
    const u32 a3 = G[7];
    const u32 buffer = frame.at(4u);
    G[4] = buffer;
    call_here(rt, ctx, 0x088418B4u);

    G[4] = 0x08C9C584u;
    const u32 slot = word(rt, buffer);
    if (slot == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    G[4] = slot;
    call_here(rt, ctx, 0x0884177Cu);
    const u32 handle = G[2];
    G[4] = buffer;
    call_here(rt, ctx, 0x08A5B9ECu);
    G[4] = handle;
    call_here(rt, ctx, 0x0888EB9Cu);
    G[4] = handle;
    const u32 table = G[2];
    call_here(rt, ctx, 0x0888EB74u);
    u32 count = G[2];

    if (static_cast<s32>(a2) > 0) {
        const u32 record = word(rt, a3);
        G[4] = 0x08C9C520u;
        if (record == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        const u32 vtable = word(rt, record);
        G[2] = word(rt, vtable + 0x3Cu);
        G[4] = record;
        call_here(rt, ctx, G[2]);
        count = G[2];
    }

    const u32 n = static_cast<s32>(count) > 0 ? count : 0u;
    const u32 entry = (n << 2) + table;
    G[5] = __builtin_bswap32(word(rt, entry + off));
    G[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A85B1Cu);

    G[4] = link;
    if (link != frame.at(0u)) {
        G[5] = word(rt, frame.at(0u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    G[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}

// Shared body of 08808D54 and 08995794: they differ in the first constant, the middle call and the two call pairs.
void walk_slot_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 first_arg, u32 mid, u32 fn_a, u32 arg_a,
                    u32 fn_b, u32 arg_b) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x1Cu), G[31]);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x14u), G[17]);

    const u32 object = G[4];
    const u32 slot = frame.at(4u);
    G[5] = first_arg;
    G[6] = frame.at(1u);
    G[4] = slot;
    G[2] = word(rt, object);
    const u32 method = word(rt, G[2] + 0x108u);
    call_here(rt, ctx, 0x08B85EB8u);

    G[5] = slot;
    G[4] = object;
    call_here(rt, ctx, method);
    const u32 out = word(rt, slot);
    G[2] = 0x08D74FD0u;
    const u32 rest = out - 0xCu;
    G[5] = 0xFFFFFFFFu;
    G[4] = out - 4u;
    if (rest != G[2]) {
        call_here(rt, ctx, 0x08B60804u);
        G[4] = rest;
        G[5] = frame.at(0u);
        if (static_cast<s32>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }

    call_here(rt, ctx, mid);
    const u32 result = G[2];
    G[4] = result;
    if (result != 0u) call_here(rt, ctx, 0x08A5BA08u);
    G[2] = word(rt, object + 0x38u);
    G[4] = G[2];
    if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u);
    put(rt, object + 0x38u, result);

    G[6] = fn_a;
    G[7] = G[6];
    G[4] = object;
    G[5] = arg_a;
    call_here(rt, ctx, 0x08B878E8u);
    G[6] = fn_b;
    G[4] = object;
    G[5] = arg_b;
    G[7] = G[6];
    call_here(rt, ctx, 0x08B878E8u);
}

// 08C3A0A8 and 08C26B8C are the same record walk; see walk_record.
void func_08C26B8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { walk_record(rt, ctx, 0x08BF7C60u); }
void func_08C3A0A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { walk_record(rt, ctx, 0x08C2DC0Cu); }
void func_08842604(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { walk_table_entry(rt, ctx, 0x78u); }
void func_08842704(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { walk_table_entry(rt, ctx, 0x88u); }

// Calls 0x08B85EB8, a method of the object, 0x08A76A94 (or the 0x08A5BA08 / 0x08A5B930 cleanups), stores the result in
// the object's field 0x38, then 0x08B878E8 twice with the two code addresses as arguments.
void func_08808D54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    walk_slot_pair(rt, ctx, 0x08C980C0u, 0x08A76A94u, 0x08808BC8u, 0x08C980CCu, 0x08808C48u, 0x08C980D0u);
}

// Same shape as 08808D54 with other constants and middle call 0x08994488 (see walk_slot_pair).
void func_08995794(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); G[5] = 0x08CA4294u; put(rt, frame.at(0x18u), G[18]); G[6] = frame.at(1u); G[18] = G[4]; put(rt, frame.at(0x10u), G[16]); G[16] = frame.at(4u); put(rt, frame.at(0x14u), G[17]); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, G[17]); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } call_here(rt, ctx, 0x08994488u); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[2] = word(rt, G[18] + 0x38u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); put(rt, G[18] + 0x38u, G[16]); G[6] = 0x089955D4u; G[7] = G[6]; G[4] = G[18]; G[5] = 0x08CA42A4u; call_here(rt, ctx, 0x08B878E8u); G[6] = 0x089954A0u; G[4] = G[18]; G[5] = 0x08CA423Cu; G[7] = G[6]; call_here(rt, ctx, 0x08B878E8u); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }

// Calls 0x08A5BB7C when a pointer is null, then calls the entry's method through its vtable and 0x08B878E8 twice.
void func_08827658(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x20u), G[20]);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x24u), G[31]);
    put(rt, frame.at(0x1Cu), G[19]);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x10u), G[16]);

    const u32 owner = G[4];
    const u32 request = G[7];
    const bool shallow = static_cast<s32>(G[6]) < 2;
    G[6] = shallow ? 1u : 0u;
    if (!shallow) {
        const u32 buffer = frame.at(4u);
        G[4] = buffer;
        call_here(rt, ctx, 0x088248E4u);
        const u32 first = word(rt, buffer);
        if (first == 0u) {
            G[4] = 0x08C99B4Cu;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        G[4] = buffer;
        const u32 kind = word(rt, first + 0x14u);
        call_here(rt, ctx, 0x08A5B9ECu);

        const u32 method_a = word(rt, request);
        if (method_a == 0u) {
            G[4] = 0x08C99B24u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        G[2] = word(rt, word(rt, method_a) + 0x3Cu);
        G[4] = method_a;
        call_here(rt, ctx, G[2]);
        const u32 first_result = G[2];

        const u32 method_b = word(rt, request + 4u);
        if (method_b == 0u) {
            G[4] = 0x08C99B24u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        G[2] = word(rt, word(rt, method_b) + 0x3Cu);
        G[4] = method_b;
        call_here(rt, ctx, G[2]);
        G[6] = G[2];

        G[4] = kind;
        G[5] = first_result;
        call_here(rt, ctx, 0x0885C1FCu);
        G[5] = G[2];
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A97A6Cu);
        G[5] = word(rt, frame.at(0u));
        if (owner != frame.at(0u)) {
            G[4] = owner;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}

// Copies a buffer through an object: calls 0x088DC1F0 first, then 0x088E44BC, 0x088E4924, 0x088D5108, 0x088DF790, and a
// method on the object's optional child; returns early (v0 0) when a call says so.
void func_088DFA68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(8u), G[18]); G[18] = G[6] & 0xFFu; put(rt, frame.at(4u), G[17]); G[17] = G[5]; put(rt, frame.at(0u), G[16]); put(rt, frame.at(0xCu), G[31]); G[16] = G[4]; call_here(rt, ctx, 0x088DC1F0u); G[5] = G[17]; if (G[2] == 0u) { G[2] = 0u; goto done; } G[3] = word(rt, G[16] + 0x130u); G[2] = 0xFFFFFFFFu; store8(G[3], G[2]); G[4] = word(rt, G[16] + 0x640u); call_here(rt, ctx, 0x088E44BCu); { const bool none = G[2] == 0u; G[2] = 0u; if (none) goto done; } G[4] = word(rt, G[16] + 0x640u); call_here(rt, ctx, 0x088E4924u); G[5] = G[2]; G[4] = G[16] + 4u; call_here(rt, ctx, 0x088D5108u); G[4] = G[16]; call_here(rt, ctx, 0x088DF790u); G[3] = word(rt, G[16] + 0x148u); G[4] = G[3]; if (G[3] != 0u) { if (G[17] == 0u) { G[17] = 0xFFFFFFFFu; } else { G[17] = word(rt, G[17] + 0x7Cu); if (static_cast<std::int32_t>(G[17]) <= 0) G[17] = 0xFFFFFFFFu; } G[3] = word(rt, G[3]); G[2] = word(rt, G[3] + 0x10u); call_here(rt, ctx, G[2]); G[4] = word(rt, G[16] + 0x640u); G[5] = G[2]; G[6] = G[17]; call_here(rt, ctx, 0x088E43D0u); G[4] = word(rt, G[16] + 0x148u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xCu); G[5] = 1u; call_here(rt, ctx, G[2]); } G[4] = G[16]; store8(G[16] + 0x5B5u, 0u); G[5] = 1u; call_here(rt, ctx, 0x088DC784u); G[4] = G[16]; G[5] = G[18]; G[6] = 0u; call_here(rt, ctx, 0x088DC32Cu); done: G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }

// Parses a buffer of entries: the first call fills the record, then a method on each entry's optional child fills the
// output; v0 is 1 on exit unless an early call returns 0.
void func_0894D9D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x10u), G[20]);
    put(rt, frame.at(0xCu), G[19]);
    put(rt, frame.at(8u), G[18]);
    put(rt, frame.at(4u), G[17]);
    put(rt, frame.at(0u), G[16]);
    put(rt, frame.at(0x1Cu), G[31]);
    put(rt, frame.at(0x18u), G[22]);
    put(rt, frame.at(0x14u), G[21]);

    const u32 self = G[4];
    const u32 a1 = G[5];
    const u32 a2 = G[6];
    const u32 a3 = G[7];
    const u32 t0 = G[8];
    G[2] = word(rt, self + 8u);
    G[2] = static_cast<s32>(a1) < static_cast<s32>(G[2]) ? 1u : 0u;
    if (G[2] == 0u) {
        G[2] = 0u;
        return;
    }
    call_here(rt, ctx, 0x0894CF40u);
    const u32 entry = G[2];
    const u32 count = word(rt, entry + 4u);
    G[2] = 0u;
    if (count == 0u) return;

    G[4] = self;
    G[5] = a1;
    call_here(rt, ctx, 0x0894CFF8u);
    const u32 found = G[2];
    const u32 record = word(rt, found + 8u);
    G[4] = a2;
    call_here(rt, ctx, 0x0894D2C0u);
    const u32 kept = G[2];
    const u32 tag = sext(load8(record + 3u), 8);
    if (kept != tag) {
        G[4] = self;
        if (tag == 4u) {
            G[5] = a1;
            call_here(rt, ctx, 0x08958DF8u);
        } else if (kept == 4u) {
            G[5] = a1;
            call_here(rt, ctx, 0x08958E98u);
        }
        store8(record + 3u, kept);
    }
    G[2] = 1u;
    if (a3 != 0u) {
        G[4] = found;
        G[5] = a3;
        G[6] = t0;
        call_here(rt, ctx, 0x089405ACu);
        G[2] = 1u;
    }
}

// Reads a flag byte from a record and passes it on: the first branch calls 0x089896CC and 0x08A85B1C; the second calls a
// method of the record and then 0x089892EC.
void func_0898B218(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x1Cu), G[31]);
    put(rt, frame.at(0x18u), G[18]);

    const u32 target = G[4];
    const u32 selector = G[7];
    if (G[6] == 0u) {
        const u32 slot = frame.at(4u);
        G[4] = slot;
        call_here(rt, ctx, 0x089896CCu);
        const u32 obj = word(rt, slot);
        if (obj == 0u) {
            G[4] = 0x08CA39F0u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        G[5] = load8(obj + 0x1E9u) != 0u ? 1u : 0u;
        const u32 holder = frame.at(8u);
        G[4] = holder;
        call_here(rt, ctx, 0x08A85B1Cu);
        G[5] = word(rt, holder);
        if (target != holder) {
            G[4] = target;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        G[4] = holder;
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        G[2] = 1u;
        if (G[6] == G[2]) {
            const u32 slot = frame.at(0u);
            G[4] = slot;
            call_here(rt, ctx, 0x089896CCu);
            const u32 obj = word(rt, slot);
            if (obj == 0u) {
                G[4] = 0x08CA39F0u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            const u32 rec = word(rt, selector);
            if (rec == 0u) {
                G[4] = 0x08CA39E8u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            G[2] = word(rt, word(rt, rec) + 0x3Cu);
            G[4] = rec;
            call_here(rt, ctx, G[2]);
            G[5] = G[2] != 0u ? 1u : 0u;
            G[4] = obj;
            call_here(rt, ctx, 0x089892ECu);
            G[4] = slot;
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
}

// Same shape as 0898B218 with other callees: the first branch calls 0x0899DD60, 0x0899D044 and 0x08A85B1C; the second
// calls a method of the record and 0x0899D050.
void func_0899E6A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x1Cu), G[31]);
    put(rt, frame.at(0x18u), G[18]);

    const u32 target = G[4];
    const u32 selector = G[7];
    if (G[6] == 0u) {
        const u32 slot = frame.at(4u);
        G[4] = slot;
        call_here(rt, ctx, 0x0899DD60u);
        const u32 obj = word(rt, slot);
        if (obj == 0u) {
            G[4] = 0x08CA496Cu;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        G[4] = obj;
        call_here(rt, ctx, 0x0899D044u);
        G[5] = G[2];
        const u32 holder = frame.at(0u);
        G[4] = holder;
        call_here(rt, ctx, 0x08A85B1Cu);
        G[5] = word(rt, holder);
        if (target != holder) {
            G[4] = target;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        G[4] = holder;
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        G[2] = 1u;
        if (G[6] == G[2]) {
            const u32 slot = frame.at(4u);
            G[4] = slot;
            call_here(rt, ctx, 0x0899DD60u);
            const u32 buffer = word(rt, slot);
            if (buffer == 0u) {
                G[4] = 0x08CA496Cu;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            const u32 rec = word(rt, selector);
            if (rec == 0u) {
                G[4] = 0x08CA485Cu;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            G[2] = word(rt, word(rt, rec) + 0x3Cu);
            G[4] = rec;
            call_here(rt, ctx, G[2]);
            G[5] = G[2] != 0u ? 1u : 0u;
            G[4] = buffer;
            call_here(rt, ctx, 0x0899D050u);
            G[4] = slot;
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
}

// Calls 0x08A85940 twice on the two inputs, then a chain of three calls on the results and 0x089BF6C0, and frees all.
void func_089BF978(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x20u), G[20]);
    put(rt, frame.at(0x1Cu), G[19]);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x24u), G[31]);
    put(rt, frame.at(0x18u), G[18]);

    const u32 a1 = G[5];
    const u32 a3 = G[7];
    const bool shallow = static_cast<s32>(G[6]) < 2;
    G[6] = shallow ? 1u : 0u;
    if (!shallow) {
        const u32 slot_a = frame.at(4u);
        const u32 slot_b = frame.at(8u);
        const u32 slot_c = frame.at(0u);
        G[4] = slot_a;
        G[5] = a3;
        call_here(rt, ctx, 0x08A85940u);
        G[5] = a3 + 4u;
        G[4] = slot_b;
        call_here(rt, ctx, 0x08A85940u);
        G[4] = slot_c;
        G[5] = a1;
        call_here(rt, ctx, 0x089BEE4Cu);

        const u32 first = word(rt, slot_c);
        G[4] = 0x08CA5EB4u;
        if (first == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        const u32 second = word(rt, slot_a);
        G[4] = 0x08CA5EACu;
        if (second == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        G[4] = second;
        call_here(rt, ctx, 0x08A855E8u);
        const u32 r1 = G[2];
        const u32 third = word(rt, slot_b);
        G[4] = 0x08CA5EACu;
        if (third == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        G[4] = third;
        call_here(rt, ctx, 0x08A855E8u);
        G[6] = G[2];
        G[5] = r1;
        G[4] = first;
        call_here(rt, ctx, 0x089BF6C0u);
        G[4] = slot_c;
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = slot_b;
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = slot_a;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}

// Reads a field of a record (0x1A0, bits 6-7) into an output, or writes those bits back from the callee's result.
void func_08A085B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x1Cu), G[31]);
    put(rt, frame.at(0x18u), G[18]);

    const u32 target = G[4];
    const u32 selector = G[7];
    if (G[6] == 0u) {
        const u32 slot = frame.at(4u);
        G[4] = slot;
        call_here(rt, ctx, 0x08A08228u);
        const u32 obj = word(rt, slot);
        if (obj == 0u) {
            G[4] = 0x08CA90C0u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        G[5] = (word(rt, obj + 0x1A0u) >> 6) & 3u;
        const u32 holder = frame.at(8u);
        G[4] = holder;
        call_here(rt, ctx, 0x08A85B1Cu);
        G[5] = word(rt, holder);
        if (target != holder) {
            G[4] = target;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        G[4] = holder;
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        G[2] = 1u;
        if (G[6] == G[2]) {
            const u32 slot = frame.at(0u);
            G[4] = slot;
            call_here(rt, ctx, 0x08A08228u);
            const u32 obj = word(rt, slot);
            if (obj == 0u) {
                G[4] = 0x08CA90C0u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            const u32 rec = word(rt, selector);
            if (rec == 0u) {
                G[4] = 0x08CA90B8u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            G[2] = word(rt, word(rt, rec) + 0x3Cu);
            G[4] = rec;
            call_here(rt, ctx, G[2]);
            const u32 bits = (word(rt, obj + 0x1A0u) & ~(3u << 6)) | ((G[2] & 3u) << 6);
            put(rt, obj + 0x1A0u, bits);
            G[4] = slot;
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
}

// Copies a three-field record through 0x08A3D8B0, 0x08A3D720 and 0x08B60804 when its size is positive.
void func_08A3E250(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x20u), G[31]);
    put(rt, frame.at(0x1Cu), G[19]);
    put(rt, frame.at(0x10u), G[16]);

    const u32 target = G[4];
    const u32 value = G[5];
    const u32 a2 = G[6];
    const u32 source = G[7];
    if (static_cast<s32>(a2) > 0) {
        const u32 record = word(rt, source);
        if (record == 0u) {
            G[4] = 0x08CAD898u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const u32 vtable = word(rt, record);
        const u32 method = word(rt, vtable + 0xCu);
        G[5] = record;
        G[4] = frame.at(0xCu);
        const u32 out = frame.at(4u);
        call_here(rt, ctx, method);
        G[5] = value;
        G[4] = out;
        call_here(rt, ctx, 0x08A3D8B0u);

        const u32 obj = word(rt, out);
        if (obj == 0u) {
            G[4] = 0x08CAD8CCu;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        G[5] = word(rt, obj + 0x14u);
        G[6] = word(rt, frame.at(0xCu));
        const u32 holder = frame.at(8u);
        G[4] = holder;
        call_here(rt, ctx, 0x08A3D720u);
        G[5] = word(rt, holder);
        if (target != holder) {
            G[4] = target;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        G[4] = holder;
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = out;
        call_here(rt, ctx, 0x08A5B9ECu);

        G[4] = word(rt, frame.at(0xCu));
        G[2] = 0x08D74FD0u;
        const u32 rest = G[4] - 0xCu;
        if (rest != G[2]) {
            G[4] -= 4u;
            G[5] = 0xFFFFFFFFu;
            call_here(rt, ctx, 0x08B60804u);
            if (static_cast<s32>(G[2]) <= 0) {
                G[4] = rest;
                G[5] = frame.at(0u);
                call_here(rt, ctx, 0x08B8542Cu);
            }
        }
    }
}

// Reads the object's child (fields 0x14, 0x10, 0x1C/0x18, 0xC) and calls 0x08A57B54 and 0x08A56824 on it; 0x08C1D1AC first.
void func_08A54958(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x20u), G[20]);
    put(rt, frame.at(0x24u), G[31]);
    put(rt, frame.at(0x1Cu), G[19]);
    put(rt, frame.at(0x18u), G[18]);

    const u32 self = G[4];
    const u32 a1 = G[5];
    const u32 a2 = G[6];
    const u32 a3 = G[7];
    G[4] = self + 0x38u;
    G[5] = a2;
    call_here(rt, ctx, 0x08C1D1ACu);
    const u32 result = G[2];
    if (self + 0x3Cu != result) {
        const u32 base = result + 0x14u;
        const u32 node = word(rt, base);
        if (node == 0u) {
            G[4] = 0x08CAF594u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const u32 extra = word(rt, node + 0x10u);
        const u32 off = word(rt, a1 + 0x1Cu);
        u32 sum = off + extra;
        if (off == 0u) {
            const u32 alt = word(rt, a1 + 0x18u);
            if (alt == 0u) {
                G[4] = 0x08CAF540u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            sum = word(rt, alt + 0xCu) + extra;
        }
        const u32 node2 = word(rt, base);
        G[5] = node2 + 0xCu;
        if (node2 == 0u) {
            G[4] = 0x08CAF594u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        G[6] = a1 + 0x18u;
        G[7] = sum;
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A57B54u);

        const u32 out = word(rt, frame.at(0u));
        if (out == 0u) {
            G[4] = 0x08CAF5E0u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        G[4] = out;
        G[5] = a3;
        call_here(rt, ctx, 0x08A56824u);
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}

// Copies `count` bytes from a buffer returned by a method, forward or backward (flag from a0), into the cell's storage.
void func_08AA71CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0xCu), G[19]);
    put(rt, frame.at(8u), G[18]);
    put(rt, frame.at(4u), G[17]);
    put(rt, frame.at(0x10u), G[31]);
    put(rt, frame.at(0u), G[16]);

    const u32 flag = G[4] & 0xFFu;
    const u32 cell = G[5];
    const u32 a2 = G[6];
    const u32 a3 = G[7];
    const u32 pointer = word(rt, cell);
    G[5] = pointer;
    if (pointer != 0u) {
        G[2] = 0xFFFFFFFFu;
        u32 count = a2;
        if (count == G[2]) {
            G[2] = word(rt, word(rt, pointer) + 0xD8u);
            G[4] = pointer;
            call_here(rt, ctx, G[2]);
            count = G[2];
        }
        if (count != 0u) {
            G[4] = a3;
            G[5] = count;
            G[6] = 0u;
            call_here(rt, ctx, 0x08B86598u);
            u32 base = word(rt, a3);
            u32 extent = word(rt, base - 4u);
            if (static_cast<s32>(extent) < 0) {
                extent = word(rt, base - 0xCu);
            } else {
                G[4] = a3;
                call_here(rt, ctx, 0x08B88FF8u);
                base = word(rt, a3);
                extent = word(rt, base - 0xCu);
            }
            const u32 target_cell = word(rt, cell);
            const u32 span = base + extent;
            const u32 dest = span - count;
            if (target_cell == 0u) {
                G[4] = 0x08CB2F34u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            G[5] = 0u;
            G[2] = word(rt, word(rt, target_cell) + 0xDCu);
            G[4] = target_cell;
            call_here(rt, ctx, G[2]);
            const u32 source = G[2];
            G[7] = source;

            u32 forward = 0u;
            u32 backward = count - 1u;
            do {
                const u32 byte = load8(source + forward);
                const u32 index = flag != 0u ? backward : forward;
                store8(dest + index, byte);
                forward += 1u;
                backward -= 1u;
            } while (count != forward);
            G[2] = source + (count - 1u);
        }
    }
}

// a0 == 1 with a1 == 0xFFFF runs one sequence of calls and tail-jumps to 0x08C3CF3C; a0 == 0 with a1 == 0xFFFF runs the
// other and tail-jumps to 0x08C3C284; any other input returns at once.
enum class Tail550 { None, A, B };

Tail550 tail_08ACA02C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    G[2] = 1u;
    put(rt, frame.at(0u), G[31]);

    const u32 a0 = G[4];
    const u32 a1 = G[5];
    if (a0 == G[2]) {
        G[5] = 0x08CB4958u;
        G[4] = 0x08D00194u;
        G[2] = 0xFFFFu;
        G[6] = 0x40u;
        if (a1 != G[2]) return Tail550::None;
        call_here(rt, ctx, 0x08C3C230u);
        G[4] = 0x08D00178u;
        call_here(rt, ctx, 0x08C3CD4Cu);
        G[4] = 0x08D00150u;
        call_here(rt, ctx, 0x08B28DCCu);
        G[4] = 0x08D00138u;
        G[5] = 0x08CB4978u;
        call_here(rt, ctx, 0x08C1A21Cu);
        G[4] = 0x08D00120u;
        G[5] = 0x08CB4990u;
        call_here(rt, ctx, 0x08C3CF04u);
        G[4] = 0x08D00114u;
        return Tail550::A;
    }
    const bool zero = a0 == 0u;
    G[5] = 0x08D00000u;
    if (!zero) return Tail550::None;
    G[2] = 0xFFFFu;
    G[4] = 0x08D00114u;
    if (a1 != G[2]) return Tail550::None;
    G[2] = 0x08CD6930u;
    put(rt, 0x08D00114u, G[2]);
    call_here(rt, ctx, 0x08B1FD74u);
    G[4] = 0x08D00120u;
    call_here(rt, ctx, 0x08C3CFACu);
    G[4] = 0x08D00138u;
    call_here(rt, ctx, 0x08C1A2D4u);
    G[4] = 0x08D00150u;
    call_here(rt, ctx, 0x08B28DC4u);
    G[4] = 0x08D00178u;
    call_here(rt, ctx, 0x08C3CD7Cu);
    G[4] = 0x08D00194u;
    return Tail550::B;
}

void func_08ACA02C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    switch (tail_08ACA02C(rt, ctx)) {
    case Tail550::A: jump(ctx, 0x08C3CF3Cu); return;
    case Tail550::B: jump(ctx, 0x08C3C284u); return;
    case Tail550::None: return;
    }
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_247
} // namespace gt::game

#define HOT247(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_247::name, gt::ReturnKind::kind)
// HOT247(0x08C26B8Cu, func_08C26B8C, Word);  // no comparable synthetic case yet
// HOT247(0x08C3A0A8u, func_08C3A0A8, Word);  // no comparable synthetic case yet
// HOT247(0x08842604u, func_08842604, Word);  // no comparable synthetic case yet
// HOT247(0x08842704u, func_08842704, Word);  // no comparable synthetic case yet
HOT247(0x08808D54u, func_08808D54, Word);
HOT247(0x08827658u, func_08827658, Word);
// HOT247(0x088DFA68u, func_088DFA68, Word);  // no comparable synthetic case yet
HOT247(0x0894D9D0u, func_0894D9D0, Word);
HOT247(0x0898B218u, func_0898B218, Word);
// HOT247(0x08995794u, func_08995794, Word);  // no comparable synthetic case yet
HOT247(0x0899E6A8u, func_0899E6A8, Word);
HOT247(0x089BF978u, func_089BF978, Word);
HOT247(0x08A085B0u, func_08A085B0, Word);
HOT247(0x08A3E250u, func_08A3E250, Word);
HOT247(0x08A54958u, func_08A54958, Word);
HOT247(0x08AA71CCu, func_08AA71CC, Word);
HOT247(0x08ACA02Cu, func_08ACA02C, Word);
