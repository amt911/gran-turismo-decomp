// Hot batch 205: forty-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_205 {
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
// A `jal` with a0.. loaded from `arguments` first (the registers the original sets before it); v0 / v1 / f0 as the callee left them.
u32 call_args(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    call_here(rt, ctx, target);
    return ctx.gpr[2];
}
// A `lw v0, slot(vtable); jalr v0` call: v0 holds the target when the callee starts.
u32 call_virtual(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = target;
    call_here(rt, ctx, target);
    return ctx.gpr[2];
}
// Two bound member calls in a row (a1 holds both: function +0x14 / adjustment +0x18, function +0x1C / adjustment +0x20; an odd
// adjustment marks a virtual one): the first is called on a2 (+ the adjustment), the second on its result (+ its adjustment)
// with a0 as the argument. Answers a0.
void call_bound_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 bound = ctx.gpr[5];
    const u32 base = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    const u32 first_adjust = word(rt, bound + 0x18u);
    const u32 first_this = base + sra(first_adjust, 1);
    const u32 first_function = word(rt, bound + 0x14u);
    u32 first_target = first_function;
    if ((first_adjust & 1u) != 0u) first_target = word(rt, word(rt, first_this) + first_function);
    const u32 result = call_virtual(rt, ctx, first_target, {first_this, first_function});
    const u32 second_adjust = word(rt, bound + 0x20u);
    const u32 second_this = result + sra(second_adjust, 1);
    u32 second_target = word(rt, bound + 0x1Cu);
    if ((second_adjust & 1u) != 0u) second_target = word(rt, word(rt, second_this) + second_target);
    call_virtual(rt, ctx, second_target, {self, second_this});
    ctx.gpr[2] = self;
}
// Descent of a binary tree (header at a0 + 4, root at +8, children at +0xC (smaller) and +8, key string at +0x10 whose length is the
// word before its data) for the lowest node whose key is not below the string a1 points at (compared by 0x08B36170 over the
// shorter length, then by length); the header when none.
void lower_bound_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 tree = ctx.gpr[4];
    const u32 key_ref = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    u32 node = word(rt, tree + 8u);
    u32 result = tree + 4u;
    if (node != 0u) {
        const u32 key = word(rt, key_ref);
        do {
            const u32 text = word(rt, node + 0x10u);
            const u32 length = word(rt, text - 0xCu);
            const u32 key_length = word(rt, key - 0xCu);
            const u32 shorter = key_length < length ? key_length : length;
            s32 order = static_cast<s32>(length - key_length);
            const u32 compared = call_args(rt, ctx, 0x08B36170u, {text, key, shorter});
            if (compared != 0u) order = static_cast<s32>(compared);
            if (order < 0) {
                node = word(rt, node + 0xCu);
            } else {
                result = node;
                node = word(rt, node + 8u);
            }
        } while (node != 0u);
    }
    ctx.gpr[2] = result;
}
// A function-local static object: once the guard byte at `guard` is clear and its acquire (0x08B6441C) succeeds, the object at
// `slot` is constructed (`construct` with the type text and `size`), gets the vtable `vtable` and 4 at +0x10, and 0x08B9D88C
// registers it; the guard is then released by a tail call to 0x08B64494 (a0 = guard) that leaves v0 as the last call put it.
void init_static_object(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 guard, u32 slot, u32 text, u32 size,
                        u32 construct, u32 vtable) {
    bool release = false;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 0x08D70000u;
        ctx.gpr[3] = sext(rt.memory().load8(guard), 8);
        ctx.gpr[4] = guard;
        if (ctx.gpr[3] == 0u) {
            call_here(rt, ctx, 0x08B6441Cu);
            if (ctx.gpr[2] != 0u) {
                ctx.gpr[5] = text;
                ctx.gpr[4] = slot;
                ctx.gpr[6] = size;
                // (the original tests slot != 0 here; the slot is a fixed address.)
                call_here(rt, ctx, construct);
                ctx.gpr[2] = vtable;
                ctx.gpr[3] = 4u;
                put(rt, slot + 0x10u, 4u);
                put(rt, slot, vtable);
                call_here(rt, ctx, 0x08B9D88Cu);
                ctx.gpr[4] = guard;
                release = true;
            }
        }
    }
    if (release) jump(ctx, 0x08B64494u);
}

