// Hot batch 189: twenty-four-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_189 {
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
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// Construct copies over [first, last) into `dest` with `construct(dest, source)` (a null destination slot is skipped), `step`
// bytes per element; v0 is the end of the destination.
void construct_range(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 construct, u32 step) {
    u32 source = ctx.gpr[4];
    const u32 last = ctx.gpr[5];
    u32 dest = ctx.gpr[6];
    if (source != last) {
        do {
            const u32 element = source;
            source += step;
            if (dest != 0u) call(rt, ctx, construct, {dest, element});
            dest += step;
        } while (source != last);
    }
    ctx.gpr[2] = dest;
}
// Destroy the elements of [first, last), `step` bytes apart: `finish(word(e + a), word(e + b), &slot)` then release the word at +a.
void destroy_range(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 finish, u32 first_offset, u32 second_offset, u32 step, u32 slot) {
    u32 cursor = ctx.gpr[4];
    const u32 last = ctx.gpr[5];
    while (cursor != last) {
        call(rt, ctx, finish, {word(rt, cursor + first_offset), word(rt, cursor + second_offset), slot});
        const u32 member = word(rt, cursor + first_offset);
        ctx.gpr[2] = member;
        cursor += step;
        if (member != 0u) call(rt, ctx, 0x08B35254u, {member});
    }
}
// Follow `advance` from the object at word(self + member) while bit 12 of its word +0xE0 is set; v0 is where it stopped.
void follow_flagged(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 member, u32 advance) {
    u32 object = word(rt, ctx.gpr[4] + member);
    if (object != 0u) {
        while ((word(rt, object + 0xE0u) & 0x1000u) != 0u) {
            object = call(rt, ctx, advance, {object});
            if (object == 0u) break;
        }
    }
    ctx.gpr[2] = object;
}
// Release a counted shared string: 0x08B60804(rep - 4, -1) leaving it alive when it returns > 0, else 0x08C74884(rep, &slot).
void release_shared(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 slot) {
    const u32 characters = word(rt, ctx.gpr[4]);
    const u32 rep = characters - 0xCu;
    ctx.gpr[2] = 0x08D77498u;
    if (rep != 0x08D77498u) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08C74884u, {rep, slot});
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
u32 signed_half(psprecomp::Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(address))));
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// Calls 0x08B7684C(0x08C7C430, 0x08CE1404) (a registration with two addresses), then reads the word at 0x08C7C42C into v1: a0 is that
// address when the word is set, else its upper half. v0 is 0; no jump is taken.
void func_088040AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    ctx.gpr[4] = 0x08C7C430u;
    ctx.gpr[5] = 0x08CE1404u;
    call_here(rt, ctx, 0x08B7684Cu);
    const u32 flag = word(rt, 0x08C7C42Cu);
    ctx.gpr[4] = high_half(0x08C7C42Cu);
    ctx.gpr[3] = flag;
    ctx.gpr[2] = 0u;
    ctx.gpr[25] = 0u;
    if (flag != 0u) ctx.gpr[4] = 0x08C7C42Cu;
}
// Keeps f12 and the three arguments across two calls: 0x08B344E0 with them as given, then 0x08869BB4(f12, word(a1), word(a2), a0 = object + 0x30);
// tail-calls 0x08B3457C with a0 = object.
void func_0880BAD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; G[18] = G[6]; G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x08B344E0u); ctx.fpr[12] = ctx.fpr[20]; G[5] = word(rt, G[17]); G[6] = word(rt, G[18]); G[4] = G[16] + 0x30u; call_here(rt, ctx, 0x08869BB4u); G[4] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; ctx.fpr[20] = f20; jump(ctx, 0x08B3457Cu); }
// Calls 0x08A5BC20(0x1C, 4) for the object, then 0x0881A5B4(that, a1) into s0, then 0x08A76AB4(object, &slot) with the slot holding s0.
void func_0881A664(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = 0x1Cu; G[17] = G[5]; G[5] = 4u; call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[5] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x0881A5B4u); G[4] = G[18]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A76AB4u); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Same as func_0881A664 with 0x08844478 as the middle call.
void func_08844530(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = 0x1Cu; G[17] = G[5]; G[5] = 4u; call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[5] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x08844478u); G[4] = G[18]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A76AB4u); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Same as func_0881A664 with 0x088455D4 as the middle call.
void func_08845694(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = 0x1Cu; G[17] = G[5]; G[5] = 4u; call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[5] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x088455D4u); G[4] = G[18]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A76AB4u); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Advances the cursor word(a0 + 0x18) by 8: when it is not a1 (the slot), calls 0x08A5BAD8(cursor, word(slot)); calls 0x088294D0(a0) for
// v0; then tail-calls 0x0885EFE0(v0, word(slot) ? word(slot) + 0x14 : 0) with v1 = word(slot).
void func_088294D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {16u, 0x0u}, {17u, 0x4u}});
        const u32 object = ctx.gpr[4];
        const u32 slot = ctx.gpr[5];
        ctx.gpr[17] = object;
        ctx.gpr[16] = slot;
        const u32 cursor = word(rt, object + 0x18u) + 0x8u;
        ctx.gpr[4] = cursor;
        if (cursor != slot) {
            ctx.gpr[5] = word(rt, slot);
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x088294D0u);
        const u32 node = ctx.gpr[2];
        const u32 value = word(rt, slot);
        ctx.gpr[3] = value;
        ctx.gpr[4] = node;
        ctx.gpr[5] = value != 0u ? value + 0x14u : 0u;
    }
    jump(ctx, 0x0885EFE0u);
}
// Same as func_088294D8 with the cursor advanced by 0xC, the tail call 0x0885EFEC and the offset 0x18 for the non-zero slot.
void func_08829538(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {16u, 0x0u}, {17u, 0x4u}});
        const u32 object = ctx.gpr[4];
        const u32 slot = ctx.gpr[5];
        ctx.gpr[17] = object;
        ctx.gpr[16] = slot;
        const u32 cursor = word(rt, object + 0x18u) + 0xCu;
        ctx.gpr[4] = cursor;
        if (cursor != slot) {
            ctx.gpr[5] = word(rt, slot);
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x088294D0u);
        const u32 node = ctx.gpr[2];
        const u32 value = word(rt, slot);
        ctx.gpr[3] = value;
        ctx.gpr[4] = node;
        ctx.gpr[5] = value != 0u ? value + 0x18u : 0u;
    }
    jump(ctx, 0x0885EFECu);
}
// Looks up 0x08C9A2F8 through 0x088297A8 into a slot; when it is empty calls 0x08A5BB7C, then calls 0x088294D0 on the slot's value,
// 0x08A5B9EC(slot), 0x0885EDF8(node) and returns 0x088E0C50(that) (v0).
void func_08829D98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x088297A8u); G[4] = 0x08C9A2F8u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885EDF8u); G[4] = G[2]; call_here(rt, ctx, 0x088E0C50u); } G[16] = s0; }
// Same as func_08829D98 with 0x0885EE70 and 0x08891574 as the last two calls.
void func_08829DF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x088297A8u); G[4] = 0x08C9A2F8u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885EE70u); G[4] = G[2]; call_here(rt, ctx, 0x08891574u); } G[16] = s0; }
// Same as func_08829D98 with 0x0885E710 and 0x08917E90 as the last two calls.
void func_0882A278(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x088297A8u); G[4] = 0x08C9A2F8u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885E710u); G[4] = G[2]; call_here(rt, ctx, 0x08917E90u); } G[16] = s0; }
// Leaf table lookup: record = word(a0) + a1 * 80 + 0x4120 (v1). When its byte +0x18 is zero, the result is +0x2C of the record at
// word(word(a0 + 0x3F50)) + sext(half +0x1E) * 392 (or its +0x1C when that is -1), and v1 is that record; otherwise the result is -1.
void func_0885E5BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 table = word(rt, ctx.gpr[4]);
    const u32 entry = table + ctx.gpr[5] * 80u + 0x4120u;
    ctx.gpr[3] = entry;
    u32 result = 0xFFFFFFFFu;
    if (load8(entry + 0x18u) == 0u) {
        const u32 index = sext(load16(entry + 0x1Eu), 16u);
        const u32 records = word(rt, table + 0x3F50u);
        const u32 record = word(rt, records) + index * 392u;
        ctx.gpr[3] = record;
        result = word(rt, record + 0x2Cu);
        if (result == 0xFFFFFFFFu) result = word(rt, record + 0x1Cu);
    }
    ctx.gpr[2] = result;
}
// Sets the vtable 0x08CC1020 at the object; when the member at +0x74 is set, calls its vtable[0] with it and word(object + 0x70), then
// clears the member and the +0x70 slot. Tail-calls 0x0886A858 with a0 = object.
void func_0887E430(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {16u, 0x0u}, {17u, 0x4u}});
        const u32 object = ctx.gpr[4];
        const u32 member = object + 0x70u;
        ctx.gpr[16] = object;
        ctx.gpr[17] = member;
        put(rt, object, 0x08CC1020u);
        const u32 handle = word(rt, member + 4u);
        ctx.gpr[3] = handle;
        if (handle != 0u) {
            const u32 vtable = word(rt, handle);
            ctx.gpr[3] = vtable;
            ctx.gpr[4] = handle;
            ctx.gpr[5] = word(rt, object + 0x70u);
            call_here(rt, ctx, word(rt, vtable));
            put(rt, member + 4u, 0u);
            put(rt, object + 0x70u, 0u);
        }
        ctx.gpr[4] = object;
    }
    jump(ctx, 0x0886A858u);
}
// Same as func_0887E430 with the vtable 0x08CC0FE8.
void func_0887E630(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {16u, 0x0u}, {17u, 0x4u}});
        const u32 object = ctx.gpr[4];
        const u32 member = object + 0x70u;
        ctx.gpr[16] = object;
        ctx.gpr[17] = member;
        put(rt, object, 0x08CC0FE8u);
        const u32 handle = word(rt, member + 4u);
        ctx.gpr[3] = handle;
        if (handle != 0u) {
            const u32 vtable = word(rt, handle);
            ctx.gpr[3] = vtable;
            ctx.gpr[4] = handle;
            ctx.gpr[5] = word(rt, object + 0x70u);
            call_here(rt, ctx, word(rt, vtable));
            put(rt, member + 4u, 0u);
            put(rt, object + 0x70u, 0u);
        }
        ctx.gpr[4] = object;
    }
    jump(ctx, 0x0886A858u);
}
// Same as func_0887E430 with the vtable 0x08CC1058.
void func_0887E690(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {16u, 0x0u}, {17u, 0x4u}});
        const u32 object = ctx.gpr[4];
        const u32 member = object + 0x70u;
        ctx.gpr[16] = object;
        ctx.gpr[17] = member;
        put(rt, object, 0x08CC1058u);
        const u32 handle = word(rt, member + 4u);
        ctx.gpr[3] = handle;
        if (handle != 0u) {
            const u32 vtable = word(rt, handle);
            ctx.gpr[3] = vtable;
            ctx.gpr[4] = handle;
            ctx.gpr[5] = word(rt, object + 0x70u);
            call_here(rt, ctx, word(rt, vtable));
            put(rt, member + 4u, 0u);
            put(rt, object + 0x70u, 0u);
        }
        ctx.gpr[4] = object;
    }
    jump(ctx, 0x0886A858u);
}
// Same as func_0887E430 with the vtable 0x08CC1090.
void func_0887E7C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {16u, 0x0u}, {17u, 0x4u}});
        const u32 object = ctx.gpr[4];
        const u32 member = object + 0x70u;
        ctx.gpr[16] = object;
        ctx.gpr[17] = member;
        put(rt, object, 0x08CC1090u);
        const u32 handle = word(rt, member + 4u);
        ctx.gpr[3] = handle;
        if (handle != 0u) {
            const u32 vtable = word(rt, handle);
            ctx.gpr[3] = vtable;
            ctx.gpr[4] = handle;
            ctx.gpr[5] = word(rt, object + 0x70u);
            call_here(rt, ctx, word(rt, vtable));
            put(rt, member + 4u, 0u);
            put(rt, object + 0x70u, 0u);
        }
        ctx.gpr[4] = object;
    }
    jump(ctx, 0x0886A858u);
}
// Bitmap at a0 + 0x198, word a1 >> 5, bit a1 & 31: clears the bit when a2 & 0xFF is 0; otherwise sets it when a1 is in [0, 0x400)
// and does nothing for other indices. v0 is the bit mask, or the word written; v1 is the word address, or the bit when set.
void func_08884DF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 1u << (G[5] & 31u); G[3] = sra(G[5], 5u) << 2; G[7] = ~G[2]; G[6] &= 0xFFu; G[2] = G[4] + 0x198u; G[3] += G[2]; if (G[6] == 0u) { G[2] = word(rt, G[3]); G[2] &= G[7]; put(rt, G[3], G[2]); return; } if (static_cast<std::int32_t>(G[5]) < 0) return; G[6] = static_cast<std::int32_t>(G[5]) < 0x400 ? 1u : 0u; G[4] = G[3]; G[3] = 1u << (G[5] & 31u); if (G[6] == 0u) return; G[2] = word(rt, G[4]); G[2] |= G[3]; put(rt, G[4], G[2]); }
void func_08884E54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool second = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {16u, 0x0u}, {17u, 0x4u}});
        const u32 object = ctx.gpr[4];
        const u32 index = ctx.gpr[5];
        ctx.gpr[16] = object;
        ctx.gpr[17] = index;
        ctx.gpr[5] = 0u;
        if (static_cast<s32>(index) < 0) {
            ctx.gpr[5] = 1u;
        } else {
            call_here(rt, ctx, 0x08884DA0u);
            ctx.gpr[4] = object;
            ctx.gpr[5] = index;
            ctx.gpr[6] = 1u;
            second = true;
        }
    }
    jump(ctx, second ? 0x08884DF4u : 0x08884DA0u);
}
void func_0888BA60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0xB0u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0xACu}, {16u, 0xA0u}, {17u, 0xA4u}, {18u, 0xA8u}});
    const u32 object = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    ctx.gpr[16] = object;
    ctx.gpr[17] = second;
    ctx.gpr[18] = first;
    ctx.gpr[5] = 1u;
    ctx.gpr[4] = word(rt, object + 4u);
    call_here(rt, ctx, 0x088D7744u);
    ctx.gpr[4] = word(rt, object + 0x18u);
    ctx.gpr[5] = frame.at(0u);
    ctx.gpr[2] = 0x15u;
    put(rt, frame.at(8u), first);
    put(rt, frame.at(0xCu), second);
    put(rt, frame.at(0u), 0x15u);
    call_here(rt, ctx, 0x088936A4u);
}
void func_0889095C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {16u, 0x0u}, {17u, 0x4u}});
    const u32 object = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    ctx.gpr[16] = object;
    ctx.gpr[17] = index;
    call_here(rt, ctx, 0x0888F548u);
    const u32 record = ctx.gpr[2];
    ctx.gpr[3] = record;
    const u32 entry = __builtin_bswap32(word(rt, record + 0xDCu));
    u32 base = 0u;
    if (__builtin_bswap32(word(rt, record + 4u)) != 0u) base = entry;
    else base = word(rt, object) + entry;
    ctx.gpr[3] = base;
    ctx.gpr[2] = (index << 5) + base;
}
void func_08890AC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {16u, 0x0u}, {17u, 0x4u}});
    const u32 object = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    ctx.gpr[16] = object;
    ctx.gpr[17] = index;
    call_here(rt, ctx, 0x0888F548u);
    const u32 record = ctx.gpr[2];
    ctx.gpr[3] = record;
    const u32 entry = __builtin_bswap32(word(rt, record + 0xECu));
    u32 base = 0u;
    if (__builtin_bswap32(word(rt, record + 4u)) != 0u) base = entry;
    else base = word(rt, object) + entry;
    ctx.gpr[3] = base;
    ctx.gpr[2] = (index << 5) + base;
}
// 0x08890B44 (a0 = a record, a1 = an index; v0 =): the element at index << 4 past a base. The base comes from the record that
// 0x0888F548(a0) returns: byte-swapped word +0xF4 alone when its byte-swapped word +4 is set, else that plus word(a0).
void func_08890B44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    ctx.gpr[16] = self;
    ctx.gpr[17] = index;
    call_here(rt, ctx, 0x0888F548u);
    const u32 record = ctx.gpr[2];
    const bool flagged = __builtin_bswap32(word(rt, record + 4u)) != 0u;
    const u32 table = __builtin_bswap32(word(rt, record + 0xF4u));
    const u32 base = flagged ? table : table + word(rt, self);
    ctx.gpr[3] = base;
    ctx.gpr[2] = (index << 4) + base;
}
// 0x08893DD0 (a0 = a record, a1 = an output word; v0 =): stores word(word(a0) + 4) at a1, calls 0x08B79A88(a1 + 4,
// word(record + 8), word(record + 4) << 5) and returns (a1 + 4) + (word(word(a0) + 4) << 5), the record read again after the call.
// A bit index: a negative one tail-calls 0x08884DA0 with a1 = 1; otherwise calls 0x08884DA0(a0, 0) and tail-calls 0x08884DF4(a0, index, 1).
// Builds the 3-word record {0x15, a1, a2} at sp and calls 0x088936A4(word(a0 + 0x18), record) after 0x088D7744(word(a0 + 4), 1).
// Record r = 0x0888F548(a0, a1); v0 = (a1 << 5) + base, where base = word(a0) + bswap(word(r + 0xDC)) when bswap(word(r + 4)) is 0,
// else bswap(word(r + 0xDC)). v1 is base.
// Same as func_0889095C with the offset 0xEC.
void func_08893DD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5] + 4u; G[16] = G[4]; G[2] = word(rt, G[4]); G[4] = G[17]; G[3] = word(rt, G[2] + 4u); put(rt, G[5], G[3]); G[2] = word(rt, G[16]); G[6] = word(rt, G[2] + 4u); G[5] = word(rt, G[2] + 8u); G[6] <<= 5; call_here(rt, ctx, 0x08B79A88u); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 4u) << 5; G[2] = G[17] + G[2]; } G[16] = s0; G[17] = s1; }
// 0x08893E30 (a0 = a record, a1 = a pointer to a word; v0 =): stores the word at a1 into word(a0) + 4, calls 0x08B79A88(word(record + 8),
// a1 + 4, word(record + 4) << 5) with record = word(a0), and returns (a1 + 4) + (word(word(a0) + 4) << 5).
void func_08893E30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5] + 4u; G[4] = word(rt, G[5]); G[3] = word(rt, G[17]); G[5] = G[16]; put(rt, G[3] + 4u, G[4]); G[2] = word(rt, G[17]); G[6] = word(rt, G[2] + 4u); G[4] = word(rt, G[2] + 8u); G[6] <<= 5; call_here(rt, ctx, 0x08B79A88u); G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 4u) << 5; G[2] = G[16] + G[2]; } G[16] = s0; G[17] = s1; }
// 0x088A5F00 (a0 = ?, a1 = a second operand; v0 =): 0x088A5EE0 is called on a0 and then on a1; v0 is 1 when the two returned
// word pairs (v0, v1) are equal, else 0.
void func_088A5F00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {18u, 0x4u}, {19u, 0x8u}});
    ctx.gpr[16] = ctx.gpr[5];
    call_here(rt, ctx, 0x088A5EE0u);
    ctx.gpr[4] = ctx.gpr[16];
    ctx.gpr[18] = ctx.gpr[2];
    ctx.gpr[19] = ctx.gpr[3];
    call_here(rt, ctx, 0x088A5EE0u);
    const u32 differs = (ctx.gpr[2] != ctx.gpr[18] || ctx.gpr[3] != ctx.gpr[19]) ? 1u : 0u;
    ctx.gpr[4] = differs;
    ctx.gpr[2] = (differs ^ 1u) & 1u;
}
// 0x088BBCF8 (a0 = an object, a1 = a pointer to a float or 0; f0 =): f0 is 0.0 unless 0x088BBC40(a0) returns non-zero; then, when a1 is set,
// 0x088BBC70(a0, 1) gives a record whose float at +0x14 is stored to a1, and f0 is the float at word(a0 + 0x24) + 0x1C.
void func_088BBCF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[4] = G[5]; G[17] = G[6]; G[16] = G[5]; call_here(rt, ctx, 0x088BBC40u); ctx.fpr[0] = 0.0f; if (G[2] != 0u) { G[4] = G[16]; G[5] = 1u; if (G[17] != 0u) { call_here(rt, ctx, 0x088BBC70u); ctx.fpr[0] = float_at(rt, G[2] + 0x14u); put_float(rt, G[17], ctx.fpr[0]); } G[2] = word(rt, G[16] + 0x24u); ctx.fpr[0] = float_at(rt, G[2] + 0x1Cu); } } G[16] = s0; G[17] = s1; }
// 0x088BBD58 (a0 = an object, a1 = a pointer to a float or 0; f0 =): f0 is 0.0 unless 0x088BBC40(a0) returns non-zero; then, when a1 is set,
// 0x088BBC70(a0, 1) gives a record whose float at +0x14 is stored to a1, and f0 is the float at word(a0 + 0x24) + 0x18.
void func_088BBD58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[4] = G[5]; G[17] = G[6]; G[16] = G[5]; call_here(rt, ctx, 0x088BBC40u); ctx.fpr[0] = 0.0f; if (G[2] != 0u) { G[4] = G[16]; G[5] = 0u; if (G[17] != 0u) { call_here(rt, ctx, 0x088BBC70u); ctx.fpr[0] = float_at(rt, G[2] + 0x14u); put_float(rt, G[17], ctx.fpr[0]); } G[2] = word(rt, G[16] + 0x24u); ctx.fpr[0] = float_at(rt, G[2] + 0x18u); } } G[16] = s0; G[17] = s1; }
// 0x088CF108 (a0 = an object with a pointer at +0 and an index at +0x10; v0 =): 0x088DA788(word(a0), word(a0 + 0x10)) gives a record.
// v0 is 1 when that record's words +0x14 and +0x18 are equal and its float at +0xC minus its float at +0 does not exceed 20.0f, else 0.
void func_088CF108(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call_set(rt, ctx, 0x088DA788u, {word(rt, ctx.gpr[4]), word(rt, ctx.gpr[4] + 0x10u)});
    ctx.gpr[4] = object;
    ctx.gpr[3] = word(rt, object + 0x14u);
    ctx.gpr[2] = word(rt, object + 0x18u);
    u32 result = 1u;
    if (ctx.gpr[3] != ctx.gpr[2]) {
        result = 0u;
    } else {
        ctx.fpr[2] = float_at(rt, object);
        ctx.fpr[1] = float_at(rt, object + 0xCu);
        ctx.fpr[0] = std::bit_cast<float>(0x41A00000u);
        ctx.fpr[1] = ctx.fpr[1] - ctx.fpr[2];
        if (ctx.fpr[0] < ctx.fpr[1]) result = 0u;
    }
    ctx.gpr[5] = result;
    ctx.gpr[2] = result;
}
// 0x088D0F38: descends a2's +0x14C object to its +0x40 object and calls that object's vtable entry at +0x1C; the
// result's own vtable entry at +0x28 is called and its result returned, 0 when either object or that result is null.
void func_088D0F38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    u32 result = 0u;
    const u32 owner = word(rt, ctx.gpr[6] + 0x14Cu);
    if (owner != 0u) {
        const u32 object = word(rt, owner + 0x40u);
        if (object != 0u) {
            const u32 inner = call_set(rt, ctx, word(rt, word(rt, object) + 0x1Cu), {object});
            if (inner != 0u) result = call_set(rt, ctx, word(rt, word(rt, inner) + 0x28u), {inner});
        }
    }
    ctx.gpr[2] = result;
}
// 0x088D60B4 (a0 = a pointer to an object; v0 =): calls 0x0892FFE0(byte-swapped word +0x2C, byte-swapped word +0x28, 0x08CE9BE8, 0x40);
// v0 is 0x08CE9BE8 unless that call returns 0, then 0.
void func_088D60B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
    const u32 object = word(rt, ctx.gpr[4]);
    ctx.gpr[16] = 0x08CE9BE8u;
    const u32 result = call_set(rt, ctx, 0x0892FFE0u, {__builtin_bswap32(word(rt, object + 0x2Cu)), __builtin_bswap32(word(rt, object + 0x28u)), 0x08CE9BE8u, 0x40u});
    if (result == 0u) ctx.gpr[16] = 0u;
    ctx.gpr[2] = ctx.gpr[16];
}
// 0x088DA9E0 (a0 = an object, a1 = an index; v0 =): 0x088D9F80(a0, a1) first; when it returns non-zero, v0 is the signed maximum of -1 and
// word(word(a0 + 0xC0) + index * 760 + 0x1FC), else -1.
void func_088DA9E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    ctx.gpr[17] = self;
    ctx.gpr[16] = index;
    call_here(rt, ctx, 0x088D9F80u);
    const u32 offset = ((index << 7) - (index << 5) - index) << 3;
    ctx.gpr[4] = offset;
    u32 best = 0xFFFFFFFFu;
    if (ctx.gpr[2] != 0u) {
        const u32 entry = word(rt, self + 0xC0u) + offset;
        ctx.gpr[4] = word(rt, entry + 0x1FCu);
        best = static_cast<s32>(ctx.gpr[4]) > static_cast<s32>(best) ? ctx.gpr[4] : best;
    }
    ctx.gpr[3] = best;
    ctx.gpr[2] = best;
}
void func_088DE874(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x088D9E58u); if (G[2] == 0u) { G[2] = load8(G[16] + 0x20u); G[4] = G[16]; if (G[2] != 0u) { call_here(rt, ctx, 0x088DC48Cu); G[4] = G[16]; call_here(rt, ctx, 0x088D9E58u); } } else { G[2] = load8(G[16] + 0x21u); G[4] = G[16]; if (G[2] != 0u) call_here(rt, ctx, 0x088DE740u); } } G[16] = s0; }
// 0x088E4754 (a0 = a pointer to an object, a1 = an index; v0 =): 0x08B344E0(word(a0) + 0x1C8) first; then the signed byte at
// cell + 0x460 (cell = a1 + word(a0)) is read and zeroed, 0x08B3457C(word(a0) + 0x1C8) is called, and v0 is that byte.
void func_088E4754(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; G[4] = word(rt, G[4]) + 0x1C8u; call_here(rt, ctx, 0x08B344E0u); G[2] = word(rt, G[17]); G[16] += G[2]; G[18] = sext(load8(G[16] + 0x460u), 8u); store8(G[16] + 0x460u, 0u); G[4] = word(rt, G[17]) + 0x1C8u; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x088E4AA8 (a0 = a pointer to an object; v0 =): calls the object's vtable entry +0x38 with the object; when that returns non-zero,
// v0 is 1 when the object's bytes +0x525 and +0x526 are both non-zero, else 0.
void func_088E4AA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    const u32 object = word(rt, self);
    ctx.gpr[4] = object;
    call_here(rt, ctx, word(rt, word(rt, object) + 0x38u));
    u32 result = 0u;
    if (ctx.gpr[2] != 0u) {
        const u32 current = word(rt, self);
        ctx.gpr[4] = current;
        result = 1u;
        if (load8(current + 0x525u) == 0u) {
            result = 0u;
        } else if (load8(current + 0x526u) == 0u) {
            result = 0u;
        }
    }
    ctx.gpr[3] = result;
    ctx.gpr[2] = result;
}
// 0x088EB3B0 (a0 = an object; v0 =): calls the vtable entry +0xBC of the component at +0x538 with that component; when the call returns
// non-zero, v0 is 1 when the word at +0x558 is not -1 and the word at +0x530 is 6, else 0.
void func_088EB3B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    const u32 component = word(rt, self + 0x538u);
    ctx.gpr[4] = component;
    call_here(rt, ctx, word(rt, word(rt, component) + 0xBCu));
    u32 result = 0u;
    if (ctx.gpr[2] != 0u) {
        ctx.gpr[3] = word(rt, self + 0x558u);
        if (ctx.gpr[3] != 0xFFFFFFFFu) {
            result = 1u;
            ctx.gpr[3] = word(rt, self + 0x530u);
            if (ctx.gpr[3] != 6u) result = 0u;
        }
    }
    ctx.gpr[4] = result;
    ctx.gpr[2] = result;
}
// 0x088EB754 (a0 = an object, a1 = an index; -1 asks the component at +0x538 through its vtable entry +0x90): v0 is
// word(a0 + 0x5A8 + 4 * index), or 0 when the component answers -1.
void func_088EB754(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    ctx.gpr[16] = self;
    ctx.gpr[17] = 0xFFFFFFFFu;
    u32 slot = index;
    if (index == 0xFFFFFFFFu) {
        const u32 component = word(rt, self + 0x538u);
        ctx.gpr[4] = component;
        call_here(rt, ctx, word(rt, word(rt, component) + 0x90u));
        slot = ctx.gpr[2];
        ctx.gpr[4] = 0u;
    }
    u32 result = 0u;
    if (slot != 0xFFFFFFFFu) result = word(rt, (slot << 2) + self + 0x5A8u);
    ctx.gpr[4] = result;
    ctx.gpr[2] = result;
}
// 0x088ECC74 (a0 = an object, a2 and a3 = two words): stores a2 and a3 in the frame at sp+0 and sp+4, copies the 4 bytes at
// object + 0x4AC to sp+8, then calls the component's (object + 0x538) vtable entry +0xF4 with (component, 0, -1, 0xC, sp, 0x10).
void func_088ECC74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), ctx.gpr[6]);
    put(rt, frame.at(4u), ctx.gpr[7]);
    const u32 self = ctx.gpr[4];
    u32 cursor = frame.at(8u);
    const u32 end = frame.at(0xCu);
    u32 source = self + 0x4ACu;
    do {
        store8(cursor, load8(source));
        ++cursor;
        ++source;
    } while (cursor != end);
    const u32 component = word(rt, self + 0x538u);
    ctx.gpr[4] = component;
    ctx.gpr[3] = word(rt, component);
    call_set(rt, ctx, word(rt, ctx.gpr[3] + 0xF4u), {component, 0u, 0xFFFFFFFFu, 0xCu, static_cast<u32>(frame.at(0u)), 0x10u});
}
// 0x088EE660 (a0 = an object; v0 =): calls 0x08B0979C(object), then 0x08B09818 on its result. When that is non-zero, 0x088EEEB8(word(object + 0x118))
// and 0x088EE1EC(object) run and v0 is 6; otherwise the object's vtable entry +0x10 is called with the object and v0 is 0.
void func_088EE660(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    call_here(rt, ctx, 0x08B0979Cu);
    ctx.gpr[4] = ctx.gpr[2];
    call_here(rt, ctx, 0x08B09818u);
    ctx.gpr[4] = self;
    if (ctx.gpr[2] != 0u) {
        ctx.gpr[4] = word(rt, self + 0x118u);
        call_here(rt, ctx, 0x088EEEB8u);
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x088EE1ECu);
        ctx.gpr[2] = 6u;
    } else {
        ctx.gpr[2] = word(rt, self);
        ctx.gpr[3] = word(rt, ctx.gpr[2] + 0x10u);
        call_here(rt, ctx, ctx.gpr[3]);
        ctx.gpr[2] = 0u;
    }
}
// 0x088EF210 (a0 = an object; no result): calls 0x08B083E4(object), sets the object's word +0 to 0x08CC3A38, clears its word +0x38 and
// byte +0x280, fills 0x120 bytes at +0x40 and at +0x160 with 0 through 0x08B36018, and sets byte +0x40 to -1.
void func_088EF210(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    call_here(rt, ctx, 0x08B083E4u);
    put(rt, self, 0x08CC3A38u);
    put(rt, self + 0x38u, 0u);
    store8(self + 0x280u, 0u);
    call_set(rt, ctx, 0x08B36018u, {self + 0x40u, 0u, 0x120u});
    call_set(rt, ctx, 0x08B36018u, {self + 0x160u, 0u, 0x120u});
    ctx.gpr[3] = 0xFFFFFFFFu;
    store8(self + 0x40u, ctx.gpr[3]);
}
// 0x088F2D38 (a0 = a list header: the signed half at +8 is the first index, word +4 the records (0x40 bytes each); v0 =): walks the
// chain from the first index, following each record's link (word +0 shifted left 19 and arithmetic right 19) while it is not negative.
// v0 is the index whose product of the floats at +0xC and +0x10 is the least below 10000000.0f (0 when none).
void func_088F2D38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = sext(load16(G[4] + 8u), 16u); G[6] = 0u; if (static_cast<std::int32_t>(G[5]) >= 0) { G[4] = word(rt, G[4] + 4u); G[1] = 0x4B189680u; ctx.fpr[2] = std::bit_cast<float>(G[1]); do { G[2] = G[4] + (G[5] << 6); ctx.fpr[1] = float_at(rt, G[2] + 0x10u); ctx.fpr[0] = float_at(rt, G[2] + 0xCu); G[3] = word(rt, G[2]); ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[1]); G[3] = sra(G[3] << 19, 19u); if (ctx.fpr[0] < ctx.fpr[2]) { ctx.fpr[2] = ctx.fpr[0]; G[6] = G[5]; } G[5] = G[3]; } while (static_cast<std::int32_t>(G[3]) >= 0); } G[2] = G[6]; }
// 0x088F32A4 (a0 = an object whose word +0x1AC is a matrix m; a1 = an output; a2 = a vector v): out = v * t with
// t = -m[3] / (v . m[0..2]), the three floats of out written to a1.
void func_088F32A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 matrix = word(rt, ctx.gpr[4] + 0x1ACu);
    ctx.gpr[2] = matrix;
    const u32 out = ctx.gpr[5];
    const u32 vector = ctx.gpr[6];
    const float vx = float_at(rt, vector);
    const float vy = float_at(rt, vector + 4u);
    const float vz = float_at(rt, vector + 8u);
    const float m0 = float_at(rt, matrix);
    const float m1 = float_at(rt, matrix + 4u);
    const float m2 = float_at(rt, matrix + 8u);
    const float m3 = float_at(rt, matrix + 0xCu);
    const float sum = psp_mul(vx, m0) + psp_mul(vy, m1) + psp_mul(vz, m2);
    const float t = -m3 / sum;
    put_float(rt, out, psp_mul(vx, t));
    const float oy = psp_mul(t, float_at(rt, vector + 4u));
    put_float(rt, out + 4u, oy);
    const float oz = psp_mul(t, float_at(rt, vector + 8u));
    put_float(rt, out + 8u, oz);
    ctx.fpr[0] = oy;
    ctx.fpr[1] = oz;
}
// 0x088F66F8 (a0 = a 3-float vector p, a1 = a 3-float vector q, written in place): q = 2 (p . q) p - q, a reflection of q about p.
void func_088F66F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 a = ctx.gpr[4];
    const u32 b = ctx.gpr[5];
    const float a0 = float_at(rt, a);
    const float a1 = float_at(rt, a + 4u);
    const float b0 = float_at(rt, b);
    const float b1 = float_at(rt, b + 4u);
    const float a2 = float_at(rt, a + 8u);
    const float b2 = float_at(rt, b + 8u);
    const float dot = psp_mul(b0, a0) + psp_mul(b1, a1) + psp_mul(b2, a2);
    const float twice = dot + dot;
    const float o0 = psp_mul(a0, twice) - b0;
    put_float(rt, b, o0);
    const float o1 = psp_mul(twice, float_at(rt, a + 4u)) - b1;
    put_float(rt, b + 4u, o1);
    const float o2 = psp_mul(twice, float_at(rt, a + 8u)) - b2;
    put_float(rt, b + 8u, o2);
    ctx.fpr[0] = o1;
    ctx.fpr[1] = o2;
}
void func_088FFFF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    const u32 object = ctx.gpr[4];
    const u32 record = ctx.gpr[5];
    put(rt, frame.at(4u), word(rt, record + 4u));
    call_set(rt, ctx, 0x08BD2A80u, {object, frame.at(4u)});
    put(rt, frame.at(0u), word(rt, record + 8u));
    call_set(rt, ctx, 0x08BD2A58u, {object + 0x10u, frame.at(0u)});
    ctx.gpr[2] = sext(load16(record), 16u);
    store16(object + 0x1Cu, ctx.gpr[2]);
    ctx.gpr[3] = load16(record + 2u);
    store16(object + 0x1Eu, ctx.gpr[3]);
}
// 0x088FFFF8 (a0 = the object, a1 = a record: words at +4 and +8, halfwords at 0 and 2): the two words go through 0x08BD2A80 and
// 0x08BD2A58 (the second on the object's +0x10); then the record's halfwords are stored at the object's +0x1C and +0x1E.
// 0x08905F54 (a0 = a block of four pointers at +4, +8, +0xC, +0x10 and a fifth at +0x14, a1 = the argument): 0x08905F30 on each
// of the first four with the argument; a tail call to 0x08905F30 on the fifth.
void func_08905F54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; G[4] = word(rt, G[4] + 4u); call_here(rt, ctx, 0x08905F30u); G[4] = word(rt, G[16] + 8u); G[5] = G[17]; call_here(rt, ctx, 0x08905F30u); G[4] = word(rt, G[16] + 0xCu); G[5] = G[17]; call_here(rt, ctx, 0x08905F30u); G[4] = word(rt, G[16] + 0x10u); G[5] = G[17]; call_here(rt, ctx, 0x08905F30u); G[4] = word(rt, G[16] + 0x14u); G[5] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08905F30u); }
// 0x08905FD8: the same as 0x08905F54 with 0x08905FB4 in place of 0x08905F30 (four calls, then the tail call on the fifth pointer).
void func_08905FD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 block = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        for (u32 offset = 4u; offset <= 0x10u; offset += 4u) call_set(rt, ctx, 0x08905FB4u, {word(rt, block + offset), argument});
    }
    ctx.gpr[4] = word(rt, block + 0x14u);
    ctx.gpr[5] = argument;
    jump(ctx, 0x08905FB4u);
}
// 0x08916408 (a0 = the object, a1 = a vector of three floats): 0x08B344E0 on the object's +0x38 with the vector; the vector's
// x goes to +0x1C, its y and z to the object's +0x24 and +0x20 (as the asm stores them); then a tail call to 0x08B3457C on +0x38.
void func_08916408(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 vector = ctx.gpr[5];
    const u32 member = object + 0x38u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        call_set(rt, ctx, 0x08B344E0u, {member, vector});
        ctx.gpr[2] = object + 0x1Cu;
        ctx.fpr[0] = float_at(rt, vector);
        ctx.fpr[2] = float_at(rt, vector + 4u);
        ctx.fpr[1] = float_at(rt, vector + 8u);
        put_float(rt, object + 0x1Cu, ctx.fpr[0]);
        ctx.gpr[4] = member;
        put_float(rt, ctx.gpr[2] + 8u, ctx.fpr[1]);
        put_float(rt, ctx.gpr[2] + 4u, ctx.fpr[2]);
    }
    jump(ctx, 0x08B3457Cu);
}
// 0x089200F4 (a0 = the owner, a1 = a kind code): the owner's member at +0x244 is an object, or 0 (result 0). Kinds 0x1A-0x1D,
// 0x1F and 0x20 call the object's table slot +0xC0 on it and return whether the answer is nonzero; any other kind returns 1.
void func_089200F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    const u32 kind = ctx.gpr[5];
    const u32 object = word(rt, ctx.gpr[4] + 0x244u);
    u32 result = 0u;
    ctx.gpr[4] = object;
    if (object != 0u) {
        const bool dispatch = (kind - 0x1Au) < 4u || kind == 0x1Fu || kind == 0x20u;
        if (!dispatch) {
            result = 1u;
        } else {
            const u32 table = word(rt, object);
            result = call_set(rt, ctx, word(rt, table + 0xC0u), {object}) != 0u ? 1u : 0u;
        }
    }
    ctx.gpr[2] = result;
}
// 0x08927E4C (a0 = the owner): 0x089273D8 gives an object; the object's table slot +0xC is called on it with 0x20. When that answer
// is nonzero, the owner's counter at +0x2050 goes up and wraps to 0 at 2; the function returns 1, else 0.
void func_08927E4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    const u32 self = ctx.gpr[4];
    const u32 owner = call_set(rt, ctx, 0x089273D8u, {self});
    const u32 table = word(rt, owner);
    u32 result = 0u;
    if (call_set(rt, ctx, word(rt, table + 0xCu), {owner, 0x20u}) != 0u) {
        const u32 count = word(rt, self + 0x2050u) + 1u;
        put(rt, self + 0x2050u, count);
        if (static_cast<s32>(count) >= 2) put(rt, self + 0x2050u, 0u);
        result = 1u;
    }
    ctx.gpr[4] = result;
    ctx.gpr[2] = result;
}
// 0x0892BC60 (a0 = the object): sets its class word to 0x08CC6740; if the pointer at +0x264 is set, calls the object's first
// table slot on it with the word at +0x260 and clears both; then a tail call to 0x08B22550 on the object.
void func_0892BC60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 slot = self + 0x260u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        ctx.gpr[2] = 0x08CC6740u;
        put(rt, self, ctx.gpr[2]);
        const u32 owner = word(rt, slot + 4u);
        if (owner != 0u) {
            const u32 table = word(rt, owner);
            call_set(rt, ctx, word(rt, table), {owner, word(rt, slot)});
            put(rt, slot + 4u, 0u);
            put(rt, slot, 0u);
        }
    }
    ctx.gpr[4] = self;
    jump(ctx, 0x08B22550u);
}
// 0x08932BFC (a0 = the object): unless its keys at +0xC8 and +0xCC are both -1, calls 0x089363FC(-1) for an object and then
// 0x08936584 on it with the keys and a scratch word at sp+0; returns the byte the callee left at sp+6. Otherwise returns -1.
void func_08932BFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x14u}, {16u, 0x10u}});
    const u32 self = ctx.gpr[4];
    u32 result = 0xFFFFFFFFu;
    const u32 key = word(rt, self + 0xC8u);
    if (key != 0xFFFFFFFFu || word(rt, self + 0xCCu) != key) {
        const u32 object = call_set(rt, ctx, 0x089363FCu, {0xFFFFFFFFu});
        call_set(rt, ctx, 0x08936584u, {object, ctx.gpr[5], word(rt, self + 0xC8u), word(rt, self + 0xCCu), frame.at(0u)});
        result = load8(frame.at(6u));
    }
    ctx.gpr[2] = result;
}
// 0x08932CE0 (a0 = the object): the same as 0x08932BFC with the keys at +0x40 and +0x44 and the returned byte at sp+0x22 (frame 0x40).
void func_08932CE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x34u}, {16u, 0x30u}});
    const u32 self = ctx.gpr[4];
    u32 result = 0xFFFFFFFFu;
    const u32 key = word(rt, self + 0x40u);
    if (key != 0xFFFFFFFFu || word(rt, self + 0x44u) != key) {
        const u32 object = call_set(rt, ctx, 0x089363FCu, {0xFFFFFFFFu});
        call_set(rt, ctx, 0x08936584u, {object, ctx.gpr[5], word(rt, self + 0x40u), word(rt, self + 0x44u), frame.at(0u)});
        result = load8(frame.at(0x22u));
    }
    ctx.gpr[2] = result;
}
// 0x0893C2C0 (a0 = the source, a1 = the destination; leaf): the byte at the destination's +0x140C is the source's flag byte at +0x110
// when that is nonzero, else the halfword at +0x2A6 times 0x51EB851F, high word >> 5. The byte at +0x140D is the source's +0x111 when
// nonzero, else the halfword at +0x23C plus 0x384, times 0x10624DD3, high word >> 6.
void func_0893C2C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 source = ctx.gpr[4];
    const u32 dest = ctx.gpr[5];
    const u32 flag = load8(source + 0x110u);
    ctx.gpr[2] = flag;
    if (flag != 0u) {
        store8(dest + 0x140Cu, flag);
    } else {
        ctx.gpr[3] = load16(dest + 0x2A6u);
        ctx.gpr[2] = 0x51EB851Fu;
        const std::uint64_t wide = static_cast<std::uint64_t>(ctx.gpr[3]) * ctx.gpr[2];
        ctx.gpr[3] = static_cast<u32>(wide >> 32) >> 5;
        store8(dest + 0x140Cu, ctx.gpr[3]);
    }
    const u32 second = load8(source + 0x111u);
    ctx.gpr[4] = second;
    if (second != 0u) {
        store8(dest + 0x140Du, second);
    } else {
        ctx.gpr[3] = load16(dest + 0x23Cu) + 0x384u;
        ctx.gpr[2] = 0x10624DD3u;
        const std::int64_t product = static_cast<std::int64_t>(static_cast<s32>(ctx.gpr[3])) * static_cast<s32>(ctx.gpr[2]);
        ctx.gpr[3] = static_cast<u32>(static_cast<std::uint64_t>(product) >> 32) >> 6;
        store8(dest + 0x140Du, ctx.gpr[3]);
    }
}
// 0x08941978 (a0 = the object, a1 = the record, a2 = a flag byte, f12 = a factor; leaf): the record's byte at +3 times 0.25 goes to
// the object's +0x40; the same byte times 0.25 times 9.8 goes to +0x44. A nonzero flag replaces them with f12 times the second
// value at +0x44 and the first times f12 at +0x40. Returns the record byte in v0.
void func_08941978(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 record = ctx.gpr[5];
    const u32 flag = ctx.gpr[6] & 0xFFu;
    const float quarter = std::bit_cast<float>(0x3E800000u);
    const float rate = std::bit_cast<float>(0x411CCCCDu);
    const float input = ctx.fpr[12];
    ctx.gpr[2] = load8(record + 3u);
    const float first = psp_mul(static_cast<float>(static_cast<s32>(ctx.gpr[2])), quarter);
    put_float(rt, object + 0x40u, first);
    const float third = psp_mul(first, input);
    const float second = psp_mul(psp_mul(static_cast<float>(static_cast<s32>(load8(record + 3u))), quarter), rate);
    const float scaled = psp_mul(input, second);
    put_float(rt, object + 0x44u, second);
    if (flag != 0u) {
        put_float(rt, object + 0x44u, scaled);
        put_float(rt, object + 0x40u, third);
    }
    ctx.gpr[6] = flag;
    ctx.fpr[0] = second;
    ctx.fpr[1] = rate;
    ctx.fpr[2] = quarter;
    ctx.fpr[3] = third;
    ctx.fpr[12] = scaled;
}
// 0x08947BA4 (a0 = ?, f0 =): 0x08947B98(a0)'s value is normalised between the floats at 0x08CF2EB8 (bottom) and 0x08CF2EBC (top): 1.0f when it is
// at or above the top, 0.0f when it is at or below the bottom, else (value - bottom) / (top - bottom).
void func_08947BA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    call_set(rt, ctx, 0x08947B98u, {ctx.gpr[4]});
    const float value = ctx.fpr[0];
    const float top = float_at(rt, 0x08CF2EBCu);
    float result = 1.0f;
    if (!(top <= value)) {
        const float bottom = float_at(rt, 0x08CF2EB8u);
        result = 0.0f;
        if (!(value <= bottom)) result = (value - bottom) / (top - bottom);
    }
    ctx.fpr[0] = result;
}
void func_089797C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    const u32 end = ctx.gpr[5];
    u32 cursor = ctx.gpr[4] + 0x190u;
    u32 count = 0u;
    ctx.gpr[3] = 4u;
    for (;;) {
        if (word(rt, cursor + 0xCu) != 0u) {
            count += 1u;
            cursor += 4u;
            if (count == 4u) {
                count = 0xFFFFFFFFu;
                break;
            }
            continue;
        }
        cursor += 0xCu;
        if (cursor != end) call_set(rt, ctx, 0x08A5BAD8u, {cursor, word(rt, end)});
        break;
    }
    ctx.gpr[2] = count;
}
void func_0897D8D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    const u32 object = ctx.gpr[4];
    call_set(rt, ctx, 0x08A76ACCu, {object});
    const u32 block = object + 0x14u;
    ctx.gpr[2] = 0x08CB8E48u;
    ctx.fpr[0] = 1.0f;
    put(rt, object, ctx.gpr[2]);
    put_float(rt, object + 0x14u, ctx.fpr[0]);
    put_float(rt, block + 0x20u, ctx.fpr[0]);
    put(rt, block + 0xCu, 0u);
    put(rt, block + 0x18u, 0u);
    put(rt, block + 4u, 0u);
    put_float(rt, block + 0x10u, ctx.fpr[0]);
    put(rt, block + 0x1Cu, 0u);
    put(rt, block + 8u, 0u);
    put(rt, block + 0x14u, 0u);
    ctx.gpr[3] = block;
}
// func_0897D8D0 with other constants:
void func_0897D9D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    const u32 object = ctx.gpr[4];
    call_set(rt, ctx, 0x08A76ACCu, {object});
    const u32 block = object + 0x14u;
    ctx.gpr[2] = 0x08CB8E48u;
    ctx.fpr[0] = 1.0f;
    put(rt, object, ctx.gpr[2]);
    put_float(rt, object + 0x14u, ctx.fpr[0]);
    put_float(rt, block + 0x20u, ctx.fpr[0]);
    put(rt, block + 0xCu, 0u);
    put(rt, block + 0x18u, 0u);
    put(rt, block + 4u, 0u);
    put_float(rt, block + 0x10u, ctx.fpr[0]);
    put(rt, block + 0x1Cu, 0u);
    put(rt, block + 8u, 0u);
    put(rt, block + 0x14u, 0u);
    ctx.gpr[3] = block;
}
void func_08993F6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        put(rt, object, 0x08CC89D0u);
        put(rt, object + 0x38u, 0x08CC8C28u);
        const u32 member = word(rt, object + 0x144u);
        if (member != 0u) call_set(rt, ctx, 0x08A5B930u, {member});
        call_set(rt, ctx, 0x08A0DD40u, {object});
    }
    ctx.gpr[4] = object;
    ctx.gpr[5] = 0x150u;
    ctx.gpr[6] = 4u;
    jump(ctx, 0x08A5BC54u);
}
void func_0899A300(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        call_set(rt, ctx, 0x089FB918u, {object});
        put(rt, object, 0x08CCBBA8u);
        put(rt, object + 0x38u, 0x08CCBE00u);
        for (u32 offset = 0x120u; offset <= 0x138u; offset += 4u) put(rt, object + offset, 0u);
    }
    ctx.gpr[2] = 0x08CCBE00u;
    ctx.gpr[4] = object;
    ctx.gpr[5] = 0u;
    jump(ctx, 0x089689C8u);
}
void func_0899BC2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    const u32 object = ctx.gpr[4];
    call_set(rt, ctx, 0x08973B94u, {object});
    put(rt, object, 0x08CCBA90u);
    put(rt, object + 0x28u, 0u);
    put(rt, object + 0x2Cu, 0u);
    const u32 tail = object + 0x2Cu;
    put(rt, tail + 0x8u, 0u);
    put(rt, tail + 0x4u, 0u);
    call_set(rt, ctx, 0x08A76AA0u, {object + 0x38u});
    call_set(rt, ctx, 0x08A61BC0u, {object + 0x3Cu, 0x08CF6ED8u});
    put(rt, object + 0x40u, 0u);
}
void func_089CE03C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const s32 count = static_cast<s32>(call_set(rt, ctx, 0x089CDFC4u, {self, index}));
    ctx.gpr[3] = static_cast<u32>(count);
    u32 result = 0u;
    if (count > 0) {
        if ((word(rt, self + 0x14Cu) & 4u) != 0u) {
            result = 1u;
        } else if (static_cast<s32>(index) >= 0 && static_cast<s32>(index) < count) {
            result = 1u;
        }
    }
    ctx.gpr[4] = result;
    ctx.gpr[2] = result;
}
void func_089CE564(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 flag = ctx.gpr[6] & 0xFFu;
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        call_set(rt, ctx, 0x08B344E0u, {0x08CF5134u});
        call_set(rt, ctx, 0x089CE508u, {object, source, flag});
    }
    ctx.gpr[4] = 0x08CF5134u;
    jump(ctx, 0x08B3457Cu);
}
void func_089CE6F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 flag = ctx.gpr[6] & 0xFFu;
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        call_set(rt, ctx, 0x08B344E0u, {0x08CF5134u});
        call_set(rt, ctx, 0x089CE694u, {object, source, flag});
    }
    ctx.gpr[4] = 0x08CF5134u;
    jump(ctx, 0x08B3457Cu);
}
void func_089CEB44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 flag = ctx.gpr[6] & 0xFFu;
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        call_set(rt, ctx, 0x08B344E0u, {0x08CF5134u});
        call_set(rt, ctx, 0x089CEAE8u, {object, source, flag});
    }
    ctx.gpr[4] = 0x08CF5134u;
    jump(ctx, 0x08B3457Cu);
}
// 0x089CECD0: takes the 0x08CF5134 guard (0x08B344E0), runs 0x089CEC74(self, second, third & 0xFF), then drops the guard with a
// tail call to 0x08B3457C.
void func_089CECD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6] & 0xFFu;
    call_set(rt, ctx, 0x08B344E0u, {0x08CF5134u});
    call_set(rt, ctx, 0x089CEC74u, {self, second, third});
    ctx.gpr[4] = 0x08CF5134u;
    jump(ctx, 0x08B3457Cu);
}
// 0x089CEE5C: takes the 0x08CF5134 guard (0x08B344E0), runs 0x089CEE00(self, second, third & 0xFF), then drops the guard with a
// tail call to 0x08B3457C.
void func_089CEE5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6] & 0xFFu;
    call_set(rt, ctx, 0x08B344E0u, {0x08CF5134u});
    call_set(rt, ctx, 0x089CEE00u, {self, second, third});
    ctx.gpr[4] = 0x08CF5134u;
    jump(ctx, 0x08B3457Cu);
}
// 0x089CE9B8: takes the 0x08CF5134 guard (0x08B344E0), runs 0x089CE964(self, second, third), then drops the guard with a tail call
// to 0x08B3457C.
void func_089CE9B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    call_set(rt, ctx, 0x08B344E0u, {0x08CF5134u});
    call_set(rt, ctx, 0x089CE964u, {self, second, third});
    ctx.gpr[4] = 0x08CF5134u;
    jump(ctx, 0x08B3457Cu);
}
// 0x089FCE28: allocates a 0x6C-byte object filled with 4 (0x08A5BC20), builds it with 0x089FCD60(allocated, second), then hands it to
// 0x089BAC44(self, &allocated).
void func_089FCE28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 allocated = call_set(rt, ctx, 0x08A5BC20u, {0x6Cu, 4u});
    call_set(rt, ctx, 0x089FCD60u, {allocated, second});
    put(rt, frame.at(0u), allocated);
    call_set(rt, ctx, 0x089BAC44u, {self, frame.at(0u)});
}
// 0x08A2DCE0: allocates a 0x1C-byte object filled with 4 (0x08A5BC20), builds it with 0x08A2DC28(allocated, second), then hands it to
// 0x08A76AB4(self, &allocated).
void func_08A2DCE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 allocated = call_set(rt, ctx, 0x08A5BC20u, {0x1Cu, 4u});
    call_set(rt, ctx, 0x08A2DC28u, {allocated, second});
    put(rt, frame.at(0u), allocated);
    call_set(rt, ctx, 0x08A76AB4u, {self, frame.at(0u)});
}
// 0x089797C0 (a0 = the array base, a1 = the end): walks 4-byte entries of the table at +0x190 (12-byte records): a record whose
// word at +0xC is set counts 1 and advances 4; an empty one advances 0xC. Returns the count of set records before the first empty
// one, or -1 after four set records. An empty record at the end gives the count; before the end it calls 0x08A5BAD8 on it.
// 0x0897D8D0 (a0 = the object): calls 0x08A76ACC on it, then sets its class word to 0x08CB8E48 and a block at +0x14: 1.0 at +0x14,
// +0x24 and +0x34; zero at +0x18, +0x1C, +0x20, +0x28, +0x2C and +0x30. Returns the block's address in v1 and the class word in v0.
// 0x08993F6C (a0 = the object): sets its class word to 0x08CC89D0 and the table 0x08CC8C28 at +0x38; calls 0x08A5B930 on the member
// at +0x144 when it is set; calls 0x08A0DD40 on the object; then a tail call to 0x08A5BC54 on the object with size 0x150 and 4.
// 0x0899A300 (a0 = the object): calls 0x089FB918 on it; sets its class word to 0x08CCBBA8 and the table 0x08CCBE00 at +0x38;
// clears the words at +0x120 to +0x138; then a tail call to 0x089689C8 on the object with a1 = 0.
// 0x0899BC2C (a0 = the object): calls 0x08973B94 on it; sets its class word to 0x08CCBA90 and zeroes +0x28, +0x2C, +0x30 and +0x34;
// calls 0x08A76AA0 on the block at +0x38 and 0x08A61BC0 on the block at +0x3C with 0x08CF6ED8; zeroes +0x40. Returns the last v0.
// 0x089CE03C (a0 = the owner, a1 = an index): 1 when 0x089CDFC4 gives a count above 0 and either the owner's word at +0x14C has
// bit 2 set or the index is in 0..count-1 (signed); else 0. v1 is the count.
// 0x089CE564 (a0 = the object, a1 = the source, a2 = a flag byte): 0x08B344E0 on the constant 0x08CF5134, then 0x089CE508 on the
// object with the source and the flag; then a tail call to 0x08B3457C with 0x08CF5134 in a0.
// 0x089CE6F0 (a0 = the object, a1 = the source, a2 = a flag byte): as 0x089CE564, with 0x089CE694 in place of 0x089CE508.
// 0x089CEB44 (a0 = the object, a1 = the source, a2 = a flag byte): as 0x089CE564, with 0x089CEAE8 in place of 0x089CE508.
void func_08A0085C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    follow_flagged(rt, ctx, 0xF4u, 0x08968E68u);
}
void func_08A0095C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    follow_flagged(rt, ctx, 0xF8u, 0x08965BCCu);
}
void func_08A00B0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    follow_flagged(rt, ctx, 0xF4u, 0x08968A38u);
}
// 0x08A0AF00: 0x08B2A0EC(&x, &y, &z) fills three floats that are stored at self+0, self+4 and self+8, the old self+0xC float is
// repeated at self+0xC and self+0x10 becomes -1 (returned in v0).
void func_08A0AF00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {52u, 0x20u}, {31u, 0x14u}});
    const u32 self = ctx.gpr[4];
    const float kept = float_at(rt, self + 0xCu);
    call_set(rt, ctx, 0x08B2A0ECu, {frame.at(0u), frame.at(4u), frame.at(8u)});
    const float x = float_at(rt, frame.at(0u));
    const float y = float_at(rt, frame.at(4u));
    const float z = float_at(rt, frame.at(8u));
    put(rt, self + 0x10u, 0xFFFFFFFFu);
    put_float(rt, self, x);
    put_float(rt, self + 4u, y);
    put_float(rt, self + 8u, z);
    put_float(rt, self + 0xCu, kept);
    ctx.gpr[2] = 0xFFFFFFFFu;
}
// 0x08A0CFC4: 0x08A02B98(self), then the 0x08CBA830 and 0x08CBAA88 vtables are installed, bit 0 of self+0x110 is set and the four
// halfwords at self+0x118..self+0x11E are cleared, ending in the tail call 0x0896A824(self, 1).
void func_08A0CFC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 self = ctx.gpr[4];
    call_set(rt, ctx, 0x08A02B98u, {self});
    put(rt, self, 0x08CBA830u);
    put(rt, self + 0x38u, 0x08CBAA88u);
    put(rt, self + 0x110u, word(rt, self + 0x110u) | 1u);
    store16(self + 0x118u, 0u);
    store16(self + 0x11Au, 0u);
    store16(self + 0x11Cu, 0u);
    store16(self + 0x11Eu, 0u);
    ctx.gpr[4] = self;
    ctx.gpr[5] = 1u;
    jump(ctx, 0x0896A824u);
}
// 0x08A330E0: 0x08A76ACC(self), then the 0x08CD1900 vtable is installed (left in v0) and self+0x14..self+0x1F are cleared.
void func_08A330E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 self = ctx.gpr[4];
    call_set(rt, ctx, 0x08A76ACCu, {self});
    const u32 tail = self + 0x14u;  // the asm's a0: the eight bytes at self+0x14 are cleared through it
    put(rt, self, 0x08CD1900u);
    store8(tail + 3u, 0u);
    put(rt, self + 0x1Cu, 0u);
    store16(tail, 0u);
    store16(tail + 4u, 0u);
    store16(tail + 2u, 0u);
    store16(tail + 6u, 0u);
    ctx.gpr[2] = 0x08CD1900u;
}
// 0x08A332D0 (a0 = the object; v0 =): 0x08B1B40C(object + 0x14) gives a word; two more than it is reduced modulo 7 by the asm's signed
// multiply-and-shift sequence and the remainder indexes the word table at 0x08CDED2C.
void func_08A332D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    const u32 dividend = call_set(rt, ctx, 0x08B1B40Cu, {ctx.gpr[4] + 0x14u}) + 0x2u;
    const std::int64_t product = static_cast<std::int64_t>(static_cast<s32>(dividend)) * static_cast<s32>(0x92492493u);
    const u32 high = static_cast<u32>(static_cast<std::uint64_t>(product) >> 32);
    const u32 quotient = sra(high + dividend, 2u) - sra(dividend, 31u);
    const u32 remainder = dividend - ((quotient << 3) - quotient);
    ctx.gpr[2] = word(rt, 0x08CDED2Cu + (remainder << 2));
}
// 0x08A444FC: 0x08A76ACC(self), then the 0x08CBE340 vtable is installed (left in v0), self+0x14 = second, self+0x18 = third and the
// byte at self+0x1C = masked.
void func_08A444FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const u32 masked = ctx.gpr[7] & 0xFFu;  // the asm's a3
    call_set(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, 0x08CBE340u);
    store8(self + 0x1Cu, masked);
    put(rt, self + 0x14u, second);
    put(rt, self + 0x18u, third);
    ctx.gpr[2] = 0x08CBE340u;
}
// 0x08A4CD1C: locks 0x08CF68F0 (0x08B2EEB8), allocates 0x2C bytes (0x08B62344) and builds them (0x08A50A7C), keeps the object at
// self+0x78, finalises it with 0x08A50400 and stores 0x08B6461C(0x1000) at self+0x98.
void func_08A4CD1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = 0x08CF68F0u; call_here(rt, ctx, 0x08B2EEB8u); G[4] = 0x2Cu; call_here(rt, ctx, 0x08B62344u); G[17] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x08A50A7Cu); G[4] = G[17]; put(rt, G[16] + 0x78u, G[17]); call_here(rt, ctx, 0x08A50400u); G[4] = 0x1000u; call_here(rt, ctx, 0x08B6461Cu); put(rt, G[16] + 0x98u, G[2]); } G[16] = s0; G[17] = s1; }
// 0x08A50FCC: takes the 0x08CF6D34 guard (0x08B344E0), releases the two objects at self+0 and self+4 (0x08C7AC68 when set) and drops
// the guard with a tail call to 0x08B3457C.
void func_08A50FCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 self = ctx.gpr[4];
    call_set(rt, ctx, 0x08B344E0u, {0x08CF6D34u});
    const u32 first = word(rt, self);
    if (first != 0u) call_set(rt, ctx, 0x08C7AC68u, {first});
    const u32 second = word(rt, self + 4u);
    if (second != 0u) call_set(rt, ctx, 0x08C7AC68u, {second});
    ctx.gpr[4] = 0x08CF6D34u;
    jump(ctx, 0x08B3457Cu);
}
// 0x08A56824: makes the object at self+0x14 sure to exist (0x08A5BB7C(0x08CAF798) when it is null) and tail-calls its vtable entry
// +0x12C with (object, self, second).
void func_08A56824(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 object = word(rt, self + 0x14u);
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAF798u});
    const u32 vtable = word(rt, object);
    ctx.gpr[2] = vtable;  // what the tail call leaves when its target does not write v0
    const u32 entry = word(rt, vtable + 0x12Cu);
    ctx.gpr[4] = object;
    ctx.gpr[5] = self;
    ctx.gpr[6] = second;
    ctx.gpr[25] = entry;
    jump(ctx, entry);
}
// func_08A56824 with other constants:
void func_08A5623C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 object = word(rt, self + 0x14u);
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAF798u});
    const u32 vtable = word(rt, object);
    ctx.gpr[2] = vtable;  // what the tail call leaves when its target does not write v0
    const u32 entry = word(rt, vtable + 0x12Cu);
    ctx.gpr[4] = object;
    ctx.gpr[5] = self;
    ctx.gpr[6] = second;
    ctx.gpr[25] = entry;
    jump(ctx, entry);
}
void func_08A569C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 object = word(rt, self + 0x14u);
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAF798u});
    const u32 vtable = word(rt, object);
    ctx.gpr[2] = vtable;  // what the tail call leaves when its target does not write v0
    const u32 entry = word(rt, vtable + 0x150u);
    ctx.gpr[4] = object;
    ctx.gpr[5] = self;
    ctx.gpr[6] = second;
    ctx.gpr[25] = entry;
    jump(ctx, entry);
}
// 0x08A5EB6C: bumps the 64-bit counter at self+0x18 / self+0x1C, passes (carry, low, high) to 0x08A5DEE8 over the local frame, pushes
// the frame value into holder (0x08A5BAD8 when holder is not the frame) and releases the frame with 0x08A5B9EC.
void func_08A5EB6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    const u32 low = word(rt, self + 0x18u);
    const u32 next = low + 1u;
    const u32 carry = next < low ? 1u : 0u;
    const u32 high = carry + word(rt, self + 0x1Cu);
    put(rt, self + 0x18u, next);
    put(rt, self + 0x1Cu, high);
    call_set(rt, ctx, 0x08A5DEE8u, {frame.at(0u), carry, next, high});
    if (holder != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {holder, word(rt, frame.at(0u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
// 0x08A83D10: bumps the 64-bit counter at self+0x18 / self+0x1C, passes (carry, low, high) to 0x08A83160 over the local frame, pushes
// the frame value into holder (0x08A5BAD8 when holder is not the frame) and releases the frame with 0x08A5B9EC.
void func_08A83D10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    const u32 low = word(rt, self + 0x18u);
    const u32 next = low + 1u;
    const u32 carry = next < low ? 1u : 0u;
    const u32 high = carry + word(rt, self + 0x1Cu);
    put(rt, self + 0x18u, next);
    put(rt, self + 0x1Cu, high);
    call_set(rt, ctx, 0x08A83160u, {frame.at(0u), carry, next, high});
    if (holder != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {holder, word(rt, frame.at(0u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
// 0x08A5EC30: bumps the 64-bit counter at self+0x18 / self+0x1C, passes (carry, low, high) to 0x08A5DEE8 over the local frame, pushes
// the frame value into holder (0x08A5BAD8 when holder is not the frame) and releases the frame with 0x08A5B9EC.
void func_08A5EC30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x14u}, {16u, 0x10u}});
    const u32 object = ctx.gpr[4];
    const u32 target = ctx.gpr[5];
    const u32 lo = word(rt, object + 0x18u);
    const u32 hi = word(rt, object + 0x1Cu);
    const u32 new_lo = lo + 1u;
    const u32 carry = new_lo < lo ? 1u : 0u;
    const u32 new_hi = carry + hi;
    put(rt, object + 0x18u, new_lo);
    put(rt, object + 0x1Cu, new_hi);
    ctx.gpr[2] = new_lo;
    ctx.gpr[3] = new_hi;
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[5] = carry;
    ctx.gpr[6] = lo;
    ctx.gpr[7] = hi;
    call_here(rt, ctx, 0x08A5DEE8u);
    if (target != frame.at(0u)) {
        ctx.gpr[4] = target;
        ctx.gpr[5] = word(rt, frame.at(0u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
// 0x08A690E4: allocates a 0x1C-byte object filled with 4 (0x08A5BC20), builds it with 0x08A68D48(allocated, second), then hands it to
// 0x08A7026C(self, &allocated).
void func_08A690E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 allocated = call_set(rt, ctx, 0x08A5BC20u, {0x1Cu, 4u});
    call_set(rt, ctx, 0x08A68D48u, {allocated, second});
    put(rt, frame.at(0u), allocated);
    call_set(rt, ctx, 0x08A7026Cu, {self, frame.at(0u)});
}
// 0x08A6B5E0: allocates a 0x24-byte object filled with 4 (0x08A5BC20), builds it with 0x08A6B590(allocated, second), then hands it to
// 0x08A71E10(self, &allocated).
void func_08A6B5E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 allocated = call_set(rt, ctx, 0x08A5BC20u, {0x24u, 4u});
    call_set(rt, ctx, 0x08A6B590u, {allocated, second});
    put(rt, frame.at(0u), allocated);
    call_set(rt, ctx, 0x08A71E10u, {self, frame.at(0u)});
}
// 0x08A7107C: 0x08A71064(self) decides: non-zero returns -1; zero calls the vtable entry +0x108 with (self, &flag, 1, -1) and returns
// the flag byte when that call returns exactly 1, else -1.
void func_08A7107C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 self = ctx.gpr[4];
    u32 result = 0xFFFFFFFFu;
    if (call_set(rt, ctx, 0x08A71064u, {self}) == 0u) {
        const u32 entry = word(rt, word(rt, self) + 0x108u);
        store8(frame.at(0u), 0u);
        if (call_set(rt, ctx, entry, {self, frame.at(0u), 1u, 0xFFFFFFFFu}) == 1u) result = load8(frame.at(0u));
    }
    ctx.gpr[2] = result;
}
// 0x08A83DD4: bumps the 64-bit counter at self+0x18 / self+0x1C, passes (carry, low, high) to 0x08A83160 over the local frame, pushes
// the frame value into holder (0x08A5BAD8 when holder is not the frame) and releases the frame with 0x08A5B9EC.
void func_08A83DD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x14u}, {16u, 0x10u}});
    const u32 object = ctx.gpr[4];
    const u32 target = ctx.gpr[5];
    const u32 lo = word(rt, object + 0x18u);
    const u32 hi = word(rt, object + 0x1Cu);
    const u32 new_lo = lo + 1u;
    const u32 carry = new_lo < lo ? 1u : 0u;
    const u32 new_hi = carry + hi;
    put(rt, object + 0x18u, new_lo);
    put(rt, object + 0x1Cu, new_hi);
    ctx.gpr[2] = new_lo;
    ctx.gpr[3] = new_hi;
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[5] = carry;
    ctx.gpr[6] = lo;
    ctx.gpr[7] = hi;
    call_here(rt, ctx, 0x08A83160u);
    if (target != frame.at(0u)) {
        ctx.gpr[4] = target;
        ctx.gpr[5] = word(rt, frame.at(0u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
void func_08A89DA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 allocated = call_set(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    call_set(rt, ctx, 0x08A89D64u, {allocated, second});
    put(rt, frame.at(0u), allocated);
    call_set(rt, ctx, 0x08A76AB4u, {self, frame.at(0u)});
}
// 0x08A8C628: calls the vtable entry +8 of the object at a1 with a0 = a1 and a1 = word(a0 + 0x78); then calls 0x08A5BB7C
// with the string 0x08CB1CC0 when word(a0 + 0x30) is null; tail-jumps to 0x08A907CC with a0 = that word and a1 = the original a1.
void func_08A8C628(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
        const u32 self = G[4];
        const u32 arg = G[5];
        G[5] = word(rt, self + 0x78u);
        G[4] = arg;
        call_here(rt, ctx, word(rt, word(rt, arg) + 8u));
        const u32 next = word(rt, self + 0x30u);
        if (next == 0u) {
            G[4] = 0x08CB1CC0u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        G[4] = next;
        G[5] = arg;
    }
    jump(ctx, 0x08A907CCu);
}
// 0x08AA0CAC: a1 == 0 calls 0x08B77D5C(0). a1 == 1 takes the object at word(a2) (0x08A5BB7C with 0x08CB28D0 when it is null),
// calls its vtable entry +0x3C on it, then passes that result to 0x08B77D5C. v0 is 1 unless the last call left another value.
void func_08AA0CAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
    if (G[5] == 0u) {
        G[4] = 0u;
        call_here(rt, ctx, 0x08B77D5Cu);
    }
    G[2] = 1u;
    if (G[5] == 1u) {
        const u32 object = word(rt, G[6]);
        if (object == 0u) {
            G[4] = 0x08CB28D0u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        G[4] = object;
        call_here(rt, ctx, word(rt, word(rt, object) + 0x3Cu));
        G[4] = G[2];
        call_here(rt, ctx, 0x08B77D5Cu);
    }
}
// 0x08AA6178: calls 0x08AA5E90(a0, word(word(a1) - 0xC)), then tail-jumps to 0x08AA5D2C with a0 = the original a0, a1 = word(a1)
// and a2 = word(word(a1) - 0xC) when that a2 is non-zero. Otherwise it returns with v0 = 0.
// 0x08A89DA8: allocates a 0x18-byte object filled with 4 (0x08A5BC20), builds it with 0x08A89D64(allocated, second), then hands it to
// 0x08A76AB4(self, &allocated).
void func_08AA6178(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; G[2] = word(rt, G[5]); G[5] = word(rt, G[2] - 0xCu); call_here(rt, ctx, 0x08AA5E90u); G[5] = word(rt, G[16]); G[4] = G[17]; G[2] = word(rt, G[5] - 0xCu); G[6] = G[2]; tail = G[2] != 0u; } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08AA5D2Cu); }
// Five functions of this batch share one shape (0x08AB022C, 0x08AB19B0, 0x08AB2F10, 0x08AB5A08, 0x08AB634C): allocate `size` bytes
// (0x08A5BC20(size, 4)), pass the block and `value` to `first`, store its result in the frame's word 0 and call `last` with
// a0 = self and a1 = that word's address. The callee's result is the function's result.
void alloc_then_store_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 self, u32 size, u32 value,
                           u32 first, u32 last) {
    G[4] = size;
    G[5] = 4u;
    call_here(rt, ctx, 0x08A5BC20u);
    G[4] = G[2];
    G[5] = value;
    call_here(rt, ctx, first);
    const u32 result = G[2];
    G[4] = self;
    G[5] = frame.at(0u);
    put(rt, frame.at(0u), result);
    call_here(rt, ctx, last);
}

// 0x08AB022C: allocates 0x18 bytes, calls 0x08AAFBF8 on them with the low half of a1, then 0x08A76AB4 with the result at the frame.
void func_08AB022C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = 0x18u; G[17] = G[5] & 0xFFFFu; G[5] = 4u; call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[5] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x08AAFBF8u); G[4] = G[18]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A76AB4u); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08AB19B0: allocates 0x18 bytes, calls 0x08AB137C on them with the low byte of a1, then 0x08A76AB4 with the result at the frame.
void func_08AB19B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = 0x18u; G[17] = G[5] & 0xFFu; G[5] = 4u; call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[5] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x08AB137Cu); G[4] = G[18]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A76AB4u); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08AB2F10: allocates 0x28 bytes, calls 0x08AB2B1C on them with a1, then 0x08A70EC8 with the result at the frame.
void func_08AB2F10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = 0x28u; G[17] = G[5]; G[5] = 4u; call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[5] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x08AB2B1Cu); G[4] = G[18]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A70EC8u); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08AB5A08: allocates 0x20 bytes, calls 0x08AB54CC on them with a1, then 0x08A7026C with the result at the frame.
void func_08AB5A08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = 0x20u; G[17] = G[5]; G[5] = 4u; call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[5] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x08AB54CCu); G[4] = G[18]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A7026Cu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08AB634C: allocates 0x28 bytes, calls 0x08AB5EC8 on them with a1, then 0x08A70EC8 with the result at the frame.
void func_08AB634C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = 0x28u; G[17] = G[5]; G[5] = 4u; call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[5] = G[17]; G[16] = G[2]; call_here(rt, ctx, 0x08AB5EC8u); G[4] = G[18]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A70EC8u); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08AB836C: skips the blanks (space, tab, LF, CR) of the string whose pointer is at word(a0 + 4) and stores the advanced pointer
// back there. v1 is the character it stopped on (v0 is 0x20 or 0x0D then). A null pointer returns at once.
void func_08AB836C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 cursor = word(rt, self + 4u);
    if (cursor == 0u) return;
    u32 character = signed_byte(rt, cursor);
    while (character != 0u) {
        cursor += 1u;
        if (character != 0x20u && character != 9u && character != 0xAu && character != 0xDu) {
            ctx.gpr[2] = 0xDu;
            ctx.gpr[3] = character;
            return;
        }
        put(rt, self + 4u, cursor);
        character = signed_byte(rt, cursor);
    }
    ctx.gpr[2] = 0x20u;
    ctx.gpr[3] = character;
}
// 0x08ABA0BC: links the object at a0 into the list whose head is the global word at 0x08D77180: word 0 = vtable 0x08CD5FB8,
// word 4 = the old head, word 8 = a0, and the head becomes a0 + 4. Then calls 0x08C3C138(a0 + 0xC, a0) and stores a1 at +0x18.
void func_08ABA0BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {16u, 0x0u}, {17u, 0x4u}});
    const u32 object = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    constexpr u32 kHead = 0x08D77180u;
    put(rt, object, 0x08CD5FB8u);
    const u32 node = object + 4u;
    const u32 old_head = word(rt, kHead);
    put(rt, object + 8u, object);
    put(rt, object + 4u, old_head);
    put(rt, kHead, node);
    ctx.gpr[2] = node;
    ctx.gpr[3] = old_head;
    ctx.gpr[4] = object + 0xCu;
    ctx.gpr[5] = object;
    ctx.gpr[6] = high_half(kHead);
    call_here(rt, ctx, 0x08C3C138u);
    put(rt, object + 0x18u, value);
}
// 0x08AC2EEC: when word(a0 + 4) is set, calls the vtable entry +0x34 of the object word(a0) with a1 = word(a0 + 4), then the
// vtable entry +0x38 of the same object with a1 = word(a0 + 4) and clears word(a0 + 4). Either way clears the byte at +8.
void func_08AC2EEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.fpr[12] = 0.0f;
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
    const u32 self = G[4];
    const u32 pointer = word(rt, self + 4u);
    G[2] = pointer;
    G[5] = pointer;
    if (pointer != 0u) {
        const u32 object = word(rt, self);
        G[4] = object;
        call_here(rt, ctx, word(rt, word(rt, object) + 0x34u));
        G[4] = word(rt, self);
        G[5] = word(rt, self + 4u);
        call_here(rt, ctx, word(rt, word(rt, G[4]) + 0x38u));
        put(rt, self + 4u, 0u);
    }
    store8(self + 8u, 0u);
}
// 0x08AC7428: calls 0x08B344E0(a0, a1), then 0x08C7AB58(word(a0 + 0x2C), a1). A negative result sets the byte at +0x28 to 1 and
// makes the value 0, else it is 1. Calls 0x08B3457C(a0) and returns that value.
void func_08AC7428(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[17] + 0x2Cu); G[5] = G[16]; G[16] = 1u; call_here(rt, ctx, 0x08C7AB58u); G[4] = G[17]; if (static_cast<std::int32_t>(G[2]) < 0) { G[2] = 1u; store8(G[17] + 0x28u, G[2]); G[16] = 0u; } call_here(rt, ctx, 0x08B3457Cu); G[2] = G[16]; } G[16] = s0; G[17] = s1; }
// 0x08AD6C34: initialises the 0x30-byte object at a0: word 0 = vtable 0x08CD6EE8, float 1.0 at +0x30, every other field zero.
void func_08AD6C34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    G[2] = 0x08CD6EE8u;
    G[1] = 0x3F800000u;
    ctx.fpr[0] = std::bit_cast<float>(G[1]);
    put_float(rt, self + 0x30u, ctx.fpr[0]);
    put(rt, self, G[2]);
    for (u32 offset = 0x4u; offset <= 0x18u; offset += 4u) put(rt, self + offset, 0u);
    for (u32 offset = 0x1Cu; offset <= 0x23u; ++offset) store8(self + offset, 0u);
    store16(self + 0x24u, 0u);
    put(rt, self + 0x28u, 0u);
    put(rt, self + 0x2Cu, 0u);
}
// func_08AD6C34 with other constants:
void func_08AD6BD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    G[2] = 0x08CD6EE8u;
    G[1] = 0x3F800000u;
    ctx.fpr[0] = std::bit_cast<float>(G[1]);
    put_float(rt, self + 0x30u, ctx.fpr[0]);
    put(rt, self, G[2]);
    for (u32 offset = 0x4u; offset <= 0x18u; offset += 4u) put(rt, self + offset, 0u);
    for (u32 offset = 0x1Cu; offset <= 0x23u; ++offset) store8(self + offset, 0u);
    store16(self + 0x24u, 0u);
    put(rt, self + 0x28u, 0u);
    put(rt, self + 0x2Cu, 0u);
}
// 0x08AD8754: calls 0x08AD85F0(a0, a1, 0x08C9089C, 0x08C908A0) again and again, a0 = each result, while the byte at the result is
// not zero and the byte at a1 is zero. Leaves v0 = the last result and v1 = the byte at it (or at a1 when the loop ends on a1).
void func_08AD8754(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
    const u32 needle = G[5];
    G[5] = needle;
    for (;;) {
        G[6] = 0x08C9089Cu;
        G[7] = 0x08C908A0u;
        call_here(rt, ctx, 0x08AD85F0u);
        G[3] = signed_byte(rt, G[2]);
        G[4] = G[2];
        if (G[3] == 0u) break;
        G[3] = signed_byte(rt, needle);
        G[5] = needle;
        if (G[3] != 0u) break;
    }
}
// 0x08AD8D54: for a1 in 2..12 calls 0x08AEB808(a0, a1), sets bit (a1 & 31) in the signed half at a0, stores it back and calls
// 0x08AEB82C(a0, a1); v0 is that call's result. Out of range: returns with v0 = 0 and no call.
void func_08AD8D54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}});
    const u32 target = ctx.gpr[4];
    const u32 bit = ctx.gpr[5];
    const bool in_range = (bit - 2u) < 0xBu;
    ctx.gpr[2] = in_range ? 1u : 0u;
    if (!in_range) return;
    call_set(rt, ctx, 0x08AEB808u, {target, bit});
    store16(target, signed_half(rt, target) | (1u << (bit & 31u)));
    // a0 and a1 are not reloaded for the second call: it gets what the first one left
    call_set(rt, ctx, 0x08AEB82Cu, {ctx.gpr[4], ctx.gpr[5]});
}
// 0x08ADAEEC: r = 0. If 0x08AD9E74(a0, 0x08C90CF8) returns an entry whose signed byte at +0x14 is not zero, r = 0x08ADAB0C(a0,
// 0x08C90CF8) > 0 ? 0 : 1. Returns r in v0 and v1.
void func_08ADAEEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}});
    const u32 self = G[4];
    G[5] = 0x08C90CF8u;
    call_here(rt, ctx, 0x08AD9E74u);
    G[3] = 0u;
    if (G[2] != 0u) {
        G[2] = signed_byte(rt, G[2] + 0x14u);
        G[4] = self;
        if (G[2] != 0u) {
            call_here(rt, ctx, 0x08ADAB0Cu);
            G[3] = static_cast<s32>(G[2]) > 0 ? 0u : 1u;
        }
    }
    G[2] = G[3];
}
// 0x08ADB33C: searches the table at a0 for key a1: entries start at +0x10, each an 8-byte header (word 0 = key, word 4 = size) followed by
// its data, and the walk ends at word(a0 + 8). A match stores the size word at *a2 (when a2 is set) and returns the address after the header;
// no match stores 0 at *a2 and returns 0.
void func_08ADB33C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 table = G[4];
    const u32 end = word(rt, table + 8u);
    const u32 key = G[5];
    const u32 out = G[6];
    u32 offset = 0x10u;
    u32 entry = table + offset;
    while (static_cast<s32>(offset) < static_cast<s32>(end)) {
        const u32 entry_key = word(rt, entry);
        offset += 8u;
        if (entry_key == key) {
            if (out != 0u) put(rt, out, word(rt, entry + 4u));
            G[2] = table + offset;
            G[3] = entry;
            return;
        }
        offset += word(rt, entry + 4u);
        entry = table + offset;
    }
    if (out != 0u) put(rt, out, 0u);
    G[3] = entry;
    G[2] = 0u;
}
// 0x08ADEB40: sets word 0x2B4 of the object at 0x08D40674 to a0 when it differs. If that changes it and bit 0x4 of the word at 0x08CDFB3C
// is set, calls 0x08AD8464(0x08C91038, a0 != 0 ? 0x08C91034 : 0x08C91048). v0 is the high half of the last address set.
void func_08ADEB40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    G[2] = high_half(0x08D40674u);
    G[5] = 0x08D40674u;
    G[3] = word(rt, G[5] + 0x2B4u);
    G[6] = G[4];
    if (G[3] != G[4]) {
        G[2] = high_half(0x08CDFB3Cu);
        G[3] = word(rt, 0x08CDFB3Cu);
        G[2] = high_half(0x08C91034u);
        put(rt, G[5] + 0x2B4u, G[4]);
        G[3] &= 4u;
        G[5] = 0x08C91034u;
        if (G[3] != 0u) {
            G[4] = 0x08C91038u;
            if (G[6] == 0u) {
                G[2] = high_half(0x08C91048u);
                G[5] = 0x08C91048u;
            }
            call_here(rt, ctx, 0x08AD8464u);
        }
    }
}
// 0x08AE6E94: walks the list from node = word(a0 + 4) along word(node + 4) while word(node + 8) is non-negative. The first node whose
// signed half at +0x14 equals a1 is handed to 0x08AE6DCC(node, a1), whose result is returned; otherwise v0 is the last link test.
void func_08AE6E94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 key = ctx.gpr[5];
    u32 node = word(rt, ctx.gpr[4] + 4u);
    u32 linkTest = word(rt, node + 8u);
    if (static_cast<s32>(linkTest) < 0) node = 0u;
    while (node != 0u) {
        if (signed_half(rt, node + 0x14u) == key) {
            ctx.gpr[2] = key;
            ctx.gpr[3] = node;
            call_set(rt, ctx, 0x08AE6DCCu, {node, key});
            return;
        }
        node = word(rt, node + 4u);
        linkTest = static_cast<s32>(word(rt, node + 8u)) < 0 ? 1u : 0u;
        if (linkTest != 0u) node = 0u;
    }
    ctx.gpr[2] = linkTest;
    ctx.gpr[3] = node;
}
// 0x08AEFA5C (a0 = ?, f0 =): 0x08AEF8E4(a0, sp, sp + 4) fills two words; f0 is 0.0 unless it returned non-zero, in which case the signed half at
// 0x08D41AD0 + 0x3A4 + 2 * ((first << 5) + second) (first = sp + 0, second = sp + 4) is converted to float and multiplied by the float at
// 0x08CB6160.
void func_08AEFA5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}});
    const u32 found = call_set(rt, ctx, 0x08AEF8E4u, {ctx.gpr[4], frame.at(0u), frame.at(0x4u)});
    ctx.fpr[0] = 0.0f;
    if (found != 0u) {
        const u32 first = word(rt, frame.at(0u)), second = word(rt, frame.at(0x4u));
        const u32 entry = 0x08D41AD0u + ((first << 5) + second) * 2u;
        ctx.fpr[1] = static_cast<float>(static_cast<s32>(signed_half(rt, entry + 0x3A4u)));
        ctx.fpr[0] = psp_mul(ctx.fpr[1], float_at(rt, 0x08CB6160u));
    }
}
// 0x08AF10C4: writes the record (a1 as a word, f12 as a float) at the cursor word(a0 + 4) and advances the cursor by 8. When the cursor
// equals word(a0 + 8) it calls 0x08C3EBD8 instead; a null cursor is advanced without a write.
void func_08AF10C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    u32 cursor = word(rt, self + 4u);
    const u32 end = word(rt, self + 8u);
    put_float(rt, frame.at(4u), ctx.fpr[12]);
    put(rt, frame.at(0u), value);
    if (cursor == end) {
        ctx.gpr[2] = end;
        ctx.gpr[3] = cursor;
        call_set(rt, ctx, 0x08C3EBD8u, {self, cursor, frame.at(0u)});
        return;
    }
    const u32 amount = word(rt, frame.at(4u));
    ctx.gpr[2] = amount;
    if (cursor != 0u) {
        put(rt, cursor, value);
        put(rt, cursor + 4u, amount);
        cursor = word(rt, self + 4u);
    }
    cursor += 8u;
    put(rt, self + 4u, cursor);
    ctx.gpr[3] = cursor;
}
void func_08AF8A50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        const u32 self = G[4];
        G[16] = self;
        call_set(rt, ctx, 0x08B537BCu, {word(rt, word(rt, self + 0x2Cu) + 0x30u)});
        u32 flags = word(rt, self);
        if ((flags & 0x20u) != 0u) {
            call_set(rt, ctx, 0x08B5281Cu, {word(rt, self + 0x10u)});
            call_set(rt, ctx, 0x08B5281Cu, {word(rt, self + 0x1Cu)});
            flags = word(rt, self);
        }
        result = ((flags >> 12u) << 12u) | (flags & 0xFDFu);
        put(rt, self, result);
        G[2] = result;
    }
}
void func_08AFBF8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const float p0 = float_at(rt, G[4]);
    const float p1 = float_at(rt, G[4] + 4u);
    const float p2 = float_at(rt, G[4] + 8u);
    const float q0 = float_at(rt, G[5]);
    const float q1 = float_at(rt, G[5] + 4u);
    const float q2 = float_at(rt, G[5] + 8u);
    const float r0 = float_at(rt, G[6]);
    const float r1 = float_at(rt, G[6] + 4u);
    const float r2 = float_at(rt, G[6] + 8u);
    const float x = p2 * q0 - q2 * p0;
    const float y = p1 * q2 - p2 * q1;
    const float z = q1 * p0 - p1 * q0;
    const float partial = y * r0 + x * r1;
    ctx.fpr[0] = partial + z * r2;
}
void func_08B014BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 out = G[5];
    const u32 record = self + 0x6Cu;
    store16(out + 0x52u, signed_half(rt, record));
    u32 index = 0xFFFFFFFFu;
    if (out != 0u) {
        const u32 table = word(rt, word(rt, self + 0x74u));
        index = sext(sra(out - table, 2u) * 0x3CF3CF3Du, 16u);
    }
    const u32 old = signed_half(rt, record);
    if (old == 0xFFFFFFFFu) store16(record + 2u, index);
    store16(record, index);
    const u32 count = word(rt, record + 4u) + 1u;
    put(rt, record + 4u, count);
    G[2] = count;
    G[4] = index;
    G[6] = record;
}
void func_08B0A034(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x40u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x38u}, {16u, 0x30u}, {17u, 0x34u}});
        const u32 self = G[4];
        const u32 other = G[5];
        G[16] = self;
        G[17] = other;
        const u32 buffer = frame.at(0u);
        call_set(rt, ctx, 0x08B09F98u, {buffer, other});
        const u32 found = call_set(rt, ctx, 0x08B09438u, {self, buffer});
        if (found != 0u) result = call_set(rt, ctx, 0x08B096DCu, {other, buffer});
        G[2] = result;
    }
}
void func_08B0A5F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 global = 0x08D473E8u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {16u, 0x0u}, {17u, 0x4u}});
        G[17] = high_half(global);
        const u32 self = G[4];
        G[16] = self;
        call_set(rt, ctx, 0x08B344E0u, {global});
        u32 obj = word(rt, word(rt, self) + 0x110u);
        if (obj != 0u && load8(obj + 0xACu) == 0u) obj = 0u;
        G[16] = obj;
        call_set(rt, ctx, 0x08B3457Cu, {global});
        G[2] = obj;
    }
}
void func_08B1205C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    (void)rt;
    const s32 n = static_cast<s32>(G[4]);
    u32 result = 0x1000u;
    if (n < 0x20) result = 0x20u;
    else if (n < 0x40) result = 0x40u;
    else if (n < 0x80) result = 0x80u;
    else if (n < 0x100) result = 0x100u;
    else if (n < 0x200) result = 0x200u;
    else if (n < 0x400) result = 0x400u;
    else if (n < 0x800) result = 0x800u;
    G[2] = result;
}
void func_08B165AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 a1 = G[5];
    const u32 a2 = G[6];
    const u32 a3 = G[7];
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        G[16] = self;
        G[17] = a3;
        G[18] = a1;
        G[19] = a2;
        call_set(rt, ctx, 0x08B11830u, {self, a1, a2, a3});
        put(rt, self + 0x10u, a3);
        put(rt, self, 0x08CD90B8u);
        put(rt, self + 0xA0u, a1);
        put(rt, self + 0xA4u, a2);
        G[2] = 0x08CD90B8u;
    }
}
void func_08B17178(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        G[16] = self;
        put(rt, self, 0x08CD91A0u);
        call_set(rt, ctx, 0x08B28BE0u, {self + 0x19B0u});
        call_set(rt, ctx, 0x08B28BE0u, {self + 0x1984u});
        call_set(rt, ctx, 0x08B28BE0u, {self + 0x1958u});
        call_set(rt, ctx, 0x08B28BE0u, {self + 0x192Cu});
        call_set(rt, ctx, 0x08B28BE0u, {self + 0x1900u});
        call_set(rt, ctx, 0x08B28BE0u, {self + 0x18D4u});
    }
    tail_call(ctx, 0x08B17FD8u, {self});
}
// func_08B17178 with other constants:
void func_08B17118(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        G[16] = self;
        put(rt, self, 0x08CD91A0u);
        call_set(rt, ctx, 0x08B28BE0u, {self + 0x19B0u});
        call_set(rt, ctx, 0x08B28BE0u, {self + 0x1984u});
        call_set(rt, ctx, 0x08B28BE0u, {self + 0x1958u});
        call_set(rt, ctx, 0x08B28BE0u, {self + 0x192Cu});
        call_set(rt, ctx, 0x08B28BE0u, {self + 0x1900u});
        call_set(rt, ctx, 0x08B28BE0u, {self + 0x18D4u});
    }
    tail_call(ctx, 0x08B17FD8u, {self});
}
void func_08B18D64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    u32 node = word(rt, self);
    put(rt, self + 4u, 0u);
    u32 total = 0u;
    u32 block = 0u;
    for (;;) {
        block = node + 0xCu;
        total = total + word(rt, block + 8u);
        put(rt, self + 4u, total);
        const u32 next = word(rt, node + 0x30u);
        if (next == 0u) break;
        node = next;
    }
    if (total == 0u) {
        put(rt, self + 8u, 0u);
        G[2] = 0u;
        G[3] = 0u;
    } else {
        put(rt, self + 8u, node);
        const u32 first = word(rt, block);
        put(rt, self + 0x10u, 0u);
        put(rt, self + 0xCu, first);
        const u32 second = word(rt, block + 4u);
        put(rt, self + 0x14u, 0u);
        put(rt, self + 0x18u, second);
        G[2] = first;
        G[3] = second;
    }
    G[5] = node;
    G[6] = block;
    G[7] = total;
}
void func_08B285C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 a0 = G[4];
    const u32 a1 = G[5];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        const u32 limit = a1 > 0x8000u ? 0x8000u : a1;
        G[16] = limit;
        const u32 r = call_set(rt, ctx, 0x08B28068u, {a0, a1});
        const u32 t = (r << 2) + 2u;
        const u32 q = static_cast<u32>((static_cast<std::uint64_t>(t) * 0xAAAAAAABull) >> 33);
        G[2] = ((q + 1u + (limit << 1)) << 1) + limit;
    }
}
void func_08B2C720(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 table = G[4];
    const u32 node_ref = G[5];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        G[17] = table;
        G[16] = node_ref;
        const u32 index = call_set(rt, ctx, 0x08B2C4A4u, {table, word(rt, node_ref + 4u) - node_ref});
        const u32 slot = table + index * 4u;
        const u32 node = word(rt, node_ref + 8u);
        const u32 link = word(rt, node_ref + 0xCu);
        if (node == 0u) put(rt, slot + 0x10u, link);
        else put(rt, node + 0xCu, link);
        if (link != 0u) put(rt, link + 8u, node);
        G[2] = slot;
    }
}
// 0x08AF8A50: releases the object at a0+0x2C+0x30 (func_08B537BC). When a0's flags word has 0x20 set, it also releases the
// words at +0x10 and +0x1C (func_08B5281C). Then the flags are written back with the low 12 bits replaced by flags & 0xFDF.
// 0x08AFBF8C: returns in f0 the single-precision sum of three minors of the vectors p (a0) and q (a1), dotted with r (a2):
// (p2*q0 - q2*p0)*r1 + (p1*q2 - p2*q1)*r0 + (q1*p0 - p1*q0)*r2. No calls, no memory writes.
// 0x08B014BC: copies the halfword at a0+0x6C to a1+0x52. Then it writes a 16-bit index to the record at a0+0x6C (and to +0x6E when
// the record held -1): a1's distance from the first word of *(a0+0x74), >> 2, times 0x3CF3CF3D, or -1 when a1 is null. It
// increments the word at a0+0x70 and returns it.
// 0x08B0A034: fills a local buffer with func_08B09F98(buffer, a1), then calls func_08B09438(a0, buffer); when that is nonzero,
// returns func_08B096DC(a1, buffer), else 0.
// 0x08B0A5F0: calls func_08B344E0 with the global at 0x08D473E8, then returns the object at [[a0]+0x110] when its byte at +0xAC is
// nonzero (else 0), after calling func_08B3457C with the same global.
// 0x08B1205C: size class of a0 (signed): 0x20 below 0x20, else the next power of two above it, 0x1000 from 0x800 on.
// 0x08B165AC: calls func_08B11830 with a0-a3, then makes a0 an object with vtable 0x08CD90B8: a3 at +0x10, a1 at +0xA0,
// a2 at +0xA4.
// 0x08B17178: sets the vtable 0x08CD91A0 at a0, runs func_08B28BE0 on the six sub-objects at +0x18D4..+0x19B0, then tail-calls
// func_08B17FD8 with a0.
// 0x08B18D64: walks the chain of nodes from the first word of a0 (the next link is the word at +0x30), storing the running sum of
// each node's word at +0x14 into a0+4. A zero sum clears a0+8; else a0+8 takes the last node, and a0+0xC..+0x18 take the
// two words at that node's +0xC block.
// 0x08B285C8: with s0 = min(a1, 0x8000) (unsigned), calls func_08B28068(a0, a1) and returns
// ((r*4 + 2) / 3 + 1 + 2*s0) * 2 + s0, where r is that call's result (the division is by multiply).
// 0x08B2C720: calls func_08B2C4A4(a0, next-link distance) and gets an index; the slot at a0 + index*4 takes the link at
// +0xC of a1's node (or its +0x10 when a1's +8 is null), and that link's +8 takes the node. Returns the slot.
void func_08B2DD88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = high_half(0x08CE0C78u); G[2] = word(rt, 0x08CE0C78u); G[17] = high_half(0x08D68D64u); G[4] = G[2]; if (static_cast<std::int32_t>(G[2]) >= 0) { call_here(rt, ctx, 0x08C7AF68u); G[3] = 0xFFFFFFFFu; put(rt, 0x08CE0C78u, G[3]); } G[2] = word(rt, 0x08D68D64u); G[4] = G[2]; if (static_cast<std::int32_t>(G[2]) > 0) { call_here(rt, ctx, 0x08C7A9C0u); put(rt, 0x08D68D64u, 0u); } } G[16] = s0; G[17] = s1; }
// 0x08B321C8: once per session (flag byte at 0x08D6916C): calls func_08C7ADF8(0x40000, 0x11, 0, 0x11, 0) and sets the flag when
// it returns >= 0. Returns 1 when the flag is set or that call succeeded, 0 when it failed.
void func_08B321C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 result = 1u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        G[16] = 0x08D70000u;
        if (load8(0x08D6916Cu) == 0u) {
            const u32 status = call_set(rt, ctx, 0x08C7ADF8u, {0x40000u, 0x11u, 0u, 0x11u, 0u});
            if (static_cast<s32>(status) < 0) {
                result = 0u;
            } else {
                store8(0x08D6916Cu, 1u);
                result = 1u;
            }
        }
        G[2] = result;
        G[3] = result;
    }
}
// 0x08B324CC: one-shot state word at 0x08D69168: state 1 calls func_08B32350, state 2 calls func_08B32460, and the word is
// cleared to 0 in every case.
void func_08B324CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        G[16] = 0x08D70000u;
        const u32 state = word(rt, 0x08D69168u);
        if (state != 0u) ctx.gpr[2] = state == 1u ? 1u : 2u;  // the constants the compares leave
        if (state == 1u) {
            call_here(rt, ctx, 0x08B32350u);
        } else if (state == 2u) {
            call_here(rt, ctx, 0x08B32460u);
        }
        put(rt, 0x08D69168u, 0u);
    }
}
void func_08B343D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08B3433Cu); G[4] = 0xFFFFFFFFu; G[5] = 0xFFFFFFFFu; if (static_cast<std::int32_t>(G[2]) >= 0) { G[2] = word(rt, frame.at(8u)); G[4] = word(rt, frame.at(0xCu)); G[6] = word(rt, frame.at(4u)); std::uint64_t wide = static_cast<std::uint64_t>(G[2]) * G[4]; ctx.lo = static_cast<std::uint32_t>(wide); ctx.hi = static_cast<std::uint32_t>(wide >> 32); G[2] = ctx.lo; G[3] = ctx.hi; wide = static_cast<std::uint64_t>(G[2]) * G[6]; ctx.lo = static_cast<std::uint32_t>(wide); ctx.hi = static_cast<std::uint32_t>(wide >> 32); G[5] = ctx.hi; G[4] = ctx.lo; ctx.lo = G[5]; const std::uint64_t accumulator = (static_cast<std::uint64_t>(ctx.hi) << 32 | ctx.lo) + static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(G[6])) * static_cast<std::int32_t>(G[3])); ctx.lo = static_cast<std::uint32_t>(accumulator); ctx.hi = static_cast<std::uint32_t>(accumulator >> 32); G[5] = ctx.lo; } G[2] = G[4]; G[3] = G[5]; } }
// 0x08B39484: initialises the object at a0 (vtables 0x08CDA928 and 0x08CDA8E8, tables 0x08CDA8F8 and 0x08CDA908, zeroed
// fields). Its +0x10 takes the word at a1+4, whose own +4 is incremented when that word is non-null.
void func_08B39484(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 table = 0x08CDA908u;
    put(rt, self, 0x08CDA928u);
    put(rt, self + 4u, 0u);
    store16(self + 8u, 0u);
    put(rt, self + 0xCu, 0x08CDA8F8u);
    const u32 member = word(rt, G[5] + 4u);
    put(rt, self + 0x10u, member);
    if (member != 0u) put(rt, member + 4u, word(rt, member + 4u) + 1u);
    put(rt, self + 0xCu, 0x08CDA8E8u);
    put(rt, self + 0x14u, table);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x1Cu, table);
    put(rt, self + 0x20u, 0u);
    G[2] = 0x08CDA8E8u;
    G[3] = member;
    G[6] = table;
}
// func_08B39484 with other constants:
void func_08B39424(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 table = 0x08CDA908u;
    put(rt, self, 0x08CDA928u);
    put(rt, self + 4u, 0u);
    store16(self + 8u, 0u);
    put(rt, self + 0xCu, 0x08CDA8F8u);
    const u32 member = word(rt, G[5] + 4u);
    put(rt, self + 0x10u, member);
    if (member != 0u) put(rt, member + 4u, word(rt, member + 4u) + 1u);
    put(rt, self + 0xCu, 0x08CDA8E8u);
    put(rt, self + 0x14u, table);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x1Cu, table);
    put(rt, self + 0x20u, 0u);
    G[2] = 0x08CDA8E8u;
    G[3] = member;
    G[6] = table;
}
// 0x08B3F980: if func_08B3F910(a0, a1) is nonzero, returns func_08B3F964(a0, a1, 4); else returns 1 when func_08B36170(a0+4, a1+4)
// is 0, else 0.
void func_08B3F980(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {16u, 0x0u}, {17u, 0x4u}});
    const u32 object = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    call_here(rt, ctx, 0x08B3F910u);
    ctx.gpr[4] = object;
    ctx.gpr[5] = value;
    ctx.gpr[6] = 4u;
    if (ctx.gpr[2] != 0u) {
        call_here(rt, ctx, 0x08B3F964u);
    } else {
        ctx.gpr[4] = object + 4u;
        ctx.gpr[5] = value + 4u;
        call_here(rt, ctx, 0x08B36170u);
        ctx.gpr[2] = ctx.gpr[2] == 0u ? 1u : 0u;
    }
}
// 0x08B52148: loops: while func_08B520F8(a0, sext8(a1)) is 0, it calls func_08B51F74(a0) and returns 0 if that is nonzero.
// Returns 1 once func_08B520F8 succeeds.
void func_08B52148(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 value = sext(G[5], 8u);
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        G[16] = self;
        G[17] = value;
        bool blocked = false;
        u32 found = call_set(rt, ctx, 0x08B520F8u, {self, value});
        while (found == 0u) {
            if (call_set(rt, ctx, 0x08B51F74u, {self}) != 0u) {
                blocked = true;
                break;
            }
            found = call_set(rt, ctx, 0x08B520F8u, {self, value});
        }
        result = blocked ? 0u : 1u;
        G[2] = result;
    }
}
// 0x08B521A8: walks the list from func_08B51F38(a0): each entry's byte at +0xC gates its +4 byte (signed), which is stored at a1
// every step. Returns 1 at the first nonzero stored byte, 0 when the list ends.
void func_08B521A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 out = G[5];
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        G[17] = self;
        G[16] = out;
        for (;;) {
            const u32 entry = call_set(rt, ctx, 0x08B51F38u, {self});
            if (entry == 0u) {
                result = 0u;
                break;
            }
            u32 value = 0u;
            if (load8(entry + 0xCu) != 0u) value = signed_byte(rt, entry + 4u);
            store8(out, value);
            if (value != 0u) {
                result = 1u;
                break;
            }
        }
        G[2] = result;
    }
}
// 0x08B527B4: r = func_08B59AC8(a1); when r != 0 and a2 != 0, calls func_08B79A88(r, a2, a1). Returns r.
void func_08B527B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 a1 = G[5];
    const u32 a2 = G[6];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0xCu}, {16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}});
        const u32 result = call_set(rt, ctx, 0x08B59AC8u, {a1});
        G[16] = result;
        G[17] = a1;
        G[18] = a2;
        if (result != 0u && a2 != 0u) call_set(rt, ctx, 0x08B79A88u, {result, a2, a1});
        G[2] = result;
    }
}
void func_08B54884(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 key = ctx.gpr[5];
    u32 node = word(rt, ctx.gpr[4] + 0x14u);
    u32 remembered = 0u;
    while (node != 0u && key != word(rt, node + 8u)) {
        if (key < word(rt, node + 8u)) {
            remembered = node;
            node = word(rt, node + 0x14u);
        } else {
            node = word(rt, node + 0x10u);
        }
    }
    if (node == 0u) node = remembered;
    ctx.gpr[3] = node;
    ctx.gpr[2] = node;
}
void func_08B5F1F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 node = ctx.gpr[4];
    const u32 head_slot = ctx.gpr[5];
    const u32 replacement = word(rt, node + 0xCu);
    const u32 inner = word(rt, replacement + 8u);
    put(rt, node + 0xCu, inner);
    if (inner != 0u) put(rt, inner + 4u, node);
    const u32 parent = word(rt, node + 4u);
    put(rt, replacement + 4u, parent);
    const u32 head = word(rt, head_slot);
    if (node == head) {
        put(rt, head_slot, replacement);
        ctx.gpr[2] = parent;
        ctx.gpr[3] = head;
    } else {
        const u32 parent_child = word(rt, parent + 8u);
        ctx.gpr[3] = parent;
        ctx.gpr[2] = parent_child;
        if (node == parent_child) put(rt, parent + 8u, replacement);
        else put(rt, parent + 0xCu, replacement);
    }
    put(rt, node + 4u, replacement);
    put(rt, replacement + 8u, node);
}
void func_08B5F258(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 node = ctx.gpr[4];
    const u32 head_slot = ctx.gpr[5];
    const u32 replacement = word(rt, node + 8u);
    const u32 inner = word(rt, replacement + 0xCu);
    put(rt, node + 8u, inner);
    if (inner != 0u) put(rt, inner + 4u, node);
    const u32 parent = word(rt, node + 4u);
    put(rt, replacement + 4u, parent);
    const u32 head = word(rt, head_slot);
    if (node == head) {
        put(rt, head_slot, replacement);
        ctx.gpr[2] = parent;
        ctx.gpr[3] = head;
    } else {
        const u32 parent_child = word(rt, parent + 0xCu);
        ctx.gpr[3] = parent;
        ctx.gpr[2] = parent_child;
        if (node == parent_child) put(rt, parent + 0xCu, replacement);
        else put(rt, parent + 8u, replacement);
    }
    put(rt, node + 4u, replacement);
    put(rt, replacement + 0xCu, node);
}
// Tree lookup for key a1, root at word(a0+0x14); a node's key is at +8, its children at +0x10 (keys at or above the node's)
// and +0x14 (below it, and the node is remembered). v0 is the node holding the key, else the last remembered node, else 0.
// Splice node a0 out of the tree whose head slot is a1: its +0xC child takes its place under its parent (+4, or the head slot
// when the node is the head), and the node becomes that child's +8 child.
// Mirror of func_08B5F1F8 on the +8 / +0xC links: node a0 is spliced out of the tree whose head slot is a1, its +8 child
// taking its place under its parent (+4, or the head slot when the node is the head); the node becomes that child's +0xC child.
void func_08B64FC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CDC170u);
        call(rt, ctx, 0x08B61BC8u, {self + 8u});
        const u32 flag = load8(self + 0xCu);
        ctx.gpr[2] = flag;
        if (flag != 0u) {
            const u32 member = word(rt, self + 0x18u);
            if (member != 0u) call(rt, ctx, 0x08B61FC0u, {member});
        }
    }
    tail_call(ctx, 0x08B5C280u, {self});
}
void func_08B65038(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CDC170u);
        call(rt, ctx, 0x08B61BC8u, {self + 8u});
        const u32 flag = load8(self + 0xCu);
        ctx.gpr[2] = flag;
        if (flag != 0u) {
            const u32 member = word(rt, self + 0x18u);
            if (member != 0u) call(rt, ctx, 0x08B61FC0u, {member});
        }
    }
    tail_call(ctx, 0x08B5C280u, {self});
}
// Walk the list headed at a0+0x18: each node goes to 0x08B64654 after its successor is read, unless 0x08B60804(node+0xC, -1)
// reports it still in use (v0 != 0). The head is then cleared.
void func_08B653DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 owner = ctx.gpr[4];
    u32 node = word(rt, owner + 0x18u);
    while (node != 0u) {
        ctx.gpr[4] = node + 0xCu;
        ctx.gpr[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08B60804u);
        ctx.gpr[4] = node;
        if (ctx.gpr[2] != 0u) break;
        const u32 next = word(rt, node);
        call_here(rt, ctx, 0x08B64654u);
        node = next;
    }
    put(rt, owner + 0x18u, 0u);
}
// Fill the record at a1 (-1, a2, a3, a0 at +0xC, flags 0x7FA at +0x10), set the value 0x08C7A888(a0) returns at 0x08D72CEC, link
// the record at the head 0x08D72CF8 (old head at +0x14), then tail-call 0x08C7A8A8 with that value as a0.
void func_08B768A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 record = ctx.gpr[5];
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[2] = 0x7FAu;
    put(rt, record + 0xCu, ctx.gpr[4]);
    put(rt, record, ctx.gpr[3]);
    put(rt, record + 4u, ctx.gpr[6]);
    put(rt, record + 8u, ctx.gpr[7]);
    put(rt, record + 0x10u, ctx.gpr[2]);
    call_here(rt, ctx, 0x08C7A888u);
    const u32 value = ctx.gpr[2];
    ctx.gpr[5] = high_half(0x08D72CF8u);
    ctx.gpr[3] = word(rt, 0x08D72CF8u);
    ctx.gpr[4] = value;
    put(rt, record + 0x14u, ctx.gpr[3]);
    ctx.gpr[3] = high_half(0x08D72CECu);
    put(rt, 0x08D72CF8u, record);
    put(rt, 0x08D72CECu, value);
    jump(ctx, 0x08C7A8A8u);
}
// When the halfword at a0+0xE has bit 0 clear: call 0x08AF802C(a0), then tail-call the function at a2 with a0 = a1 and a1 = the
// result. Otherwise return.
void func_08BA5FA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    u32 continuation = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {16u, 0x0u}, {17u, 0x4u}});
        const u32 object = ctx.gpr[4];
        const u32 target = ctx.gpr[5];
        continuation = ctx.gpr[6];
        const u32 flag = load16(object + 0xEu) & 1u;
        ctx.gpr[2] = flag;
        if (flag == 0u) {
            call_here(rt, ctx, 0x08AF802Cu);
            ctx.gpr[4] = target;
            ctx.gpr[5] = ctx.gpr[2];
            ctx.gpr[25] = continuation;
            tail = true;
        }
    }
    if (tail) jump(ctx, continuation);
}
void func_08BDD878(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    destroy_range(rt, ctx, 0x08BDD7D8u, 4u, 8u, 0x10u, frame.at(0x0u));
}
// Walk the 0x10-byte records from a0 up to a1: 0x08BDD7D8(word(+4), word(+8), &frame[0]) for each, then 0x08B35254(word(+4))
// when that pointer is not null.
void func_08BDDC68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[5]; G[16] = G[4]; while (G[16] != G[17]) { G[4] = word(rt, G[16] + 0x4u); G[5] = word(rt, G[16] + 0x8u); G[6] = frame.at(0u); call_here(rt, ctx, 0x08BDD7D8u); G[2] = word(rt, G[16] + 0x4u); G[16] += 0x10u; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B35254u); } } G[16] = s0; G[17] = s1; }
void func_08C0DC90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    destroy_range(rt, ctx, 0x08BE5888u, 0u, 4u, 0xCu, frame.at(0x0u));
}
void func_08C0DCF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    destroy_range(rt, ctx, 0x08BE5888u, 0u, 4u, 0xCu, frame.at(0x0u));
}
// Merge the pair (word(a1), word(a1+4)) into the pairs below a1, writing downwards from a0. A pair moves up one slot while its
// +0x134 key is below the one being placed (equal keys: the second word decides); the pair goes in the slot it stops at.
void func_08BF8E6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = word(rt, ctx.gpr[5]);
    const u32 first_tail = word(rt, ctx.gpr[5] + 4u);
    u32 out = ctx.gpr[4];
    u32 source = ctx.gpr[4] - 8u;
    for (;;) {
        const u32 element = word(rt, source);
        const s32 key_first = static_cast<s32>(word(rt, first + 0x134u));
        const s32 key_element = static_cast<s32>(word(rt, element + 0x134u));
        if (key_first < key_element) {
            // moves
        } else if (key_element < key_first) {
            ctx.gpr[2] = 0u;
            ctx.gpr[3] = static_cast<u32>(key_element);
            break;
        } else {
            const u32 source_tail = word(rt, source + 4u);
            ctx.gpr[3] = source_tail;
            if (!(static_cast<s32>(first_tail) < static_cast<s32>(source_tail))) {
                ctx.gpr[2] = 0u;
                break;
            }
        }
        put(rt, out + 4u, word(rt, source + 4u));
        put(rt, out, element);
        out = source;
        source -= 8u;
    }
    put(rt, out, first);
    put(rt, out + 4u, first_tail);
}
void func_08C02658(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_range(rt, ctx, 0x08A1A718u, 4u);
}
void func_08C06694(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_range(rt, ctx, 0x0896418Cu, 0x10u);
}
void func_08C124BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_range(rt, ctx, 0x089FA280u, 0x10u);
}
// For each 0xC-byte element from a0 up to a1: 0x08C0E654(element, a2), except when the element is a2 itself.
void func_08C0E814(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[6]; if (G[4] != G[5]) { G[2] = G[4]; G[16] = G[4]; do { G[4] = G[2]; G[5] = G[17]; if (G[17] != G[2]) call_here(rt, ctx, 0x08C0E654u); G[2] = G[16] + 0xCu; G[16] = G[2]; } while (G[2] != G[18]); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// Tear down the tree at a1 (its owner is a0): each node's +0xC subtree is torn down by this function first, then the node is
// freed with 0x08A5BC54(node, 0x18, 4), and the walk continues along +8.
void func_08C1EC60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 owner = ctx.gpr[4];
    u32 node = ctx.gpr[5];
    if (node != 0u) {
        do {
            ctx.gpr[5] = word(rt, node + 0xCu);
            ctx.gpr[4] = owner;
            call_here(rt, ctx, 0x08C1EC60u);
            const u32 next = word(rt, node + 8u);
            ctx.gpr[4] = node;
            ctx.gpr[5] = 0x18u;
            ctx.gpr[6] = 4u;
            call_here(rt, ctx, 0x08A5BC54u);
            node = next;
        } while (node != 0u);
    }
}
// Free every node of the circular list headed at a0: 0x08A5B9EC(node+8) then 0x08A5BC54(node, 0xC, 4), node by node, until
// the walk comes back to the head.
void func_08C1F510(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = word(rt, G[4]); G[18] = G[4]; if (G[17] != G[4]) { G[16] = word(rt, G[17]); for (;;) { G[4] = G[17] + 8u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; G[5] = 0xCu; G[6] = 4u; G[17] = G[16]; call_here(rt, ctx, 0x08A5BC54u); if (G[18] == G[16]) break; G[16] = word(rt, G[17]); } } } G[16] = s0; G[17] = s1; G[18] = s2; }
// Free every node of the circular list headed at a0: 0x08A5B9EC(node+8) then 0x08A5BC54(node, 0xC, 4), node by node, until
// the walk comes back to the head.
void func_08C2AF5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = word(rt, G[4]); G[18] = G[4]; if (G[17] != G[4]) { G[16] = word(rt, G[17]); for (;;) { G[4] = G[17] + 8u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; G[5] = 0xCu; G[6] = 4u; G[17] = G[16]; call_here(rt, ctx, 0x08A5BC54u); if (G[18] == G[16]) break; G[16] = word(rt, G[17]); } } } G[16] = s0; G[17] = s1; G[18] = s2; }
// Free every node of the circular list headed at a0: 0x08A5B9EC(node+8) then 0x08A5BC54(node, 0xC, 4), node by node, until
// the walk comes back to the head.
void func_08C2F9F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = word(rt, G[4]); G[18] = G[4]; if (G[17] != G[4]) { G[16] = word(rt, G[17]); for (;;) { G[4] = G[17] + 8u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; G[5] = 0xCu; G[6] = 4u; G[17] = G[16]; call_here(rt, ctx, 0x08A5BC54u); if (G[18] == G[16]) break; G[16] = word(rt, G[17]); } } } G[16] = s0; G[17] = s1; G[18] = s2; }
// Free every node of the circular list headed at a0: 0x08A5B9EC(node+8) then 0x08A5BC54(node, 0xC, 4), node by node, until
// the walk comes back to the head.
void func_08C35220(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = word(rt, G[4]); G[18] = G[4]; if (G[17] != G[4]) { G[16] = word(rt, G[17]); for (;;) { G[4] = G[17] + 8u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; G[5] = 0xCu; G[6] = 4u; G[17] = G[16]; call_here(rt, ctx, 0x08A5BC54u); if (G[18] == G[16]) break; G[16] = word(rt, G[17]); } } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08C25238(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    construct_range(rt, ctx, 0x08A6972Cu, 4u);
}
// For each 4-byte slot from a1 back to a0 (source a0, end a1, destination a2): 0x08B88F44(dest, source) unless the destination
// is null. v0 is the destination after the last slot.
void func_08C30DAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[4]; G[16] = G[6]; if (G[4] != G[5]) { do { G[5] = G[17]; G[4] = G[16]; G[17] += 0x4u; if (G[16] != 0u) call_here(rt, ctx, 0x08B88F44u); G[16] += 0x4u; } while (G[18] != G[17]); } G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// Copy the 0x10-byte record at a2 into the one at a0: 0x08A6972C(a0) first, then the words at +0 and +4 (and +0xC after
// 0x08B88F44(a0+0xC, a2+8)).
void func_08C2BB2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 record = ctx.gpr[4];
    const u32 source = ctx.gpr[6];
    call_here(rt, ctx, 0x08A6972Cu);
    const u32 first = word(rt, source);
    const u32 second = word(rt, source + 4u);
    const u32 dest = record + 4u;
    put(rt, record + 4u, first);
    ctx.gpr[4] = record + 0xCu;
    ctx.gpr[5] = source + 8u;
    put(rt, dest + 4u, second);
    call_here(rt, ctx, 0x08B88F44u);
    ctx.gpr[2] = word(rt, source + 0xCu);
    put(rt, dest + 0xCu, ctx.gpr[2]);
}
// One insertion step of a sort over 8-byte records (value at +0, float key at +4): the record at a1 is written into the slot
// a0 after the records above it whose float is greater, each of those moving up one slot.
void func_08C3E7E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 hole = ctx.gpr[4];
    u32 cursor = hole - 8u;
    ctx.fpr[1] = float_at(rt, ctx.gpr[5] + 4u);
    ctx.fpr[0] = float_at(rt, cursor + 4u);
    const bool less = ctx.fpr[1] < ctx.fpr[0];
    const u32 key = word(rt, ctx.gpr[5]);
    if (less) {
        u32 compare = hole - 0xCu;
        for (;;) {
            ctx.gpr[2] = word(rt, cursor);
            ctx.gpr[3] = word(rt, cursor + 4u);
            const u32 source = cursor;
            put(rt, hole, ctx.gpr[2]);
            cursor -= 8u;
            put(rt, hole + 4u, ctx.gpr[3]);
            hole = source;
            ctx.fpr[0] = float_at(rt, compare);
            const bool more = ctx.fpr[1] < ctx.fpr[0];
            compare -= 8u;
            if (!more) break;
        }
    }
    put_float(rt, hole + 4u, ctx.fpr[1]);
    put(rt, hole, key);
}
// For each 8-byte slot from a0 up to a1: call the first vtable method of the object in the slot with (object, a2). v0 is a2.
void func_08C3EB78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[6]; G[16] = G[4]; if (G[4] != G[5]) { G[4] = word(rt, G[16]); for (;;) { G[5] = G[17]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3]); G[16] += 8u; call_here(rt, ctx, G[2]); if (G[18] == G[16]) break; G[4] = word(rt, G[16]); } } G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// Set the vtable word at a0 to 0x08CD7000; if the object at +8 is set, call its first vtable method with (object, word(a0+4)) and
// clear the links at +4 and +8. Then tail-call 0x08AF20E8(a0).
void func_08C3F180(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CD7000u;
    put(rt, self, ctx.gpr[2]);
    const u32 object = word(rt, self + 8u);
    ctx.gpr[3] = object;
    ctx.gpr[4] = object;
    if (object != 0u) {
        ctx.gpr[3] = word(rt, object);
        ctx.gpr[2] = word(rt, ctx.gpr[3]);
        ctx.gpr[5] = word(rt, self + 4u);
        call_here(rt, ctx, ctx.gpr[2]);
        put(rt, self + 8u, 0u);
        put(rt, self + 4u, 0u);
    }
    ctx.gpr[4] = self;
    jump(ctx, 0x08AF20E8u);
}
// Binary search over the pointer table from a0 to a1 (4 bytes an entry, the halfword at +4 of each entry is the key): v0 is the
// first entry whose key is not below word(a2) (signed compare). a3 is stored at byte 0 of the frame.
void func_08C422AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[5] -= ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    u32 count = sra(ctx.gpr[5], 2u);
    u32 base = ctx.gpr[4];
    store8(frame.at(0u), ctx.gpr[7]);
    if (static_cast<s32>(count) > 0) {
        const s32 key = static_cast<s32>(word(rt, ctx.gpr[6]));
        u32 half = sra(count, 1u);
        do {
            const u32 probe = base + (half << 2);
            const u32 entry = word(rt, probe);
            count -= half;
            const bool below = static_cast<s32>(load16(entry + 4u)) < key;
            count -= 1u;
            if (below) base = probe + 4u;
            else count = half;
            half = sra(count, 1u);
        } while (static_cast<s32>(count) > 0);
    }
    ctx.gpr[3] = count;
    ctx.gpr[2] = base;
}
void func_08C4AFB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 src = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    u32 dst = ctx.gpr[6];
    if (src != end) {
        do {
            const u32 next = src + 0x18u;
            if (dst != 0u) {
                const u32 w0 = word(rt, src);
                const u32 w1 = word(rt, src + 4u);
                const u32 w2 = word(rt, src + 8u);
                const u32 w3 = word(rt, src + 0xCu);
                const u32 w4 = word(rt, src + 0x10u);
                const u32 w5 = word(rt, src + 0x14u);
                put(rt, dst, w0);
                put(rt, dst + 4u, w1);
                put(rt, dst + 8u, w2);
                put(rt, dst + 0xCu, w3);
                put(rt, dst + 0x10u, w4);
                put(rt, dst + 0x14u, w5);
                ctx.gpr[3] = w1;
            }
            src = next;
            dst += 0x18u;
        } while (src != end);
    }
    ctx.gpr[2] = dst;
}
void func_08C7452C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 entry_s0 = ctx.gpr[16];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = ctx.gpr[4];
        const u32 flag = word(rt, self + 8u);
        ctx.gpr[2] = flag;
        if (static_cast<std::int32_t>(flag) < 0) {
            ctx.gpr[6] = 0u;
            tail = true;
        } else {
            if (self != 0x08D77498u) {
                ctx.gpr[4] = self + 8u;
                ctx.gpr[5] = 1u;
                call_here(rt, ctx, 0x08B6085Cu);
            }
            ctx.gpr[2] = self + 0xCu;
        }
    }
    ctx.gpr[16] = entry_s0;
    if (tail) jump(ctx, 0x08C74458u);
}
// Copies 0x18-byte records (six words) from [a0, a1) to the destination a2, record after record; a null destination
// skips the copy but still advances it. Returns the destination after the last record in v0 (a2 when a0 == a1).
// Let flag = word(a0 + 8). If flag < 0: tail-jump to 08C74458 with a0, a1 unchanged and a2 = 0.
// Otherwise, unless a0 is the fixed object 0x08D77498, call 08B6085C(a0 + 8, 1). Returns a0 + 0xC in v0.
void func_08C75770(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    release_shared(rt, ctx, frame.at(0x0u));
}
void func_08C757D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    release_shared(rt, ctx, frame.at(0x0u));
}
void func_08C76274(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const u32 fourth = ctx.gpr[7];
    u32 extra;
    {
        GuestFrame frame(ctx, 0x20u);
        extra = call(rt, ctx, 0x08B35F60u, {fourth});
    }
    tail_call(ctx, 0x08C75FF8u, {first, second, third, fourth, extra});
}
// Calls 08C7835C(a0 + 0xC). Then tail-jumps to 08C54CFC(target, a1), where vtable = word(a0), target = a0 +
// word(vtable - 0xC), and a1 = 0 if the call returned non-zero, else word(target + 0x14) | 4. v0 = vtable.
void func_08C78514(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 entry_s0 = ctx.gpr[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = ctx.gpr[4];
        ctx.gpr[4] = self + 0xCu;
        call_here(rt, ctx, 0x08C7835Cu);
        const bool ok = ctx.gpr[2] != 0u;
        const u32 vtable = word(rt, self);
        const u32 target = self + word(rt, vtable - 0xCu);
        u32 flags = 0u;
        if (!ok) {
            flags = word(rt, target + 0x14u) | 4u;
        }
        ctx.gpr[2] = vtable;
        ctx.gpr[4] = target;
        ctx.gpr[5] = flags;
    }
    ctx.gpr[16] = entry_s0;
    jump(ctx, 0x08C54CFCu);
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_189
} // namespace gt::game