// With a count (a2) > 0: 0x088297A8 fills a scratch handle in the frame and 0x088294D0 turns the object it names into a value (a null
// handle is reported by 0x08A5BB7C with 0x08C9A2F8); the scratch is released (0x08A5B9EC); the virtual `slot` of the object at *a3
// (null reported with 0x08C9A2B4) answers an argument, and `target` is called with (value, argument).
void lookup_then_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 slot, u32 target) {
    const s32 count = static_cast<s32>(ctx.gpr[6]);
    const u32 list = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[4] = frame.at(0u);
    if (count <= 0) return;
    call_here(rt, ctx, 0x088297A8u);
    const u32 handle = word(rt, frame.at(0u));
    ctx.gpr[4] = 0x08C9A2F8u;
    if (handle == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    const u32 value = call_args(rt, ctx, 0x088294D0u, {handle});
    call_args(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    const u32 object = word(rt, list);
    ctx.gpr[4] = 0x08C9A2B4u;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    const u32 argument = call_virtual(rt, ctx, word(rt, word(rt, object) + slot), {object});
    call_args(rt, ctx, target, {value, argument});
}
// Whether the key code a1 is one of a small set; the set depends on the flag at +0x120 of a0. Parameters are the codes the original
// compares with (`first`..`second` / `base` for the flagged set, `third`..`last` for the other).
void key_code_in_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 first, u32 second, u32 base, u32 third, u32 fourth,
                     u32 fifth, u32 last) {
    const u32 code = ctx.gpr[5];
    bool inside = false;
    if (word(rt, ctx.gpr[4] + 0x120u) != 0u) {
        if (code == first) inside = true;
        else if (static_cast<s32>(first) < static_cast<s32>(code)) inside = code == second;
        else inside = code - base < 2u;
    } else {
        if (code == third) inside = true;
        else if (static_cast<s32>(third) < static_cast<s32>(code)) inside = code == fourth || code == fifth;
        else inside = code == last;
    }
    ctx.gpr[2] = inside ? 1u : 0u;
}
// Calls the null-pointer reporter (0x08A5BB7C) with `text` when `pointer` is null.
void report_if_null(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 pointer, u32 text) {
    ctx.gpr[4] = text;
    if (pointer == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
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

// Shared body of 0x088288DC, 0x0882897C and 0x08828A1C (frame 0x30). 0x088248E4 fills the slot at sp+4 with a record pointer;
// a null record first calls 0x08A5BB7C with the static 0x08C99B4C. The record's +0x14 word is the name, and the slot is destroyed
// with 0x08A5B9EC. When a2 is not positive: `make_target` on the name gives a value, `store_target` stores it with the slot at sp+0,
// the object in a0 is released with 0x08A5BAD8 when it is not that slot, and sp+0 is destroyed with 0x08A5B9EC.
void slot_record_store(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 make_target, u32 store_target) {
    const u32 object = ctx.gpr[4];
    const u32 count = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    const u32 slot = frame.at(4u);
    const u32 result_slot = frame.at(0u);
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x088248E4u);
    const u32 record = word(rt, frame.at(4u));
    if (record == 0u) {
        ctx.gpr[4] = 0x08C99B4Cu;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    const u32 name = word(rt, record + 0x14u);
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08A5B9ECu);
    if (static_cast<s32>(count) <= 0) {
        ctx.gpr[4] = name;
        call_here(rt, ctx, make_target);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[4] = result_slot;
        call_here(rt, ctx, store_target);
        ctx.gpr[4] = object;
        if (object != result_slot) {
            ctx.gpr[5] = word(rt, result_slot);
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = result_slot;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// Looks up a record into a slot and, when a2 is not positive, stores a value built from its name (0x0885D210 / 0x08A85B1C);
// see slot_record_store.
void func_088288DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[18] = frame.at(4u); G[19] = G[4]; G[4] = G[18]; G[17] = G[6]; call_here(rt, ctx, 0x088248E4u); G[4] = 0x08C99B4Cu; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[18]; G[16] = word(rt, G[16] + 0x14u); call_here(rt, ctx, 0x08A5B9ECu); if (static_cast<std::int32_t>(G[17]) <= 0) { G[4] = G[16]; call_here(rt, ctx, 0x0885D210u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_0882A7AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    lookup_then_call(rt, ctx, 0x3Cu, 0x0885F66Cu);
}
// Lowest tree node whose key is not below the key string (see lower_bound_string); answers the header when none.
void func_08B93E98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    lower_bound_string(rt, ctx);
}
void func_08BA31C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    init_static_object(rt, ctx, 0x08D75460u, 0x08D75D48u, 0x08CA02ACu, 0x50u, 0x08BA3184u, 0x08CC09A0u);
}
// Two bound member calls in a row on a0 .. a2 (see call_bound_pair); answers a0.
void func_08BEBCB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; G[3] = word(rt, G[5] + 0x18u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[6] + G[2]; G[2] = G[3] & 1u; G[5] = word(rt, G[5] + 0x14u); if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[5]; G[2] = word(rt, G[2]); } else G[2] = G[5]; call_here(rt, ctx, G[2]); G[4] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[5] = G[4] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[5]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[5] = G[3] + G[4]; } G[4] = G[17]; call_here(rt, ctx, G[2]); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// Shared body of 0x08BFFC10, 0x08C0AF24, 0x08C0B204 and 0x08C1B07C (frame 0x20). `resolve` is called with a0 = the slot at
// sp+0, which holds an object on return. The bound record at t0 gives the function (+0) and the adjustment (+4; odd = virtual):
// that member is called on the object (+ adjustment >> 1, in a1), its result goes to 0x08A85B1C with the slot at sp+4, the
// object in a0 is released with 0x08A5BAD8 unless it is that slot, and both slots are destroyed with 0x08A5B9EC.
void bound_member_release(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 resolve) {
    const u32 object = ctx.gpr[4];
    const u32 bound_function = word(rt, ctx.gpr[8]);
    const u32 bound_adjust = word(rt, ctx.gpr[8] + 4u);
    GuestFrame frame(ctx, 0x20u);
    const u32 slot0 = frame.at(0u);
    const u32 slot4 = frame.at(4u);
    ctx.gpr[4] = slot0;
    call_here(rt, ctx, resolve);
    const u32 self = word(rt, slot0);
    const u32 adjust = sra(bound_adjust, 1);
    const u32 this_ptr = self + adjust;
    u32 target = bound_function;
    if ((bound_adjust & 1u) != 0u) target = word(rt, word(rt, this_ptr) + bound_function);
    ctx.gpr[4] = this_ptr;
    ctx.gpr[5] = adjust;
    call_here(rt, ctx, target);
    ctx.gpr[4] = slot4;
    ctx.gpr[5] = ctx.gpr[2];
    call_here(rt, ctx, 0x08A85B1Cu);
    ctx.gpr[4] = object;
    if (object != slot4) {
        ctx.gpr[5] = word(rt, slot4);
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = slot4;
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = slot0;
    call_here(rt, ctx, 0x08A5B9ECu);
}
// Resolves an object through 0x089BEE4C, then calls its bound member (see bound_member_release).
void func_08BFFC10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[16] = word(rt, G[8] + 4u); G[17] = word(rt, G[8]); call_here(rt, ctx, 0x089BEE4Cu); G[3] = word(rt, frame.at(0u)); G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[16]) >> 1); G[16] &= 1u; G[8] = G[17]; G[4] = G[3] + G[5]; if (G[16] != 0u) { G[4] = G[3] + G[5]; G[2] = word(rt, G[4]); G[2] += G[17]; G[8] = word(rt, G[2]); } call_here(rt, ctx, G[8]); G[16] = frame.at(4u); G[4] = G[16]; G[5] = G[2]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != G[16]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Two bound member calls in a row on a0 .. a2 (see call_bound_pair); answers a0.
void func_08BF2E78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; G[3] = word(rt, G[5] + 0x18u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[6] + G[2]; G[2] = G[3] & 1u; G[5] = word(rt, G[5] + 0x14u); if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[5]; G[2] = word(rt, G[2]); } else G[2] = G[5]; call_here(rt, ctx, G[2]); G[4] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[5] = G[4] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[5]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[5] = G[3] + G[4]; } G[4] = G[17]; call_here(rt, ctx, G[2]); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// Two bound member calls in a row on a0 .. a2 (see call_bound_pair); answers a0.
void func_08BF8920(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; G[3] = word(rt, G[5] + 0x18u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[6] + G[2]; G[2] = G[3] & 1u; G[5] = word(rt, G[5] + 0x14u); if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[5]; G[2] = word(rt, G[2]); } else G[2] = G[5]; call_here(rt, ctx, G[2]); G[4] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[5] = G[4] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[5]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[5] = G[3] + G[4]; } G[4] = G[17]; call_here(rt, ctx, G[2]); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// Two bound member calls in a row on a0 .. a2 (see call_bound_pair); answers a0.
void func_08BFC3C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; G[3] = word(rt, G[5] + 0x18u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[6] + G[2]; G[2] = G[3] & 1u; G[5] = word(rt, G[5] + 0x14u); if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[5]; G[2] = word(rt, G[2]); } else G[2] = G[5]; call_here(rt, ctx, G[2]); G[4] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[5] = G[4] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[5]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[5] = G[3] + G[4]; } G[4] = G[17]; call_here(rt, ctx, G[2]); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
void func_08C039F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_bound_pair(rt, ctx);
}
// func_08C039F0 with other constants:
void func_08C08B34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_bound_pair(rt, ctx);
}
// Two bound member calls in a row on a0 .. a2 (see call_bound_pair); answers a0.
void func_08C05FCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; G[3] = word(rt, G[5] + 0x18u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[6] + G[2]; G[2] = G[3] & 1u; G[5] = word(rt, G[5] + 0x14u); if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[5]; G[2] = word(rt, G[2]); } else G[2] = G[5]; call_here(rt, ctx, G[2]); G[4] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[5] = G[4] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[5]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[5] = G[3] + G[4]; } G[4] = G[17]; call_here(rt, ctx, G[2]); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
void func_08C1568C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_bound_pair(rt, ctx);
}
// Two bound member calls in a row on a0 .. a2 (see call_bound_pair); answers a0.
void func_08C159E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; G[3] = word(rt, G[5] + 0x18u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[6] + G[2]; G[2] = G[3] & 1u; G[5] = word(rt, G[5] + 0x14u); if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[5]; G[2] = word(rt, G[2]); } else G[2] = G[5]; call_here(rt, ctx, G[2]); G[4] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[5] = G[4] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[5]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[5] = G[3] + G[4]; } G[4] = G[17]; call_here(rt, ctx, G[2]); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
void func_08C29E44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    call_bound_pair(rt, ctx);
}
// Two bound member calls in a row on a0 .. a2 (see call_bound_pair); answers a0.
void func_08C37540(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; G[3] = word(rt, G[5] + 0x18u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[6] + G[2]; G[2] = G[3] & 1u; G[5] = word(rt, G[5] + 0x14u); if (G[2] != 0u) { G[2] = word(rt, G[4]); G[2] += G[5]; G[2] = word(rt, G[2]); } else G[2] = G[5]; call_here(rt, ctx, G[2]); G[4] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[5] = G[4] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[5]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[5] = G[3] + G[4]; } G[4] = G[17]; call_here(rt, ctx, G[2]); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
void func_0882AE18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    lookup_then_call(rt, ctx, 0x30u, 0x0885F004u);
}
void func_0882B924(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    lookup_then_call(rt, ctx, 0x3Cu, 0x0885EC98u);
}
void func_0882BE60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    lookup_then_call(rt, ctx, 0x3Cu, 0x0885F028u);
}
void func_0882BF00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    lookup_then_call(rt, ctx, 0x3Cu, 0x0885F048u);
}
void func_08BAEE1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    lower_bound_string(rt, ctx);
}
// Same lower-bound descent as 0x08B93E98 (see lower_bound_string).
void func_08C1B7AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    lower_bound_string(rt, ctx);
}
// Same lower-bound descent as 0x08B93E98 (see lower_bound_string).
void func_08C1BAF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    lower_bound_string(rt, ctx);
}
// Same lower-bound descent as 0x08B93E98 (see lower_bound_string).
void func_08C4EF88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[18] = word(rt, G[4] + 8u); G[20] = G[4] + 4u; if (G[18] != 0u) { G[19] = word(rt, G[5]); do { G[2] = word(rt, G[18] + 0x10u); G[5] = G[19]; G[16] = word(rt, G[2] - 0xCu); G[2] = frame.at(4u); put(rt, frame.at(0u), G[16]); G[17] = word(rt, G[19] - 0xCu); G[3] = G[17] < G[16] ? 1u : 0u; put(rt, frame.at(4u), G[17]); if (G[3] == 0u) G[2] = frame.at(0u); G[16] -= G[17]; G[6] = word(rt, G[2]); G[4] = word(rt, G[18] + 0x10u); call_here(rt, ctx, 0x08B36170u); if (G[2] != 0u) G[16] = G[2]; if (static_cast<std::int32_t>(G[16]) < 0) G[2] = word(rt, G[18] + 0xCu); else { G[2] = word(rt, G[18] + 8u); G[20] = G[18]; } G[18] = G[2]; } while (G[2] != 0u); } G[2] = G[20]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08BA32CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    init_static_object(rt, ctx, 0x08D75468u, 0x08D75D5Cu, 0x08CA02B4u, 0x40u, 0x08BA3288u, 0x08CC0950u);
}
void func_08BA33D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    init_static_object(rt, ctx, 0x08D75470u, 0x08D75D70u, 0x08CA02BCu, 0x30u, 0x08BA338Cu, 0x08CC0900u);
}
void func_08BA34D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    init_static_object(rt, ctx, 0x08D75478u, 0x08D75D84u, 0x08CA02C8u, 0x20u, 0x08BA3490u, 0x08CC08B0u);
}
void func_08BA35D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    init_static_object(rt, ctx, 0x08D75480u, 0x08D75D98u, 0x08CA02D0u, 0x10u, 0x08BA3594u, 0x08CC0860u);
}
// Resolves an object through 0x089EE140, then calls its bound member (see bound_member_release).
void func_08C0AF24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[16] = word(rt, G[8] + 4u); G[17] = word(rt, G[8]); call_here(rt, ctx, 0x089EE140u); G[3] = word(rt, frame.at(0u)); G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[16]) >> 1); G[16] &= 1u; G[8] = G[17]; G[4] = G[3] + G[5]; if (G[16] != 0u) { G[4] = G[3] + G[5]; G[2] = word(rt, G[4]); G[2] += G[17]; G[8] = word(rt, G[2]); } call_here(rt, ctx, G[8]); G[16] = frame.at(4u); G[4] = G[16]; G[5] = G[2]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != G[16]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Resolves an object through 0x089EE140, then calls its bound member (see bound_member_release).
void func_08C0B204(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[16] = word(rt, G[8] + 4u); G[17] = word(rt, G[8]); call_here(rt, ctx, 0x089EE140u); G[3] = word(rt, frame.at(0u)); G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[16]) >> 1); G[16] &= 1u; G[8] = G[17]; G[4] = G[3] + G[5]; if (G[16] != 0u) { G[4] = G[3] + G[5]; G[2] = word(rt, G[4]); G[2] += G[17]; G[8] = word(rt, G[2]); } call_here(rt, ctx, G[8]); G[16] = frame.at(4u); G[4] = G[16]; G[5] = G[2]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != G[16]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Resolves an object through 0x08A33604, then calls its bound member (see bound_member_release).
void func_08C1B07C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[16] = word(rt, G[8] + 4u); G[17] = word(rt, G[8]); call_here(rt, ctx, 0x08A33604u); G[3] = word(rt, frame.at(0u)); G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[16]) >> 1); G[16] &= 1u; G[8] = G[17]; G[4] = G[3] + G[5]; if (G[16] != 0u) { G[4] = G[3] + G[5]; G[2] = word(rt, G[4]); G[2] += G[17]; G[8] = word(rt, G[2]); } call_here(rt, ctx, G[8]); G[16] = frame.at(4u); G[4] = G[16]; G[5] = G[2]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != G[16]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Same as 0x088288DC with 0x0885C0DC as the name builder (see slot_record_store).
void func_0882897C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[18] = frame.at(4u); G[19] = G[4]; G[4] = G[18]; G[17] = G[6]; call_here(rt, ctx, 0x088248E4u); G[4] = 0x08C99B4Cu; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[18]; G[16] = word(rt, G[16] + 0x14u); call_here(rt, ctx, 0x08A5B9ECu); if (static_cast<std::int32_t>(G[17]) <= 0) { G[4] = G[16]; call_here(rt, ctx, 0x0885C0DCu); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Same as 0x088288DC with 0x0885D248 as the name builder and 0x08A97A6C as the store (see slot_record_store).
void func_08828A1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[18] = frame.at(4u); G[19] = G[4]; G[4] = G[18]; G[17] = G[6]; call_here(rt, ctx, 0x088248E4u); G[4] = 0x08C99B4Cu; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[18]; G[16] = word(rt, G[16] + 0x14u); call_here(rt, ctx, 0x08A5B9ECu); if (static_cast<std::int32_t>(G[17]) <= 0) { G[4] = G[16]; call_here(rt, ctx, 0x0885D248u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Calls vtable slot +8 of the object in a1, with a1 = a local at sp+8 that holds the vtable 0x08CCD978 (the local at sp+0xC
// holds 0x08D74FD0 + 0xC, so the static object at 0x08D74FD0 can be told apart). Afterwards sp+8 gets the vtable 0x08CCD990,
// and the object at sp+0xC is destroyed (0x08B60804, then 0x08B8542C when its result is not positive) unless it is the static
// one at 0x08D74FD0. Answers 0x08CCD990 when nothing is destroyed, else the last call's result.
void func_08970938(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x28u), G[31]); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = 0xFFFFFFFFu; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0xCu), G[2]); G[2] = 0x08CCD978u; put(rt, frame.at(0x10u), G[3]); G[3] = frame.at(4u); put(rt, frame.at(0x14u), G[3]); put(rt, frame.at(8u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(8u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0xCu)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(8u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); } }
void func_089CC960(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    key_code_in_set(rt, ctx, 0xFF54u, 0xFF99u, 0xFEE6u, 0xFEE7u, 0xFF53u, 0xFF98u, 0xFEE5u);
}
// Dispatch on the 16-bit field at a1 + 4: zero calls 0x08A4F73C on the object's +0x10 (or its +8 when that is null);
// otherwise 0x08A50F48 on its +0xC child (a0 = 0x20 when there is none), or 0x08A4F5C0 and then 0x08A4F73C on its +8 object.
void func_08A50288(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = load16(ctx.gpr[5] + 4u);
    ctx.gpr[3] = self;
    if (ctx.gpr[2] == 0u) {
        const u32 inner = word(rt, self + 0x10u);
        ctx.gpr[2] = inner;
        ctx.gpr[4] = inner != 0u ? inner : word(rt, self + 8u);
        call_here(rt, ctx, 0x08A4F73Cu);
        return;
    }
    const u32 child = word(rt, self + 0xCu);
    ctx.gpr[2] = child;
    if (child != 0u) {
        ctx.gpr[4] = child;
        call_here(rt, ctx, 0x08A50F48u);
        return;
    }
    const u32 owner = word(rt, self + 8u);
    ctx.gpr[4] = 0x20u;
    call_here(rt, ctx, 0x08A4F5C0u);
    const u32 packed = ctx.gpr[2];
    store16(frame.at(0x14u), ctx.gpr[3]);
    ctx.gpr[3] = packed & 0xFFFFu;
    ctx.gpr[6] = packed;
    ctx.gpr[2] = load16(frame.at(0x14u));
    ctx.gpr[4] = owner;
    ctx.gpr[5] = frame.at(0u);
    put(rt, frame.at(0u), packed);
    store16(frame.at(4u), ctx.gpr[2]);
    put(rt, frame.at(0x10u), packed);
    call_here(rt, ctx, 0x08A4F73Cu);
}
// Calls slot +0x28 of the object at a0. A non-zero answer wraps the object: 0x08A56884 stores the wrapped object at sp, slot +0x40
// of it is called (0x08CAF778 and 0x08A5BB7C first when it is null), then 0x08A5B9EC on sp. Otherwise 0x08A76DC8 is called on a0.
// Answers the last call's v0 and v1.
void func_08A57264(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 result = 0u;
    u32 result_v1 = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 self = ctx.gpr[4];
        const u32 found = call_virtual(rt, ctx, word(rt, word(rt, self) + 0x28u), {});
        ctx.gpr[5] = self;
        if (found != 0u) {
            ctx.gpr[4] = frame.at(0u);
            call_here(rt, ctx, 0x08A56884u);
            const u32 wrapped = word(rt, frame.at(0u));
            ctx.gpr[4] = 0x08CAF778u;
            if (wrapped == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
            ctx.gpr[4] = wrapped;
            result = call_virtual(rt, ctx, word(rt, word(rt, wrapped) + 0x40u), {});
            result_v1 = ctx.gpr[3];
            ctx.gpr[4] = frame.at(0u);
            call_here(rt, ctx, 0x08A5B9ECu);
        } else {
            result = call_args(rt, ctx, 0x08A76DC8u, {self});
            result_v1 = ctx.gpr[3];
        }
    }
    ctx.gpr[2] = result;
    ctx.gpr[3] = result_v1;
}
// Makes room for a range of size a3 at the buffer at this+0x1C (0x08B86674 when too small, 0x08B88FF8 when the word before
// the buffer is not negative), then tail-calls 0x08B79A88 on buffer + a1 with a1 = a2 and a2 = a3.
void func_08A6B880(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[2] = G[5] + G[7]; G[20] = G[6]; G[6] = 0u; G[19] = G[7]; G[18] = G[5]; G[5] = G[2]; G[17] = G[4]; G[16] = G[4] + 0x1Cu; G[8] = word(rt, G[4] + 0x1Cu); G[3] = word(rt, G[8] - 0xCu); G[2] = G[3] < G[2] ? 1u : 0u; G[4] = G[16]; if (G[2] != 0u) { call_here(rt, ctx, 0x08B86674u); G[8] = word(rt, G[17] + 0x1Cu); } G[2] = word(rt, G[8] - 4u); G[4] = G[16]; if (static_cast<std::int32_t>(G[2]) >= 0) { call_here(rt, ctx, 0x08B88FF8u); G[8] = word(rt, G[17] + 0x1Cu); } G[4] = G[8] + G[18]; G[5] = G[20]; G[6] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; jump(ctx, 0x08B79A88u); }
// Calls slot +0x58 of the object at [a3] (0x08CB1BE8 and 0x08A5BB7C first when it is null), passes its answer to 0x08B71BD0 with
// the owner's fields at +0x18 / +0x1C, then 0x08A97A6C with a flag for a negative answer, and 0x08A5BAD8 / 0x08A5B9EC to finish.
void func_08A8B8FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; G[16] = word(rt, G[7]); G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB1BE8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[5] = word(rt, G[2] + 0x58u); G[4] = G[16]; call_here(rt, ctx, G[5]); G[6] = G[2]; G[4] = G[18]; G[5] = G[19]; G[7] = G[3]; call_here(rt, ctx, 0x08B71BD0u); G[5] = static_cast<std::int32_t>(G[2]) < 0 ? 1u : 0u; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08C0B060(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[16] = word(rt, G[8] + 4u); G[17] = word(rt, G[8]); call_here(rt, ctx, 0x089EE140u); G[3] = word(rt, frame.at(0u)); G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[16]) >> 1); G[16] &= 1u; G[8] = G[17]; G[4] = G[3] + G[5]; if (G[16] != 0u) { G[4] = G[3] + G[5]; G[2] = word(rt, G[4]); G[2] += G[17]; G[8] = word(rt, G[2]); } call_here(rt, ctx, G[8]); ctx.fpr[12] = ctx.fpr[0]; G[16] = frame.at(4u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[4] = G[18]; if (G[18] != G[16]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Descent from the root at header+8 (children +0xC / +8, key text at +0x10 with its length in the word before it), comparing
// the key at [a1] with 0x08B36170 over the shorter length, then by length; answers the last node whose order was negative (header+4 when
// none).
void func_08C1BA58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 header = ctx.gpr[4];
    const u32 key_ref = ctx.gpr[5];
    u32 node = word(rt, header + 8u);
    u32 result = header + 4u;
    if (node != 0u) {
        const u32 key = word(rt, key_ref);
        do {
            const u32 key_length = word(rt, key - 0xCu);
            put(rt, frame.at(0u), key_length);
            const u32 text = word(rt, node + 0x10u);
            const u32 length = word(rt, text - 0xCu);
            put(rt, frame.at(4u), length);
            const bool length_is_less = length < key_length;
            ctx.gpr[3] = length_is_less ? 1u : 0u;
            const u32 shorter = word(rt, frame.at(length_is_less ? 4u : 0u));
            u32 order = key_length - length;
            const u32 compared = call_args(rt, ctx, 0x08B36170u, {key, text, shorter});
            if (compared != 0u) order = compared;
            if (static_cast<s32>(order) >= 0) {
                node = word(rt, node + 0xCu);
            } else {
                result = node;
                node = word(rt, node + 8u);
            }
        } while (node != 0u);
    }
    ctx.gpr[2] = result;
}
// Links a record into the list headed at 0x08D74FD0: records at sp+8 and sp+0xC are filled, slot +8 of the object at a1 is called
// on it, then 0x08B60804 (on the node's key) decides whether 0x08B8542C removes the node at sp+0xC from the list.
void func_08972B68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 list_head = 0x08D74FD0u;
    const u32 object = ctx.gpr[5];
    const u32 vtable = word(rt, object);
    put(rt, frame.at(0xCu), list_head + 0xCu);
    put(rt, frame.at(0x10u), 0xFFFFFFFFu);
    put(rt, frame.at(0x14u), frame.at(4u));
    put(rt, frame.at(8u), 0x08CCD978u);
    ctx.gpr[4] = object;
    ctx.gpr[5] = frame.at(8u);
    ctx.gpr[6] = vtable;
    call_virtual(rt, ctx, word(rt, vtable + 8u), {});
    ctx.gpr[3] = word(rt, frame.at(0xCu));
    const u32 link = ctx.gpr[3] - 0xCu;
    ctx.gpr[2] = 0x08CCD990u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    put(rt, frame.at(8u), 0x08CCD990u);
    ctx.gpr[4] = ctx.gpr[3] - 4u;
    if (link != list_head) {
        call_here(rt, ctx, 0x08B60804u);
        ctx.gpr[4] = link;
        ctx.gpr[5] = frame.at(0u);
        if (static_cast<s32>(ctx.gpr[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
}
// Same as 0x08A50288 with 0x08A4F750 and 0x08A510B4 as the callees.
void func_08A50328(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x30u); G[2] = load16(G[5] + 4u); G[3] = G[4]; if (G[2] == 0u) { G[2] = word(rt, G[4] + 0x10u); G[4] = G[2]; if (G[2] == 0u) G[4] = word(rt, G[3] + 8u); call_here(rt, ctx, 0x08A4F750u); } else { G[2] = word(rt, G[3] + 0xCu); G[4] = 0x20u; if (G[2] != 0u) { G[4] = G[2]; call_here(rt, ctx, 0x08A510B4u); } else { G[16] = word(rt, G[3] + 8u); call_here(rt, ctx, 0x08A4F5C0u); G[6] = word(rt, frame.at(0x10u)); store16(frame.at(0x14u), G[3]); G[3] = G[2] & 0xFFFFu; G[6] = (G[6] & 0xFFFF0000u) | G[3]; G[2] >>= 16; G[6] = (G[6] & 0xFFFFu) | (G[2] << 16); G[2] = load16(frame.at(0x14u)); G[4] = G[16]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[6]); store16(frame.at(4u), G[2]); put(rt, frame.at(0x10u), G[6]); call_here(rt, ctx, 0x08A4F750u); } } } G[16] = s0; }
// Same as 0x08A57264 with slot +0x50 of the wrapped object and 0x08A76DEC on a0 when the slot +0x28 answer is zero.
// Answers the last call's v0 and v1.
void func_08A574A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 result = 0u;
    u32 result_v1 = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 self = ctx.gpr[4];
        const u32 found = call_virtual(rt, ctx, word(rt, word(rt, self) + 0x28u), {});
        ctx.gpr[5] = self;
        if (found != 0u) {
            ctx.gpr[4] = frame.at(0u);
            call_here(rt, ctx, 0x08A56884u);
            const u32 wrapped = word(rt, frame.at(0u));
            ctx.gpr[4] = 0x08CAF778u;
            if (wrapped == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
            ctx.gpr[4] = wrapped;
            result = call_virtual(rt, ctx, word(rt, word(rt, wrapped) + 0x50u), {});
            result_v1 = ctx.gpr[3];
            ctx.gpr[4] = frame.at(0u);
            call_here(rt, ctx, 0x08A5B9ECu);
        } else {
            result = call_args(rt, ctx, 0x08A76DECu, {self});
            result_v1 = ctx.gpr[3];
        }
    }
    ctx.gpr[2] = result;
    ctx.gpr[3] = result_v1;
}
// Same as 0x08A6B880 with the buffer at this+0x14.
void func_08A6C528(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[2] = G[5] + G[7]; G[20] = G[6]; G[6] = 0u; G[19] = G[7]; G[18] = G[5]; G[5] = G[2]; G[17] = G[4]; G[16] = G[4] + 0x14u; G[8] = word(rt, G[4] + 0x14u); G[3] = word(rt, G[8] - 0xCu); G[2] = G[3] < G[2] ? 1u : 0u; G[4] = G[16]; if (G[2] != 0u) { call_here(rt, ctx, 0x08B86674u); G[8] = word(rt, G[17] + 0x14u); } G[2] = word(rt, G[8] - 4u); G[4] = G[16]; if (static_cast<std::int32_t>(G[2]) >= 0) { call_here(rt, ctx, 0x08B88FF8u); G[8] = word(rt, G[17] + 0x14u); } G[4] = G[8] + G[18]; G[5] = G[20]; G[6] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; jump(ctx, 0x08B79A88u); }
void func_08C1984C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[16] = word(rt, G[8] + 4u); G[17] = word(rt, G[8]); call_here(rt, ctx, 0x08A23C8Cu); G[3] = word(rt, frame.at(0u)); G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[16]) >> 1); G[16] &= 1u; G[8] = G[17]; G[4] = G[3] + G[5]; if (G[16] != 0u) { G[4] = G[3] + G[5]; G[2] = word(rt, G[4]); G[2] += G[17]; G[8] = word(rt, G[2]); } call_here(rt, ctx, G[8]); ctx.fpr[12] = ctx.fpr[0]; G[16] = frame.at(4u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[4] = G[18]; if (G[18] != G[16]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Same descent as 0x08C1BA58 (same asm).
void func_08C1BC9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 header = ctx.gpr[4];
    const u32 key_ref = ctx.gpr[5];
    u32 node = word(rt, header + 8u);
    u32 result = header + 4u;
    if (node != 0u) {
        const u32 key = word(rt, key_ref);
        do {
            const u32 key_length = word(rt, key - 0xCu);
            put(rt, frame.at(0u), key_length);
            const u32 text = word(rt, node + 0x10u);
            const u32 length = word(rt, text - 0xCu);
            put(rt, frame.at(4u), length);
            const bool length_is_less = length < key_length;
            ctx.gpr[3] = length_is_less ? 1u : 0u;
            const u32 shorter = word(rt, frame.at(length_is_less ? 4u : 0u));
            u32 order = key_length - length;
            const u32 compared = call_args(rt, ctx, 0x08B36170u, {key, text, shorter});
            if (compared != 0u) order = compared;
            if (static_cast<s32>(order) >= 0) {
                node = word(rt, node + 0xCu);
            } else {
                result = node;
                node = word(rt, node + 8u);
            }
        } while (node != 0u);
    }
    ctx.gpr[2] = result;
}
void func_089CD228(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    key_code_in_set(rt, ctx, 0xFF52u, 0xFF97u, 0xFEE4u, 0xFEE6u, 0xFF51u, 0xFF96u, 0xFEE4u);
}
// fopen-style mode text at a1 ("r", "w" or "a", then an optional "+" in either of the next two bytes): the open flags go to *a2 and
// the answer is the mode class (4, 8, 0x108, or 0x10 with "+"); anything else stores EINVAL (0x16) at *a0 and answers 0.
// Same as 0x08A8B8FC, with 0x08B71C58 and a flag for an answer below one.
void func_08A8B99C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; G[16] = word(rt, G[7]); G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB1BE8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[5] = word(rt, G[2] + 0x58u); G[4] = G[16]; call_here(rt, ctx, G[5]); G[6] = G[2]; G[4] = G[18]; G[5] = G[19]; G[7] = G[3]; call_here(rt, ctx, 0x08B71C58u); G[5] = static_cast<std::int32_t>(G[2]) < 1 ? 1u : 0u; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Index of a1 (0x088212D0) against the middle of the 2-byte range [begin, end) at this+0 / this+4: below the middle 0x08B8A828
// takes the front part, otherwise 0x08B8AB38 takes the rest; then 0x08B79BAC runs on a1 with the length in bytes (even).
void func_088219F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const u32 index = call_args(rt, ctx, 0x088212D0u, {value});
    const u32 begin = word(rt, self);
    const u32 end = word(rt, self + 4u);
    const u32 half = sra(end - begin, 1);
    ctx.gpr[7] = frame.at(0u);
    store16(frame.at(0u), 0u);
    if (index < half) {
        ctx.gpr[4] = self;
        ctx.gpr[5] = begin + (index << 1);
        ctx.gpr[6] = end;
        call_here(rt, ctx, 0x08B8A828u);
    } else {
        ctx.gpr[4] = self;
        ctx.gpr[5] = end;
        ctx.gpr[6] = index - half;
        call_here(rt, ctx, 0x08B8AB38u);
    }
    const u32 new_begin = word(rt, self);
    ctx.gpr[6] = word(rt, self + 4u) - new_begin;
    ctx.gpr[6] &= ~1u;
    ctx.gpr[4] = new_begin;
    ctx.gpr[5] = value;
    call_here(rt, ctx, 0x08B79BACu);
}
// Calls 0x088DF3CC on the service at [[a0] + 0x5AC]; a non-zero answer returns 1. Otherwise 0x088DA394 on the service gives a
// value and v3, which pick a wait (0x08B2E2B8 with 10000 or 1000, answer 0) or 0x088DC718 on the service (answer 1).
void func_0885EA5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[4]); G[16] = word(rt, G[2] + 0x5ACu); G[4] = G[16]; call_here(rt, ctx, 0x088DF3CCu); G[3] = 1u; if (G[2] == 0u) { G[4] = G[16]; call_here(rt, ctx, 0x088DA394u); G[4] = G[2]; G[5] = G[3]; int path; if (static_cast<std::int32_t>(G[3]) > 0) path = 0; else if (G[3] == 0u) { G[2] = G[2] < 0x3A99u ? 1u : 0u; path = G[2] != 0u ? 1 : 0; } else { G[2] = G[2] < 0x3A99u ? 1u : 0u; path = 1; } if (path == 1) { if (static_cast<std::int32_t>(G[5]) > 0) path = 2; else if (G[5] != 0u || G[4] == 0u) path = 3; else path = 2; } if (path == 0) { G[4] = 0x2710u; call_here(rt, ctx, 0x08B2E2B8u); G[3] = 0u; } else if (path == 2) { G[4] = 0x3E8u; call_here(rt, ctx, 0x08B2E2B8u); G[3] = 0u; } else { G[4] = G[16]; call_here(rt, ctx, 0x088DC718u); G[3] = 1u; } } G[2] = G[3]; } G[16] = s0; }
// Four calls on a temporary at sp+4 and the owner (0x08AB85F0, 0x08AB856C twice, 0x088757EC on the second answer, 0x08879E14 with
// a1 kept); then the node at sp+4 is unlinked from the list headed at 0x08D75298 with 0x08B60804 and, when that does not answer
// above zero, 0x08B93554.
void func_0887A038(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = frame.at(4u); G[17] = G[4]; G[4] = G[16]; G[18] = G[5]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x088757ECu); G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, 0x08879E14u); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0887E8F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[4] = word(rt, G[4] + 0x70u); jump(ctx, 0x088807F8u); }
void func_088921D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[4] = word(rt, G[4]); jump(ctx, 0x08892140u); }
// One-time setup guarded by the byte at +0x18: when it is clear and the word at +0 is set, the count at +0x24 (when the word at
// +0x14 is clear) runs 0x08894B70 and sets +0xC; then a block from 0x08894B60 gets the words at +8, +0xC, +0x10 byte-swapped.
// Sets the flag to 1 and answers 1; a set flag answers its own value.
void func_08894EC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 done = load8(self + 0x18u);
    if (done != 0u) {
        ctx.gpr[2] = done;
        return;
    }
    u32 head = word(rt, self);
    ctx.gpr[2] = 1u;
    if (head != 0u) {
        if (word(rt, self + 0x14u) == 0u) {
            const u32 count = word(rt, self + 0x24u);
            ctx.gpr[5] = count;
            if (static_cast<s32>(count) > 0) {
                ctx.gpr[4] = self;
                call_here(rt, ctx, 0x08894B70u);
                head = word(rt, self);
                put(rt, self + 0xCu, word(rt, self + 0x2Cu) - word(rt, self + 0x28u) + 0x21u);
            }
        }
        ctx.gpr[4] = head;
        call_here(rt, ctx, 0x08894B60u);
        const u32 block = ctx.gpr[2];
        ctx.gpr[3] = __builtin_bswap32(word(rt, self + 8u));
        put(rt, block + 0xCu, ctx.gpr[3]);
        ctx.gpr[4] = __builtin_bswap32(word(rt, self + 0xCu));
        put(rt, block + 8u, ctx.gpr[4]);
        ctx.gpr[3] = __builtin_bswap32(word(rt, self + 0x10u));
        put(rt, block + 0x10u, ctx.gpr[3]);
        ctx.gpr[2] = 1u;
    }
    store8(self + 0x18u, 1u);
}
// Resets the object at a0: fills its buffer (from [a0]+0x20, length [a0+4]-0x20) with 0x08B36018, then takes a block from
// 0x08894B60 and zeroes its fields (+0x14 byte-swapped), and clears the object's own fields, calling 0x0892B440 on the
// sub-block at +0x1C and +0x3C.
void func_08895BFC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[5] = 0u; G[16] = G[4]; G[6] = word(rt, G[4] + 4u); G[4] = word(rt, G[4]); G[6] -= 0x20u; G[4] += 0x20u; call_here(rt, ctx, 0x08B36018u); G[4] = word(rt, G[16]); call_here(rt, ctx, 0x08894B60u); G[3] = 0u; put(rt, G[2] + 8u, G[3]); put(rt, G[2] + 0xCu, G[3]); put(rt, G[2] + 0x10u, G[3]); G[4] = word(rt, G[16] + 0x14u); put(rt, G[2] + 0x1Cu, G[3]); G[4] = __builtin_bswap32(G[4]); put(rt, G[2] + 0x14u, G[4]); put(rt, G[2] + 0x18u, G[3]); G[2] = 0x20u; G[17] = word(rt, G[16] + 0x1Cu); put(rt, G[16] + 0xCu, G[2]); G[4] = G[17]; put(rt, G[16] + 8u, 0u); put(rt, G[16] + 0x10u, 0u); call_here(rt, ctx, 0x0892B440u); G[4] = G[17] + 0x20u; call_here(rt, ctx, 0x0892B440u); put(rt, G[17] + 0x40u, 0u); store8(G[16] + 0x18u, 0u); put(rt, G[16] + 0x24u, 0u); } G[16] = s0; G[17] = s1; }
// Releases the two owned objects of this: the one at +0xD0 (its slot 0 with a1 = +0xD0 when set) and the one at +0x8C, each
// after 0x08B1C950 on the member at +0xDC / +0x98; then tail-calls 0x08898F78 on this.
void func_08896B40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC1F60u; G[16] = G[4]; G[18] = G[16] + 0x8Cu; G[17] = G[16] + 0xD0u; put(rt, G[4], G[2]); G[4] = G[4] + 0xDCu; call_here(rt, ctx, 0x08B1C950u); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0xD0u); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0xD0u, 0u); } G[4] = G[16] + 0x98u; call_here(rt, ctx, 0x08B1C950u); G[3] = word(rt, G[18] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x8Cu); call_here(rt, ctx, G[2]); put(rt, G[18] + 4u, 0u); put(rt, G[16] + 0x8Cu, 0u); } G[4] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08898F78u); }
// Frees the record at this+0x4C when its pointer at a1+0x10 is set: 0x08B1BEBC on it, then 0x0889F3A8 on the entry at
// this + count * 0xAD8 + 0x60 (a1 = a2, a2 = 0), then a tail call to 0x08B1C104 on (this+0x4C, count).
void func_0889DE44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 owner = ctx.gpr[4];
        const u32 key = ctx.gpr[6];
        const u32 sub = owner + 0x4Cu;
        const u32 value = word(rt, ctx.gpr[5] + 0x10u);
        ctx.gpr[2] = value;
        ctx.gpr[5] = value;
        ctx.gpr[4] = sub;
        if (value != 0u) {
            call_here(rt, ctx, 0x08B1BEBCu);
            const u32 count = word(rt, sub + 4u);
            ctx.gpr[4] = 0xAD8u;
            ctx.gpr[5] = key;
            const std::int64_t product = static_cast<std::int64_t>(static_cast<std::int32_t>(count)) *
                                         static_cast<std::int32_t>(ctx.gpr[4]);
            ctx.lo = static_cast<std::uint32_t>(product);
            ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(product) >> 32);
            ctx.gpr[6] = 0u;
            ctx.gpr[4] = ctx.lo + 0x60u;
            ctx.gpr[4] = owner + ctx.gpr[4];
            call_here(rt, ctx, 0x0889F3A8u);
            ctx.gpr[4] = sub;
            ctx.gpr[5] = count;
            tail = true;
        }
    }
    if (tail) jump(ctx, 0x08B1C104u);
}
// Loops over the count at +0x28: each index takes the floats of 0x088FDC78 and 0x088FDB9C (on +0x10) and calls
// 0x088CAC4C with flags 0 and 1. Answers 0 after a loop, else the count.
void func_088CB1CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put_float(rt, frame.at(0x14u), ctx.fpr[21]);
    put_float(rt, frame.at(0x10u), ctx.fpr[20]);
    const u32 self = ctx.gpr[4];
    const u32 count = word(rt, self + 0x28u);
    ctx.gpr[2] = count;
    if (static_cast<s32>(count) > 0) {
        u32 index = 0u;
        for (;;) {
            ctx.gpr[4] = word(rt, self + 0x10u);
            ctx.gpr[5] = index;
            call_here(rt, ctx, 0x088FDC78u);
            ctx.fpr[20] = ctx.fpr[0];
            ctx.gpr[4] = word(rt, self + 0x10u);
            ctx.gpr[5] = index;
            call_here(rt, ctx, 0x088FDB9Cu);
            ctx.fpr[21] = ctx.fpr[0];
            ctx.fpr[12] = ctx.fpr[20];
            ctx.gpr[4] = self;
            ctx.gpr[5] = index;
            ctx.gpr[6] = 0u;
            call_here(rt, ctx, 0x088CAC4Cu);
            ctx.fpr[12] = ctx.fpr[21];
            ctx.gpr[4] = self;
            ctx.gpr[5] = index;
            ctx.gpr[6] = 1u;
            call_here(rt, ctx, 0x088CAC4Cu);
            index += 1u;
            const u32 limit = word(rt, self + 0x28u);
            ctx.gpr[2] = static_cast<s32>(index) < static_cast<s32>(limit) ? 1u : 0u;
            if (ctx.gpr[2] == 0u) break;
        }
    }
    ctx.fpr[21] = float_at(rt, frame.at(0x14u));
    ctx.fpr[20] = float_at(rt, frame.at(0x10u));
}
// Piecewise-linear value of a0's float at +0x148 minus the one at +0x14C (magnitude), over the knots at +0x7C (span), +0x80, +0x84,
// +0x88, +0x8C and +0x90 (asm 088CF554). Answers in f0.
void func_088CF554(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float distance = std::fabs(float_at(rt, self + 0x148u) - float_at(rt, self + 0x14Cu));
    const float span = float_at(rt, self + 0x7Cu);
    float result = 0.0f;
    if (distance < span) {
        result = distance * float_at(rt, self + 0x80u) / span;
    } else {
        const float knot1 = float_at(rt, self + 0x84u);
        if (distance < knot1) {
            const float low = float_at(rt, self + 0x80u);
            const float high = float_at(rt, self + 0x88u);
            result = low + (high - low) * (distance - span) / (knot1 - span);
        } else {
            const float knot2 = float_at(rt, self + 0x8Cu);
            if (distance < knot2) {
                const float low = float_at(rt, self + 0x88u);
                const float high = float_at(rt, self + 0x90u);
                result = low + (high - low) * (distance - knot1) / (knot2 - knot1);
            } else {
                result = float_at(rt, self + 0x90u);
            }
        }
    }
    ctx.fpr[0] = result;
}
// Adds a2 * 1000 (64 bits; the high word also takes a3 * 1000) to the pair answered by 0x088D9C70 (v0 / v1) and stores the sum at
// +0x30 / +0x34 of the object at a0 + 0x130. A negative a3 first takes a2 and a3 from the object: +0x640 through 0x088E4EC0 when set,
// else +0xA0 / +0xA4. Answers the callee's v0 / v1.
void func_088DA2F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 scale = ctx.gpr[6];
    u32 extra = ctx.gpr[7];
    GuestFrame frame(ctx, 0x10u);
    if (static_cast<s32>(ctx.gpr[7]) < 0) {
        const u32 held = word(rt, self + 0x640u);
        if (held != 0u) {
            extra = 0u;
            scale = call_args(rt, ctx, 0x088E4EC0u, {held});
        } else {
            scale = word(rt, self + 0xA0u);
            extra = word(rt, self + 0xA4u);
        }
    }
    const u32 object = word(rt, self + 0x130u);
    const u32 base_low = call_args(rt, ctx, 0x088D9C70u, {self});
    const u32 base_high = ctx.gpr[3];
    const std::uint64_t product = static_cast<std::uint64_t>(scale) * 1000u;
    const u32 low = base_low + static_cast<u32>(product);
    const u32 carry = low < base_low ? 1u : 0u;
    const u32 high = carry + base_high + static_cast<u32>(product >> 32) + 1000u * extra;
    put(rt, object + 0x30u, low);
    put(rt, object + 0x34u, high);
}
// Answers 4 when the virtual call at +0xAC of the object at +0x538 says so (its arguments: the object and 64 * count, where count is
// 0x08B099A4's answer). Otherwise: 0 after a 0x08B0A998 report (0x2E when the call at +0xB8 is non-zero; 0x2D when 60 * count is below
// the word at +0x560), and 3 when neither applies.
void func_088EC09C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08B0979Cu); G[4] = G[2]; G[5] = 0u; call_here(rt, ctx, 0x08B099A4u); G[4] = word(rt, G[16] + 0x538u); G[5] = G[2] << 6; G[2] <<= 2; G[3] = word(rt, G[4]); G[17] = G[5] - G[2]; G[2] = word(rt, G[3] + 0xACu); call_here(rt, ctx, G[2]); G[3] = 4u; if (G[2] == 0u) { G[4] = word(rt, G[16] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xB8u); call_here(rt, ctx, G[2]); G[4] = 0x2Eu; bool call = true; if (G[2] == 0u) { G[2] = word(rt, G[16] + 0x560u); G[4] = 0x2Du; G[2] = G[17] < G[2] ? 1u : 0u; G[3] = 3u; if (G[2] == 0u) call = false; } if (call) { call_here(rt, ctx, 0x08B0A998u); G[3] = 0u; } } G[2] = G[3]; } G[16] = s0; G[17] = s1; }
// Walks the list at a1 (its count from 0x088D46B8; 0x088D4768 finds each element into a scratch slot, and the walk stops at the first
// one it does not find). Answers 1 when 0x08B09C78 passes for every element found, else 0.
void func_088ED3F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    const u32 scratch = frame.at(0u);
    const u32 count = call_args(rt, ctx, 0x088D46B8u, {source});
    call_args(rt, ctx, 0x08B09F98u, {scratch});
    u32 misses = 0u;
    u32 index = 0u;
    if (static_cast<s32>(count) > 0) {
        do {
            ctx.gpr[6] = 0xFFFFFFFFu;
            ++index;
            const u32 found = call_args(rt, ctx, 0x088D4768u, {source, scratch});
            if (found == 0u) break;
            const u32 unit = call_args(rt, ctx, 0x08B0979Cu, {});
            const u32 checked = call_args(rt, ctx, 0x08B09C78u, {unit, scratch});
            if (checked == 0u) ++misses;
        } while (count != index);
    }
    call_args(rt, ctx, 0x08B09290u, {scratch});
    ctx.gpr[2] = misses == 0u ? 1u : 0u;
}
// Builds the object at a0's pointer (the owner): a 0x3C block from 0x08B62344, initialised by 0x08B083E4, gets the vtable 0x08CC3A20,
// the owner at +0x38 and a link to itself in the owner's +0. Then four 0x90-byte entries from a 0x240 block (0x08B6461C) are cleared
// (their +0 and +0x88 bytes, 0x08B36018 on +0x48 with 0x40 bytes); the block is linked at the owner's +4, and the tail call
// 0x08B28DCC runs with a0 = owner + 8.
void func_088EEF20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 first = call_args(rt, ctx, 0x08B62344u, {0x3Cu});
        call_args(rt, ctx, 0x08B083E4u, {first});
        put(rt, first, 0x08CC3A20u);
        put(rt, first + 0x38u, owner);
        put(rt, owner, first);
        const u32 block = call_args(rt, ctx, 0x08B6461Cu, {0x240u});
        u32 entry = block;
        u32 remaining = 4u;
        do {
            put(rt, entry, 0u);
            store8(entry + 0x88u, 0u);
            --remaining;
            ctx.gpr[6] = 0x40u;
            call_args(rt, ctx, 0x08B36018u, {entry + 0x48u, 0u});
            entry += 0x90u;
        } while (remaining != 0u);
        put(rt, owner + 4u, block);
        ctx.gpr[4] = owner + 8u;
    }
    jump(ctx, 0x08B28DCCu);
}
// Dot product of the vector at a1 with the plane at a2 (normal +0 / +4 / +8, offset +0xC) against the point at a0: answers 1 when
// the plane value and the point value pass the sign tests of asm 088F7B48, else 0.
void func_088F7B48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 point = ctx.gpr[4];
    const u32 vector = ctx.gpr[5];
    const u32 plane = ctx.gpr[6];
    const float n0 = float_at(rt, plane);
    const float n1 = float_at(rt, plane + 4u);
    const float n2 = float_at(rt, plane + 8u);
    const float offset = float_at(rt, plane + 0xCu);
    const float q0 = float_at(rt, vector);
    const float q1 = float_at(rt, vector + 4u);
    const float q2 = float_at(rt, vector + 8u);
    const float p0 = float_at(rt, point);
    const float p1 = float_at(rt, point + 4u);
    const float p2 = float_at(rt, point + 8u);
    const float plane_value = offset + (n0 * q0 + n1 * q1 + n2 * q2);
    const float point_value = p0 * n0 + p1 * n1 + p2 * n2 + offset;
    ctx.gpr[2] = 1u;
    if (plane_value < 0.0f && point_value < plane_value) return;
    if (!(0.0f < plane_value)) {
        ctx.gpr[2] = 0u;
        return;
    }
    if (!(point_value <= 0.0f)) ctx.gpr[2] = 0u;
}
// Three components at a0 (+0, +4, +8) from the pair at a1 / a2 at index a3 and the parameter f12: the weights alpha (on a2) and beta
// (on a1) come from the index's pair; the component at index a3 is the parameter itself, the others are beta * a1 + alpha * a2.
// The parameter is answered back in f12 when index 2 (the component unchanged).
void func_088FB338(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 index = ctx.gpr[7];
    const float parameter = ctx.fpr[12];
    const u32 offset = index << 2;
    ctx.gpr[2] = offset + second;
    ctx.gpr[3] = offset + first;
    ctx.fpr[1] = float_at(rt, offset + first);
    ctx.fpr[2] = float_at(rt, offset + second);
    ctx.gpr[1] = 0x3F800000u;
    ctx.fpr[0] = std::bit_cast<float>(ctx.gpr[1]);
    ctx.fpr[5] = parameter;
    ctx.fpr[3] = ctx.fpr[2] - ctx.fpr[1];
    ctx.fpr[2] = ctx.fpr[2] - parameter;
    ctx.fpr[1] = parameter - ctx.fpr[1];
    ctx.gpr[3] = out + 4u;
    ctx.fpr[0] = ctx.fpr[0] / ctx.fpr[3];
    ctx.fpr[3] = parameter;
    ctx.fpr[4] = psp_mul(ctx.fpr[0], ctx.fpr[1]);
    ctx.fpr[2] = psp_mul(ctx.fpr[0], ctx.fpr[2]);
    float component[3] = {parameter, parameter, parameter};
    for (u32 k = 0u; k < 3u; ++k) {
        if (index != k) {
            ctx.fpr[1] = float_at(rt, first + 4u * k);
            ctx.fpr[0] = float_at(rt, second + 4u * k);
            ctx.fpr[1] = psp_mul(ctx.fpr[2], ctx.fpr[1]);
            ctx.fpr[0] = psp_mul(ctx.fpr[4], ctx.fpr[0]);
            component[k] = ctx.fpr[1] + ctx.fpr[0];
        }
        put_float(rt, out + 4u * k, component[k]);
    }
    ctx.fpr[3] = component[0];
    ctx.fpr[5] = component[1];
    ctx.fpr[12] = component[2];
    ctx.gpr[2] = 2u;
}
// Drops the reference held at a0 + 0x14 (both holder fields cleared): when the object's count at +4 falls to 0, its virtual +8 runs;
// when its count at +8 then falls to 0, its virtual +0xC runs. The holder's flag bytes +1 and +0 are cleared last.
// (The original uses ll/sc; this is the same sequence without atomicity.)
void func_08910C84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 holder = word(rt, self + 0x14u);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0x14u, 0u);
    if (holder != 0u) {
        ctx.gpr[3] = holder + 4u;
        const u32 uses = word(rt, holder + 4u);
        put(rt, holder + 4u, uses - 1u);
        ctx.gpr[2] = 1u;
        if (uses == 1u) {
            const u32 vtable = word(rt, holder);
            ctx.gpr[3] = vtable;
            call_virtual(rt, ctx, word(rt, vtable + 8u), {holder});
            ctx.gpr[3] = holder + 8u;
            const u32 second_uses = word(rt, holder + 8u);
            put(rt, holder + 8u, second_uses - 1u);
            ctx.gpr[2] = 1u;
            if (second_uses == 1u) {
                const u32 second_vtable = word(rt, holder);
                ctx.gpr[3] = second_vtable;
                call_virtual(rt, ctx, word(rt, second_vtable + 0xCu), {holder});
            }
        }
    }
    store8(self + 1u, 0u);
    store8(self, 0u);
}
// Makes entry a1 of the table at a0 + 0x1F70 current, while the flag byte at +0x1FCF is clear: the old current value moves to +0x1FB4,
// the object from 0x08927120 gets its +0x14 method run, +0x1FAC is cleared, +0x1FA8 = index, and for index 0 the object from a second
// 0x08927120 gets its +0x18 method run with a1 = 0. Then +0x1FB8 = index, +0x1FC8 = 0, +0x1FC5 = 1 and v0 = 1.
void func_08927148(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 slot = self + (index << 2);
    ctx.gpr[2] = slot;
    ctx.gpr[3] = load8(self + 0x1FCFu);
    if (ctx.gpr[3] == 0u) {
        const u32 previous = word(rt, self + 0x1FA4u);
        const u32 next = word(rt, slot + 0x1F70u);
        ctx.gpr[3] = previous;
        put(rt, self + 0x1FB4u, previous);
        put(rt, self + 0x1FA4u, next);
        ctx.gpr[2] = next;
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08927120u);
        const u32 object = ctx.gpr[2];
        const u32 vtable = word(rt, object);
        ctx.gpr[3] = vtable;
        call_virtual(rt, ctx, word(rt, vtable + 0x14u), {object});
        ctx.gpr[4] = self;
        put(rt, self + 0x1FACu, 0u);
        put(rt, self + 0x1FA8u, index);
        if (index == 0u) {
            ctx.gpr[5] = 0u;
            call_here(rt, ctx, 0x08927120u);
            const u32 second_object = ctx.gpr[2];
            const u32 second_vtable = word(rt, second_object);
            ctx.gpr[3] = second_vtable;
            call_virtual(rt, ctx, word(rt, second_vtable + 0x18u), {second_object, 0u});
        }
        ctx.gpr[2] = 1u;
        put(rt, self + 0x1FB8u, index);
        put(rt, self + 0x1FC8u, 0u);
        store8(self + 0x1FC5u, 1u);
    }
}
// Fills the record at a1 from the owner at a0: 0x089277B4 gives the unit, 0x08926AB8 links it to the record's +0x5C, then the owner's
// answers go to +0x6C (0x0892795C), +0x70 (the owner's +0x1FB0), +0x74 (the unit's virtual +8), +0x78 (0x089279E0), +0x7C and +0x80
// (floats from 0x089280F4 and 0x08928794) and +0x84 (0x08927904).
void func_08928880(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4]; G[16] = G[5]; call_here(rt, ctx, 0x089277B4u); G[4] = G[2]; G[5] = G[16] + 0x5Cu; G[17] = G[2]; call_here(rt, ctx, 0x08926AB8u); G[4] = G[18]; call_here(rt, ctx, 0x0892795Cu); put(rt, G[16] + 0x6Cu, G[2]); G[2] = word(rt, G[18] + 0x1FB0u); put(rt, G[16] + 0x70u, G[2]); G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 8u); G[4] = G[17]; call_here(rt, ctx, G[2]); put(rt, G[16] + 0x74u, G[2]); G[4] = G[18]; call_here(rt, ctx, 0x089279E0u); put(rt, G[16] + 0x78u, G[2]); G[4] = G[18]; call_here(rt, ctx, 0x089280F4u); put_float(rt, G[16] + 0x7Cu, ctx.fpr[0]); G[4] = G[18]; call_here(rt, ctx, 0x08928794u); put_float(rt, G[16] + 0x80u, ctx.fpr[0]); G[4] = G[18]; call_here(rt, ctx, 0x08927904u); put(rt, G[16] + 0x84u, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Brackets the lookup 0x0893A55C of a0 (the pair a1 / a2) with 0x08939F4C and 0x08939F54. When it finds an entry (not -1), 0x0893A3DC,
// 0x08B79A88 (with a3, the answer and the word at the owner's +4) and 0x0893A13C run on it. Answers 1 when an entry was found, else 0.
void func_0893A61C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    call_here(rt, ctx, 0x08939F4Cu);
    const u32 entry = call_args(rt, ctx, 0x0893A55Cu, {owner, a1, a2});
    u32 found = 0u;
    if (entry != 0xFFFFFFFFu) {
        found = 1u;
        call_args(rt, ctx, 0x0893A3DCu, {owner, entry});
        const u32 answer = ctx.gpr[2];
        call_args(rt, ctx, 0x08B79A88u, {a3, answer, word(rt, owner + 4u)});
        call_args(rt, ctx, 0x0893A13Cu, {owner, entry});
    }
    call_args(rt, ctx, 0x08939F54u, {owner});
    ctx.gpr[2] = found;
}
// Calls 0x08959180, then 0x0894CFF8 (a0 owner, a1 arg) gives the unit. When the owner's +0x1C handle is set: 0x089593B8 takes the first
// call's answer, 0x08959B58 the unit, 0x08958D40 the owner, 0x0895A0D8 the unit with a scratch slot (a2 = 0x08958D40's answer), and finally the handle's
// virtual +8 runs with (arg, scratch). Answers the handle (0 when not set) or the last call's v0.
void func_08958DF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    GuestFrame frame(ctx, 0x60u);
    call_here(rt, ctx, 0x08959180u);
    const u32 first = ctx.gpr[2];
    const u32 unit = call_args(rt, ctx, 0x0894CFF8u, {owner, arg});
    const u32 handle = word(rt, owner + 0x1Cu);
    ctx.gpr[2] = handle;
    if (handle != 0u) {
        call_args(rt, ctx, 0x089593B8u, {first});
        call_args(rt, ctx, 0x08959B58u, {unit});
        call_args(rt, ctx, 0x08958D40u, {owner});
        ctx.gpr[6] = ctx.gpr[2];
        call_args(rt, ctx, 0x0895A0D8u, {unit, frame.at(0u)});
        const u32 object = word(rt, owner + 0x1Cu);
        ctx.gpr[6] = frame.at(0u);
        call_args(rt, ctx, word(rt, word(rt, object) + 8u), {object, arg});
    }
}
// Two stages on the pair in the frame: 0x0896A35C fills the pair from a0 (args 0, the pair, 0); 0x08965D34 gives the answer from the
// pair's first float (copied to the scratch slot); then the pair's second float takes the scratch's value and 0x0896A9C4 runs.
// Answers 0x08965D34's v0. Both float inputs (f12, f13) are passed through unchanged.
void func_0896B5C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float fa = ctx.fpr[12];
    const float fb = ctx.fpr[13];
    GuestFrame frame(ctx, 0x30u);
    const u32 scratch = frame.at(0u);
    const u32 pair = frame.at(4u);
    ctx.gpr[8] = 0u;
    call_args(rt, ctx, 0x0896A35Cu, {self, 0u, pair, 0u});
    ctx.fpr[12] = fa;
    ctx.fpr[13] = fb;
    put_float(rt, scratch, float_at(rt, pair));
    const u32 answer = call_args(rt, ctx, 0x08965D34u, {scratch, 0u, pair, 0u});
    ctx.fpr[12] = fa;
    ctx.fpr[13] = fb;
    put_float(rt, pair, float_at(rt, scratch));
    call_args(rt, ctx, 0x0896A9C4u, {self, 0u, pair, 0u});
    ctx.gpr[2] = answer;
}
// The same two stages as 0896B5C0 with the pair as a1 (a2 = 0): 0x0896A35C fills the pair from a0, 0x08965D34 gives the answer from the
// scratch copy of the pair's first float, then the pair's second float takes it and 0x0896A9C4 runs (a2 = 0 again). Answers the v0 of
// 0x08965D34. Both float inputs (f12, f13) are passed through unchanged.
void func_0896B660(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float fa = ctx.fpr[12];
    const float fb = ctx.fpr[13];
    GuestFrame frame(ctx, 0x30u);
    const u32 scratch = frame.at(0u);
    const u32 pair = frame.at(4u);
    ctx.gpr[8] = 0u;
    call_args(rt, ctx, 0x0896A35Cu, {self, pair, 0u, 0u});
    ctx.fpr[12] = fa;
    ctx.fpr[13] = fb;
    put_float(rt, scratch, float_at(rt, pair));
    const u32 answer = call_args(rt, ctx, 0x08965D34u, {scratch, pair, 0u, 0u});
    ctx.fpr[12] = fa;
    ctx.fpr[13] = fb;
    put_float(rt, pair, float_at(rt, scratch));
    call_args(rt, ctx, 0x0896A9C4u, {self, pair, 0u, 0u});
    ctx.gpr[2] = answer;
}
// Initialises the object at a0: its vtable 0x08CB92F8 at +0 and 0x08CB9530 at +0x38 (the sub-object link), then the calls 0x08965B78 on
// its +0x80 member and 0x08968F98 on its +0xD0 member. When the table at +0xCC is not the static one (0x08D74FD0), 0x08B60804 measures it,
// and a non-positive answer reports through 0x08B8542C. Finally 0x08A5B9EC on +0xA0 and 0x089B8884 on +0x84 run, and 0x089BBAC8 on the object.
void func_0896BB6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CB92F8u);
    put(rt, self + 0x38u, 0x08CB9530u);
    call_args(rt, ctx, 0x08965B78u, {word(rt, self + 0x80u)});
    call_args(rt, ctx, 0x08968F98u, {word(rt, self + 0xD0u)});
    const u32 table = word(rt, self + 0xCCu);
    const u32 first = table - 0xCu;
    if (first != 0x08D74FD0u) {
        const u32 status = call_args(rt, ctx, 0x08B60804u, {table - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(status) <= 0) call_args(rt, ctx, 0x08B8542Cu, {first, frame.at(0u)});
    }
    call_args(rt, ctx, 0x08A5B9ECu, {self + 0xA0u});
    call_args(rt, ctx, 0x089B8884u, {self + 0x84u});
    call_args(rt, ctx, 0x089BBAC8u, {self});
}
// For a2 > 0: 0x08978000 fills a handle at the frame's +0; when the handle is null 0x08A5BB7C reports with 0x08CA2F94. 0x089797C0 turns
// the handle (with a3) into a value, which 0x08A85B1C stores in the frame's +4 scratch; when a0 differs from it, 0x08A5BAD8 takes a0 and
// the scratch's word. Both scratch slots are released through 0x08A5B9EC.
void func_08979820(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 kind = ctx.gpr[7];
    const u32 count = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    const u32 handle_slot = frame.at(0u);
    const u32 value_slot = frame.at(4u);
    if (static_cast<s32>(count) > 0) {
        ctx.gpr[4] = handle_slot;
        call_here(rt, ctx, 0x08978000u);
        const u32 handle = word(rt, handle_slot);
        if (handle == 0u) call_args(rt, ctx, 0x08A5BB7Cu, {0x08CA2F94u});
        const u32 value = call_args(rt, ctx, 0x089797C0u, {handle, kind});
        call_args(rt, ctx, 0x08A85B1Cu, {value_slot, value});
        if (owner != value_slot) call_args(rt, ctx, 0x08A5BAD8u, {owner, word(rt, value_slot)});
        call_args(rt, ctx, 0x08A5B9ECu, {value_slot});
        call_args(rt, ctx, 0x08A5B9ECu, {handle_slot});
    }
}
// Clamp helper for 0899D174 / 0899D214: stores `value` at a0's +0x120, clamps it into the range +0x124 .. +0x128 (storing each clamp),
// and when the result is not `base` (the old +0x120) sets 0x60 in the flags at +0x13C. Answers bit 5 of the flags.
u32 store_clamped_field(psprecomp::Runtime &rt, u32 self, float base, float value) {
    put_float(rt, self + 0x120u, value);
    float clamped = value;
    const float lower = float_at(rt, self + 0x124u);
    if (value < lower) {
        clamped = lower;
        put_float(rt, self + 0x120u, lower);
    }
    const float upper = float_at(rt, self + 0x128u);
    if (upper < clamped) {
        clamped = upper;
        put_float(rt, self + 0x120u, upper);
    }
    u32 flags = word(rt, self + 0x13Cu);
    if (!(base == clamped)) {
        flags |= 0x60u;
        put(rt, self + 0x13Cu, flags);
    }
    return (flags >> 5) & 1u;
}
// Ratio of a0's +0x120 and the scale at +0x134 for the float argument f12 (added to the stored value), through 0x08B664A0; the
// result goes through store_clamped_field.
void func_0899D174(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const float base = float_at(rt, self + 0x120u);
    const float divisor = float_at(rt, self + 0x134u);
    ctx.fpr[12] = (base + ctx.fpr[12]) / divisor;
    call_here(rt, ctx, 0x08B664A0u);
    const float value = psp_mul(divisor, ctx.fpr[0]);
    ctx.gpr[2] = store_clamped_field(rt, self, base, value);
}
// As 0899D174 with the argument subtracted: f12 = (+0x120 - f12) / (+0x134), through 0x08B664A0 and store_clamped_field.
void func_0899D214(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const float base = float_at(rt, self + 0x120u);
    const float divisor = float_at(rt, self + 0x134u);
    ctx.fpr[12] = (base - ctx.fpr[12]) / divisor;
    call_here(rt, ctx, 0x08B664A0u);
    const float value = psp_mul(divisor, ctx.fpr[0]);
    ctx.gpr[2] = store_clamped_field(rt, self, base, value);
}
// Widens two boxes: the pointers a1 and a2 (each two floats after the 0x089A8A68 answer's +0 / +4 / +8 / +0xC words) take the maximum
// of their low / high parts and then the minimum of the sums, exactly as asm 089A8A78 does.
void func_089A8A78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 low = ctx.gpr[5];
    const u32 high = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    call_here(rt, ctx, 0x089A8A68u);
    const u32 source = ctx.gpr[2];
    const float source0 = float_at(rt, source);
    if (float_at(rt, low) < source0) put_float(rt, low, source0);
    const float source1 = float_at(rt, source + 4u);
    if (float_at(rt, high) < source1) put_float(rt, high, source1);
    const float sum_low = float_at(rt, source) + float_at(rt, source + 8u);
    if (sum_low < float_at(rt, low)) put_float(rt, low, sum_low);
    const float sum_high = float_at(rt, source + 4u) + float_at(rt, source + 0xCu);
    if (sum_high < float_at(rt, high)) put_float(rt, high, sum_high);
}
// Looks up the object for the record at sp+8 (0x089AB370 fills it; a null record is reported with 0x08CA50C4 through 0x08A5BB7C), turns it
// into a handle with 0x089AA5A0 and releases the record (0x08A5B9EC). A non-null handle is stored in the frame's +0 and handed to 0x08969188
// with the frame's +4 slot; the owner's word there is then released with 0x08A5BAD8 when it differs, and the slot with 0x08A5B9EC.
void func_089ADA98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = frame.at(8u); G[18] = G[4]; G[4] = G[19]; G[17] = frame.at(4u); call_here(rt, ctx, 0x089AB370u); G[4] = 0x08CA50C4u; G[16] = word(rt, frame.at(8u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x089AA5A0u); G[16] = G[2]; G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; G[5] = frame.at(0u); if (G[16] != 0u) { put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08969188u); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08A0AE60 (the three floats at sp + 0/+4/+8 are read by 0x08A0AD9C(a0, sp, sp + 4, sp + 8); v0 = f0 = a fraction): a quarter of a value that
// takes the frame's word at +4 as a limit: below 0.25 it is 1 - the word at +8, else the word at 0 gains 1/3 (wrapped below 1 by one),
// is multiplied by 3 and has 1 added; the result is multiplied by 0.25 into f0.
void func_08A0AE60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}});
    call_set(rt, ctx, 0x08A0AD9Cu, {ctx.gpr[4], frame.at(0u), frame.at(0x4u), frame.at(0x8u)});
    const float limit = float_at(rt, frame.at(0x4u));
    const float third = float_at(rt, frame.at(0x8u));
    float scaled;
    if (0.25f <= limit) {
        float advanced = float_at(rt, frame.at(0u)) + std::bit_cast<float>(0x3EAAAAABu);
        put_float(rt, frame.at(0u), advanced);
        if (1.0f < advanced) {
            advanced = advanced - 1.0f;
            put_float(rt, frame.at(0u), advanced);
        }
        scaled = psp_mul(advanced, 3.0f) + 1.0f;
    } else {
        scaled = 1.0f - third;
    }
    ctx.fpr[0] = psp_mul(scaled, 0.25f);
}
// Fills the record at a0 + 8 (a1 at +0x30, a3 at +0x60) and, when a2 points at a pair, fills it through 0x08B7C830 at a0 + 0x44 and + 0x54;
// then 0x08ACB5B4 on the record, and 0x08ACB1BC on a0 until it answers 0. Tail-calls 0x08A1CB1C.
void func_08A1D398(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[19] = G[4] + 8u; G[18] = G[6]; G[17] = G[4]; G[4] = G[19]; G[16] = G[5]; G[20] = G[7]; call_here(rt, ctx, 0x08A1CDBCu); put(rt, G[19] + 0x30u, G[16]); if (G[18] != 0u) { G[5] = word(rt, G[18]); G[4] = G[17] + 0x44u; G[6] = 0xDu; call_here(rt, ctx, 0x08B7C830u); G[5] = word(rt, G[18] + 4u); G[4] = G[17] + 0x54u; G[6] = 0x14u; call_here(rt, ctx, 0x08B7C830u); } put(rt, G[19] + 0x60u, G[20]); G[5] = G[19]; G[4] = G[17]; call_here(rt, ctx, 0x08ACB5B4u); do { G[4] = G[17]; call_here(rt, ctx, 0x08ACB1BCu); G[4] = G[17]; } while (G[2] != 0u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; jump(ctx, 0x08A1CB1Cu); }
// Builds a 0x38-byte block (0x08A5BC20) filled through 0x08A7E914 and 0x08A76AB4 into the object at a0, which is created by
// 0x08A5BB7C when empty and registered by 0x08B86FB0. Answers a0.
void func_08A2D068(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[5] = 0x08CAC248u;
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A69B3Cu);
    ctx.gpr[4] = 0x38u;
    ctx.gpr[5] = 4u;
    call_here(rt, ctx, 0x08A5BC20u);
    const u32 block = ctx.gpr[2];
    ctx.gpr[4] = block;
    ctx.gpr[5] = frame.at(0u);
    call_here(rt, ctx, 0x08A7E914u);
    ctx.gpr[5] = frame.at(4u);
    ctx.gpr[4] = self;
    put(rt, frame.at(4u), block);
    call_here(rt, ctx, 0x08A76AB4u);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A69D68u);
    // The value loaded here is passed on even when 0x08A5BB7C creates the object (as the original does).
    const u32 owner = word(rt, self);
    ctx.gpr[4] = 0x08CAC258u;
    if (owner == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[4] = owner;
    ctx.gpr[5] = 0x08CAC260u;
    ctx.gpr[6] = 0x08A4C9A4u;
    call_here(rt, ctx, 0x08B86FB0u);
    ctx.gpr[2] = self;
}
// Resets the object at a0: vtable 0x08CB8AC8, the owner at +0x42C (its vtable slot +4 called, then cleared), then the range
// at +0x420..+0x428 handed to 0x08B876E0 and 0x08A5BC54, and 0x08A5B9EC / 0x08A780B0 on the parts at +0x14 and the object.
void func_08A32974(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CB8AC8u; G[16] = G[4]; G[17] = G[4] + 0x420u; G[3] = word(rt, G[4] + 0x42Cu); put(rt, G[16], G[2]); G[4] = G[3]; if (G[3] != 0u) { G[2] = word(rt, G[3]); G[3] = word(rt, G[2] + 4u); call_here(rt, ctx, G[3]); } put(rt, G[16] + 0x42Cu, 0u); G[6] = frame.at(0u); G[4] = word(rt, G[16] + 0x420u); G[5] = word(rt, G[17] + 4u); call_here(rt, ctx, 0x08B876E0u); G[2] = word(rt, G[16] + 0x420u); G[5] = word(rt, G[17] + 8u); G[6] = 4u; G[4] = G[2]; G[5] -= G[2]; G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 2); G[5] <<= 2; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BC54u); G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x08A780B0u); } G[16] = s0; G[17] = s1; }
void func_08A3AD70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; put_float(rt, frame.at(0x20u), ctx.fpr[20]); G[1] = 0x40400000u; ctx.fpr[20] = std::bit_cast<float>(G[1]); if (static_cast<std::int32_t>(G[6]) > 0) { G[16] = word(rt, G[7]); G[4] = 0x08CAD518u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); ctx.fpr[20] = ctx.fpr[0]; } G[4] = frame.at(0u); G[5] = G[17]; call_here(rt, ctx, 0x08A3A9D0u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CAD544u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); ctx.fpr[12] = ctx.fpr[20]; G[4] = G[16]; call_here(rt, ctx, 0x08A3A480u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); ctx.fpr[20] = float_at(rt, frame.at(0x20u)); } G[16] = s0; G[17] = s1; }
// Walks the list at a0 + 0x14 (first node at +0x28, end sentinel a0 + 0x18, node payload at +0x10) and calls 0x08B35FD8 on each
// payload with a1 as key; the first node that matches is stored at +0x10 and the walk ends, otherwise 0x08B5F16C steps on.
// Answers 1.
void func_08A506B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 key = G[5];
    GuestFrame frame(ctx, 0x20u);
    put(rt, self + 0x10u, word(rt, self + 8u));
    if (key != 0u) {
        const u32 list = self + 0x14u;
        const u32 sentinel = self + 0x18u;
        if (word(rt, list + 0x14u) != 0u) {
            u32 node = word(rt, self + 0x20u);
            while (sentinel != node) {
                const u32 item = word(rt, node + 0x10u);
                G[4] = word(rt, item);
                G[5] = key;
                call_here(rt, ctx, 0x08B35FD8u);
                G[4] = node;
                if (G[2] == 0u) {
                    put(rt, self + 0x10u, item);
                    break;
                }
                call_here(rt, ctx, 0x08B5F16Cu);
                node = G[2];
            }
        }
    }
    G[2] = 1u;
}
// Calls the virtual slot 0x28 of the object at a0. When it answers nonzero, 0x08A56884 yields an item (0x08CAF778 is the name
// used when it is null), whose virtual 0x58 is called, and 0x08A5B9EC releases the frame; otherwise 0x08A76E00 is called on
// the object. Answers v0 and v1 of that last result.
void func_08A575DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 vtable = word(rt, self);
    ctx.gpr[3] = vtable;
    const u32 answered = call_indirect(rt, ctx, word(rt, vtable + 0x28u), {self});
    const u32 holder = frame.at(0u);
    u32 result = 0u;
    u32 high = 0u;
    if (answered != 0u) {
        call_set(rt, ctx, 0x08A56884u, {holder, self});
        const u32 item = word(rt, holder);
        if (item == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAF778u});
        const u32 item_vtable = word(rt, item);
        const u32 method = word(rt, item_vtable + 0x58u);
        ctx.gpr[2] = item_vtable;
        result = call_set(rt, ctx, method, {item, method});
        high = ctx.gpr[3];
        call_set(rt, ctx, 0x08A5B9ECu, {holder});
    } else {
        result = call_set(rt, ctx, 0x08A76E00u, {self, self});
        high = ctx.gpr[3];
    }
    ctx.gpr[2] = result;
    ctx.gpr[3] = high;
}
// Builds a temporary (frame + 4) from the argument a1: 0x08AAB5DC on it, then 0x08AABA8C and 0x08AAB540 with it, and 0x08B88F44
// on a0 with its result. Then, when the block at +4 is not the empty one (0x08D74FD0), 0x08B60804 and, if its answer is not
// positive, 0x08B8542C release it. Answers a0.
void func_08A6222C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 value = G[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 scratch = frame.at(4u);
    G[4] = scratch;
    G[5] = value;
    call_here(rt, ctx, 0x08AAB5DCu);
    G[4] = scratch;
    G[2] = word(rt, value + 8u);
    G[5] = word(rt, G[2] + 4u);
    call_here(rt, ctx, 0x08AABA8Cu);
    G[4] = scratch;
    call_here(rt, ctx, 0x08AAB540u);
    G[5] = G[2];
    G[4] = self;
    call_here(rt, ctx, 0x08B88F44u);
    G[3] = word(rt, frame.at(4u));
    const u32 block = G[3] - 0xCu;
    G[4] = G[3] - 4u;
    G[5] = 0xFFFFFFFFu;
    if (block != 0x08D74FD0u) {
        call_here(rt, ctx, 0x08B60804u);
        G[4] = block;
        G[5] = frame.at(0u);
        if (static_cast<s32>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    G[2] = self;
}
// Reads the object at a3 (a vtable call on it, 0x5C, with the buffer at sp + 4 as its argument), then 0x08A97A6C compares the
// result with the limit at object + 0x14, 0x08A5BAD8 releases the buffer when it differs from a1's, and 0x08A5B9EC and
// 0x08A69D68 finish it. Callee-saved s0-s3 restored.
void func_08A6A038(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[17] = G[4]; G[4] = 0x08CB044Cu; G[19] = G[5]; G[18] = frame.at(4u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0x5Cu); G[4] = frame.at(0u); call_here(rt, ctx, G[2]); G[3] = word(rt, G[17] + 0x14u); G[5] = word(rt, frame.at(0u)); G[4] = G[18]; G[5] = G[5] < G[3] ? 1u : 0u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[19]; if (G[19] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A69D68u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Fills the table at a0 (entries at +0, count at +0xC): 0x08A728FC and 0x08A729F8 first, then for each entry 0x08A76AA0 on a
// temporary, 0x08A5BAD8 on the entry when it is not that temporary, and 0x08A5B9EC on the temporary, for every entry.
void func_08A72AF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[5] = 0u; G[17] = G[4]; call_here(rt, ctx, 0x08A728FCu); G[4] = G[17]; G[5] = 0u; call_here(rt, ctx, 0x08A729F8u); G[2] = word(rt, G[17] + 0xCu); if (static_cast<std::int32_t>(G[2]) > 0) { G[19] = frame.at(0u); G[18] = 0u; G[16] = word(rt, G[17]); for (;;) { G[2] = G[18] << 2; G[4] = frame.at(0u); G[16] += G[2]; G[18] += 1u; call_here(rt, ctx, 0x08A76AA0u); G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[2] = word(rt, G[17] + 0xCu); G[2] = static_cast<std::int32_t>(G[18]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; if (G[2] == 0u) break; G[16] = word(rt, G[17]); } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Asks the object at a3 for its virtual 0x40 and compares the answer with the two words at a0 + 0x18 / + 0x1C (a flag for 0x08A97A6C);
// 0x08A5BAD8 releases the buffer when it is not a1, and 0x08A5B9EC finishes it.
void func_08A838C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[17] = G[5]; G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB168Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x40u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = frame.at(0u); G[5] = 0u; if (G[2] != G[18] || G[3] != G[19]) G[5] = 1u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Clears the state at a0: vtable 0x08CCF110, 0x08A88DA4, the optional 0x08B61FC0 on the handle at +0x138 (when the flag at +0x144
// is set), 0x08B0C808 on a0 + 0x20, then the release of the block at +0x1C as 0x08B60804 / 0x08B8542C, and finally 0x08A72308.
void func_08A89308(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CCF110u; G[16] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x08A88DA4u); G[2] = load8(G[16] + 0x144u); if (G[2] != 0u) { G[2] = word(rt, G[16] + 0x138u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B61FC0u); } G[4] = G[16] + 0x20u; call_here(rt, ctx, 0x08B0C808u); G[3] = word(rt, G[16] + 0x1Cu); G[2] = 0x08D74FD0u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08A72308u); } G[16] = s0; G[17] = s1; }
// Virtual 0x58 of the object at a3 (its answer goes to a2), then 0x08B71980 on a0 + 0x18 / + 0x1C with it and a3 = v1;
// the flag (answer < 1) goes to 0x08A97A6C, and the buffer is released as in the other object callers.
void func_08A8B678(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; G[16] = word(rt, G[7]); G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB1BE8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[5] = word(rt, G[2] + 0x58u); G[4] = G[16]; call_here(rt, ctx, G[5]); G[6] = G[2]; G[4] = G[18]; G[5] = G[19]; G[7] = G[3]; call_here(rt, ctx, 0x08B71980u); G[5] = G[2] < 1u ? 1u : 0u; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Same as 0x08A8B678 with 0x08B71A08 in place of 0x08B71980, and the flag is set when the answer is nonzero.
void func_08A8B718(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; G[16] = word(rt, G[7]); G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB1BE8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[5] = word(rt, G[2] + 0x58u); G[4] = G[16]; call_here(rt, ctx, G[5]); G[6] = G[2]; G[4] = G[18]; G[5] = G[19]; G[7] = G[3]; call_here(rt, ctx, 0x08B71A08u); G[5] = G[2] != 0u ? 1u : 0u; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Same as 0x08A8B678 with 0x08B71A90 in place of 0x08B71980, and the flag is set when the answer is above 0 (signed).
void func_08A8B7B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; G[16] = word(rt, G[7]); G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB1BE8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16]); G[5] = word(rt, G[2] + 0x58u); G[4] = G[16]; call_here(rt, ctx, G[5]); G[6] = G[2]; G[4] = G[18]; G[5] = G[19]; G[7] = G[3]; call_here(rt, ctx, 0x08B71A90u); G[5] = static_cast<std::int32_t>(G[2]) > 0 ? 1u : 0u; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A8C384(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 first = word(rt, self + 0x30u);
    report_if_null(rt, ctx, first, 0x08CB1CC0u);
    const u32 second = word(rt, first + 0x30u);
    report_if_null(rt, ctx, second, 0x08CB1CC8u);
    const u32 owner = word(rt, self + 0x30u);
    const u32 count = word(rt, second + 0x18u);
    report_if_null(rt, ctx, owner, 0x08CB1CC0u);
    const u32 inner = word(rt, owner + 0x30u);
    report_if_null(rt, ctx, inner, 0x08CB1CC8u);
    put(rt, inner + 0x18u, count + 1u);
    ctx.gpr[2] = count;
}
// Calls 0x08B85EB8 on a temporary (sp + 4, with sp + 1 as a2) and 0x08C31E0C on a0 + 8 with it; then the block released as in
// 0x08A6222C. Answers the word at +0x14 of the result, or 0 when the result is the head (a0 + 0xC).
void func_08AA9AC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[17] = frame.at(4u); G[6] = frame.at(1u); G[18] = G[4]; G[16] = G[4] + 8u; G[4] = G[17]; call_here(rt, ctx, 0x08B85EB8u); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08C31E0Cu); G[3] = word(rt, frame.at(4u)); G[17] = G[2]; G[16] = G[3] - 0xCu; G[2] = 0x08D74FD0u; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = G[18] + 0xCu; G[3] = 0u; if (G[2] != G[17]) G[3] = word(rt, G[17] + 0x14u); G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// Writes the vtable 0x08CD55E8 into a0, releases the block at the object's +0x18 as in 0x08A6222C, then 0x08A69D68 on a0 + 0x10,
// 0x08A5B930 on the word at +0xC when set, 0x08A5BB5C on a0, and 0x08A5BC54 with 0x24 and 4.
void func_08AAE7D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    GuestFrame frame(ctx, 0x20u);
    G[3] = 0x08CD55E8u;
    G[5] = 0xFFFFFFFFu;
    G[2] = word(rt, self + 0x18u);
    G[4] = G[2] - 4u;
    const u32 block = G[2] - 0xCu;
    G[2] = 0x08D74FD0u;
    put(rt, self, G[3]);
    if (block != G[2]) {
        call_here(rt, ctx, 0x08B60804u);
        G[4] = block;
        G[5] = frame.at(0u);
        if (static_cast<s32>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    G[4] = self + 0x10u;
    call_here(rt, ctx, 0x08A69D68u);
    G[2] = word(rt, self + 0xCu);
    G[4] = G[2];
    if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u);
    G[4] = self;
    call_here(rt, ctx, 0x08A5BB5Cu);
    G[4] = self;
    G[5] = 0x24u;
    G[6] = 4u;
    call_here(rt, ctx, 0x08A5BC54u);
}
// Dispatch on a0 (1 or 0) with the name pointers 0x08CFFA70 / 0x08CFFA54 / 0x08CFFA2C; answers nothing, tail-calls 0x08B28DCC
// or 0x08C3C284 and returns early when the pair does not match 0xFFFF.
void func_08ABA6A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 selector = ctx.gpr[4];
        const u32 value = ctx.gpr[5];
        ctx.gpr[2] = 1u;
        ctx.gpr[3] = value;
        if (selector == 1u) {
            ctx.gpr[4] = 0x08CFFA70u;
            ctx.gpr[5] = 0x08CB432Cu;
            ctx.gpr[2] = 0xFFFFu;
            ctx.gpr[6] = 4u;
            if (value != 0xFFFFu) return;
            call_here(rt, ctx, 0x08C3C230u);
            ctx.gpr[4] = 0x08CFFA54u;
            call_here(rt, ctx, 0x08C3C1B4u);
            ctx.gpr[4] = 0x08CFFA2Cu;
            target = 0x08B28DCCu;
        } else {
            ctx.gpr[4] = 0x08D00000u;
            if (selector != 0u) return;
            ctx.gpr[2] = 0xFFFFu;
            ctx.gpr[4] = 0x08CFFA2Cu;
            if (value != 0xFFFFu) return;
            call_here(rt, ctx, 0x08B28DC4u);
            ctx.gpr[4] = 0x08CFFA54u;
            call_here(rt, ctx, 0x08C3C274u);
            ctx.gpr[4] = 0x08CFFA70u;
            target = 0x08C3C284u;
        }
    }
    jump(ctx, target);
}
// Clears the two words at a0 when a3 (the size) is under 0x44. Otherwise 0x08AC1EAC on a2 when it is set, stores a1 at a0, takes
// a 0x14-byte block (0x08B62344) with the vtable 0x08CD65C0, flag 1, a1 and a2 as in the source, links it at a0 + 4 and
// 0x08B8E380 on a0 + 4. Answers a0.
void func_08AC1F40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[6];
    ctx.gpr[7] = ctx.gpr[7] < 0x44u ? 1u : 0u;
    if (ctx.gpr[7] != 0u) {
        put(rt, self, 0u);
        put(rt, self + 4u, 0u);
    } else {
        ctx.gpr[4] = source;
        if (source != 0u) call_here(rt, ctx, 0x08AC1EACu);
        put(rt, self, source);
        ctx.gpr[4] = 0x14u;
        call_here(rt, ctx, 0x08B62344u);
        const u32 block = ctx.gpr[2];
        ctx.gpr[3] = 0x08CD65C0u;
        ctx.gpr[7] = 1u;
        put(rt, block + 4u, 1u);
        ctx.gpr[5] = source;
        ctx.gpr[4] = self + 4u;
        put(rt, block, 0x08CD65C0u);
        ctx.gpr[6] = source;
        put(rt, block + 8u, 1u);
        put(rt, block + 0xCu, source);
        put(rt, self + 4u, block);
        call_here(rt, ctx, 0x08B8E380u);
    }
    ctx.gpr[2] = self;
}
// Calls 0x08AD5ED8 on the word at a0 + 0x29C with the record at a1 + 0x14; when that answers 0 and a slot there is set, 0x08AD6398
// releases it; then 0x08AD6D8C on the same word with a2 fills the slot, and when it is set the flag a3 is stored at +0x23 and a1 at +4.
// Answers 1 when it stored, 0 otherwise.
void func_08AD1F9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = G[7]; G[19] = G[5]; G[18] = G[6]; G[17] = G[5] + 0x14u; G[16] = G[4]; G[4] = word(rt, G[4] + 0x29Cu); G[5] = word(rt, G[17] + 8u); call_here(rt, ctx, 0x08AD5ED8u); G[3] = 1u; if (G[2] == 0u) { G[2] = word(rt, G[17] + 8u); G[5] = G[2]; if (G[2] != 0u) { G[4] = word(rt, G[16] + 0x29Cu); call_here(rt, ctx, 0x08AD6398u); G[4] = word(rt, G[16] + 0x29Cu); } G[5] = G[18]; call_here(rt, ctx, 0x08AD6D8Cu); put(rt, G[17] + 8u, G[2]); G[3] = 0u; if (G[2] != 0u) { store8(G[2] + 0x23u, G[20]); G[3] = 1u; put(rt, G[2] + 4u, G[19]); } } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// Sets or clears bit 4 of the flags at a0 + 0x8A (and the bit of a1 in +0x8B that matches it) around 0x08AEB808 / 0x08AEB82C, then
// does the same on the word at +0xC with a1 (nonzero sets the bit, zero clears it).
void func_08ADFCEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5];
    const u32 wanted = flag == 0u ? 0u : 4u;
    const u32 flags = self + 0x8Au;
    GuestFrame frame(ctx, 0x20u);
    const u32 current = sext(load8(flags + 1u), 8) & 4u;
    ctx.gpr[2] = current;
    if (current != wanted) {
        call_here(rt, ctx, 0x08AEB808u);
        store8(self + 0x8Au, load8(self + 0x8Au) | 4u);
        const u32 changed = (load8(flags + 1u) & ~4u) | wanted;
        ctx.gpr[3] = changed;
        store8(flags + 1u, changed);
        call_here(rt, ctx, 0x08AEB82Cu);
    }
    call_here(rt, ctx, 0x08AEB808u);
    const u32 state = word(rt, self + 0xCu);
    const u32 next = flag != 0u ? (state | 4u) : (state & ~4u);
    ctx.gpr[2] = next;
    put(rt, self + 0xCu, next);
    call_here(rt, ctx, 0x08AEB82Cu);
}
void func_08AE2C98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const s32 index = static_cast<s32>(G[4]);
    const u32 argument = G[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 table = 0x08D40930u;
    if (index >= 0) {
        const s32 last = static_cast<s32>(word(rt, table + 0x28u) - 1u);
        if (!(last < index)) {
            const u32 record = word(rt, table + 0x24u) + static_cast<u32>(index) * 36u;
            if ((word(rt, record + 0xCu) & 1u) != 0u) {
                G[2] = record;
                return;
            }
        }
    }
    if (argument != 0u && (word(rt, 0x08CDFB3Cu) & 2u) != 0u) {
        G[4] = word(rt, 0x08CDFB44u);
        G[5] = 0x08C9145Cu;
        G[6] = 0xC3u;
        G[7] = 0x08C91468u;
        call_here(rt, ctx, 0x08AD83B8u);
    }
    G[2] = 0u;
}
// Table lookup in the records at 0x08D40930 (36-byte records from the table pointer at +0x24, count at +0x28): answers the record of
// `index` when it is valid and its bit 0 (at +0xC) is set. Otherwise answers 0, and when a1 is non-null and the flag word 0x08CDFB3C has
// bit 1 it first calls 0x08AD83B8 with (word 0x08CDFB44, 0x08C9145C, 0xC3, 0x08C91468).
// Walks the chain of nodes from the word at a0+0x18 along each node's next pointer (+4), stopping at a null node or at one whose key
// (+8) is negative. A node whose key equals the word at a1+4 gets its byte +0x55 set to 1, after 0x08AE85E8 has been called with its
// halfword +0x1A and the argument block (8, the word at a1+8) at the frame. Answers 1 when the last key read is negative, else 0.
void func_08AE39C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x60u); G[16] = 0u; G[3] = word(rt, G[4] + 0x18u); G[18] = word(rt, G[5] + 8u); G[2] = word(rt, G[3] + 8u); G[2] = static_cast<std::int32_t>(G[2]) < 0 ? 1u : 0u; if (G[2] == 0u) G[16] = G[3]; G[17] = word(rt, G[5] + 4u); if (G[16] != 0u) { G[20] = 8u; G[19] = 1u; do { G[2] = word(rt, G[16] + 8u); G[5] = frame.at(0u); if (G[2] == G[17]) { put(rt, frame.at(0u), G[20]); put(rt, frame.at(4u), G[18]); G[4] = sext(load16(G[16] + 0x1Au), 16); call_here(rt, ctx, 0x08AE85E8u); store8(G[16] + 0x55u, G[19]); } G[3] = word(rt, G[16] + 4u); G[2] = word(rt, G[3] + 8u); G[2] = static_cast<std::int32_t>(G[2]) < 0 ? 1u : 0u; if (G[2] != 0u) G[3] = 0u; G[16] = G[3]; } while (G[3] != 0u); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// Table lookup in the 160-byte records at 0x08D40978 (table pointer at +0x24, count at +0x28): answers the record of `index` when it is
// valid and its bit 0 (at +0xC) is set. Otherwise answers 0, and when a1 is non-null and the flag word 0x08CDFB3C has bit 1 it first calls
// 0x08AD83B8 with (word 0x08CDFB44, 0x08C91908, 0x17C, 0x08C91914).
void func_08AE655C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const s32 index = static_cast<s32>(G[4]);
    const u32 argument = G[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 table = 0x08D40978u;
    if (index >= 0) {
        const s32 last = static_cast<s32>(word(rt, table + 0x28u) - 1u);
        if (!(last < index)) {
            const u32 record = word(rt, table + 0x24u) + static_cast<u32>(index) * 160u;
            if ((word(rt, record + 0xCu) & 1u) != 0u) {
                G[2] = record;
                return;
            }
        }
    }
    if (argument != 0u && (word(rt, 0x08CDFB3Cu) & 2u) != 0u) {
        G[4] = word(rt, 0x08CDFB44u);
        G[5] = 0x08C91908u;
        G[6] = 0x17Cu;
        G[7] = 0x08C91914u;
        call_here(rt, ctx, 0x08AD83B8u);
    }
    G[2] = 0u;
}
// Fills the run of 0x08D40A38 entries for `index` (< 8) with (base, end, count, base) at slot index*16 and at the 32 records from
// index*512+0x80; answers `count`, or 0 when index >= 8 or end < base (end = base + count - 1).
void func_08AE9540(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 index = G[4];
    const u32 base = G[5];
    const u32 count = G[6];
    const u32 end = base + count - 1u;
    GuestFrame frame(ctx, 0x10u);
    G[2] = 0u;
    if (index >= 8u || static_cast<s32>(end) < static_cast<s32>(base)) return;
    const u32 table = 0x08D40A38u;
    const u32 length = end - base + 1u;
    const u32 slot = table + index * 16u;
    put(rt, slot + 0x18u, base);
    put(rt, slot + 0xCu, base);
    put(rt, slot + 0x10u, end);
    put(rt, slot + 0x14u, length);
    put(rt, frame.at(4u), end);
    put(rt, frame.at(8u), length);
    put(rt, frame.at(0xCu), base);
    put(rt, frame.at(0u), base);
    u32 record = table + index * 512u + 0x80u;
    for (u32 i = 0; i < 32u; ++i, record += 0x10u) {
        put(rt, record + 0xCu, base);
        put(rt, record + 0x10u, end);
        put(rt, record + 0x14u, length);
        put(rt, record + 0x18u, base);
    }
    G[2] = count;
}
// Calls 0x08B5240C on the object (a1) with a1 = the word at +0x1C of the row picked by a1's signed halfword at +0x8E (32-byte rows in the
// array at a0+0x1C), and a2 = the word at +8 of the entry picked by a1's signed halfword at +0x8A (12-byte entries at a0+0x2C; a2 = 0 when
// that index is negative or the count at a0+0x26 is zero). Then, when the flag (a2) is non-negative, tail-calls 0x08B52560 with
// (object, 8, flag); otherwise answers the call's v0.
void func_08AF6D2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = G[4];
    const u32 object = G[5];
    const u32 flag = G[6];
    GuestFrame frame(ctx, 0x10u);
    const u32 row = word(rt, owner + 0x1Cu) + static_cast<u32>(signed_half(rt, object + 0x8Eu)) * 32u;
    const s32 index = static_cast<s32>(signed_half(rt, object + 0x8Au));
    u32 entry_value = 0u;
    if (index >= 0 && load16(owner + 0x26u) != 0u) {
        const u32 entry = word(rt, owner + 0x2Cu) + static_cast<u32>(index) * 12u;
        entry_value = word(rt, entry + 8u);
    }
    G[4] = object;
    G[5] = word(rt, row + 0x1Cu);
    G[6] = entry_value;
    call_here(rt, ctx, 0x08B5240Cu);
    G[4] = object;
    G[5] = 8u;
    G[6] = flag;
    if (static_cast<s32>(flag) >= 0) jump(ctx, 0x08B52560u);
}
// Finds a node in the list that starts at the slot of the table entry a1 (entries of 240 bytes at word(a0), slot = signed halfword at
// +0xEC, a negative slot means none): the nodes are 8-byte records in the array at a0+0x44, walked by their signed link at +6 (a negative
// link ends the walk) and matched by their signed halfword at +2 against a2. Answers the matching node, or 0. The frame gets the node and
// list pointers the asm stores there.
void func_08B01804(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = G[4];
    const u32 key = G[6];
    GuestFrame frame(ctx, 0x30u);
    const u32 table = word(rt, owner) + G[5] * 240u;
    const s32 slot = static_cast<s32>(signed_half(rt, table + 0xECu));
    G[3] = static_cast<u32>(slot);
    G[7] = owner;
    if (slot < 0) {
        G[2] = 0u;
        G[5] = 0u;
        return;
    }
    const u32 links = owner + 0x44u;
    const u32 base = word(rt, links);
    const u32 first = base + static_cast<u32>(slot) * 8u;
    const u32 scratch = word(rt, frame.at(0u));
    put(rt, frame.at(0x20u), scratch);
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(8u), first);
    put(rt, frame.at(4u), links);
    put(rt, frame.at(0x10u), scratch);
    put(rt, frame.at(0x14u), links);
    put(rt, frame.at(0x18u), first);
    put(rt, frame.at(0x1Cu), 0u);
    put(rt, frame.at(0x24u), links);
    put(rt, frame.at(0x28u), first);
    put(rt, frame.at(0x2Cu), 0u);
    G[4] = scratch;
    G[3] = links;
    u32 node = first;
    while (node != 0u) {
        if (signed_half(rt, node + 2u) == key) {
            G[2] = node;
            G[5] = node;
            return;
        }
        const s32 link = static_cast<s32>(signed_half(rt, node + 6u));
        if (link < 0) break;
        node = base + static_cast<u32>(link) * 8u;
    }
    G[2] = 0u;
    G[5] = 0u;
}
// Calls 0x08B05B1C on the object (a0) once per count at +0x40 (with f12 = the argument f12) when the word at +0x34 is set, then tail-calls
// 0x08B058A0 with (object, a1) and f12; when +0x34 is clear it answers 0. f20 keeps the argument and is restored from the frame.
void func_08B05D24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 object = G[4];
    const u32 argument = G[5];
    put_float(rt, frame.at(0x10u), ctx.fpr[20]);
    ctx.fpr[20] = ctx.fpr[12];
    bool tail = false;
    G[2] = word(rt, object + 0x34u);
    if (G[2] != 0u) {
        ctx.fpr[12] = ctx.fpr[20];
        if (static_cast<s32>(word(rt, object + 0x40u)) > 0) {
            u32 done = 0u;
            do {
                G[4] = object;
                call_here(rt, ctx, 0x08B05B1Cu);
                done += 1u;
                ctx.fpr[12] = ctx.fpr[20];
            } while (static_cast<s32>(done) < static_cast<s32>(word(rt, object + 0x40u)));
        }
        G[4] = object;
        G[5] = argument;
        tail = true;
    }
    ctx.fpr[20] = float_at(rt, frame.at(0x10u));
    if (tail) jump(ctx, 0x08B058A0u);
}
// Float: calls 0x08BBBEC4 for a0 with a1 = the object at +0x38 and again for a0+0xC with a1 = the object at +0x50, and answers
// (first + second) - clamp(f14, -f13 .. f13) * f12, where the clamp is f14 limited to [-f13, f13] (f13 is the width, f12 the scale).
// f20-f23 are saved in the frame and restored.
void func_08B05F9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); put_float(rt, frame.at(0x14u), ctx.fpr[21]); ctx.fpr[21] = ctx.fpr[13]; G[17] = G[4]; G[16] = G[5]; G[5] += 0x38u; put_float(rt, frame.at(0x1Cu), ctx.fpr[23]); ctx.fpr[23] = ctx.fpr[12]; put_float(rt, frame.at(0x18u), ctx.fpr[22]); ctx.fpr[22] = ctx.fpr[14]; put_float(rt, frame.at(0x10u), ctx.fpr[20]); call_here(rt, ctx, 0x08BBBEC4u); G[4] = G[17] + 0xCu; G[5] = G[16] + 0x50u; ctx.fpr[20] = ctx.fpr[0]; call_here(rt, ctx, 0x08BBBEC4u); ctx.fpr[1] = -ctx.fpr[21]; const bool low = ctx.fpr[22] < ctx.fpr[1]; ctx.fpr[20] = ctx.fpr[20] + ctx.fpr[0]; if (!low) ctx.fpr[1] = ctx.fpr[22]; if (!(ctx.fpr[1] < ctx.fpr[21])) ctx.fpr[1] = ctx.fpr[21]; ctx.fpr[0] = ctx.fpr[1] * ctx.fpr[23]; ctx.fpr[0] = ctx.fpr[20] - ctx.fpr[0]; ctx.fpr[23] = float_at(rt, frame.at(0x1Cu)); ctx.fpr[22] = float_at(rt, frame.at(0x18u)); ctx.fpr[21] = float_at(rt, frame.at(0x14u)); ctx.fpr[20] = float_at(rt, frame.at(0x10u)); } G[16] = s0; G[17] = s1; }
// Copies 0xC0 bytes from a1 to a0+0xE4, 16 bytes per step (each step reads its four words before writing them): word by word when both
// addresses are 4-aligned, byte by byte otherwise. Leaves the destination and source ends in a2 and a3, and the last words in v0, v1, a0, a1.
void func_08B088F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 source = G[5];
    const u32 destination = G[4] + 0xE4u;
    const u32 end = source + 0xC0u;
    const bool aligned = ((source | destination) & 3u) == 0u;
    u32 from = source;
    u32 to = destination;
    u32 chunk[4] = {0u, 0u, 0u, 0u};
    do {
        for (u32 k = 0; k < 4u; ++k) {
            const u32 address = from + 4u * k;
            if (aligned) {
                chunk[k] = word(rt, address);
            } else {
                chunk[k] = static_cast<u32>(load8(address)) | (static_cast<u32>(load8(address + 1u)) << 8) |
                           (static_cast<u32>(load8(address + 2u)) << 16) | (static_cast<u32>(load8(address + 3u)) << 24);
            }
        }
        for (u32 k = 0; k < 4u; ++k) {
            if (aligned) {
                put(rt, to + 4u * k, chunk[k]);
            } else {
                for (u32 b = 0; b < 4u; ++b) store8(to + 4u * k + b, chunk[k] >> (8u * b));
            }
        }
        from += 0x10u;
        to += 0x10u;
    } while (from != end);
    G[2] = chunk[0];
    G[3] = chunk[1];
    G[4] = chunk[2];
    G[5] = chunk[3];
    G[6] = to;
    G[7] = from;
    G[8] = end;
}
// Calls 0x08B344E0 with 0x08D473E8, then calls a virtual of the object at word(a0)+0x110 (none when that is 0): slot +0x14 for mode 2;
// for mode 5 slot +0x18 first, and slot +0x14 again only when that answers 5. Mode 0 means the word at 0x08CE0A24. Ends with a tail call
// to 0x08B3457C with 0x08D473E8.
void func_08B0A79C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = G[4];
    u32 mode = G[5];
    G[4] = 0x08D473E8u;
    call_here(rt, ctx, 0x08B344E0u);
    if (mode == 0u) mode = word(rt, 0x08CE0A24u);
    const u32 target = word(rt, word(rt, object) + 0x110u);
    if (target != 0u) {
        if (mode == 2u) {
            G[4] = target;
            G[2] = word(rt, target);
            call_here(rt, ctx, word(rt, G[2] + 0x14u));
        } else if (mode == 5u) {
            G[4] = target;
            G[2] = word(rt, word(rt, target) + 0x18u);
            call_here(rt, ctx, G[2]);
            if (G[2] == mode) {
                G[4] = target;
                G[2] = word(rt, target);
                call_here(rt, ctx, word(rt, G[2] + 0x14u));
            }
        }
    }
    G[4] = 0x08D473E8u;
    jump(ctx, 0x08B3457Cu);
}
// Calls 0x08B0F264 on a 0x40-byte scratch block at sp+0x10 (its first four words zeroed; a1-a3 as the caller gave them, t0 = sp, t1 = the
// low byte of the caller's t0), then copies the 60 bytes of the block (sp+0x10..sp+0x4C) to a0, in 16-byte steps followed by three words.
// Answers a0.
void func_08B0F920(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 destination = G[4];
    const u32 low_byte = G[8] & 0xFFu;
    GuestFrame frame(ctx, 0x60u);
    const u32 block = frame.at(0x10u);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    G[9] = low_byte;
    G[8] = frame.at(0u);
    G[4] = block;
    call_here(rt, ctx, 0x08B0F264u);
    u32 from = block;
    u32 to = destination;
    const u32 end = frame.at(0x40u);
    do {
        G[2] = word(rt, from);
        G[3] = word(rt, from + 4u);
        G[4] = word(rt, from + 8u);
        G[5] = word(rt, from + 0xCu);
        put(rt, to, G[2]);
        from += 0x10u;
        to += 0x10u;
        put(rt, to - 0xCu, G[3]);
        put(rt, to - 8u, G[4]);
        put(rt, to - 4u, G[5]);
    } while (from != end);
    G[2] = word(rt, from + 8u);
    G[3] = word(rt, from);
    G[4] = word(rt, from + 4u);
    put(rt, to + 8u, G[2]);
    put(rt, to, G[3]);
    put(rt, to + 4u, G[4]);
    G[2] = destination;
}
void func_08B1F5DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 expected_first = ctx.gpr[5];
    const u32 desired_first = ctx.gpr[6];
    const u32 expected_second = ctx.gpr[7];
    const u32 desired_second = ctx.gpr[8];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[4] = self + 8u;
    call_here(rt, ctx, 0x08B34D40u);
    bool swapped = false;
    if (word(rt, self) == expected_first && word(rt, self + 4u) == expected_second) {
        put(rt, self, desired_first);
        swapped = true;
        put(rt, self + 4u, desired_second);
    }
    call_args(rt, ctx, 0x08B34D80u, {self + 8u});
    ctx.gpr[2] = swapped ? 1u : 0u;
}
// Through the chain of owners at +0x30 (each null one reported with its text): the counter at +0x18 of the second link is read and
// stored incremented in the same place reached again from a0; answers the old value.
// Calls the slot +0x48 of the object at a0+0xB0 with a1 = the word at +0xC0. When it answers 1, calls the slot +0x68 of the same object with
// (the halfword at +0x938 in a frame block, 0x4E21, 0xC, 1, the word at +0xC0), then stores -1 at +0xC0 and answers -1. A negative answer
// stores -1 at +0xC0 and 1 at +0xB8 and answers -1; zero and positive answers pass through unchanged.
void func_08B408B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = G[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 sub = word(rt, object + 0xB0u);
    G[4] = sub;
    G[5] = word(rt, object + 0xC0u);
    G[2] = word(rt, word(rt, sub) + 0x48u);
    call_here(rt, ctx, G[2]);
    const s32 answer = static_cast<s32>(G[2]);
    if (answer == 1) {
        const u32 scale = load16(object + 0x938u);
        const u32 target = word(rt, object + 0xB0u);
        put(rt, frame.at(8u), 0u);
        store16(frame.at(8u), scale);
        put(rt, frame.at(0u), 0u);
        put(rt, frame.at(4u), 0u);
        G[4] = target;
        G[5] = 0x4E21u;
        G[6] = frame.at(0u);
        G[7] = 0xCu;
        G[8] = word(rt, object + 0xC0u);
        G[9] = 1u;
        G[2] = word(rt, word(rt, target) + 0x68u);
        call_here(rt, ctx, G[2]);
        put(rt, object + 0xC0u, 0xFFFFFFFFu);
        G[2] = 0xFFFFFFFFu;
    } else if (answer < 0) {
        put(rt, object + 0xC0u, 0xFFFFFFFFu);
        store8(object + 0xB8u, 1u);
        G[2] = 0xFFFFFFFFu;
    }
}
// Virtual dispatch on the object (a0): slot +0x84 is called with (0, a1, 0) and answers r; a negative r is the answer. Otherwise slot +0x80
// is called with a1 = r and answers s, and s = 0 is the answer. Otherwise slot +0x94 is called with a1 = s, and the object's slot +0xA8 is
// tail-called with (object, s).
void func_08B47E9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    u32 vtable = word(rt, object);
    u32 method = word(rt, vtable + 0x84u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = vtable;
    const u32 first = call_set(rt, ctx, method, {object, 0u, argument, 0u});
    if (static_cast<s32>(first) < 0) return;
    vtable = word(rt, object);
    method = word(rt, vtable + 0x80u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = vtable;
    const u32 second = call_set(rt, ctx, method, {object, first});
    if (second == 0u) return;
    vtable = word(rt, object);
    method = word(rt, vtable + 0x94u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = vtable;
    call_set(rt, ctx, method, {object, second});
    vtable = word(rt, object);
    ctx.gpr[3] = vtable;
    ctx.gpr[4] = object;
    ctx.gpr[5] = second;
    ctx.gpr[25] = word(rt, vtable + 0xA8u);
    jump(ctx, ctx.gpr[25]);
}
// Allocates a 0xC-byte block (align 0x10, 0x08B2CB18) from the pool at a0+0x28 and, when it is not null, stores a1, a2 and a3 in it; then
// allocates a second block the same way and, when that is not null, calls 0x08C524C4 with (second, first). Tail-calls 0x08B1FBEC with
// (a0+0xC, second).
void func_08B47FD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = G[6]; G[6] = 0x10u; G[19] = G[5]; G[5] = 0xCu; G[18] = G[4]; G[16] = G[7]; G[4] = word(rt, G[4] + 0x28u); call_here(rt, ctx, 0x08B2CB18u); G[17] = G[2]; G[5] = 0xCu; G[6] = 0x10u; if (G[2] != 0u) { put(rt, G[2], G[19]); put(rt, G[2] + 4u, G[20]); put(rt, G[2] + 8u, G[16]); } G[4] = word(rt, G[18] + 0x28u); call_here(rt, ctx, 0x08B2CB18u); G[16] = G[2]; G[5] = G[17]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08C524C4u); G[4] = G[18] + 0xCu; G[5] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; jump(ctx, 0x08B1FBECu); }
// Calls 0x08B52320 on a2 and divides t3*8 by its answer n (unsigned; n = 0 gives lo = 0xFFFFFFFF and hi = the dividend). Then calls
// 0x08B52308 with (a0, a3, a1, a2, t0 = the quotient) and tail-calls 0x08B54730 with (a0, a3, the entry t0, the entry t1).
void func_08B5236C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 a0 = G[4];
    const u32 a1 = G[5];
    const u32 a2 = G[6];
    const u32 a3 = G[7];
    const u32 t0 = G[8];
    const u32 t1 = G[9];
    const u32 dividend = G[11] << 3;
    GuestFrame frame(ctx, 0x20u);
    G[4] = a2;
    call_here(rt, ctx, 0x08B52320u);
    if (G[2] == 0u) {
        ctx.lo = 0xFFFFFFFFu;
        ctx.hi = dividend;
    } else {
        ctx.lo = dividend / G[2];
        ctx.hi = dividend % G[2];
    }
    const u32 quotient = ctx.lo;
    G[4] = a0;
    G[5] = a3;
    G[6] = a1;
    G[7] = a2;
    G[8] = quotient;
    call_here(rt, ctx, 0x08B52308u);
    G[4] = a0;
    G[5] = a3;
    G[6] = t0;
    G[7] = t1;
    jump(ctx, 0x08B54730u);
}
// Allocates a block (0x08B59AC8) of unit * (a1 rounded up to 64) * a2 bytes, unit = 4 when a3 is 3, else 2. The block pointer is stored at
// a0; when it is not null the object gets a2 at +0x1C and +0xC, a3 at +4, a1 at +8 and +0x18, and zeros at +0x10 and +0x14. Answers 1 when the
// block was allocated, else 0.
void func_08B52870(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = G[4];
    const u32 count = G[5];
    const u32 stride = G[6];
    const u32 kind = G[7];
    GuestFrame frame(ctx, 0x20u);
    const u32 unit = kind == 3u ? 4u : 2u;
    const u32 rounded = (count + 0x3Fu) & ~0x3Fu;
    G[4] = unit * rounded * stride;
    call_here(rt, ctx, 0x08B59AC8u);
    const u32 block = G[2];
    put(rt, object, block);
    G[2] = 0u;
    if (block != 0u) {
        put(rt, object + 0x1Cu, stride);
        put(rt, object + 4u, kind);
        put(rt, object + 0x18u, count);
        put(rt, object + 8u, count);
        put(rt, object + 0xCu, stride);
        put(rt, object + 0x10u, 0u);
        put(rt, object + 0x14u, 0u);
        G[2] = 1u;
    }
}
void func_08B61540(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 name = ctx.gpr[5];
    const u32 mode = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    const u32 handle = call_args(rt, ctx, 0x08B613D8u, {mode});
    u32 result = 0u;
    if (handle != 0u && call_args(rt, ctx, 0x08B61534u, {self, name}) == 0u) {
        const u32 file = call_args(rt, ctx, 0x08B78040u, {name, handle});
        put(rt, self, file);
        if (file != 0u) {
            store8(self + 4u, 1u);
            if (name == 0u) call_args(rt, ctx, 0x08B7B3C0u, {file, 0u, 2u, 0u});
            result = self;
        }
    }
    ctx.gpr[2] = result;
}
// Under the lock at a0 + 8 (0x08B34D40 / 0x08B34D80): when the pair at a0 equals (a1, a3) it becomes (a2, t0); answers whether it did.
// Stores a0..a3 in a frame record, has 0x08B72314 fill two results (the record and a second block at sp+0x28, from sp and sp+8), and when
// both first words are at least 2 answers 0x08B72440 on the two results. Otherwise answers -1.
void func_08B71B30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 block = frame.at(0x10u);
    const u32 other = frame.at(0x28u);
    put(rt, frame.at(0u), G[4]);
    put(rt, frame.at(4u), G[5]);
    put(rt, frame.at(8u), G[6]);
    put(rt, frame.at(0xCu), G[7]);
    G[4] = frame.at(0u);
    G[5] = block;
    call_here(rt, ctx, 0x08B72314u);
    G[4] = frame.at(8u);
    G[5] = other;
    call_here(rt, ctx, 0x08B72314u);
    u32 result = 0xFFFFFFFFu;
    if (word(rt, block) >= 2u && word(rt, other) >= 2u) {
        G[4] = block;
        G[5] = other;
        call_here(rt, ctx, 0x08B72440u);
        result = G[2];
    }
    G[2] = result;
}
void func_08B785BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 error_out = ctx.gpr[4];
    const u32 text = ctx.gpr[5];
    const u32 flags_out = ctx.gpr[6];
    u32 result = 0u;
    u32 access = 0u;
    u32 base = 0u;
    const u32 mode = sext(load8(text), 8);
    if (mode == 'r') {
        result = 4u;
        access = 0u;
        base = 0u;
    } else if (mode == 'w') {
        result = 8u;
        access = 1u;
        base = 0x600u;
    } else if (mode == 'a') {
        result = 0x108u;
        access = 1u;
        base = 0x208u;
    } else {
        put(rt, error_out, 0x16u);
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 second = sext(load8(text + 1u), 8);
    if (second != 0u && (second == '+' || sext(load8(text + 2u), 8) == '+')) {
        access = 2u;
        result = 0x10u;
    }
    put(rt, flags_out, base | access);
    ctx.gpr[2] = result;
}
// Looks up a handle for the mode a2 (0x08B613D8); when there is one and 0x08B61534 accepts (a0, a1), 0x08B78040(a1, handle) opens
// the file stored at *a0 and a flag byte 1 is set at +4 (with a null a1 0x08B7B3C0 also rewinds it); answers a0, or 0.
// The static object at 0x08D75DAC (vtable 0x08CC07A0, 4 at +0x10), constructed once from the text 0x08CA02D8, guarded by the byte at 0x08D75488.
void func_08BA3678(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    init_static_object(rt, ctx, 0x08D75488u, 0x08D75DACu, 0x08CA02D8u, 0u, 0x08B9FF6Cu, 0x08CC07A0u);
}
// Allocates a 0x14-byte block (0x08B62344) for the object, calls 0x08BC52E0 on it, sets its float +0 to 100 and +4 to 1000, calls 0x08BC53B0
// at +4, 0x08BC5480 at +8 and 0x08BC5550 at +0xC (word +8 and byte +0xC are cleared), then initialises the record a0 with 0x08BC5178 (zeroed
// words and byte, byte +8 set to 1 after the call). Answers a0.
void func_08BC55DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 record = G[4];
    GuestFrame frame(ctx, 0x10u);
    G[4] = 0x14u;
    call_here(rt, ctx, 0x08B62344u);
    const u32 object = G[2];
    G[4] = object;
    call_here(rt, ctx, 0x08BC52E0u);
    put_float(rt, object, std::bit_cast<float>(0x42C80000u));
    G[4] = object + 4u;
    call_here(rt, ctx, 0x08BC53B0u);
    put_float(rt, object + 4u, std::bit_cast<float>(0x447A0000u));
    G[4] = object + 8u;
    call_here(rt, ctx, 0x08BC5480u);
    G[4] = object + 0xCu;
    put(rt, object + 8u, 0u);
    call_here(rt, ctx, 0x08BC5550u);
    store8(object + 0xCu, 0u);
    G[4] = record;
    G[5] = object;
    G[6] = 0u;
    put(rt, object + 0x10u, 0u);
    put(rt, record, 0u);
    put(rt, record + 4u, 0u);
    store8(record + 8u, 0u);
    call_here(rt, ctx, 0x08BC5178u);
    store8(record + 8u, 1u);
    G[2] = record;
}
// Sets the vtable 0x08CC55E0 at a0. When the pointer at +0x14 is set, decrements its counts at +4 and +8; a count that was 1 calls the
// pointer's virtual slot +8 (then +0xC) with the pointer. Then tail-calls 0x08BAEF88 with a0.
void func_08BD6718(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = G[4];
    GuestFrame frame(ctx, 0x10u);
    G[2] = 0x08CC55E0u;
    put(rt, owner, G[2]);
    const u32 pointer = word(rt, owner + 0x14u);
    if (pointer != 0u) {
        const u32 first_count = word(rt, pointer + 4u);
        put(rt, pointer + 4u, first_count - 1u);
        if (first_count == 1u) {
            G[2] = word(rt, word(rt, pointer) + 8u);
            G[4] = pointer;
            call_here(rt, ctx, G[2]);
            const u32 second_count = word(rt, pointer + 8u);
            put(rt, pointer + 8u, second_count - 1u);
            if (second_count == 1u) {
                G[2] = word(rt, word(rt, pointer) + 0xCu);
                G[4] = pointer;
                call_here(rt, ctx, G[2]);
            }
        }
    }
    G[4] = owner;
    jump(ctx, 0x08BAEF88u);
}
// Walks the 0x1C-byte records from a0 up to a1. Each record's pair at +0xC/+0x10 goes to 0x08BDD7C8 and its pair at +0/+4
// to 0x08BDD7B8 (the third argument is a stack scratch slot: sp+1, then sp+0); a non-null pointer left at +0xC or +0 is freed by 0x08B35254.
void func_08BDDCC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[18] = G[5]; G[17] = G[4]; if (G[5] != G[4]) { G[19] = frame.at(1u); G[16] = G[4] + 4u; G[4] = word(rt, G[16] + 0xCu); for (;;) { G[5] = word(rt, G[16] + 0x10u); G[6] = G[19]; G[17] += 0x1Cu; call_here(rt, ctx, 0x08BDD7C8u); G[2] = word(rt, G[16] + 0xCu); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B35254u); G[4] = word(rt, G[16]); G[5] = word(rt, G[16] + 4u); G[6] = frame.at(0u); call_here(rt, ctx, 0x08BDD7B8u); G[2] = word(rt, G[16]); G[16] += 0x1Cu; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B35254u); if (G[17] == G[18]) break; G[4] = word(rt, G[16] + 0xCu); } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Splits the range a0..a1 at mid = a0 + ((a1 - a0) >> 4) * 8. Ranges under 15 steps (of 8 bytes) tail-jump to 0x08BF8ECC
// unchanged; larger ones recurse on [a0, mid) and [mid, a1), then tail-jump to 0x08BFA724 with the two halves' bounds.
void func_08BFA8F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; std::uint32_t target = 0x08BF8ECCu; { G[3] = G[5] - G[4]; G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 4); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 3); GuestFrame frame(ctx, 0x10u); G[2] <<= 3; G[3] = static_cast<std::int32_t>(G[3]) < 0xF ? 1u : 0u; G[18] = G[5]; G[17] = G[4]; G[16] = G[4] + G[2]; if (G[3] == 0u) { G[5] = G[16]; call_here(rt, ctx, 0x08BFA8F8u); G[4] = G[16]; G[5] = G[18]; G[6] = G[16]; call_here(rt, ctx, 0x08BFA8F8u); G[7] = G[16] - G[17]; G[8] = G[18] - G[16]; G[4] = G[17]; G[5] = G[16]; G[6] = G[18]; G[9] = G[16]; G[7] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[7]) >> 3); G[8] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[8]) >> 3); target = 0x08BFA724u; } } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, target); }
// Copies up to a2 bytes from the ring buffer at a0 to a1, then advances the ring: read cursor at +8 (data at +0x10, wrapping
// at 0x100), bytes left at +0xC. Answers the number copied. A leaf: no calls, no frame.
void func_08C1B56C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = word(rt, G[4] + 0xCu); G[2] = G[6] < G[7] ? 1u : 0u; if (G[2] != 0u) G[7] = G[6]; G[10] = G[7]; if (G[7] == 0u) { G[2] = G[7]; return; } G[8] = word(rt, G[4] + 8u); G[9] = 0u; G[11] = G[7] + G[8]; G[2] = G[8] + 0x10u; G[3] = G[11] < 0x101u ? 1u : 0u; G[6] = G[4] + G[2]; bool tail = true; if (G[3] == 0u) { G[2] = 0x100u; G[8] = G[2] - G[8]; if (G[8] != 0u) { G[3] = 0u; do { G[2] = load8(G[6]); G[3] += 1u; G[6] += 1u; store8(G[5], G[2]); G[5] += 1u; } while (G[8] != G[3]); } G[11] -= 0x100u; G[6] = G[4] + 0x10u; if (G[11] == 0u) tail = false; else { G[10] = G[11]; G[9] = 0u; } } if (tail) { do { G[2] = load8(G[6]); G[9] += 1u; G[6] += 1u; store8(G[5], G[2]); G[5] += 1u; } while (G[10] != G[9]); } G[2] = word(rt, G[4] + 0xCu); put(rt, G[4] + 8u, G[11]); G[2] -= G[7]; put(rt, G[4] + 0xCu, G[2]); G[2] = G[7]; }
// For the object at a0 (its end pointer at +4) and the entries a1+4 up to that end: calls 0x08A5BAD8(slot, entry) for each entry
// (slots from a1 on; the call is skipped when the slot already holds the entry), then moves the end back one word through
// 0x08A5B9EC. Answers a1.
void func_08C2E0AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 object = G[4];
    const u32 dst = G[5];
    u32 src = dst + 4u;
    u32 end = word(rt, object + 4u);
    if (src != end) {
        const s32 count = static_cast<s32>(end - src) >> 2;
        u32 slot = dst;
        if (count > 0) {
            s32 done = 0;
            do {
                ++done;
                ctx.gpr[4] = slot;
                if (src != slot) {
                    ctx.gpr[5] = word(rt, src);
                    call_here(rt, ctx, 0x08A5BAD8u);
                }
                src += 4u;
                slot += 4u;
            } while (done != count);
            end = word(rt, object + 4u);
        }
    }
    ctx.gpr[4] = end - 4u;
    put(rt, object + 4u, ctx.gpr[4]);
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[2] = dst;
}
// Walks entries down from a0 - 4 while the predicate (vtable slot +8 of the object in a2, arguments object, a1, entry) accepts
// them; each passed entry is handed on to 0x08A5BAD8 with the cursor (a0) as its first argument. When the walk stops above
// a1, the last cursor and the word at a1 go to 0x08A5BAD8 as a tail call.
void func_08C2E724(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; bool tail = false; { GuestFrame frame(ctx, 0x20u); G[19] = G[6]; G[18] = G[5]; G[17] = G[4]; G[16] = G[4] - 4u; for (;;) { G[3] = word(rt, G[19]); G[4] = G[19]; G[6] = G[16]; G[2] = word(rt, G[3] + 8u); G[5] = G[18]; call_here(rt, ctx, G[2]); G[4] = G[17]; if (G[2] == 0u) break; const bool same = G[17] == G[16]; G[17] = G[16]; if (!same) { G[5] = word(rt, G[16]); call_here(rt, ctx, 0x08A5BAD8u); G[17] = G[16]; } G[16] -= 4u; } if (G[17] != G[18]) { G[5] = word(rt, G[18]); tail = true; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; if (tail) jump(ctx, 0x08A5BAD8u); }
// Works the entry range a0..a1 (4-byte entries): up to 16 entries go to 0x08C2E7C4(a0, a1, a2) in one call. Longer ranges call
// 0x08C2E7C4(a0, a0 + 0x40, a2) first, then for each entry from a0 + 0x40 up to a1: 0x08A76ABC(scratch, entry),
// 0x08C2E724(entry, scratch, a2) and 0x08A5B9EC(scratch). Answers the last callee's v0.
void func_08C2E8F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; G[2] = G[17] - G[4]; G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 2); G[2] = static_cast<std::int32_t>(G[2]) < 0x11 ? 1u : 0u; G[18] = G[6]; if (G[2] != 0u) { G[5] = G[17]; call_here(rt, ctx, 0x08C2E7C4u); } else { G[16] = G[4] + 0x40u; G[5] = G[16]; call_here(rt, ctx, 0x08C2E7C4u); G[19] = frame.at(0u); if (G[16] != G[17]) { G[5] = G[16]; do { G[4] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = G[16]; G[5] = frame.at(0u); G[6] = G[18]; call_here(rt, ctx, 0x08C2E724u); G[16] += 4u; G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[5] = G[16]; } while (G[17] != G[16]); } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Writes a run of bytes at a0. The signed length byte at a2 is read; when it is positive and below the room to the limit
// (a0 gets the low byte of a1 as the fill value), it recurses on a0 with a1 = fill, a2 + flag and a3 - flag (flag = (a3 ^ 1) != 0),
// then writes the fill byte at the returned pointer. Finally the bytes from the start (or limit - length) up to the limit are
// copied to the output. Answers the output end.
void func_08C5942C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = G[9] - G[8]; G[18] = sext(G[5] & 0xFFu, 8); G[5] = G[4]; G[17] = G[6]; G[16] = G[9]; G[3] = sext(load8(G[6]), 8); G[2] = static_cast<std::int32_t>(G[3]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[6] = G[8]; if (G[2] != 0u) { G[9] -= G[3]; if (static_cast<std::int32_t>(G[3]) > 0) { G[6] = G[7] ^ 1u; G[6] = G[6] != 0u ? 1u : 0u; G[7] -= G[6]; G[5] = G[18]; G[6] = G[17] + G[6]; call_here(rt, ctx, 0x08C5942Cu); G[3] = sext(load8(G[17]), 8); G[5] = G[2] + 1u; store8(G[2], G[18]); G[6] = G[16] - G[3]; } } G[8] = G[6]; G[9] = G[16]; do { G[2] = load8(G[8]); G[8] += 1u; store8(G[5], G[2]); G[5] += 1u; } while (G[8] != G[9]); G[2] = G[5]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// Calls 0x08C74B68 with the arguments as they came in (a3 = t0), then, when t0 is nonzero, writes t0 bytes of the value
// at a3 through the pointer at a0 + a1: a single byte is stored directly, longer runs go to 0x08B79A88(dst, a3, t0).
// Answers a0.
void func_08C74D38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[7]; G[7] = G[8]; G[16] = G[8]; G[18] = G[4]; G[17] = G[5]; call_here(rt, ctx, 0x08C74B68u); G[5] = G[19]; if (G[16] != 0u) { G[2] = word(rt, G[18]); G[6] = G[16]; G[3] = G[2] + G[17]; G[2] = 1u; G[4] = G[3]; if (G[16] == G[2]) { G[2] = load8(G[19]); store8(G[3], G[2]); } else call_here(rt, ctx, 0x08B79A88u); } G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_205
} // namespace gt::game

#define HOT205(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_205::name, gt::ReturnKind::kind)
// HOT205(0x088288DCu, func_088288DC, Word);  // no comparable synthetic case yet
HOT205(0x0882A7ACu, func_0882A7AC, Word);
HOT205(0x08B93E98u, func_08B93E98, Word);
HOT205(0x08BA31C8u, func_08BA31C8, Word);
HOT205(0x08BEBCB8u, func_08BEBCB8, Word);
// HOT205(0x08BFFC10u, func_08BFFC10, Word);  // no comparable synthetic case yet
HOT205(0x08BF2E78u, func_08BF2E78, Word);
HOT205(0x08BF8920u, func_08BF8920, Word);
HOT205(0x08BFC3C0u, func_08BFC3C0, Word);
HOT205(0x08C039F0u, func_08C039F0, Word);
HOT205(0x08C08B34u, func_08C08B34, Word);
HOT205(0x08C05FCCu, func_08C05FCC, Word);
HOT205(0x08C1568Cu, func_08C1568C, Word);
HOT205(0x08C159E4u, func_08C159E4, Word);
HOT205(0x08C29E44u, func_08C29E44, Word);
HOT205(0x08C37540u, func_08C37540, Word);
HOT205(0x0882AE18u, func_0882AE18, Word);
HOT205(0x0882B924u, func_0882B924, Word);
HOT205(0x0882BE60u, func_0882BE60, Word);
HOT205(0x0882BF00u, func_0882BF00, Word);
HOT205(0x08BAEE1Cu, func_08BAEE1C, Word);
HOT205(0x08C1B7ACu, func_08C1B7AC, Word);
HOT205(0x08C1BAF8u, func_08C1BAF8, Word);
HOT205(0x08C4EF88u, func_08C4EF88, Word);
HOT205(0x08BA32CCu, func_08BA32CC, Word);
HOT205(0x08BA33D0u, func_08BA33D0, Word);
HOT205(0x08BA34D4u, func_08BA34D4, Word);
HOT205(0x08BA35D8u, func_08BA35D8, Word);
// HOT205(0x08C0AF24u, func_08C0AF24, Word);  // no comparable synthetic case yet
// HOT205(0x08C0B204u, func_08C0B204, Word);  // no comparable synthetic case yet
// HOT205(0x08C1B07Cu, func_08C1B07C, Word);  // no comparable synthetic case yet
// HOT205(0x0882897Cu, func_0882897C, Word);  // no comparable synthetic case yet
// HOT205(0x08828A1Cu, func_08828A1C, Word);  // no comparable synthetic case yet
HOT205(0x08970938u, func_08970938, Word);
HOT205(0x089CC960u, func_089CC960, Word);
HOT205(0x08A50288u, func_08A50288, Word);
HOT205(0x08A57264u, func_08A57264, DoubleWord);
HOT205(0x08A6B880u, func_08A6B880, Word);
// HOT205(0x08A8B8FCu, func_08A8B8FC, Word);  // no comparable synthetic case yet
// HOT205(0x08C0B060u, func_08C0B060, Word);  // no comparable synthetic case yet
HOT205(0x08C1BA58u, func_08C1BA58, Word);
HOT205(0x08972B68u, func_08972B68, Word);
HOT205(0x08A50328u, func_08A50328, Word);
HOT205(0x08A574A8u, func_08A574A8, DoubleWord);
// HOT205(0x08A6C528u, func_08A6C528, Word);  // no comparable synthetic case yet
// HOT205(0x08C1984Cu, func_08C1984C, Word);  // no comparable synthetic case yet
HOT205(0x08C1BC9Cu, func_08C1BC9C, Word);
HOT205(0x089CD228u, func_089CD228, Word);
// HOT205(0x08A8B99Cu, func_08A8B99C, Word);  // no comparable synthetic case yet
HOT205(0x088219F8u, func_088219F8, Word);
// HOT205(0x0885EA5Cu, func_0885EA5C, Word);  // no comparable synthetic case yet
// HOT205(0x0887A038u, func_0887A038, Word);  // no comparable synthetic case yet
HOT205(0x0887E8F0u, func_0887E8F0, Word);
HOT205(0x088921D8u, func_088921D8, Word);
HOT205(0x08894EC4u, func_08894EC4, Word);
// HOT205(0x08895BFCu, func_08895BFC, Word);  // no comparable synthetic case yet
// HOT205(0x08896B40u, func_08896B40, Word);  // no comparable synthetic case yet
HOT205(0x0889DE44u, func_0889DE44, Word);
HOT205(0x088CB1CCu, func_088CB1CC, Word);
HOT205(0x088CF554u, func_088CF554, Float);
HOT205(0x088DA2F4u, func_088DA2F4, Word);
// HOT205(0x088EC09Cu, func_088EC09C, Word);  // no comparable synthetic case yet
HOT205(0x088ED3F4u, func_088ED3F4, Word);
HOT205(0x088EEF20u, func_088EEF20, Word);
HOT205(0x088F7B48u, func_088F7B48, Word);
HOT205(0x088FB338u, func_088FB338, Word);
HOT205(0x08910C84u, func_08910C84, Word);
HOT205(0x08927148u, func_08927148, Word);
// HOT205(0x08928880u, func_08928880, Word);  // no comparable synthetic case yet
HOT205(0x0893A61Cu, func_0893A61C, Word);
HOT205(0x08958DF8u, func_08958DF8, Word);
HOT205(0x0896B5C0u, func_0896B5C0, Word);
HOT205(0x0896B660u, func_0896B660, Word);
HOT205(0x0896BB6Cu, func_0896BB6C, Word);
HOT205(0x08979820u, func_08979820, Word);
HOT205(0x0899D174u, func_0899D174, Word);
HOT205(0x0899D214u, func_0899D214, Word);
HOT205(0x089A8A78u, func_089A8A78, Word);
// HOT205(0x089ADA98u, func_089ADA98, Word);  // no comparable synthetic case yet
HOT205(0x08A0AE60u, func_08A0AE60, Float);
// HOT205(0x08A1D398u, func_08A1D398, Word);  // no comparable synthetic case yet
HOT205(0x08A2D068u, func_08A2D068, Word);
// HOT205(0x08A32974u, func_08A32974, Word);  // no comparable synthetic case yet
// HOT205(0x08A3AD70u, func_08A3AD70, Word);  // no comparable synthetic case yet
HOT205(0x08A506B8u, func_08A506B8, Word);
HOT205(0x08A575DCu, func_08A575DC, DoubleWord);
HOT205(0x08A6222Cu, func_08A6222C, Word);
// HOT205(0x08A6A038u, func_08A6A038, Word);  // no comparable synthetic case yet
// HOT205(0x08A72AF4u, func_08A72AF4, Word);  // no comparable synthetic case yet
// HOT205(0x08A838C0u, func_08A838C0, Word);  // no comparable synthetic case yet
HOT205(0x08A89308u, func_08A89308, Word);
// HOT205(0x08A8B678u, func_08A8B678, Word);  // no comparable synthetic case yet
// HOT205(0x08A8B718u, func_08A8B718, Word);  // no comparable synthetic case yet
// HOT205(0x08A8B7B8u, func_08A8B7B8, Word);  // no comparable synthetic case yet
HOT205(0x08A8C384u, func_08A8C384, Word);
// HOT205(0x08AA9AC8u, func_08AA9AC8, Word);  // no comparable synthetic case yet
HOT205(0x08AAE7D4u, func_08AAE7D4, Word);
HOT205(0x08ABA6A4u, func_08ABA6A4, Word);
HOT205(0x08AC1F40u, func_08AC1F40, Word);
// HOT205(0x08AD1F9Cu, func_08AD1F9C, Word);  // no comparable synthetic case yet
HOT205(0x08ADFCECu, func_08ADFCEC, Word);
HOT205(0x08AE2C98u, func_08AE2C98, Word);
HOT205(0x08AE39C4u, func_08AE39C4, Word);
HOT205(0x08AE655Cu, func_08AE655C, Word);
HOT205(0x08AE9540u, func_08AE9540, Word);
HOT205(0x08AF6D2Cu, func_08AF6D2C, Word);
HOT205(0x08B01804u, func_08B01804, Word);
HOT205(0x08B05D24u, func_08B05D24, Word);
// HOT205(0x08B05F9Cu, func_08B05F9C, Float);  // a synthetic case mismatched: two NaN inputs, the payload of the add.s depends on the host operand order (FINDINGS, NaN payload)
HOT205(0x08B088F0u, func_08B088F0, Word);
HOT205(0x08B0A79Cu, func_08B0A79C, Word);
HOT205(0x08B0F920u, func_08B0F920, Word);
HOT205(0x08B1F5DCu, func_08B1F5DC, Word);
HOT205(0x08B408B0u, func_08B408B0, Word);
HOT205(0x08B47E9Cu, func_08B47E9C, Word);
// HOT205(0x08B47FD8u, func_08B47FD8, Word);  // no comparable synthetic case yet
HOT205(0x08B5236Cu, func_08B5236C, Word);
HOT205(0x08B52870u, func_08B52870, Word);
HOT205(0x08B61540u, func_08B61540, Word);
HOT205(0x08B71B30u, func_08B71B30, Word);
HOT205(0x08B785BCu, func_08B785BC, Word);
HOT205(0x08BA3678u, func_08BA3678, Word);
HOT205(0x08BC55DCu, func_08BC55DC, Word);
HOT205(0x08BD6718u, func_08BD6718, Word);
// HOT205(0x08BDDCC8u, func_08BDDCC8, Word);  // no comparable synthetic case yet
HOT205(0x08BFA8F8u, func_08BFA8F8, Word);
HOT205(0x08C1B56Cu, func_08C1B56C, Word);
HOT205(0x08C2E0ACu, func_08C2E0AC, Word);
// HOT205(0x08C2E724u, func_08C2E724, Word);  // no comparable synthetic case yet
HOT205(0x08C2E8F4u, func_08C2E8F4, Word);
// HOT205(0x08C5942Cu, func_08C5942C, Word);  // no comparable synthetic case yet
// HOT205(0x08C74D38u, func_08C74D38, Word);  // no comparable synthetic case yet