#define HOT189(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_189::name, gt::ReturnKind::kind)
HOT189(0x088040ACu, func_088040AC, Word);
// HOT189(0x0880BAD8u, func_0880BAD8, Word);  // no comparable synthetic case yet
HOT189(0x0881A664u, func_0881A664, Word);
HOT189(0x08844530u, func_08844530, Word);
HOT189(0x08845694u, func_08845694, Word);
HOT189(0x088294D8u, func_088294D8, Word);
HOT189(0x08829538u, func_08829538, Word);
// HOT189(0x08829D98u, func_08829D98, Word);  // no comparable synthetic case yet
// HOT189(0x08829DF8u, func_08829DF8, Word);  // no comparable synthetic case yet
// HOT189(0x0882A278u, func_0882A278, Word);  // no comparable synthetic case yet
HOT189(0x0885E5BCu, func_0885E5BC, Word);
HOT189(0x0887E430u, func_0887E430, Word);
HOT189(0x0887E630u, func_0887E630, Word);
HOT189(0x0887E690u, func_0887E690, Word);
HOT189(0x0887E7C0u, func_0887E7C0, Word);
HOT189(0x08884DF4u, func_08884DF4, Word);
HOT189(0x08884E54u, func_08884E54, Word);
HOT189(0x0888BA60u, func_0888BA60, Word);
HOT189(0x0889095Cu, func_0889095C, Word);
HOT189(0x08890AC0u, func_08890AC0, Word);
HOT189(0x08890B44u, func_08890B44, Word);
// HOT189(0x08893DD0u, func_08893DD0, Word);  // no comparable synthetic case yet
HOT189(0x08893E30u, func_08893E30, Word);
HOT189(0x088A5F00u, func_088A5F00, Word);
// HOT189(0x088BBCF8u, func_088BBCF8, Float);  // no comparable synthetic case yet
// HOT189(0x088BBD58u, func_088BBD58, Float);  // no comparable synthetic case yet
HOT189(0x088CF108u, func_088CF108, Word);
HOT189(0x088D0F38u, func_088D0F38, Word);
HOT189(0x088D60B4u, func_088D60B4, Word);
HOT189(0x088DA9E0u, func_088DA9E0, Word);
// HOT189(0x088DE874u, func_088DE874, Word);  // a synthetic case mismatched: to fix
// HOT189(0x088E4754u, func_088E4754, Word);  // no comparable synthetic case yet
HOT189(0x088E4AA8u, func_088E4AA8, Word);
HOT189(0x088EB3B0u, func_088EB3B0, Word);
HOT189(0x088EB754u, func_088EB754, Word);
HOT189(0x088ECC74u, func_088ECC74, Word);
HOT189(0x088EE660u, func_088EE660, Word);
HOT189(0x088EF210u, func_088EF210, Word);
// HOT189(0x088F2D38u, func_088F2D38, Word);  // no comparable synthetic case yet
HOT189(0x088F32A4u, func_088F32A4, Word);
HOT189(0x088F66F8u, func_088F66F8, Word);
HOT189(0x088FFFF8u, func_088FFFF8, Word);
// HOT189(0x08905F54u, func_08905F54, Word);  // no comparable synthetic case yet
HOT189(0x08905FD8u, func_08905FD8, Word);
HOT189(0x08916408u, func_08916408, Word);
HOT189(0x089200F4u, func_089200F4, Word);
HOT189(0x08927E4Cu, func_08927E4C, Word);
HOT189(0x0892BC60u, func_0892BC60, Word);
HOT189(0x08932BFCu, func_08932BFC, Word);
HOT189(0x08932CE0u, func_08932CE0, Word);
HOT189(0x0893C2C0u, func_0893C2C0, Word);
HOT189(0x08941978u, func_08941978, Word);
HOT189(0x08947BA4u, func_08947BA4, Float);
HOT189(0x089797C0u, func_089797C0, Word);
HOT189(0x0897D8D0u, func_0897D8D0, Word);
HOT189(0x0897D9D8u, func_0897D9D8, Word);
HOT189(0x08993F6Cu, func_08993F6C, Word);
HOT189(0x0899A300u, func_0899A300, Word);
HOT189(0x0899BC2Cu, func_0899BC2C, Word);
HOT189(0x089CE03Cu, func_089CE03C, Word);
HOT189(0x089CE564u, func_089CE564, Word);
HOT189(0x089CE6F0u, func_089CE6F0, Word);
HOT189(0x089CEB44u, func_089CEB44, Word);
HOT189(0x089CECD0u, func_089CECD0, Word);
HOT189(0x089CEE5Cu, func_089CEE5C, Word);
HOT189(0x089CE9B8u, func_089CE9B8, Word);
HOT189(0x089FCE28u, func_089FCE28, Word);
HOT189(0x08A2DCE0u, func_08A2DCE0, Word);
HOT189(0x08A0085Cu, func_08A0085C, Word);
HOT189(0x08A0095Cu, func_08A0095C, Word);
HOT189(0x08A00B0Cu, func_08A00B0C, Word);
HOT189(0x08A0AF00u, func_08A0AF00, Word);
HOT189(0x08A0CFC4u, func_08A0CFC4, Word);
HOT189(0x08A330E0u, func_08A330E0, Word);
HOT189(0x08A332D0u, func_08A332D0, Word);
HOT189(0x08A444FCu, func_08A444FC, Word);
// HOT189(0x08A4CD1Cu, func_08A4CD1C, Word);  // no comparable synthetic case yet
HOT189(0x08A50FCCu, func_08A50FCC, Word);
HOT189(0x08A56824u, func_08A56824, Word);
HOT189(0x08A5623Cu, func_08A5623C, Word);
HOT189(0x08A569C4u, func_08A569C4, Word);
HOT189(0x08A5EB6Cu, func_08A5EB6C, Word);
HOT189(0x08A83D10u, func_08A83D10, Word);
HOT189(0x08A5EC30u, func_08A5EC30, Word);
HOT189(0x08A690E4u, func_08A690E4, Word);
HOT189(0x08A6B5E0u, func_08A6B5E0, Word);
HOT189(0x08A7107Cu, func_08A7107C, Word);
HOT189(0x08A83DD4u, func_08A83DD4, Word);
HOT189(0x08A89DA8u, func_08A89DA8, Word);
HOT189(0x08A8C628u, func_08A8C628, Word);
HOT189(0x08AA0CACu, func_08AA0CAC, Word);
// HOT189(0x08AA6178u, func_08AA6178, Word);  // no comparable synthetic case yet
HOT189(0x08AB022Cu, func_08AB022C, Word);
HOT189(0x08AB19B0u, func_08AB19B0, Word);
HOT189(0x08AB2F10u, func_08AB2F10, Word);
HOT189(0x08AB5A08u, func_08AB5A08, Word);
HOT189(0x08AB634Cu, func_08AB634C, Word);
HOT189(0x08AB836Cu, func_08AB836C, Word);
HOT189(0x08ABA0BCu, func_08ABA0BC, Word);
HOT189(0x08AC2EECu, func_08AC2EEC, Word);
// HOT189(0x08AC7428u, func_08AC7428, Word);  // no comparable synthetic case yet
HOT189(0x08AD6C34u, func_08AD6C34, Word);
HOT189(0x08AD6BD4u, func_08AD6BD4, Word);
HOT189(0x08AD8754u, func_08AD8754, Word);
HOT189(0x08AD8D54u, func_08AD8D54, Word);
HOT189(0x08ADAEECu, func_08ADAEEC, Word);
HOT189(0x08ADB33Cu, func_08ADB33C, Word);
HOT189(0x08ADEB40u, func_08ADEB40, Word);
HOT189(0x08AE6E94u, func_08AE6E94, Word);
HOT189(0x08AEFA5Cu, func_08AEFA5C, Float);
HOT189(0x08AF10C4u, func_08AF10C4, Word);
HOT189(0x08AF8A50u, func_08AF8A50, Word);
HOT189(0x08AFBF8Cu, func_08AFBF8C, Float);
HOT189(0x08B014BCu, func_08B014BC, Word);
HOT189(0x08B0A034u, func_08B0A034, Word);
HOT189(0x08B0A5F0u, func_08B0A5F0, Word);
HOT189(0x08B1205Cu, func_08B1205C, Word);
HOT189(0x08B165ACu, func_08B165AC, Word);
HOT189(0x08B17178u, func_08B17178, Word);
HOT189(0x08B17118u, func_08B17118, Word);
HOT189(0x08B18D64u, func_08B18D64, Word);
HOT189(0x08B285C8u, func_08B285C8, Word);
HOT189(0x08B2C720u, func_08B2C720, Word);
// HOT189(0x08B2DD88u, func_08B2DD88, Word);  // no comparable synthetic case yet
HOT189(0x08B321C8u, func_08B321C8, Word);
HOT189(0x08B324CCu, func_08B324CC, Word);
// HOT189(0x08B343D0u, func_08B343D0, DoubleWord);  // no comparable synthetic case yet
HOT189(0x08B39484u, func_08B39484, Word);
HOT189(0x08B39424u, func_08B39424, Word);
HOT189(0x08B3F980u, func_08B3F980, Word);
HOT189(0x08B52148u, func_08B52148, Word);
HOT189(0x08B521A8u, func_08B521A8, Word);
HOT189(0x08B527B4u, func_08B527B4, Word);
HOT189(0x08B54884u, func_08B54884, Word);
HOT189(0x08B5F1F8u, func_08B5F1F8, Word);
HOT189(0x08B5F258u, func_08B5F258, Word);
HOT189(0x08B64FC4u, func_08B64FC4, Word);
HOT189(0x08B65038u, func_08B65038, Word);
HOT189(0x08B653DCu, func_08B653DC, Word);
HOT189(0x08B768A4u, func_08B768A4, Word);
HOT189(0x08BA5FA0u, func_08BA5FA0, Word);
HOT189(0x08BDD878u, func_08BDD878, Word);
// HOT189(0x08BDDC68u, func_08BDDC68, Word);  // no comparable synthetic case yet
HOT189(0x08C0DC90u, func_08C0DC90, Word);
HOT189(0x08C0DCF0u, func_08C0DCF0, Word);
HOT189(0x08BF8E6Cu, func_08BF8E6C, Word);
HOT189(0x08C02658u, func_08C02658, Word);
HOT189(0x08C06694u, func_08C06694, Word);
HOT189(0x08C124BCu, func_08C124BC, Word);
// HOT189(0x08C0E814u, func_08C0E814, Word);  // no comparable synthetic case yet
HOT189(0x08C1EC60u, func_08C1EC60, Word);
// HOT189(0x08C1F510u, func_08C1F510, Word);  // no comparable synthetic case yet
// HOT189(0x08C2AF5Cu, func_08C2AF5C, Word);  // no comparable synthetic case yet
// HOT189(0x08C2F9F0u, func_08C2F9F0, Word);  // no comparable synthetic case yet
// HOT189(0x08C35220u, func_08C35220, Word);  // no comparable synthetic case yet
HOT189(0x08C25238u, func_08C25238, Word);
// HOT189(0x08C30DACu, func_08C30DAC, Word);  // no comparable synthetic case yet
HOT189(0x08C2BB2Cu, func_08C2BB2C, Word);
HOT189(0x08C3E7E0u, func_08C3E7E0, Word);
// HOT189(0x08C3EB78u, func_08C3EB78, Word);  // no comparable synthetic case yet
HOT189(0x08C3F180u, func_08C3F180, Word);
HOT189(0x08C422ACu, func_08C422AC, Word);
HOT189(0x08C4AFB4u, func_08C4AFB4, Word);
HOT189(0x08C7452Cu, func_08C7452C, Word);
HOT189(0x08C75770u, func_08C75770, Word);
HOT189(0x08C757D8u, func_08C757D8, Word);
HOT189(0x08C76274u, func_08C76274, Word);
HOT189(0x08C78514u, func_08C78514, Word);
