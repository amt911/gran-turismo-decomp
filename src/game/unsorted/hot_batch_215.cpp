// Hot batch 215: fifty-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_215 {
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

// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee
// does not take stays as the caller had it; v0 / v1 / f0 afterwards are the callee's.
std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

using u32 = std::uint32_t;
using s32 = std::int32_t;

// The `std::string` representation every empty string shares.
constexpr u32 kEmptyStreamText = 0x08D74FD0u;

// Drops one reference of the string whose characters start at `data` (representation at data - 0xC, count at data - 4): the shared
// empty representation is left alone, otherwise 0x08B60804 decrements the count and `destroy` frees the representation at zero or
// below. a0 / a1 are left as the original leaves them (the pointer and -1, or the representation and the frame).
void drop_string_reference(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 data, u32 empty_text, u32 destroy) {
    const u32 representation = data - 0xCu;
    ctx.gpr[4] = data - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (representation == empty_text) return;
    const s32 remaining = static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
    ctx.gpr[4] = representation;
    ctx.gpr[5] = frame.at(0u);
    if (remaining <= 0) call_set(rt, ctx, destroy, {representation, frame.at(0u)});
}

// 0x08991794 and five copies: asks the object a0 (virtual +0x108) to fill the frame slot at sp + 4 from `label`, releases the
// string, makes a new object with `creator`, releases the one held at self + 0x38 (0x08A5B930) and stores the new one there
// (0x08A5BA08 first touches it).
void replace_member_object(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 label, u32 creator) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(4u);
    ctx.gpr[5] = label;
    ctx.gpr[6] = frame.at(1u);
    const u32 method = word(rt, word(rt, self) + 0x108u);
    call_set(rt, ctx, 0x08B85EB8u, {text, label, frame.at(1u)});
    call_set(rt, ctx, method, {self, text});
    const u32 data = word(rt, text);
    ctx.gpr[3] = data;
    ctx.gpr[2] = kEmptyStreamText;
    drop_string_reference(rt, ctx, frame, data, kEmptyStreamText, 0x08B8542Cu);
    call_here(rt, ctx, creator);
    const u32 created = ctx.gpr[2];
    ctx.gpr[4] = created;
    if (created != 0u) call_set(rt, ctx, 0x08A5BA08u, {created});
    const u32 previous = word(rt, self + 0x38u);
    ctx.gpr[2] = previous;
    ctx.gpr[4] = previous;
    if (previous != 0u) call_set(rt, ctx, 0x08A5B930u, {previous});
    put(rt, self + 0x38u, created);
}

// 0x0883DACC and three copies: for a1 > 0, takes the object *a2 (a null one reports `error_text` through 0x08A5BB7C), asks it
// for a value (virtual +0xC into the slot at sp + 8), converts the value with `convert` and stores it through 0x08A85B1C into
// the slot at sp + 4, which is copied into a0 when it is not the slot itself (0x08A5BAD8); then both slots are released.
void convert_slot_value(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 error_text, u32 convert) {
    const u32 target = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 holder = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    if (static_cast<s32>(count) <= 0) return;
    const u32 object = word(rt, holder);
    ctx.gpr[4] = error_text;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    const u32 vtable = word(rt, object);
    ctx.gpr[3] = vtable;
    const u32 method = word(rt, vtable + 0xCu);
    ctx.gpr[2] = method;
    call_set(rt, ctx, method, {frame.at(8u), object});
    call_set(rt, ctx, convert, {word(rt, frame.at(8u))});
    call_set(rt, ctx, 0x08A85B1Cu, {frame.at(4u), ctx.gpr[2]});
    ctx.gpr[4] = target;
    if (target != frame.at(4u)) call_set(rt, ctx, 0x08A5BAD8u, {target, word(rt, frame.at(4u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    const u32 data = word(rt, frame.at(8u));
    ctx.gpr[3] = data;
    ctx.gpr[2] = kEmptyStreamText;
    drop_string_reference(rt, ctx, frame, data, kEmptyStreamText, 0x08B8542Cu);
}

// 0x08982268 / 0x08982330 / 0x0899F764 / 0x0899F82C: when the component at self + `offset` is set, gets the owner slot (0x08A98C1C
// into sp + 0xC), looks the owner's list (+0x14) up for self (0x08A76AAC), copies it into a0 when it is not the slot at sp + 8
// (0x08A5BAD8), and runs the handler a1 over the component (0x0899C97C, 0x089A9324) before releasing the three slots.
void run_component_handler(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset) {
    const u32 self = ctx.gpr[4];
    const u32 handler = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const u32 owner_slot = frame.at(0xCu);
    ctx.gpr[5] = 1u;
    const u32 component = word(rt, self + offset);
    ctx.gpr[2] = component;
    ctx.gpr[4] = owner_slot;
    if (component == 0u) return;
    call_set(rt, ctx, 0x08A98C1Cu, {owner_slot, 1u});
    const u32 owner = word(rt, owner_slot);
    ctx.gpr[2] = owner;
    const u32 list = word(rt, owner + 0x14u);
    put(rt, frame.at(4u), self);
    call_set(rt, ctx, 0x08A76AACu, {frame.at(8u), frame.at(4u)});
    ctx.gpr[4] = list;
    if (list != frame.at(8u)) call_set(rt, ctx, 0x08A5BAD8u, {list, word(rt, frame.at(8u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    call_set(rt, ctx, 0x0899C97Cu, {frame.at(0u), handler, self, self + offset, owner_slot});
    call_set(rt, ctx, 0x089A9324u, {handler, frame.at(0u)});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call_set(rt, ctx, 0x08A5B9ECu, {owner_slot});
}

// 0x089DD580 and two copies: a mode switch on a2. Mode 0 takes the object in the slot at sp + 4 (built by 0x089DB3B4; a null one
// reports 0x08CA752C), attaches it with `attach_first` into the slot at sp and copies that into a0 when it is a different slot;
// mode 1 detaches it with `attach_second(object, a3)`; any other mode does nothing. The slot at sp + 4 is released at the end.
void bind_by_mode(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 attach_first, u32 attach_second) {
    const u32 target = ctx.gpr[4];
    const u32 mode = ctx.gpr[6];
    const u32 argument = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const u32 slot = frame.at(4u);
    call_set(rt, ctx, 0x089DB3B4u, {slot});
    ctx.gpr[2] = 1u;
    if (mode == 0u) {
        const u32 object = word(rt, slot);
        ctx.gpr[5] = object;
        if (object == 0u) {
            ctx.gpr[4] = 0x08CA752Cu;
            call_here(rt, ctx, 0x08A5BB7Cu);
            ctx.gpr[5] = object;
        }
        call_set(rt, ctx, attach_first, {frame.at(0u), object});
        ctx.gpr[4] = target;
        if (target != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {target, word(rt, frame.at(0u))});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    } else if (mode == 1u) {
        const u32 object = word(rt, slot);
        ctx.gpr[4] = object;
        if (object == 0u) {
            ctx.gpr[4] = 0x08CA752Cu;
            call_here(rt, ctx, 0x08A5BB7Cu);
            ctx.gpr[4] = object;
        }
        call_set(rt, ctx, attach_second, {object, argument});
    }
    call_set(rt, ctx, 0x08A5B9ECu, {slot});
}

// 0x08A0E0F4 / 0x08A0E1BC: reads one value from the stream a1 (virtual +8 with a descriptor tagged 0x08CCD978 and a temporary
// string that points at the value in the frame slot at sp + 4), drops the string and passes the value to two calls on self.
void apply_stream_value_twice(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 first, u32 second) {
    const u32 self = ctx.gpr[4];
    const u32 stream = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const u32 vtable = word(rt, stream);
    ctx.gpr[6] = vtable;
    put(rt, frame.at(0xCu), kEmptyStreamText + 0xCu);
    put(rt, frame.at(0x10u), 0xFFFFFFFFu);
    put(rt, frame.at(0x14u), frame.at(4u));
    put(rt, frame.at(8u), 0x08CCD978u);
    call_set(rt, ctx, word(rt, vtable + 8u), {stream, frame.at(8u), vtable});
    const u32 data = word(rt, frame.at(0xCu));
    ctx.gpr[3] = data;
    ctx.gpr[2] = 0x08CCD990u;
    put(rt, frame.at(8u), 0x08CCD990u);
    drop_string_reference(rt, ctx, frame, data, kEmptyStreamText, 0x08B8542Cu);
    const u32 value = word(rt, frame.at(4u));
    call_set(rt, ctx, first, {self, value});
    call_set(rt, ctx, second, {self, value});
}

// 0x089E1334 / 0x089E13FC: for a2 > 0, builds a handle (0x089E1104 into the slot at sp), asks the object *a3 for a float
// (virtual +0x54) and writes the pair (f0, 1.0) into the handle's object as two values (0x089E0550 with modes `first_mode` and
// `second_mode`); the float pair lives in the frame at sp + 4 / +0xC / +0x10.
void write_float_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 first_mode, u32 second_mode) {
    const u32 count = ctx.gpr[6];
    const u32 holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[4] = frame.at(0u);
    if (static_cast<s32>(count) <= 0) return;
    call_set(rt, ctx, 0x089E1104u, {frame.at(0u)});
    const u32 source = word(rt, holder);
    ctx.gpr[4] = 0x08CA7770u;
    if (source == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    const u32 vtable = word(rt, source);
    ctx.gpr[3] = vtable;
    const u32 method = word(rt, vtable + 0x54u);
    ctx.gpr[2] = method;
    call_set(rt, ctx, method, {source});
    const u32 object = word(rt, frame.at(0u));
    ctx.gpr[4] = 0x08CA77A4u;
    ctx.gpr[1] = 0x3F800000u;
    ctx.fpr[1] = std::bit_cast<float>(0x3F800000u);
    put_float(rt, frame.at(0xCu), ctx.fpr[0]);
    put_float(rt, frame.at(0x10u), ctx.fpr[1]);
    put_float(rt, frame.at(4u), ctx.fpr[0]);
    put(rt, frame.at(8u), 0u);
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    call_set(rt, ctx, 0x089E0550u, {object, first_mode, frame.at(4u)});
    const u32 second_object = word(rt, frame.at(0u));
    ctx.gpr[4] = 0x08CA77A4u;
    if (second_object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    call_set(rt, ctx, 0x089E0550u, {second_object, second_mode, frame.at(0xCu)});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_0883DACC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_slot_value(rt, ctx, 0x08C9BD48u, 0x089301B8u); }
// 0x08969438 and 0x089FFB74 (other constants): `a2` selects the mode. Mode 0 asks 0x08969244 for an object into the frame slot, calls its member at +0x84 (+0x78 in 0x089FFB74) through 0x089B8BA0 and releases the slot. Mode 1 asks 0x08969244 for the slot, runs 0x089AB370 on a3 into the second slot, calls the object's virtual +0x1D0 (+0x1D4) with that slot, then releases both. Other modes do nothing.
void func_08969438(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 argument = G[7];
    const u32 mode = G[6];
    GuestFrame frame(ctx, 0x20u);
    G[4] = frame.at(0u);
    if (mode == 0u) {
        call_here(rt, ctx, 0x08969244u);
        const u32 object = word(rt, frame.at(0u));
        G[4] = 0x08CA2880u;
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        G[4] = object + 0x84u;
        call_here(rt, ctx, 0x089B8BA0u);
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
        return;
    }
    const u32 second_slot = frame.at(4u);
    G[2] = 1u;
    G[4] = frame.at(0u);
    if (mode != 1u) return;
    call_here(rt, ctx, 0x08969244u);
    G[5] = argument;
    G[4] = second_slot;
    call_here(rt, ctx, 0x089AB370u);
    const u32 object = word(rt, frame.at(0u));
    G[4] = 0x08CA2880u;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    const u32 vtable = word(rt, object);
    G[3] = vtable;
    G[5] = word(rt, second_slot);
    G[4] = object;
    G[2] = word(rt, vtable + 0x1D0u);
    call_here(rt, ctx, G[2]);
    G[4] = second_slot;
    call_here(rt, ctx, 0x08A5B9ECu);
    G[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
void func_08982268(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { run_component_handler(rt, ctx, 0x1F4u); }
// 0x08991794: replace_member_object with label 0x08CA3FBC and creator 0x08A76A94 (see above).
void func_08991794(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { replace_member_object(rt, ctx, 0x08CA3FBCu, 0x08A76A94u); }
// func_08991794 with other constants:
void func_089C85AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { replace_member_object(rt, ctx, 0x08CA6628u, 0x089A88B8u); }
void func_089D4D6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { replace_member_object(rt, ctx, 0x08CA6CBCu, 0x089FEDFCu); }
void func_089FE04C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { replace_member_object(rt, ctx, 0x08CA88A8u, 0x089FEDFCu); }
void func_089FEE9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { replace_member_object(rt, ctx, 0x08CA8998u, 0x08965418u); }
void func_08A5D0BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { replace_member_object(rt, ctx, 0x08CB0060u, 0x08A76A94u); }
void func_08A9B808(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { replace_member_object(rt, ctx, 0x08CB2540u, 0x08A76A94u); }
void func_089DD580(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { bind_by_mode(rt, ctx, 0x089DCADCu, 0x089DCE68u); }
// 0x08A0E0F4: apply_stream_value_twice (above) with the two calls 0x08A0D4F8 and 0x08A0D024.
void func_08A0E0F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    apply_stream_value_twice(rt, ctx, 0x08A0D4F8u, 0x08A0D024u);
}
// 0x08BF8858: calls the method at this+0x14 of the object a1 (this+0x18 holds the this-adjustment; bit 0 says the slot is a vtable offset), takes the object it returns, makes a temporary from a2 with 0x08BF7C08, calls the member at +0x24/+0x28 of this on that object with the temporary, and releases it.
void func_08BF8858(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[6]; G[17] = G[4]; G[7] = word(rt, G[4] + 0x18u); G[5] = word(rt, G[5]); G[6] = word(rt, G[17] + 0x14u); G[4] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[7]) >> 1); G[3] = G[7] & 1u; G[2] = G[6]; if (G[3] != 0u) G[2] = word(rt, word(rt, G[4]) + G[6]); call_here(rt, ctx, G[2]); G[4] = G[2]; G[2] = word(rt, G[17] + 0x28u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[16] = G[4] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[17] + 0x24u); G[2] = word(rt, G[16]) + G[3]; G[17] = word(rt, G[2]); } else { G[17] = word(rt, G[17] + 0x24u); G[16] = G[3] + G[4]; } G[5] = G[18]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08BF7C08u); G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, G[17]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08C5F8A8 and 0x08C5F9A8 (identical code): stores the flag (a2 != 0) at self+4 and the word 0x08CDB7C0 at self, keeps the result of 0x08B5C230 at self+8, then stores 0x08CDBA98 at self and asks 0x08B35FD8 whether the value a1 is of the string 0x08CB57E4. When it is not, it asks the same with 0x08CB57E8; when both answer yes it calls 0x08B61BC8 on self+8 and 0x08B61B90 (a1 = value, a2 = 0) on it.
void func_08C5F8A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = 0x08CE0000u; G[6] = G[6] != 0u ? 1u : 0u; G[2] = 0x08CDB7C0u; G[17] = G[5]; G[16] = G[4]; put(rt, G[4] + 4u, G[6]); put(rt, G[4], G[2]); call_here(rt, ctx, 0x08B5C230u); put(rt, G[16] + 8u, G[2]); G[2] = 0x08CDBA98u; G[5] = 0x08CB57E4u; G[4] = G[17]; put(rt, G[16], G[2]); call_here(rt, ctx, 0x08B35FD8u); G[5] = 0x08CB0000u; if (G[2] != 0u) { G[5] = 0x08CB57E8u; G[4] = G[17]; call_here(rt, ctx, 0x08B35FD8u); if (G[2] != 0u) { G[18] = G[16] + 8u; G[4] = G[18]; call_here(rt, ctx, 0x08B61BC8u); G[4] = G[18]; G[5] = G[17]; G[6] = 0u; call_here(rt, ctx, 0x08B61B90u); } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_088402C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_slot_value(rt, ctx, 0x08C9BD48u, 0x0892C8A4u); }
void func_088406B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_slot_value(rt, ctx, 0x08C9BD48u, 0x0892C8DCu); }
void func_08A4B638(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_slot_value(rt, ctx, 0x08CAED38u, 0x08B0F1F4u); }
// 0x089FFB74: the same mode dispatcher as 0x08969438 with the constants of its own: mode 0 uses member +0x78, mode 1 the virtual +0x1D4; the first call is 0x089FF65C.
void func_089FFB74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 argument = G[7];
    const u32 mode = G[6];
    GuestFrame frame(ctx, 0x20u);
    G[4] = frame.at(0u);
    if (mode == 0u) {
        call_here(rt, ctx, 0x089FF65Cu);
        const u32 object = word(rt, frame.at(0u));
        G[4] = 0x08CA8A30u;
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        G[4] = object + 0x78u;
        call_here(rt, ctx, 0x089B8BA0u);
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
        return;
    }
    const u32 second_slot = frame.at(4u);
    G[2] = 1u;
    G[4] = frame.at(0u);
    if (mode != 1u) return;
    call_here(rt, ctx, 0x089FF65Cu);
    G[5] = argument;
    G[4] = second_slot;
    call_here(rt, ctx, 0x089AB370u);
    const u32 object = word(rt, frame.at(0u));
    G[4] = 0x08CA8A30u;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    const u32 vtable = word(rt, object);
    G[3] = vtable;
    G[5] = word(rt, second_slot);
    G[4] = object;
    G[2] = word(rt, vtable + 0x1D4u);
    call_here(rt, ctx, G[2]);
    G[4] = second_slot;
    call_here(rt, ctx, 0x08A5B9ECu);
    G[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
void func_08982330(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { run_component_handler(rt, ctx, 0x1F8u); }
void func_0899F764(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { run_component_handler(rt, ctx, 0x168u); }
void func_0899F82C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { run_component_handler(rt, ctx, 0x16Cu); }
void func_089C84D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { replace_member_object(rt, ctx, 0x08CA6614u, 0x0897721Cu); }
// 0x089FEA10: replace_member_object with label 0x08CA8928 and creator 0x08A0CF80 (see above).
void func_089FEA10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { replace_member_object(rt, ctx, 0x08CA8928u, 0x08A0CF80u); }
void func_08A7B358(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { replace_member_object(rt, ctx, 0x08CB129Cu, 0x08A5CF74u); }
void func_08A8A720(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { replace_member_object(rt, ctx, 0x08CB1BD8u, 0x08A5CF74u); }
void func_08A906F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { replace_member_object(rt, ctx, 0x08CB1E64u, 0x08A76A94u); }
void func_089DE5C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { bind_by_mode(rt, ctx, 0x089DDEA4u, 0x089DE324u); }
// 0x089DF050: calls 0x089DB3B4 with the frame slot sp + 4 as a0, then reads that slot as an object. Mode a2 == 0 passes the object
// (a null one reports 0x08CA752C through 0x08A5BB7C) to 0x089DDCC4 with the frame slot sp as the output; the value it fills is copied into
// a0 with 0x08A5BAD8 when it is not self, and the slot sp is released. Mode a2 == 1 passes the object and a3 to 0x089DEBD4. Then the
// slot sp + 4 is released (0x08A5B9EC) in every mode.
void func_089DF050(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = frame.at(4u); G[17] = G[4]; G[4] = G[19]; G[16] = G[6]; G[18] = G[7]; call_here(rt, ctx, 0x089DB3B4u); G[2] = 1u; if (G[16] == 0u) { G[16] = word(rt, frame.at(4u)); G[5] = G[16]; if (G[16] == 0u) { G[4] = 0x08CA752Cu; call_here(rt, ctx, 0x08A5BB7Cu); G[5] = G[16]; } G[4] = frame.at(0u); call_here(rt, ctx, 0x089DDCC4u); G[5] = word(rt, frame.at(0u)); if (G[17] != frame.at(0u)) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } else { const bool one = G[16] == G[2]; G[16] = word(rt, frame.at(4u)); if (one) { if (G[16] == 0u) { G[4] = 0x08CA752Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; G[5] = G[18]; call_here(rt, ctx, 0x089DEBD4u); } } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A0E1BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { apply_stream_value_twice(rt, ctx, 0x08A0D4B0u, 0x08A0D4D4u); }
// 0x08BFDD50: the same member-pointer chain as 0x08BF8858, with the temporary built by 0x08BF7BE0.
void func_08BFDD50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[6]; G[17] = G[4]; G[7] = word(rt, G[4] + 0x18u); G[5] = word(rt, G[5]); G[6] = word(rt, G[17] + 0x14u); G[4] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[7]) >> 1); G[3] = G[7] & 1u; G[2] = G[6]; if (G[3] != 0u) G[2] = word(rt, word(rt, G[4]) + G[6]); call_here(rt, ctx, G[2]); G[4] = G[2]; G[2] = word(rt, G[17] + 0x28u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[16] = G[4] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[17] + 0x24u); G[2] = word(rt, G[16]) + G[3]; G[17] = word(rt, G[2]); } else { G[17] = word(rt, G[17] + 0x24u); G[16] = G[3] + G[4]; } G[5] = G[18]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08BF7BE0u); G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, G[17]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08C1370C: the same member-pointer chain as 0x08BF8858, with the temporary built by 0x08C0C3C4 and released by 0x089F9B74.
void func_08C1370C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[6]; G[17] = G[4]; G[7] = word(rt, G[4] + 0x18u); G[5] = word(rt, G[5]); G[6] = word(rt, G[17] + 0x14u); G[4] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[7]) >> 1); G[3] = G[7] & 1u; G[2] = G[6]; if (G[3] != 0u) G[2] = word(rt, word(rt, G[4]) + G[6]); call_here(rt, ctx, G[2]); G[4] = G[2]; G[2] = word(rt, G[17] + 0x28u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[16] = G[4] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[17] + 0x24u); G[2] = word(rt, G[16]) + G[3]; G[17] = word(rt, G[2]); } else { G[17] = word(rt, G[17] + 0x24u); G[16] = G[3] + G[4]; } G[5] = G[18]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08C0C3C4u); G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, G[17]); G[4] = frame.at(0u); call_here(rt, ctx, 0x089F9B74u); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08C29D7C: the same member-pointer chain as 0x08BF8858, with the temporary built by 0x08BF7BE0.
void func_08C29D7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[6];
    const u32 flags = word(rt, self + 0x18u);
    const u32 object = word(rt, ctx.gpr[5]);
    const u32 method = word(rt, self + 0x14u);
    ctx.gpr[7] = flags;
    ctx.gpr[5] = object;
    ctx.gpr[6] = method;
    ctx.gpr[4] = object + static_cast<u32>(static_cast<s32>(flags) >> 1);
    ctx.gpr[3] = flags & 1u;
    call_here(rt, ctx, (flags & 1u) != 0u ? word(rt, word(rt, ctx.gpr[4]) + method) : method);
    const u32 result = ctx.gpr[2];
    const u32 second = word(rt, self + 0x28u);
    const u32 base = result + static_cast<u32>(static_cast<s32>(second) >> 1);
    const u32 second_method = (second & 1u) != 0u ? word(rt, word(rt, base) + word(rt, self + 0x24u)) : word(rt, self + 0x24u);
    ctx.gpr[5] = argument;
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08BF7BE0u);
    ctx.gpr[4] = base;
    ctx.gpr[5] = frame.at(0u);
    call_here(rt, ctx, second_method);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
// 0x08C5F9A8: the same code as 0x08C5F8A8 (see there).
void func_08C5F9A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = 0x08CE0000u; G[6] = G[6] != 0u ? 1u : 0u; G[2] = 0x08CDB7C0u; G[17] = G[5]; G[16] = G[4]; put(rt, G[4] + 4u, G[6]); put(rt, G[4], G[2]); call_here(rt, ctx, 0x08B5C230u); put(rt, G[16] + 8u, G[2]); G[2] = 0x08CDBA98u; G[5] = 0x08CB57E4u; G[4] = G[17]; put(rt, G[16], G[2]); call_here(rt, ctx, 0x08B35FD8u); G[5] = 0x08CB0000u; if (G[2] != 0u) { G[5] = 0x08CB57E8u; G[4] = G[17]; call_here(rt, ctx, 0x08B35FD8u); if (G[2] != 0u) { G[18] = G[16] + 8u; G[4] = G[18]; call_here(rt, ctx, 0x08B61BC8u); G[4] = G[18]; G[5] = G[17]; G[6] = 0u; call_here(rt, ctx, 0x08B61B90u); } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x0880DBCC: for a1 < 10 (signed), calls the method at +0x1A4 of the object in the slot a0 + 0x180 + 4 * (3 * a1 + 5) (a1 as it
// came in). When that returns zero, calls the method at +0x1A8 of the same object with a1 = 1, calls 0x08A0F0CC on the slot 4 * (3 * a1 + 6)
// with a1 = 1, calls the +0x1A8 method of that slot's object with a1 = 1, and tail-jumps to 0x08A0F0CC. For a1 >= 10 it returns 0.
void func_0880DBCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = ctx.gpr[4];
        const u32 index = ctx.gpr[5];
        if (static_cast<s32>(index) < 0xA) {
            u32 combined = 0u;
            if (static_cast<s32>(index) >= 0) combined = index * 3u;
            const u32 entry = ((combined + 5u) << 2) + self;
            ctx.gpr[4] = word(rt, entry + 0x180u);
            ctx.gpr[3] = word(rt, ctx.gpr[4]);
            call_here(rt, ctx, word(rt, ctx.gpr[3] + 0x1A4u));
            ctx.gpr[5] = 1u;
            if (ctx.gpr[2] == 0u) {
                ctx.gpr[4] = word(rt, entry + 0x180u);
                ctx.gpr[3] = word(rt, ctx.gpr[4]);
                call_here(rt, ctx, word(rt, ctx.gpr[3] + 0x1A8u));
                ctx.gpr[4] = word(rt, entry + 0x180u);
                const u32 next = ((combined + 6u) << 2) + self;
                call_here(rt, ctx, 0x08A0F0CCu);
                ctx.gpr[4] = word(rt, next + 0x180u);
                ctx.gpr[5] = 1u;
                ctx.gpr[3] = word(rt, ctx.gpr[4]);
                call_here(rt, ctx, word(rt, ctx.gpr[3] + 0x1A8u));
                ctx.gpr[4] = word(rt, next + 0x180u);
                tail = true;
            }
        } else {
            ctx.gpr[2] = 0u;
        }
    }
    if (tail) jump(ctx, 0x08A0F0CCu);
}
// 0x0883D800 and three copies: for a1 > 0, takes the value of a2 through 0x0883B848, 0x08930E48 and 0x0892C964, makes an object of it with
// 0x08B85EB8 in the slot sp + 4 and hands it to 0x08A6D2D4 with the slot sp + 8; the slot sp + 8 is copied into self when it is not
// the same, released (0x08A5B9EC) and then the string in the slot sp + 4 is dropped.
void func_0883D800(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 slot4 = frame.at(4u);
    const u32 slot8 = frame.at(8u);
    ctx.gpr[4] = ctx.gpr[6];
    if (static_cast<s32>(count) > 0) {
        call_here(rt, ctx, 0x0883B848u);
        ctx.gpr[5] = ctx.gpr[3];
        ctx.gpr[4] = ctx.gpr[2];
        call_here(rt, ctx, 0x08930E48u);
        ctx.gpr[4] = ctx.gpr[2];
        call_here(rt, ctx, 0x0892C964u);
        ctx.gpr[5] = ctx.gpr[2];
        ctx.gpr[6] = frame.at(1u);
        ctx.gpr[4] = slot4;
        call_here(rt, ctx, 0x08B85EB8u);
        ctx.gpr[4] = slot8;
        ctx.gpr[5] = slot4;
        call_here(rt, ctx, 0x08A6D2D4u);
        ctx.gpr[4] = self;
        if (self != slot8) {
            ctx.gpr[5] = word(rt, frame.at(8u));
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = slot8;
        call_here(rt, ctx, 0x08A5B9ECu);
        const u32 data = word(rt, slot4);
        ctx.gpr[3] = data;
        ctx.gpr[2] = kEmptyStreamText;
        drop_string_reference(rt, ctx, frame, data, kEmptyStreamText, 0x08B8542Cu);
    }
}
// 0x08857E1C: stores 0x08CBD238 at self and the result of 0x08B62344(8) at self + 0x14, which 0x088A7B3C initialises with a1 and a2 & 0xFF.
// Then, when the byte at 0x08D751E0 is zero, asks 0x08B6441C about that byte's address and, when it answers non-zero, stores 0x08CBF2D8 at
// 0x08D751E8 and calls 0x08B64494. The pointer 0x08D751E8 is stored at self + 0x18 in every case.
void func_08857E1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 mode = ctx.gpr[6] & 0xFFu;
    call_here(rt, ctx, 0x08A76ACCu);
    put(rt, self, 0x08CBD238u);
    ctx.gpr[4] = 8u;
    call_here(rt, ctx, 0x08B62344u);
    const u32 block = ctx.gpr[2];
    ctx.gpr[4] = block;
    ctx.gpr[5] = count;
    ctx.gpr[6] = mode;
    call_here(rt, ctx, 0x088A7B3Cu);
    put(rt, self + 0x14u, block);
    ctx.gpr[3] = 0x08D70000u;
    ctx.gpr[2] = 0x08D70000u;
    const u32 flag = sext(load8(0x08D751E0u), 8);
    ctx.gpr[5] = flag;
    ctx.gpr[4] = 0x08D751E0u;
    u32 string_slot = 0x08D751E8u;
    if (flag == 0u) {
        call_here(rt, ctx, 0x08B6441Cu);
        ctx.gpr[5] = 0x08D70000u;
        ctx.gpr[4] = 0x08D751E0u;
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[2] = 0x08CBF2D8u;
            put(rt, 0x08D751E8u, ctx.gpr[2]);
            call_here(rt, ctx, 0x08B64494u);
        }
    }
    put(rt, self + 0x14u + 4u, string_slot);
}
// 0x0886A074: the low byte of a2 selects the path. Set: 0x08B344E0 locks word(a0 + 4) + 0x4210; the table at word(a0 + 4) + 0xC
// keeps an index at +0x4200 and the current one at +0x4202, and entry (table + 0x84 * index) gets a 1 at +4, a 0 at +0 and the
// wrapped index (a1 = the argument, a2 = 0x7E) through 0x08B7C830 when the index moved on; then 0x08B3457C runs on the lock. Clear:
// 0x08B3457C's sibling 0x088750C8 tail-runs on word(a0 + 4) + 8.
void func_0886A074(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 tail = 0x08B3457Cu;
    G[6] &= 0xFFu;
    {
        GuestFrame frame(ctx, 0x20u);
        if (G[6] == 0u) {
            G[4] = word(rt, G[4] + 4u) + 8u;
            tail = 0x088750C8u;
        } else {
            const u32 block = word(rt, G[4] + 4u);
            const u32 channel = block + 0x4210u;
            const u32 table = block + 0xCu;
            G[4] = channel;
            call_here(rt, ctx, 0x08B344E0u);
            const u32 index = load16(table + 0x4200u);
            const u32 current = load16(table + 0x4202u);
            const u32 offset = (index << 2) + (index << 7);
            const u32 entry = table + offset;
            const u32 next = (index + 1u) & 0x7Fu;
            G[2] = offset;
            G[3] = index + 1u;
            G[4] = entry + 5u;
            G[6] = 0x7Eu;
            G[7] = current;
            if (current != next) {
                G[2] = 1u;
                store8(entry + 4u, 1u);
                call_here(rt, ctx, 0x08B7C830u);
                put(rt, entry, 0u);
                store16(table + 0x4200u, next);
            }
            G[4] = channel;
        }
    }
    jump(ctx, tail);
}
// 0x08878FF8: 0x08AB85F0 builds the key in the frame slot sp + 4 and 0x08AB856C reads it twice (the first read is kept for the
// last call). When the word at sp + 0xC is positive, 0x088756F0 looks the object a0 up (a1 = 0), 0x0886A9A0 and 0x08B9A72C convert
// the result (a1 = 1) and, when it is set, 0x0886F844 stores it with the first key. Last, the string in the slot is dropped: the
// shared empty text 0x08D75298 is left alone, otherwise 0x08B60804 and 0x08B93554 when its count reaches zero.
void func_08878FF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = frame.at(4u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[4] = G[16]; G[18] = G[2]; call_here(rt, ctx, 0x08AB856Cu); G[6] = G[2]; G[2] = word(rt, frame.at(0xCu)); G[4] = G[17]; if (static_cast<std::int32_t>(G[2]) > 0) { G[5] = 0u; call_here(rt, ctx, 0x088756F0u); G[4] = G[2]; if (G[2] != 0u) { G[5] = 1u; call_here(rt, ctx, 0x0886A9A0u); G[4] = G[2]; call_here(rt, ctx, 0x08B9A72Cu); G[4] = G[2]; if (G[2] != 0u) { G[5] = G[18]; call_here(rt, ctx, 0x0886F844u); } } } G[4] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[4] - 0xCu; if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B93554u); } } } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x088A5F60: calls 0x088A5F00 on a0 and a1. When it returns non-zero, copies the object *a1 into the object *a0 (the eight words at
// +0x28..+0x24, the bytes at +0x2C..+0x2E and the word at +0x30) and returns 1; otherwise returns 0.
void func_088A5F60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 destination = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    call_here(rt, ctx, 0x088A5F00u);
    u32 copied = 0u;
    if (ctx.gpr[2] != 0u) {
        const u32 from = word(rt, source);
        const u32 to = word(rt, destination);
        copied = 1u;
        constexpr u32 offsets[8] = {0x28u, 0xCu, 0x10u, 0x14u, 0x18u, 0x1Cu, 0x20u, 0x24u};
        u32 values[8];
        for (int i = 0; i < 8; ++i) values[i] = word(rt, from + offsets[i]);
        for (int i = 0; i < 8; ++i) put(rt, to + offsets[i], values[i]);
        store8(to + 0x2Cu, load8(from + 0x2Cu));
        store8(to + 0x2Du, load8(from + 0x2Du));
        store8(to + 0x2Eu, load8(from + 0x2Eu));
        put(rt, to + 0x30u, word(rt, from + 0x30u));
    }
    ctx.gpr[2] = copied;
}
// 0x088AC10C: copies the two positions of a0 (+0x1C..+0x24 and +0x3C..+0x44) and the angle +0x28 into the 0x30 bytes of a1,
// folds the angle into a whole number of turns: from 8 turns on it subtracts 2*pi*trunc((|angle| + pi) / 2*pi) signed, and stores
// it at a1 + 0x20; then 0x088AC0C4(self, f12 = the value at +0x48) lands at a1 + 0x2C.
void func_088AC10C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { ctx.fpr[0] = float_at(rt, G[4] + 0x1Cu); GuestFrame frame(ctx, 0x10u); G[1] = 0x40C90FDBu; ctx.fpr[3] = std::bit_cast<float>(G[1]); G[16] = G[5]; G[3] = G[5] + 0x20u; ctx.fpr[2] = 0.0f; put_float(rt, G[5], ctx.fpr[0]); ctx.fpr[5] = ctx.fpr[3]; ctx.fpr[1] = float_at(rt, G[4] + 0x20u); put_float(rt, G[5] + 0x4u, ctx.fpr[1]); ctx.fpr[0] = float_at(rt, G[4] + 0x24u); put_float(rt, G[5] + 0x8u, ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[4] + 0x3Cu); put_float(rt, G[5] + 0xCu, ctx.fpr[1]); ctx.fpr[0] = float_at(rt, G[4] + 0x40u); put_float(rt, G[5] + 0x10u, ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[4] + 0x44u); put_float(rt, G[5] + 0x14u, ctx.fpr[1]); G[1] = 0x40490FDBu; ctx.fpr[1] = std::bit_cast<float>(G[1]); ctx.fpr[4] = float_at(rt, G[4] + 0x28u); ctx.fpr[0] = std::fabs(ctx.fpr[4]); ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[1]; const bool neg = ctx.fpr[4] < ctx.fpr[2]; ctx.fpr[0] = ctx.fpr[0] / ctx.fpr[3]; G[5] = trunc_w_s(ctx.fpr[0]); ctx.fpr[1] = std::bit_cast<float>(G[5]); G[2] = static_cast<std::int32_t>(G[5]) < 8 ? 1u : 0u; ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(G[5])); if (G[2] == 0u) { if (neg) ctx.fpr[0] = psp_mul(ctx.fpr[5], ctx.fpr[0]); else { G[1] = 0xC0C90FDBu; ctx.fpr[5] = std::bit_cast<float>(G[1]); ctx.fpr[0] = psp_mul(ctx.fpr[5], ctx.fpr[0]); } ctx.fpr[4] = ctx.fpr[4] + ctx.fpr[0]; } put_float(rt, G[3], ctx.fpr[4]); ctx.fpr[12] = float_at(rt, G[4] + 0x48u); call_here(rt, ctx, 0x088AC0C4u); put_float(rt, G[16] + 0x2Cu, ctx.fpr[0]); } G[16] = s0; }
// 0x088CF8B0: the interpolated value +0x58 of a0 over the signed index at +0xC0, between the column +0x4C and the row +0x4E:
// at or above the row it is the value itself, inside the column it runs from +0x54 to +0x58, and below the column (down to the
// minimum +0x4A) it continues from +0x50 with a step of 1.0 per index.
void func_088CF8B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const s32 index = static_cast<s32>(word(rt, G[4] + 0xC0u));
    const s32 high = static_cast<s32>(sext(load16(G[4] + 0x4Eu), 16));
    if (index >= high) {
        ctx.fpr[0] = float_at(rt, G[4] + 0x58u);
        return;
    }
    const s32 low = static_cast<s32>(sext(load16(G[4] + 0x4Cu), 16));
    const float fraction = static_cast<float>(index - low);
    const float span = static_cast<float>(high - low);
    if (index >= low) {
        const float base = float_at(rt, G[4] + 0x54u);
        const float end = float_at(rt, G[4] + 0x58u);
        ctx.fpr[0] = base + psp_mul(end - base, fraction) / span;
        return;
    }
    const s32 minimum = static_cast<s32>(sext(load16(G[4] + 0x4Au), 16));
    if (minimum < index) {
        const float base = float_at(rt, G[4] + 0x50u);
        const float end = float_at(rt, G[4] + 0x54u);
        ctx.fpr[0] = base + psp_mul(end - base, static_cast<float>(index - minimum)) /
                                static_cast<float>(low - minimum);
        return;
    }
    const float base = float_at(rt, G[4] + 0x50u);
    ctx.fpr[0] = 1.0f + psp_mul(base - 1.0f, static_cast<float>(index)) / static_cast<float>(minimum);
}
// 0x088E8394: when a0's link at +0x2E4 is valid (its byte +0 is not -1, its byte +0x37 is set, a0's kind at +4 is not 3) and the object
// 0x088E7EA0 returns (byte +5 set) has the link's +0x14 word as its first word, not equal to the kind: stores that word into *a1 and
// returns 1, unless the word is 1, where it returns 1 only when the object's byte +4 equals the link's byte +0x3F. Otherwise 0.
void func_088E8394(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    u32 result = 0u;
    const u32 link = word(rt, self + 0x2E4u);
    const u32 kind = word(rt, self + 4u);
    if (link != 0u && kind != 3u && sext(load8(link), 8) != 0xFFFFFFFFu && sext(load8(link + 0x37u), 8) != 0u) {
        call_here(rt, ctx, 0x088E7EA0u);
        const u32 object = ctx.gpr[2];
        if (object != 0u && sext(load8(object + 5u), 8) != 0u) {
            const u32 expected = word(rt, link + 0x14u);
            const u32 object_word = word(rt, object);
            if (object_word == expected && kind != object_word) {
                put(rt, out, object_word);
                if (object_word != 1u) {
                    result = 1u;
                } else {
                    result = load8(object + 4u) == sext(load8(word(rt, self + 0x2E4u) + 0x3Fu), 8) ? 1u : 0u;
                }
            }
        }
    }
    ctx.gpr[2] = result;
}
// 0x088EBAC8: the object at self + 0x538 gets 0x08B08754 and its method +0xD4 (a1 = 0x088EE14C). When self's byte +0x521 is set,
// self's method +0x10 runs on self, the object is released through 0x08B08544, 0x08B0859C and 0x08B085F4 (a1 = a2 = 0) and its
// method +0xF8 (a1 = a2 = 0), then the words at +0x578 / +0x57C / +0x580 become -1 and the byte at +0x588 is cleared. Always: the
// object's method +0xD8 is tail-called with the object in a0.
void func_088EBAC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[5] = 0x088EE14Cu; G[16] = G[4]; G[4] = word(rt, G[4] + 0x538u); call_here(rt, ctx, 0x08B08754u); G[4] = word(rt, G[16] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xD4u); call_here(rt, ctx, G[2]); G[2] = load8(G[16] + 0x521u); G[4] = G[16]; if (G[2] != 0u) { G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 0x10u); call_here(rt, ctx, G[3]); G[4] = word(rt, G[16] + 0x538u); G[5] = 0u; G[6] = 0u; call_here(rt, ctx, 0x08B08544u); G[4] = word(rt, G[16] + 0x538u); G[5] = 0u; G[6] = 0u; call_here(rt, ctx, 0x08B0859Cu); G[4] = word(rt, G[16] + 0x538u); G[5] = 0u; G[6] = 0u; call_here(rt, ctx, 0x08B085F4u); G[4] = word(rt, G[16] + 0x538u); G[5] = 0u; G[2] = word(rt, G[4]); G[3] = word(rt, G[2] + 0xF8u); G[6] = 0u; call_here(rt, ctx, G[3]); G[2] = 0xFFFFFFFFu; put(rt, G[16] + 0x580u, G[2]); put(rt, G[16] + 0x578u, G[2]); put(rt, G[16] + 0x57Cu, G[2]); store8(G[16] + 0x588u, 0u); } G[4] = word(rt, G[16] + 0x538u); G[2] = word(rt, G[4]); G[25] = word(rt, G[2] + 0xD8u); } G[16] = s0; jump(ctx, G[25]); }
// 0x088ECFB0: slot = a0 + a1 * 0x90 + 0x218 (a1 indexes a 0x90-byte table). When slot's word +0x84 differs from a0's word +0x51C,
// returns that slot word in v0. Otherwise: when slot's byte +0x88 is set, tail-calls method +0x78 of a0's object (a1 = slot);
// else runs 0x08B344E0 on a0 + 0x1C8, and when slot's byte +0x89 is set, runs method +0x1F8 of a0 on the slot (a1 = word +0x1FC)
// if it exists, clears that byte, and tail-calls 0x08B3457C with a0 = a0 + 0x1C8.
void func_088ECFB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 slot = self + ctx.gpr[5] * 0x90u + 0x218u;
    u32 tail = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 slot_word = word(rt, slot + 0x84u);
        if (word(rt, self + 0x51Cu) != slot_word) {
            ctx.gpr[2] = slot_word;
            return;
        }
        ctx.gpr[5] = slot;
        if (sext(load8(slot + 0x88u), 8) != 0u) {
            const u32 vtable = word(rt, self);
            ctx.gpr[2] = vtable;
            tail = word(rt, vtable + 0x78u);
        } else {
            const u32 inner = self + 0x1C8u;
            ctx.gpr[4] = inner;
            call_here(rt, ctx, 0x08B344E0u);
            if (sext(load8(slot + 0x89u), 8) != 0u) {
                if (word(rt, self + 0x1F8u) != 0u) {
                    ctx.gpr[4] = slot;
                    ctx.gpr[5] = word(rt, self + 0x1FCu);
                    call_here(rt, ctx, word(rt, self + 0x1F8u));
                }
                store8(slot + 0x89u, 0u);
            }
            ctx.gpr[4] = inner;
            tail = 0x08B3457Cu;
        }
    }
    if (tail != 0u) jump(ctx, tail);
}
// 0x088ED2AC: sets self's vtable to 0x08CC3970 and releases what it holds: 0x08B61FC0 on the objects at +0x120 and +0x544 (when set);
// 0x088EF034 then 0x08B64654 on the object at +0x118 (when set); the method +4 of the object at +0x114 (on itself, when set); 0x088EF428
// then 0x08B64654 on the object at +0xAC (when set); 0x08B28DC4 on the sub-objects at self + 0x1C8, 0xEC and 0xC4. Tail-calls
// 0x08B64654 on self.
void func_088ED2AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC3970u);
        ctx.gpr[4] = word(rt, self + 0x120u);
        if (ctx.gpr[4] != 0u) call_here(rt, ctx, 0x08B61FC0u);
        ctx.gpr[4] = word(rt, self + 0x544u);
        if (ctx.gpr[4] != 0u) call_here(rt, ctx, 0x08B61FC0u);
        const u32 first = word(rt, self + 0x118u);
        if (first != 0u) {
            ctx.gpr[4] = first;
            call_here(rt, ctx, 0x088EF034u);
            ctx.gpr[4] = first;
            call_here(rt, ctx, 0x08B64654u);
        }
        ctx.gpr[4] = word(rt, self + 0x114u);
        if (ctx.gpr[4] != 0u) call_here(rt, ctx, word(rt, word(rt, ctx.gpr[4]) + 4u));
        const u32 second = word(rt, self + 0xACu);
        if (second != 0u) {
            ctx.gpr[4] = second;
            call_here(rt, ctx, 0x088EF428u);
            ctx.gpr[4] = second;
            call_here(rt, ctx, 0x08B64654u);
        }
        ctx.gpr[4] = self + 0x1C8u;
        call_here(rt, ctx, 0x08B28DC4u);
        ctx.gpr[4] = self + 0xECu;
        call_here(rt, ctx, 0x08B28DC4u);
        ctx.gpr[4] = self + 0xC4u;
        call_here(rt, ctx, 0x08B28DC4u);
        ctx.gpr[4] = self;
    }
    jump(ctx, 0x08B64654u);
}
// 0x088F9E38: scans the list whose holder is word(a0) (cursor at holder + 4, end at holder + 8) for the halfword a1 (sign-extended).
// Found: 0x08B03A04 on holder + 0x1C, 0x08BBBC8C on holder + 4 (a1 = the match), then a record built by 0x08BBB790 (a1 = holder + 8,
// a2 = a frame area) with 0x08BBB694 as its first word; the result of 0x08BBB790 is v0, the holder's word is stored as v1 in the frame.
// Not found: v0, v1 and a0 are the last halfword, the next cursor and that cursor (the entry values when the list is empty).
void func_088F9E38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 entry = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const u32 holder = word(rt, entry);
    const u32 end = word(rt, holder + 8u);
    u32 cursor = word(rt, holder + 4u);
    u32 last_key = ctx.gpr[2];
    u32 last_next = ctx.gpr[3];
    u32 last_a0 = entry;
    bool found = false;
    if (cursor != end) {
        for (;;) {
            last_key = sext(load16(cursor), 16);
            const u32 next = cursor + 4u;
            last_next = next;
            last_a0 = next;
            if (last_key == key) {
                found = true;
                break;
            }
            if (next == end) break;
            cursor = next;
        }
    }
    if (!found) {
        ctx.gpr[2] = last_key;
        ctx.gpr[3] = last_next;
        ctx.gpr[4] = last_a0;
        return;
    }
    ctx.gpr[4] = word(rt, holder + 0x1Cu);
    call_here(rt, ctx, 0x08B03A04u);
    ctx.gpr[4] = word(rt, entry) + 4u;
    ctx.gpr[5] = cursor;
    call_here(rt, ctx, 0x08BBBC8Cu);
    const u32 target = ctx.gpr[2];
    const u32 holder_now = word(rt, entry);
    ctx.gpr[4] = target;
    ctx.gpr[5] = word(rt, holder_now + 8u);
    ctx.gpr[6] = frame.at(0u);
    ctx.gpr[2] = 0x08BBB694u;
    put(rt, frame.at(0u), 0x08BBB694u);
    put(rt, frame.at(4u), 0u);
    call_here(rt, ctx, 0x08BBB790u);
    const u32 result = ctx.gpr[2];
    const u32 result_v1 = ctx.gpr[3];
    put(rt, frame.at(8u), result);
    put(rt, frame.at(0xCu), result_v1);
    put(rt, frame.at(0x10u), result);
    put(rt, frame.at(0x14u), result_v1);
}
// 0x08908F70: the entry with the smallest value among the entries of the list at word(a0 + 0x24) (count = halfword at a0 + 4, 0x10 bytes
// each). Each entry is measured by 0x08908DD0 (a0 = entry, a1 = the argument); the first strictly smaller value wins, starting from FLT_MAX.
// Returns the winning entry in v0 (0 when the list is empty) and the bit pattern of the smallest value in v1 (also stored at sp + 4).
void func_08908F70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s6 = G[22]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x40u); G[22] = 0u; G[19] = G[5]; G[1] = 0x7F7FFFFFu; ctx.fpr[20] = std::bit_cast<float>(G[1]); G[2] = load16(G[4] + 4u); G[17] = G[4]; if (static_cast<std::int32_t>(G[2]) > 0) { G[18] = 0u; G[3] = word(rt, G[17] + 0x24u); for (;;) { G[2] = G[18] << 4; G[5] = G[19]; G[16] = G[3] + G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08908DD0u); G[18] += 1u; if (ctx.fpr[0] < ctx.fpr[20]) { ctx.fpr[20] = ctx.fpr[0]; G[22] = G[16]; } G[2] = load16(G[17] + 4u); G[2] = static_cast<std::int32_t>(G[18]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; if (G[2] == 0u) break; G[3] = word(rt, G[17] + 0x24u); } } put_float(rt, frame.at(4u), ctx.fpr[20]); G[2] = G[22]; G[3] = word(rt, frame.at(4u)); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[22] = s6; ctx.fpr[20] = f20; }
// 0x08910D2C: runs 0x08910C84 on a0, then walks the list of slots from a0 + 0x18 down to a0 + 0x10 (8 bytes each, object at +4). Each
// object's count at +4 is decremented; when it was 1 the object's method +8 runs on it. The count at +8 is then decremented the same way
// and, at 1, the method +0xC runs. Objects with a null pointer are skipped.
void func_08910D2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 end = self + 0x10u;
    u32 cursor = self + 0x18u;
    call_here(rt, ctx, 0x08910C84u);
    if (end != 0u) {
        while (cursor != end) {
            cursor -= 8u;
            const u32 object = word(rt, cursor + 4u);
            if (object == 0u) continue;
            const u32 count = word(rt, object + 4u);
            put(rt, object + 4u, count - 1u);
            if (count != 1u) continue;
            ctx.gpr[4] = object;
            call_here(rt, ctx, word(rt, word(rt, object) + 8u));
            const u32 second = word(rt, object + 8u);
            put(rt, object + 8u, second - 1u);
            if (second != 1u) continue;
            ctx.gpr[4] = object;
            call_here(rt, ctx, word(rt, word(rt, object) + 0xCu));
        }
    }
}
// 0x08938BEC: a0 = self. Calls 0x08938DC8 on a 0x40-byte buffer at sp + 0x40, copies its three 16-byte entries to sp + 0 and its
// last entry's words 0-2 to sp + 0x30 (word 3 is not copied), then stores the words at sp + 0x20 and sp + 0x10 into self + 4 and
// self + 8. When the word at the pointer in sp + 0x20 is the tag 0x42445447, runs 0x08938AA4 (a1 = that pointer, a2 = sp + 0x30,
// a3 = -1), then 0x0893A31C on self + 0x28 with a1 = the callee's word at the object's +0xC and a2 = 3, and returns word(self + 8).
// Otherwise returns -1. v1 is the word of the tag pointer unless the last call left its own.
void func_08938BEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x90u); G[16] = frame.at(0x40u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08938DC8u); G[6] = frame.at(0u); G[7] = frame.at(0x70u); do { G[2] = word(rt, G[16]); G[3] = word(rt, G[16] + 4u); G[4] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 0xCu); put(rt, G[6], G[2]); G[16] += 0x10u; G[6] += 0x10u; put(rt, G[6] - 0xCu, G[3]); put(rt, G[6] - 8u, G[4]); put(rt, G[6] - 4u, G[5]); } while (G[16] != G[7]); G[2] = word(rt, G[16] + 8u); G[3] = word(rt, G[16]); G[4] = word(rt, G[16] + 4u); put(rt, G[6] + 8u, G[2]); put(rt, G[6], G[3]); put(rt, G[6] + 4u, G[4]); G[5] = word(rt, frame.at(0x20u)); G[2] = word(rt, frame.at(0x10u)); put(rt, G[17] + 4u, G[5]); put(rt, G[17] + 8u, G[2]); G[2] = 0x42445447u; G[3] = word(rt, G[5]); G[7] = 0xFFFFFFFFu; if (G[3] == G[2]) { G[4] = G[17]; call_here(rt, ctx, 0x08938AA4u); G[2] = word(rt, G[17] + 4u); G[4] = G[17] + 0x28u; G[6] = 3u; G[5] = word(rt, G[2] + 0xCu); call_here(rt, ctx, 0x0893A31Cu); G[7] = word(rt, G[17] + 8u); } G[2] = G[7]; } G[16] = s0; G[17] = s1; }
// 0x0894C178: a0 = self, a1 / a2 = two halfword arguments (stored at sp + 0 and sp + 2), a3 = an output of two floats. Both outputs
// start at 0. For i = 0, 1: when the float at self + 0xE4 + 4i is not 0, 0x0894C07C runs on (self, the halfword i, i) and its result
// is added to the sum and stored at a3 + 4i. Returns sum + 1.0 in f0.
void func_0894C178(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[7];
    GuestFrame frame(ctx, 0x40u);
    store16(frame.at(0u), ctx.gpr[5]);
    store16(frame.at(2u), ctx.gpr[6]);
    put_float(rt, out, 0.0f);
    put_float(rt, out + 4u, 0.0f);
    float sum = 0.0f;
    for (u32 i = 0u; i < 2u; ++i) {
        const float weight = float_at(rt, self + 0xE4u + 4u * i);
        ctx.gpr[4] = self;
        ctx.gpr[6] = i;
        if (weight != 0.0f) {
            ctx.gpr[5] = sext(load16(frame.at(0u) + 2u * i), 16);
            call_here(rt, ctx, 0x0894C07Cu);
            sum = sum + ctx.fpr[0];
            put_float(rt, out + 4u * i, ctx.fpr[0]);
        }
    }
    ctx.fpr[0] = sum + 1.0f;
}
// 0x08978C74: resets the object a0 (vtable 0x08CBB740) and its members: when self + 0x19C is set, 0x08A5B9EC runs on the four slots
// self + 0x1A8, 0x1A4, 0x1A0 and 0x19C; 0x08BEDDC4 on self + 0x18C and self + 0x184; when the pointer at self + 0x74 is set, 0x08A5BC54
// runs on it with a1 = (word(self + 0x84) - pointer) & ~3 and a2 = 4; then 0x08B28BE0 on self + 0x48, 0x08B28DC4 on self + 0x20,
// 0x08BEDD64 on self + 0x18 and 0x08A780B0 on self. Tail-calls 0x08A5BC54 on self with a1 = 0x210 and a2 = 4.
void func_08978C74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { G[2] = 0x08CBB740u; GuestFrame frame(ctx, 0x10u); G[3] = G[4] + 0x19Cu; G[17] = G[4]; put(rt, G[4], G[2]); if (G[3] != 0u) { G[16] = G[4] + 0x1ACu; G[18] = 4u; if (G[3] != G[16]) { G[16] -= 4u; do { G[18] -= 1u; G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[16] -= 4u; } while (G[18] != 0u); } } G[4] = G[17] + 0x18Cu; call_here(rt, ctx, 0x08BEDDC4u); G[4] = G[17] + 0x184u; call_here(rt, ctx, 0x08BEDDC4u); G[2] = word(rt, G[17] + 0x74u); G[3] = G[17] + 0x74u; if (G[2] != 0u) { G[5] = word(rt, G[3] + 0x10u); G[4] = G[2]; G[6] = 4u; G[5] = (G[5] - G[2]) & 0xFFFFFFFCu; call_here(rt, ctx, 0x08A5BC54u); } G[4] = G[17] + 0x48u; call_here(rt, ctx, 0x08B28BE0u); G[4] = G[17] + 0x20u; call_here(rt, ctx, 0x08B28DC4u); G[4] = G[17] + 0x18u; call_here(rt, ctx, 0x08BEDD64u); G[4] = G[17]; call_here(rt, ctx, 0x08A780B0u); G[4] = G[17]; G[5] = 0x210u; G[6] = 4u; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08A5BC54u); }
// 0x08996F6C: a0 = self, a2 = mode, a3 = argument. Mode 0: 0x08996570 fills the slot sp + 0; the object it holds (or the string
// 0x08CA43BC through 0x08A5BB7C when it is null) goes to 0x08995DA8; when that result is not self, 0x08A5BAD8 copies it into self;
// then 0x08A5B9EC releases the slot. Mode 1: 0x08996570 fills sp + 0, 0x08A76ABC fills sp + 4 from the argument, 0x08996F50 runs on the
// object (a1 = sp + 4) and 0x08A5B9EC releases sp + 4 and sp + 0. Any other mode does nothing.
void func_08996F6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 argument = G[7];
    const u32 mode = G[6];
    GuestFrame frame(ctx, 0x20u);
    if (mode == 0u) {
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08996570u);
        const u32 object = word(rt, frame.at(0u));
        G[4] = 0x08CA43BCu;
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        G[4] = object;
        call_here(rt, ctx, 0x08995DA8u);
        if (G[2] != self) {
            G[5] = word(rt, G[2]);
            G[4] = self;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
        return;
    }
    const u32 second_slot = frame.at(4u);
    G[2] = 1u;
    if (mode != 1u) return;
    G[4] = frame.at(0u);
    call_here(rt, ctx, 0x08996570u);
    G[5] = argument;
    G[4] = second_slot;
    call_here(rt, ctx, 0x08A76ABCu);
    const u32 object = word(rt, frame.at(0u));
    if (object == 0u) {
        G[4] = 0x08CA43BCu;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    G[4] = object;
    G[5] = second_slot;
    call_here(rt, ctx, 0x08996F50u);
    G[4] = second_slot;
    call_here(rt, ctx, 0x08A5B9ECu);
    G[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
// 0x089C677C: 0x08B344E0 runs on 0x08CF4E98 first. Then the list from word(a0 + 0x54) is walked up to the end at a0 + 0x4C: for each
// node, 0x089F0B0C runs on word(node + 0x14) with a1 = word(a1) (a null item reports 0x08CA638C through 0x08A5BB7C first); a non-zero
// result ends the walk with 1; otherwise the next node comes from 0x08B5F100 (a0 = node) and reaching the end gives 0. Last, 0x08B3457C
// runs on 0x08CF4E98. Returns the walk's result in v0.
void func_089C677C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[21] = 0x08CF0000u; G[16] = G[4]; G[4] = 0x08CF4E98u; G[19] = G[5]; G[18] = G[16] + 0x4Cu; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[16] + 0x54u); G[16] = G[4]; if (G[4] == G[18]) G[16] = 0u; else { G[20] = 0x08CA0000u; for (;;) { G[17] = word(rt, G[4] + 0x14u); G[4] = 0x08CA638Cu; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = word(rt, G[19]); G[4] = G[17]; call_here(rt, ctx, 0x089F0B0Cu); G[4] = G[16]; if (G[2] != 0u) { G[16] = 1u; break; } call_here(rt, ctx, 0x08B5F100u); G[16] = G[2]; G[4] = G[2]; if (G[18] == G[2]) { G[16] = 0u; break; } } } G[4] = 0x08CF4E98u; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
// 0x089E126C: when a2 > 0: 0x089E1104 fills the slot sp + 0; the object at word(a3) gets its method +0x54 run on it (0x08CA7770 through
// 0x08A5BB7C when the object is null). Then the slots sp + 4 and sp + 0xC are written from 1.0, the result f0 and 0 (sp + 4 = 0,
// sp + 8 = sp + 0x10 = f0), and 0x089E0550 runs on the object in sp + 0 with a1 = 3 and a2 = sp + 4, then on the object in sp + 0 again
// (0x08CA77A4 when null) with a1 = 2 and a2 = sp + 0xC; 0x08A5B9EC finally releases sp + 0.
void func_089E126C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[4] = frame.at(0u);
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        call_here(rt, ctx, 0x089E1104u);
        const u32 object = word(rt, out);
        ctx.gpr[4] = 0x08CA7770u;
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[4] = object;
        call_here(rt, ctx, word(rt, word(rt, object) + 0x54u));
        const float first = ctx.fpr[0];
        const u32 node = word(rt, frame.at(0u));
        ctx.fpr[1] = 1.0f;
        ctx.gpr[4] = 0x08CA77A4u;
        put_float(rt, frame.at(0xCu), 1.0f);
        put_float(rt, frame.at(0x10u), first);
        put(rt, frame.at(4u), 0u);
        put_float(rt, frame.at(8u), first);
        if (node == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[4] = node;
        ctx.gpr[5] = 3u;
        ctx.gpr[6] = frame.at(4u);
        call_here(rt, ctx, 0x089E0550u);
        const u32 second = word(rt, frame.at(0u));
        ctx.gpr[4] = 0x08CA77A4u;
        if (second == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[4] = second;
        ctx.gpr[5] = 2u;
        ctx.gpr[6] = frame.at(0xCu);
        call_here(rt, ctx, 0x089E0550u);
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
void func_089E1334(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { write_float_pair(rt, ctx, 0u, 3u); }
void func_089E13FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { write_float_pair(rt, ctx, 1u, 2u); }
// 0x089EF980: sets self's vtable to 0x08CBF080 and the word at +0x38 to 0x08CBF2BC, releases the slots at +0x244 and +0x240 (0x08A5B9EC),
// then releases the two strings held at +0x23C and +0x238: each one that is not the shared empty text is decremented through 0x08B60804
// (a1 = -1), and when the count drops to zero or below 0x08B8542C frees it (a0 = its representation, a1 = sp + 1 or sp + 0). Finally
// 0x089E2430 runs on self.
void func_089EF980(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { G[2] = 0x08CBF080u; GuestFrame frame(ctx, 0x20u); G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CBF2BCu; put(rt, G[16] + 0x38u, G[2]); G[4] += 0x244u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x240u; call_here(rt, ctx, 0x08A5B9ECu); G[18] = 0x08D74FD0u; G[2] = word(rt, G[16] + 0x23Cu); G[5] = 0xFFFFFFFFu; G[17] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[17] != G[18]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(1u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = word(rt, G[16] + 0x238u); G[5] = 0xFFFFFFFFu; G[17] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[17] != G[18]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x089E2430u); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x089FCD60: 0x089BB804 runs on self first; then self's vtable is set to 0x08CC7808 and the word at +0x38 to 0x08CC79A4. 0x08B85EB8 fills
// sp + 2 from the argument into self + 0x64; 0x08A5D414 runs on self + 0x68 with a1 = 0x08CF6ED8; 0x08B85EB8 fills sp + 1 into sp + 4
// from the argument; 0x089FCA70 runs on self with a1 = sp + 4. Then the string at word(sp + 4) is released as in 0x089EF980 (a1 = -1 to
// 0x08B60804, and 0x08B8542C with a1 = sp when the count drops to zero or below), unless it is the shared empty text.
void func_089FCD60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = G[4];
    const u32 argument = G[5];
    const u32 text = frame.at(4u);
    call_here(rt, ctx, 0x089BB804u);
    put(rt, self, 0x08CC7808u);
    put(rt, self + 0x38u, 0x08CC79A4u);
    G[4] = self + 0x64u;
    G[5] = argument;
    G[6] = frame.at(2u);
    call_here(rt, ctx, 0x08B85EB8u);
    G[4] = self + 0x68u;
    G[5] = 0x08CF6ED8u;
    call_here(rt, ctx, 0x08A5D414u);
    G[4] = text;
    G[5] = argument;
    G[6] = frame.at(1u);
    call_here(rt, ctx, 0x08B85EB8u);
    G[4] = self;
    G[5] = text;
    call_here(rt, ctx, 0x089FCA70u);
    const u32 data = word(rt, text);
    const u32 representation = data - 0xCu;
    G[4] = data - 4u;
    G[5] = 0xFFFFFFFFu;
    if (representation != kEmptyStreamText) {
        call_here(rt, ctx, 0x08B60804u);
        G[4] = representation;
        G[5] = frame.at(0u);
        if (static_cast<s32>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    } else {
        G[2] = kEmptyStreamText;
    }
}
// 0x08A12B60: 0x08ACCB50 on self + 0x240 (a1 = 0, a2 = sp, a3 = sp + 4); then 0x08A197F0 on self + 0x140, which first reads the word at
// its +8 (kept as the record). Scaling: when the record is set and 0x08A197F0 returned non-zero, the two floats at sp and sp + 4 (read as
// integers) are converted, multiplied by 2^-9 and stored at self + 0x1B0 / 0x1B4; otherwise both get 1.0. Then 0x08ACCB98 on self + 0x240
// (a1 = 0), and 0x08A128E0 on self + 0x1E0 (a1 = 0x3E9, a2 = 0x7530) and on self + 0x1CC (a1 = 0x3E9, a2 = 0xEA60).
void func_08A12B60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[7] = frame.at(4u);
    ctx.gpr[6] = frame.at(0u);
    ctx.gpr[5] = 0u;
    ctx.gpr[4] = self + 0x240u;
    call_here(rt, ctx, 0x08ACCB50u);
    ctx.gpr[4] = self + 0x140u;
    const u32 record = word(rt, self + 0x148u);
    call_here(rt, ctx, 0x08A197F0u);
    ctx.fpr[0] = 1.0f;
    bool both_one = true;
    if (record != 0u) {
        ctx.fpr[3] = std::bit_cast<float>(0x3B000000u);
        if (ctx.gpr[2] != 0u) {
            both_one = false;
            ctx.fpr[0] = float_at(rt, frame.at(0u));
            ctx.fpr[1] = float_at(rt, frame.at(4u));
            ctx.fpr[2] = static_cast<float>(static_cast<std::int32_t>(std::bit_cast<std::uint32_t>(ctx.fpr[0])));
            ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(std::bit_cast<std::uint32_t>(ctx.fpr[1])));
            ctx.fpr[2] = psp_mul(ctx.fpr[2], ctx.fpr[3]);
            ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[3]);
            put_float(rt, self + 0x1B0u, ctx.fpr[2]);
            put_float(rt, self + 0x1B4u, ctx.fpr[0]);
        }
    }
    if (both_one) {
        put_float(rt, self + 0x1B4u, ctx.fpr[0]);
        put_float(rt, self + 0x1B0u, ctx.fpr[0]);
    }
    ctx.gpr[4] = self + 0x240u;
    ctx.gpr[5] = 0u;
    call_here(rt, ctx, 0x08ACCB98u);
    ctx.gpr[4] = self + 0x1E0u;
    ctx.gpr[5] = 0x3E9u;
    ctx.gpr[6] = 0x7530u;
    call_here(rt, ctx, 0x08A128E0u);
    ctx.gpr[4] = self + 0x1CCu;
    ctx.gpr[5] = 0x3E9u;
    ctx.gpr[6] = 0xEA60u;
    call_here(rt, ctx, 0x08A128E0u);
}
// 0x08A19728: a1 = out (a byte flag is written there), a2 = limit, a3 = third, t0 = fourth (0x08CA9D14 when 0). 0x08A19698 runs first
// (a0 unchanged) and its result x is measured by 0x08B35F60; then 0x08B35F60 on a3 and on the fourth. When the sum of the three measures
// is below the unsigned limit, the byte at out is cleared and 0x08B7B9AC copies x, a3 and the fourth into out. Returns 1 in that case, else 0.
void func_08A19728(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[5];
    const u32 limit = ctx.gpr[6];
    const u32 third = ctx.gpr[7];
    u32 fourth = ctx.gpr[8];
    if (fourth == 0u) fourth = 0x08CA9D14u;
    GuestFrame frame(ctx, 0x20u);
    call_here(rt, ctx, 0x08A19698u);
    const u32 x = ctx.gpr[2];
    ctx.gpr[4] = x;
    call_here(rt, ctx, 0x08B35F60u);
    const u32 first_measure = ctx.gpr[2];
    ctx.gpr[4] = third;
    call_here(rt, ctx, 0x08B35F60u);
    const u32 second_measure = ctx.gpr[2];
    ctx.gpr[4] = fourth;
    call_here(rt, ctx, 0x08B35F60u);
    const u32 sum = first_measure + second_measure + ctx.gpr[2];
    const bool below = sum < limit;
    ctx.gpr[2] = 0u;
    if (below) {
        ctx.gpr[4] = out;
        ctx.gpr[5] = x;
        store8(out, 0u);
        call_here(rt, ctx, 0x08B7B9ACu);
        ctx.gpr[4] = out;
        ctx.gpr[5] = third;
        call_here(rt, ctx, 0x08B7B9ACu);
        ctx.gpr[4] = out;
        ctx.gpr[5] = fourth;
        call_here(rt, ctx, 0x08B7B9ACu);
        ctx.gpr[2] = 1u;
    }
}
// 0x08A87DC4: a2 = mode, a3 = out. In mode 1: 0x08A87CD8 fills sp + 4 (the text); the text is checked against 0x08CB19C4 (0x08A5BB7C
// when null), the object at word(out) against 0x08CB195C, its method +0x54 runs on it, and 0x08A87814 runs on the text with f12 = the
// method's f0; then 0x08A5B9EC releases sp + 4. Always: 0x08A76AA0 fills sp + 0; when self is not that slot, 0x08A5BAD8 copies its word
// into self; then 0x08A5B9EC releases sp + 0.
void func_08A87DC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 mode = ctx.gpr[6];
    const u32 out = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const u32 text_slot = frame.at(4u);
    if (mode == 1u) {
        ctx.gpr[4] = text_slot;
        call_here(rt, ctx, 0x08A87CD8u);
        const u32 text = word(rt, text_slot);
        ctx.gpr[4] = 0x08CB19C4u;
        if (text == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        const u32 object = word(rt, out);
        ctx.gpr[4] = 0x08CB195Cu;
        if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[4] = object;
        call_here(rt, ctx, word(rt, word(rt, object) + 0x54u));
        ctx.fpr[12] = ctx.fpr[0];
        ctx.gpr[4] = text;
        call_here(rt, ctx, 0x08A87814u);
        ctx.gpr[4] = text_slot;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A76AA0u);
    ctx.gpr[4] = self;
    if (self != frame.at(0u)) {
        ctx.gpr[5] = word(rt, frame.at(0u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
// 0x08A8DFC8: a0 = self. The count at self + 0x48 drops by one entry; the object at word(self + 0x50) is released through 0x08C2BA70
// (a1 = its word + 8) and 0x08B64654 when it is set; then self + 0x50 takes the last entry (0 when the list is empty). When the entry's
// byte +0x20 was set and the list was not empty, 0x08A8BFE8 runs on self and 0x08A67DE4 on the object at self + 0x60's +8, and the
// function tail-calls 0x08A8C628; otherwise it tail-calls 0x08A8C688.
void func_08A8DFC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; std::uint32_t tail = 0x08A8C688u; { GuestFrame frame(ctx, 0x20u); G[18] = G[4] + 0x44u; G[17] = G[4]; G[3] = word(rt, G[18] + 4u); G[2] = word(rt, G[4] + 0x50u); G[3] -= 4u; G[19] = load8(G[2] + 0x20u); put(rt, G[18] + 4u, G[3]); G[16] = word(rt, G[4] + 0x50u); G[4] = G[16]; if (G[16] != 0u) { G[5] = word(rt, G[16] + 8u); call_here(rt, ctx, 0x08C2BA70u); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); G[3] = word(rt, G[18] + 4u); } G[2] = word(rt, G[17] + 0x44u); G[4] = G[17]; if (G[2] == G[3]) put(rt, G[17] + 0x50u, 0u); else { G[2] = word(rt, G[3] - 4u); put(rt, G[17] + 0x50u, G[2]); if (G[19] != 0u) { G[2] = word(rt, G[17] + 0x60u); G[16] = word(rt, G[2] + 8u); call_here(rt, ctx, 0x08A8BFE8u); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08A67DE4u); G[5] = G[2]; G[4] = G[17]; tail = 0x08A8C628u; } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, tail); }
// 0x08A90888: a0 = self. When the object at self + 0x30 is null, 0x08A5BB7C reports 0x08CB1E08. With a non-empty range (the count from its
// +0x1C / +0x20 pointers, 0x3C-byte blocks of 4): 0x08A5BC20 allocates a block (a1 = 4), 0x08AB50FC runs on it, the block is stored in
// sp + 0 and 0x08A5BAB8 fills sp + 4 from it; when self + 0x30 is not that slot, 0x08A5BAD8 copies sp + 4's word into it; then 0x08A5B9EC
// releases sp + 4. Finally the word at self + 0x14 (when set) goes through 0x08A5B930 and is cleared.
void func_08A90888(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    const u32 slot = frame.at(4u);
    const u32 block_slot = frame.at(0u);
    const u32 field = self + 0x30u;
    const u32 object = word(rt, field);
    ctx.gpr[4] = 0x08CB1E08u;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    const u32 begin = word(rt, object + 0x1Cu);
    const u32 end = word(rt, object + 0x20u);
    if ((static_cast<s32>(end - begin) >> 2) != 0) {
        ctx.gpr[5] = 4u;
        ctx.gpr[4] = 0x3Cu;
        call_here(rt, ctx, 0x08A5BC20u);
        const u32 block = ctx.gpr[2];
        ctx.gpr[4] = block;
        call_here(rt, ctx, 0x08AB50FCu);
        ctx.gpr[4] = slot;
        ctx.gpr[5] = block_slot;
        put(rt, block_slot, block);
        call_here(rt, ctx, 0x08A5BAB8u);
        ctx.gpr[4] = field;
        if (field != slot) {
            ctx.gpr[5] = word(rt, slot);
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        ctx.gpr[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
    const u32 owner = word(rt, self + 0x14u);
    ctx.gpr[2] = owner;
    ctx.gpr[4] = owner;
    if (owner != 0u) call_here(rt, ctx, 0x08A5B930u);
    put(rt, self + 0x14u, 0u);
}
void func_08A98B54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const u32 list = self + 0x14u;
    u32 bytes = index << 2;
    call_here(rt, ctx, 0x08A76ACCu);
    put(rt, self, 0x08CB7108u);
    put(rt, list, 0u);
    put(rt, list + 4u, 0u);
    put(rt, list + 8u, 0u);
    const u32 block = call_set(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    put(rt, list + 8u, block + bytes);
    put(rt, list, block);
    put(rt, list + 4u, block);
    call_set(rt, ctx, 0x08A76AA0u, {frame.at(4u)});
    call_set(rt, ctx, 0x08B85AF4u, {block, index, frame.at(4u), frame.at(0u)});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    const u32 used = word(rt, list);
    bytes += used;
    put(rt, list + 4u, bytes);
    store8(self + 0x20u, 0u);
    ctx.gpr[2] = used;
}
// 0x08A98B54: sets the object's vtable to 0x08CB7108 and its list (self + 0x14, + 0x18, + 0x1C) to a block of index * 4 bytes from
// 0x08A5BC20. The block is filled through 0x08A76AA0 and 0x08B85AF4 (the frame's string at sp + 4), the list's end is set to
// the block's end, and the used size (the block size plus the word at self + 0x14) goes to self + 0x18. Clears the flag at self + 0x20.
// 0x08AA2F1C: reads the object at *a1 (a null one reports the text 0x08CB2B50 through 0x08A5BB7C). Asks it for a value through its
// vtable +0xC into the slot at sp + 4, converts that into the slot at sp + 8 (0x08A6D2D4), appends it to the list at self (0x08A76ABC),
// releases the slot (0x08A5B9EC) and drops the string held in the slot at sp + 4. Returns self.
void func_08AA2F1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[4] = 0x08CB2B50u; G[18] = frame.at(4u); G[16] = word(rt, G[5]); G[17] = frame.at(8u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0xCu); G[4] = G[18]; call_here(rt, ctx, G[2]); G[5] = G[18]; G[4] = G[17]; call_here(rt, ctx, 0x08A6D2D4u); G[5] = G[17]; G[4] = G[19]; call_here(rt, ctx, 0x08A76ABCu); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08AC1364: releases the array object at self. Its vtable becomes 0x08CD6530; unless its flag (bit 0 of the half at self + 0x3E) is
// set, its elements are destroyed from the last back to the first (each through its vtable's entry 0) down to the list head at
// self + 0x38, and the block is freed (0x08B61FC0, at the element count's header). The list head is then cleared. The half at
// self + 0x3C is cleared, the vtable becomes 0x08CD6578 and the base release 0x08B64654 is tail-called.
void func_08AC1364(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD6530u);
        const u32 begin = word(rt, self + 0x38u);
        if (begin != 0u) {
            const bool flagged = (load16(self + 0x3Eu) & 1u) != 0u;
            if (!flagged) {
                const u32 count = word(rt, begin - 4u);
                const u32 end = begin + count * 44u;
                u32 released = end;
                if (begin != end) {
                    u32 element = end - 44u;
                    do {
                        released = element;
                        const u32 element_vtable = word(rt, element);
                        const u32 destructor = word(rt, element_vtable);
                        ctx.gpr[2] = element_vtable;
                        ctx.gpr[3] = destructor;
                        call_set(rt, ctx, destructor, {element});
                        element = released - 44u;
                    } while (word(rt, self + 0x38u) != released);
                }
                call_set(rt, ctx, 0x08B61FC0u, {released - 4u});
            }
            put(rt, self + 0x38u, 0u);
        }
        store16(self + 0x3Cu, 0u);
        call_set(rt, ctx, 0x08AC2680u, {self + 4u});
        put(rt, self, 0x08CD6578u);
        ctx.gpr[4] = self;
        ctx.gpr[2] = 0x08CD6578u;
    }
    jump(ctx, 0x08B64654u);
}
// 0x08ACA880: moves up to a3 bytes from the source a2 through 0x08C7A830 (handle a1, at most 0x4000 bytes a call) and stores the
// total moved at *t0. A negative result is passed on through 0x08ACA144 after the total is stored. Returns 0x80001000 without a call
// when a1 is negative, a2 or a3 is 0, or t0 is 0; otherwise the last call's v0 (0 when all bytes were moved).
void func_08ACA880(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 handle = ctx.gpr[5];
    u32 source = ctx.gpr[6];
    u32 remaining = ctx.gpr[7];
    const u32 moved_slot = ctx.gpr[8];
    GuestFrame frame(ctx, 0x20u);
    if (static_cast<s32>(handle) < 0 || source == 0u || remaining == 0u || moved_slot == 0u) {
        ctx.gpr[2] = 0x80001000u;
        return;
    }
    u32 moved = 0u;
    for (;;) {
        const u32 chunk = remaining < 0x4001u ? remaining : 0x4000u;
        const u32 done = call_set(rt, ctx, 0x08C7A830u, {handle, source, chunk});
        remaining -= done;
        if (static_cast<s32>(done) == 0) break;
        source += done;
        if (static_cast<s32>(done) < 0) {
            const u32 result = call_set(rt, ctx, 0x08ACA144u, {done});
            put(rt, moved_slot, moved);
            ctx.gpr[2] = result;
            return;
        }
        moved += done;
        if (remaining == 0u) break;
    }
    put(rt, moved_slot, moved);
    ctx.gpr[2] = 0u;
}
// 0x08ADF54C: with a0 >= 0 calls 0x08ADC4E0 (a0, a1 and the slots sp + 4, + 8, + 0xC); with a0 < 0 calls 0x08ADC764 (a1, slot sp)
// instead. When that returns non-zero, the three slots are passed to 0x08ADEBA0 with a0 = the slot at sp + 4, a1 = a0, a2 = the
// slot at sp + 8, a3 = the slot at sp + 0xC, t0 = a2 and t1 = a1, and its result is returned. When it returns 0, the flag word at
// 0x08CDFB3C (bit 0, also v1) decides: if set, 0x08AD83B8 is called with the word at 0x08CDFB40. Returns -2 in that case.
void func_08ADF54C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 a0 = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), a0);
    u32 status;
    if (static_cast<s32>(a0) < 0) {
        status = call_set(rt, ctx, 0x08ADC764u, {a1, frame.at(0u), frame.at(4u), frame.at(8u), frame.at(0xCu)});
    } else {
        status = call_set(rt, ctx, 0x08ADC4E0u, {a0, a1, frame.at(4u), frame.at(8u), frame.at(0xCu)});
    }
    if (status != 0u) {
        call_set(rt, ctx, 0x08ADEBA0u,
                 {word(rt, frame.at(4u)), word(rt, frame.at(0u)), word(rt, frame.at(8u)), word(rt, frame.at(0xCu)), a2, a1});
        return;
    }
    const u32 flag = word(rt, 0x08CDFB3Cu) & 1u;
    ctx.gpr[5] = 0x08C90FE4u;
    ctx.gpr[6] = 0x49Du;
    ctx.gpr[7] = 0x08C91114u;
    ctx.gpr[8] = a1;
    ctx.gpr[3] = flag;
    if (flag != 0u) call_set(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C90FE4u, 0x49Du, 0x08C91114u, a1, ctx.gpr[9], ctx.gpr[10], ctx.gpr[11]});
    ctx.gpr[2] = 0xFFFFFFFEu;
}
// 0x08B11080: opens the root 0x08D47468 (0x08B34888), walks the list headed at 0x08D47460 (node + 8 is the next) and asks each node's
// object: vtable +0x1C with (object, a0) first; when that is non-zero, vtable +0x20 with the object, and the walk stops at that
// node. The root is closed again (0x08B34B24). Returns the stop value in v0 and the last v1 of the second call in v1.
void func_08B11080(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    constexpr u32 root = 0x08D47468u;
    GuestFrame frame(ctx, 0x20u);
    call_set(rt, ctx, 0x08B34888u, {root});
    u32 found = 0u;
    u32 last_v1 = 0u;
    u32 node = word(rt, 0x08D47460u);
    while (node != 0u) {
        const u32 object = word(rt, node);
        const u32 vtable = word(rt, object);
        ctx.gpr[3] = vtable;
        const u32 method = word(rt, vtable + 0x1Cu);
        if (call_indirect(rt, ctx, method, {object, self}) != 0u) {
            const u32 vtable_again = word(rt, object);
            ctx.gpr[3] = vtable_again;
            const u32 second = word(rt, vtable_again + 0x20u);
            found = call_indirect(rt, ctx, second, {object});
            last_v1 = ctx.gpr[3];
            if ((found | last_v1) != 0u) break;
        }
        node = word(rt, node + 8u);
    }
    call_set(rt, ctx, 0x08B34B24u, {root});
    ctx.gpr[2] = found;
    ctx.gpr[3] = last_v1;
}
void func_08B126BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0xA0u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xD0u); call_here(rt, ctx, G[2]); G[4] = 0x100000u; G[16] = G[2] + G[4]; G[6] = G[16] < G[2] ? 1u : 0u; G[2] = frame.at(0xCu); G[4] = frame.at(0u); put(rt, frame.at(0u), G[2]); G[2] = 0x80u; G[17] = G[6] + G[3]; put(rt, frame.at(4u), G[2]); put(rt, frame.at(8u), 0u); store8(frame.at(0xCu), 0u); call_here(rt, ctx, 0x08B1262Cu); G[5] = 0x08CB4BD4u; G[4] = G[2]; call_here(rt, ctx, 0x08B23A70u); G[4] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08B122C4u); G[6] = 0u; G[7] = 0u; if (static_cast<std::int32_t>(G[3]) >= 0) { G[6] = G[2]; G[7] = G[3]; } G[4] = G[16] - G[6]; G[2] = G[16] < G[4] ? 1u : 0u; G[5] = G[17] - G[7]; G[3] = G[7] < G[17] ? 1u : 0u; G[5] -= G[2]; bool pos = G[3] != 0u; if (!pos) { G[2] = 0u; G[3] = 0u; G[8] = G[6] < G[16] ? 1u : 0u; pos = G[7] == G[17] && G[8] != 0u; } if (pos) { G[2] = G[4]; G[3] = G[5]; } } G[16] = s0; G[17] = s1; }
// 0x08B129F4: for a count > 0 takes the record at word(a1 + 0x10). When its first word is non-negative it is passed to 0x08B33A24;
// when its +0x10 word is negative its length (+4) loses the word at self + 0x254. The count is stored at +0x10 and the result of
// 0x08B11F8C (self, self + 0x12C, length + the word at +8) at +0. A negative result tail-calls 0x08B1297C (self, a1), as does a
// negative count; a zero count returns with v0 unchanged.
void func_08B129F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x20u);
        if (static_cast<s32>(count) > 0) {
            const u32 record = word(rt, source + 0x10u);
            if (static_cast<s32>(word(rt, record)) >= 0) call_set(rt, ctx, 0x08B33A24u, {word(rt, record)});
            u32 length = word(rt, record + 4u);
            if (static_cast<s32>(word(rt, record + 0x10u)) < 0) {
                length -= word(rt, self + 0x254u);
                put(rt, record + 4u, length);
            }
            put(rt, record + 0x10u, count);
            const u32 result = call_set(rt, ctx, 0x08B11F8Cu, {self, self + 0x12Cu, length + word(rt, record + 8u)});
            put(rt, record, result);
            tail = static_cast<s32>(result) < 0;
        } else if (static_cast<s32>(count) < 0) {
            tail = true;
        }
    }
    if (tail) {
        ctx.gpr[4] = self;
        ctx.gpr[5] = source;
        jump(ctx, 0x08B1297Cu);
    }
}
// func_08B1928C: the parent-scope lookup is a tail call to itself in the original (08B19328 j 0x08B1928C); here a
// loop, since a decompiled tail call to its own entry reads as a return (ctx.pc == entry: tools/self_tail_audit.py).
void func_08B1928C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    for (;;) {
        GuestFrame frame(ctx, 0x20u);
        const u32 recurse = G[6] & 0xFFu;
        const u32 scope = G[4];
        const u32 name = G[5];
        u32 entry = word(rt, scope + 0xCu);
        if (entry == 0u) {
            G[2] = 0u;  // an empty list answers 0 at once, with no parent lookup (08B192C0 j 08B19338)
            return;
        }
        bool found = false;
        while (entry != 0u) {
            G[4] = word(rt, entry + 8u);
            G[5] = name;
            call_here(rt, ctx, 0x08B35FD8u);
            if (G[2] == 0u) {
                found = true;
                break;
            }
            entry = word(rt, entry + 4u);
        }
        if (found) {
            G[2] = entry;
            return;
        }
        G[2] = 0u;
        if (recurse == 0u) return;
        G[4] = word(rt, scope + 0x30u);
        G[5] = name;
        if (G[4] == 0u) return;
        G[6] = 1u;
    }
}
// 0x08B1DEB4: looks the path a1 up in the list at scope + 0xC: its first segment (up to the first '/', copied to the frame when
// shorter than 0x40) is compared with the key at +4 of each entry through 0x08B7B8C4; a greater key moves to +0x14, an equal one
// returns the entry, or recurses on it with the rest of the path when another '/' follows. Nothing found answers 0.
void func_08B1DEB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x60u);
    const u32 scope = G[4];
    const u32 path = G[5];
    u32 result = 0u;
    G[4] = path;
    G[5] = 0x2Fu;
    call_here(rt, ctx, 0x08B35ED0u);
    const u32 slash = G[2];
    const u32 length = slash - path;
    if (length < 0x40u) {
        G[4] = frame.at(0u);
        G[5] = path;
        G[6] = length;
        call_here(rt, ctx, 0x08B7C830u);
        u32 entry = word(rt, scope + 0xCu);
        store8(frame.at(0u) + length, 0u);
        while (entry != 0u) {
            G[4] = frame.at(0u);
            G[5] = word(rt, entry + 4u);
            call_here(rt, ctx, 0x08B7B8C4u);
            if (static_cast<s32>(G[2]) > 0) {
                entry = word(rt, entry + 0x14u);
                continue;
            }
            if (G[2] != 0u) {
                entry = 0u;
                break;
            }
            G[3] = sext(load8(slash), 8);
            if (G[3] == 0x2Fu) {
                G[4] = entry;
                G[5] = slash + 1u;
                call_here(rt, ctx, 0x08B1DEB4u);
                entry = G[2];
            }
            break;
        }
        result = entry;
    }
    G[2] = result;
}
void func_08B27250(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 0x08CD9660u; put(rt, G[4], G[2]); jump(ctx, 0x08B27198u); }
void func_08B2EBE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x60u); G[19] = frame.at(4u); G[18] = 0x08D70000u; G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x08C7A9E8u); G[3] = 0x08D70000u; G[5] = word(rt, 0x08D690F0u); G[4] = G[19]; if (G[2] == G[5]) { G[4] = G[17]; if (G[16] != 0u) call_here(rt, ctx, G[16]); } else { call_here(rt, ctx, 0x08B28D34u); G[4] = 0x08D690C4u; put(rt, frame.at(0x30u), G[16]); put(rt, frame.at(0x34u), G[17]); call_here(rt, ctx, 0x08B34888u); G[2] = 0x08D70000u; G[3] = word(rt, 0x08D690C0u); G[4] = 0x08D690C4u; put(rt, 0x08D690C0u, frame.at(0u)); put(rt, frame.at(0u), G[3]); call_here(rt, ctx, 0x08B34B24u); G[4] = 0x08D690C4u; call_here(rt, ctx, 0x08B34888u); G[4] = 0x08D690C4u; call_here(rt, ctx, 0x08B34C1Cu); G[4] = 0x08D690C4u; call_here(rt, ctx, 0x08B34B24u); G[4] = G[19]; call_here(rt, ctx, 0x08B28C44u); G[4] = G[19]; call_here(rt, ctx, 0x08B28BE0u); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08B39804: sets the object at a1 to hold a2 (its words +4 and +8) and calls 0x08B39148 on it; the result goes to a slot in the frame,
// which 0x08B396D4 then fills. When that result is 0xD the object at self takes vtable 0x08CDA8F8 and the owner in the frame (+8),
// its count is bumped and the vtable is 0x08CDA908; otherwise 0x08B388D4 reports the text 0x08CB55DC, and self gets vtable
// 0x08CDA908 with a null owner. Both end by releasing the frame's object through 0x08C50CCC. Returns self.
void func_08B39804(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    const u32 value = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    put(rt, object + 4u, value);
    put(rt, object + 8u, value);
    const u32 status = call_set(rt, ctx, 0x08B39148u, {object, object, value});
    put(rt, frame.at(0u), status);
    call_set(rt, ctx, 0x08B396D4u, {frame.at(4u), object, frame.at(0u)});
    const u32 kind = word(rt, frame.at(0u));
    if (kind == 0xDu) {
        const u32 owner = word(rt, frame.at(8u));
        put(rt, self, 0x08CDA8F8u);
        put(rt, self + 4u, owner);
        if (owner != 0u) put(rt, owner + 4u, word(rt, owner + 4u) + 1u);
        put(rt, self, 0x08CDA908u);
    } else {
        call_set(rt, ctx, 0x08B388D4u, {0x08CB55DCu});
        put(rt, self, 0x08CDA908u);
        put(rt, self + 4u, 0u);
    }
    call_set(rt, ctx, 0x08C50CCCu, {frame.at(4u)});
    ctx.gpr[2] = self;
}
// 0x08B47134: when the byte at self + 0x8C is set, reads the pieces it needs: the word at word(self + 0x38) (the first of them
// is the word that object holds) through 0x08B3F8A8 and 0x08B3FA54 (a2), 0x08B47BC0 (a1, 0) and 0x08B47BB4 (a1), then calls
// 0x08C7AE48 with (that word, the first result, the second result's low half, the third result, the fourth, 1000000, a3 & 0xFF).
// Returns 1 when that call's result is non-negative and 0 otherwise (also when the byte is clear); v0 and v1 are the same value.
void func_08B47134(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 flags = ctx.gpr[7] & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    u32 result = 0u;
    if (load8(self + 0x8Cu) != 0u) {
        const u32 first_word = word(rt, word(rt, self + 0x38u));
        const u32 first = call_set(rt, ctx, 0x08B3F8A8u, {a2});
        const u32 second = call_set(rt, ctx, 0x08B3FA54u, {a2});
        const u32 third = call_set(rt, ctx, 0x08B47BC0u, {a1, 0u});
        const u32 fourth = call_set(rt, ctx, 0x08B47BB4u, {a1});
        const u32 status = call_set(rt, ctx, 0x08C7AE48u, {first_word, first, second & 0xFFFFu, third, fourth, 1000000u, flags});
        result = static_cast<s32>(status) >= 0 ? 1u : 0u;
    }
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}
// 0x08B617E4: sums two counts. When a2 is non-zero, 0x08B61664 (self) gives a pointer, and 0x08B61484 (pointer, a1, a2) counts from it;
// when that count is not a2 it is the result. Otherwise (and after a count equal to a2) the same pair runs again with self, a3 and
// t0, and the two counts are added. Returns the sum (v0).
void func_08B617E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[21] = G[8]; G[20] = G[7]; G[19] = G[4]; G[18] = G[5]; G[17] = 0u; G[16] = G[6]; bool second = true; if (G[6] != 0u) { call_here(rt, ctx, 0x08B61664u); G[4] = G[2]; G[5] = G[18]; G[6] = G[16]; call_here(rt, ctx, 0x08B61484u); G[17] = G[2]; second = G[16] == G[2]; } if (second) { G[4] = G[19]; call_here(rt, ctx, 0x08B61664u); G[4] = G[2]; G[5] = G[20]; G[6] = G[21]; call_here(rt, ctx, 0x08B61484u); G[17] += G[2]; } G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
// 0x08B618AC: converts a count to a 64-bit result (v0 low, v1 sign). It is (-1, -1) when a3 > 0, when a3 == 0 and a2 is negative,
// when a3 == -1 and a2 < 0x80000000 (unsigned), and when a3 < -1. Otherwise 0x08B61664 (self) gives a value that 0x08B7E88C takes
// with (that value, a2, t0, a3 = -1); its result is returned sign-extended.
void func_08B618AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    const u32 t0 = ctx.gpr[8];
    GuestFrame frame(ctx, 0x10u);
    const s32 count = static_cast<s32>(a3);
    bool convert = false;
    if (count == 0) {
        convert = static_cast<s32>(a2) >= 0;
    } else if (count == -1) {
        convert = a2 >= 0x80000000u;
    }
    if (!convert) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        ctx.gpr[3] = 0xFFFFFFFFu;
        return;
    }
    const u32 pointer = call_set(rt, ctx, 0x08B61664u, {self});
    const u32 value = call_set(rt, ctx, 0x08B7E88Cu, {pointer, a2, t0, 0xFFFFFFFFu});
    ctx.gpr[2] = value;
    ctx.gpr[3] = static_cast<u32>(static_cast<s32>(value) >> 31);
}
// 0x08B62038: when the flag byte 0x08D721B0 is clear, 0x08C7A888 starts the library and the signed counter byte at 0x08D721B1 is
// bumped: at 1 the flag is set after 0x08C7A8A8 and 0x08B6202C, otherwise 0x08C7A8A8 runs and 0x08C7A988(100) polls the flag twice
// per pass until it turns set. At the end the signed word at 0x08CE0E04 is raised to 0 when negative; v0 = 0x08CE0000.
void func_08B62038(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    if (sext(load8(0x08D721B0u), 8) == 0u) {
        call_here(rt, ctx, 0x08C7A888u);
        G[4] = G[2];
        const u32 counter = sext(load8(0x08D721B0u + 1u) + 1u, 8);
        store8(0x08D721B0u + 1u, counter);
        if (counter == 1u) {
            call_here(rt, ctx, 0x08C7A8A8u);
            call_here(rt, ctx, 0x08B6202Cu);
            store8(0x08D721B0u, counter);
        } else {
            call_here(rt, ctx, 0x08C7A8A8u);
            while (sext(load8(0x08D721B0u), 8) == 0u) {
                G[4] = 0x64u;
                call_here(rt, ctx, 0x08C7A988u);
                if (sext(load8(0x08D721B0u), 8) != 0u) break;
                G[4] = 0x64u;
                call_here(rt, ctx, 0x08C7A988u);
            }
        }
    }
    G[2] = 0x08CE0000u;
    const u32 value = word(rt, 0x08CE0E04u);
    put(rt, 0x08CE0E04u, static_cast<s32>(value) < 0 ? 0u : value);
}
// 0x08B659B4: writes a printf conversion spec at a1 from the flags word at a0 + 0xC (no calls): '%', then '+' for 0x800, '#' for
// 0x400, then '.' and '*' with the byte a2 as the precision when it is non-zero; the conversion is 'f' when flags & 0x104 == 4,
// 'e' / 'E' when it is 0x100, and 'g' / 'G' otherwise (upper case when 0x4000 is set). The string is NUL-terminated.
// v0 is the flags & 0x4000 (0x66 on the 'f' path) and v1 is the conversion (4 on the 'f' path), as the asm leaves them.
void func_08B659B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 spec = ctx.gpr[4];
    const u32 buffer = ctx.gpr[5];
    const s32 precision = static_cast<std::int8_t>(ctx.gpr[6]);
    const u32 flags = word(rt, spec + 0xCu);
    store8(buffer, '%');
    u32 p = buffer + 1u;
    if ((flags & 0x800u) != 0u) {
        store8(p, '+');
        p += 1u;
    }
    if ((flags & 0x400u) != 0u) {
        store8(p, '#');
        p += 1u;
    }
    store8(p, '.');
    store8(p + 1u, '*');
    u32 conversion_at = p + 2u;
    if (precision != 0) {
        store8(p + 2u, static_cast<u32>(precision));
        conversion_at = p + 3u;
    }
    const u32 mask = flags & 0x104u;
    const bool upper = (flags & 0x4000u) != 0u;
    u32 conversion;
    if (mask == 0x4u) {
        conversion = 'f';
    } else if (mask == 0x100u) {
        conversion = upper ? 'E' : 'e';
    } else {
        conversion = upper ? 'G' : 'g';
    }
    store8(conversion_at, conversion);
    store8(conversion_at + 1u, 0u);
    ctx.gpr[2] = mask == 0x4u ? 0x66u : (flags & 0x4000u);
    ctx.gpr[3] = mask == 0x4u ? 0x4u : conversion;
}
void func_08B77654(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08B80000u; G[3] = 0x08B79E68u; if (G[3] != 0u) { call_here(rt, ctx, 0x08B79E68u); G[16] = G[2]; call_here(rt, ctx, 0x08B796C4u); G[6] = 0x08C90000u; G[3] = 0x08C90000u; G[5] = 0x08C96B94u; G[4] = 0x08C96B9Cu; if (G[16] != G[2]) { call_here(rt, ctx, 0x08C7A960u); G[4] = G[17]; call_here(rt, ctx, 0x08C7AAA8u); } G[4] = G[16]; call_here(rt, ctx, 0x08B7AE14u); G[4] = G[16]; call_here(rt, ctx, 0x08B7A0A8u); G[16] = G[2]; call_here(rt, ctx, 0x08C7A8E0u); G[5] = 0u; G[6] = 0u; G[7] = frame.at(0u); G[8] = 0u; G[4] = G[16]; if (G[2] != G[16]) { call_here(rt, ctx, 0x08C7A8D0u); G[4] = G[16]; call_here(rt, ctx, 0x08C7A8C8u); G[4] = G[17]; call_here(rt, ctx, 0x08C7AAA8u); } } G[4] = 1u; G[5] = 0u; G[6] = 0u; G[7] = 0u; G[8] = 0u; call_here(rt, ctx, 0x08C7A908u); } G[16] = s0; G[17] = s1; }
// 0x08B94D30: allocates an 0x18-byte block (0x08B35DA0) and, unless the block is -0x10, stores the word at a3 in its +0x10 and fills the
// +0x14 part through 0x08B9432C (a1 = a3 + 4). Then 0x08B5F2B8 (the insert-left flag, the block, a2, self + 4) takes it, self's counter at +0x14 goes up
// by one, and the block is returned (v0), with the new counter in v1.
void func_08B94D30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    // insert_left: a child slot was given (a1), the parent is the header, or the key is below the parent's (signed).
    const u32 left = (ctx.gpr[5] != 0u || a2 == self + 4u || static_cast<std::int32_t>(word(rt, a3)) < static_cast<std::int32_t>(word(rt, a2 + 0x10u))) ? 1u : 0u;
    const u32 block = call_set(rt, ctx, 0x08B35DA0u, {0x18u});
    if (block + 0x10u != 0u) {
        put(rt, block + 0x10u, word(rt, a3));
        call_set(rt, ctx, 0x08B9432Cu, {block + 0x14u, a3 + 4u});
    }
    call_set(rt, ctx, 0x08B5F2B8u, {left, block, a2, self + 4u});
    const u32 count = word(rt, self + 0x14u) + 1u;
    put(rt, self + 0x14u, count);
    ctx.gpr[2] = block;
    ctx.gpr[3] = count;
}
// 0x08BAB48C: releases the three records of 0x50 bytes that end at self + 0x100 (0x08BAA4E0 on the words +0x40 / +0x44 with the
// frame as a2, then 0x08B35254 on a set +0x40), destroys the object at self + 0xC through its vtable (a1 = word(self + 8)) and
// leaves 0x08CBF368 as the vtable at self (0x08CC1A10 while the records go).
void func_08BAB48C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = G[4];
    put(rt, self, 0x08CC1A10u);
    if (self + 0x10u != 0u) {
        u32 entry = self + 0x100u;
        for (u32 remaining = 3u; remaining != 0u; remaining -= 1u) {
            entry -= 0x50u;
            const u32 first = word(rt, entry + 0x40u);
            G[4] = first;
            G[5] = word(rt, entry + 0x44u);
            G[6] = frame.at(0u);
            call_here(rt, ctx, 0x08BAA4E0u);
            const u32 leftover = word(rt, entry + 0x40u);  // the call may clear the record: the original re-reads it
            if (leftover != 0u) {
                G[4] = leftover;
                call_here(rt, ctx, 0x08B35254u);
            }
        }
    }
    const u32 slot = self + 8u;
    const u32 object = word(rt, slot + 4u);
    if (object != 0u) {
        G[4] = object;
        G[5] = word(rt, slot);
        G[3] = word(rt, object);
        G[2] = word(rt, G[3]);
        call_here(rt, ctx, G[2]);
        put(rt, slot + 4u, 0u);
        put(rt, slot, 0u);
    }
    G[2] = 0x08CBF368u;
    put(rt, self, 0x08CBF368u);
}
// 0x08BE7134: calls 0x089D76A8 on a frame slot, then with count = (end - base) >> 3 and limit = count * 0xCCCCCCCD (low word, as
// the emitter's mult) takes element base + index * 40 into 0x08BE5DC0 when index < limit, else index - limit into 0x08BE6DB8;
// the slot is set to 0x08CCE6E0 and 0x089D6684 runs on it, its result returned.
void func_08BE7134(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 container = self + 0xA8u;
    GuestFrame frame(ctx, 0x40u);
    const u32 scratch = frame.at(0u);
    ctx.gpr[4] = scratch;
    call_here(rt, ctx, 0x089D76A8u);
    const u32 base = word(rt, self + 0xA8u);
    const u32 end = word(rt, container + 4u);
    const u32 count = static_cast<u32>(static_cast<s32>(end - base) >> 3);
    const u32 limit = count * 0xCCCCCCCDu;
    const u32 element = base + index * 40u;
    const bool below = index < limit;
    put(rt, scratch, 0x08CCE6E0u);
    put(rt, frame.at(0x20u), 0u);
    put(rt, frame.at(0x24u), 0u);
    ctx.gpr[4] = container;
    ctx.gpr[7] = scratch;
    if (below) {
        ctx.gpr[5] = element;
        ctx.gpr[6] = end;
        call_here(rt, ctx, 0x08BE5DC0u);
    } else {
        ctx.gpr[5] = end;
        ctx.gpr[6] = index - limit;
        call_here(rt, ctx, 0x08BE6DB8u);
    }
    ctx.gpr[2] = 0x08CCE6E0u;
    ctx.gpr[4] = scratch;
    put(rt, scratch, 0x08CCE6E0u);
    call_here(rt, ctx, 0x089D6684u);
}
// 0x08BF981C: allocates a 0x18-byte node (0x08A5BC20) and links it into the tree at self + 4 (0x08B5F2B8). When a1 is 0 and a2 is
// not the header, the node goes left if the word at a3 is below the word at a2 + 0x10 (unsigned). A set node gets the pair at a3
// at +0x10 / +0x14, and the count at self + 0x14 grows by one. v0 = node, v1 = new count.
void func_08BF981C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 hint = ctx.gpr[6];
    const u32 source = ctx.gpr[7];
    const u32 header = self + 4u;
    GuestFrame frame(ctx, 0x20u);
    u32 left = 1u;
    if (ctx.gpr[5] == 0u && hint != header) left = word(rt, source) < word(rt, hint + 0x10u) ? 1u : 0u;
    ctx.gpr[4] = 0x18u;
    ctx.gpr[5] = 4u;
    call_here(rt, ctx, 0x08A5BC20u);
    const u32 node = ctx.gpr[2];
    if (node + 0x10u != 0u) {
        const u32 first = word(rt, source);
        const u32 second = word(rt, source + 4u);
        put(rt, node + 0x10u, first);
        put(rt, node + 0x14u, second);
    }
    ctx.gpr[4] = left;
    ctx.gpr[5] = node;
    ctx.gpr[6] = hint;
    ctx.gpr[7] = header;
    call_here(rt, ctx, 0x08B5F2B8u);
    const u32 count = word(rt, self + 0x14u) + 1u;
    put(rt, self + 0x14u, count);
    ctx.gpr[2] = node;
    ctx.gpr[3] = count;
}
// 0x08C013AC: as 0x08BF981C, with 0x08B88F44 (node + 0x14, a1 = a3 + 4) run after the pair's first word is stored at node + 0x10.
// The left test is unsigned, the node is linked by 0x08B5F2B8. v0 = node, v1 = new count.
void func_08C013AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 hint = ctx.gpr[6];
    const u32 source = ctx.gpr[7];
    const u32 header = self + 4u;
    GuestFrame frame(ctx, 0x20u);
    u32 left = 1u;
    if (ctx.gpr[5] == 0u && hint != header) left = word(rt, source) < word(rt, hint + 0x10u) ? 1u : 0u;
    ctx.gpr[4] = 0x18u;
    ctx.gpr[5] = 4u;
    call_here(rt, ctx, 0x08A5BC20u);
    const u32 node = ctx.gpr[2];
    if (node + 0x10u != 0u) {
        const u32 first = word(rt, source);
        put(rt, node + 0x10u, first);
        ctx.gpr[4] = node + 0x14u;
        ctx.gpr[5] = source + 4u;
        call_here(rt, ctx, 0x08B88F44u);
    }
    ctx.gpr[4] = left;
    ctx.gpr[5] = node;
    ctx.gpr[6] = hint;
    ctx.gpr[7] = header;
    call_here(rt, ctx, 0x08B5F2B8u);
    const u32 count = word(rt, self + 0x14u) + 1u;
    put(rt, self + 0x14u, count);
    ctx.gpr[2] = node;
    ctx.gpr[3] = count;
}
// 0x08C1ED4C: as 0x08BF981C, but the left test is signed (slt). v0 = node, v1 = new count.
void func_08C1ED4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 hint = ctx.gpr[6];
    const u32 source = ctx.gpr[7];
    const u32 header = self + 4u;
    GuestFrame frame(ctx, 0x20u);
    u32 left = 1u;
    if (ctx.gpr[5] == 0u && hint != header) {
        left = static_cast<s32>(word(rt, source)) < static_cast<s32>(word(rt, hint + 0x10u)) ? 1u : 0u;
    }
    ctx.gpr[4] = 0x18u;
    ctx.gpr[5] = 4u;
    call_here(rt, ctx, 0x08A5BC20u);
    const u32 node = ctx.gpr[2];
    if (node + 0x10u != 0u) {
        const u32 first = word(rt, source);
        const u32 second = word(rt, source + 4u);
        put(rt, node + 0x10u, first);
        put(rt, node + 0x14u, second);
    }
    ctx.gpr[4] = left;
    ctx.gpr[5] = node;
    ctx.gpr[6] = hint;
    ctx.gpr[7] = header;
    call_here(rt, ctx, 0x08B5F2B8u);
    const u32 count = word(rt, self + 0x14u) + 1u;
    put(rt, self + 0x14u, count);
    ctx.gpr[2] = node;
    ctx.gpr[3] = count;
}
// 0x08C215DC: looks up the entry for key a1 (0x08A6158C), calls its virtual +0x30 method on it (or on the text 0x08CB0284 through
// 0x08A5BB7C when there is none). A nonzero result takes the entry: 0x08A61DD4 (key, word(self + 8)), 0x08A85B1C (slot, flag 1),
// 0x08A61584 (key, slot), 0x08A5B9EC (slot). A zero result releases the frame slot instead: 0x08A85B1C (flag 0), 0x08A61584, 0x08A5B9EC.
void func_08C215DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[4] = G[5]; G[18] = frame.at(4u); G[17] = G[5]; call_here(rt, ctx, 0x08A6158Cu); G[4] = 0x08CB0284u; G[16] = word(rt, G[2]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x30u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = G[17]; G[5] = 0u; if (G[2] != 0u) { G[5] = word(rt, G[19] + 8u); call_here(rt, ctx, 0x08A61DD4u); G[4] = G[18]; G[5] = 1u; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, 0x08A61584u); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A61584u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08C216A4: as 0x08C215DC with the branch inverted: a zero result takes the entry (0x08A61DD4, 0x08A85B1C flag 0, 0x08A61584,
// 0x08A5B9EC on the slot); a nonzero one releases the frame slot (0x08A85B1C flag 1, 0x08A61584, 0x08A5B9EC).
void func_08C216A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[4] = G[5]; G[18] = frame.at(4u); G[17] = G[5]; call_here(rt, ctx, 0x08A6158Cu); G[4] = 0x08CB0284u; G[16] = word(rt, G[2]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x30u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = G[17]; G[5] = 1u; if (G[2] == 0u) { G[5] = word(rt, G[19] + 8u); call_here(rt, ctx, 0x08A61DD4u); G[4] = G[18]; G[5] = 0u; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, 0x08A61584u); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A61584u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08C3483C: the insertion point for the key a1 in the tree at a0 (root at +8). The node key at +0x14 picks the child at +8 or
// +0xC (unsigned); on equal keys the strings word(a1) and word(node + 0x10) (lengths at -0xC) are compared by 0x08B36170 over the
// longer length, and a negative answer goes left (+8), anything else right (+0xC). v0 is the parent (a0 + 4 until a left turn).
void func_08C3483C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 key = G[5];
    u32 slot = G[4] + 4u;
    u32 node = word(rt, G[4] + 8u);
    if (node != 0u) {
        const u32 search = word(rt, key + 4u);
        while (node != 0u) {
            const u32 node_key = word(rt, node + 0x14u);
            if (search < node_key) {
                slot = node;
                node = word(rt, node + 8u);
                continue;
            }
            if (node_key < search) {
                node = word(rt, node + 0xCu);
                continue;
            }
            const u32 key_text = word(rt, key);
            const u32 key_length = word(rt, key_text - 0xCu);
            const u32 node_text = word(rt, node + 0x10u);
            const u32 node_length = word(rt, node_text - 0xCu);
            put(rt, frame.at(0u), key_length);
            put(rt, frame.at(4u), node_length);
            const u32 longest = word(rt, node_length < key_length ? frame.at(0u) : frame.at(4u));
            const s32 delta = static_cast<s32>(key_length) - static_cast<s32>(node_length);
            G[4] = key_text;
            G[5] = node_text;
            G[6] = longest;
            call_here(rt, ctx, 0x08B36170u);
            const s32 compared = G[2] != 0u ? static_cast<s32>(G[2]) : delta;
            if (compared >= 0) {
                node = word(rt, node + 0xCu);
            } else {
                slot = node;
                node = word(rt, node + 8u);
            }
        }
    }
    G[2] = slot;
}
void func_08C38048(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = G[8]; G[16] = G[6]; call_here(rt, ctx, 0x08AA2854u); G[19] = G[3]; G[5] = word(rt, G[17] + 0x18u); G[16] = word(rt, G[16]); G[6] = word(rt, G[17] + 0x14u); G[4] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 1); G[3] = G[5] & 1u; G[18] = G[2]; G[7] = G[6]; G[4] = G[16] + G[4]; if (G[3] != 0u) { G[2] = word(rt, G[4]) + G[6]; G[7] = word(rt, G[2]); } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[17] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[17] + 0x1Cu); G[2] = word(rt, G[4]) + G[3]; G[25] = word(rt, G[2]); } else { G[25] = word(rt, G[17] + 0x1Cu); G[4] = G[3] + G[5]; } G[6] = G[18]; G[7] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, G[25]); }
void func_08C3E628(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = G[5] - 1u; G[2] = (G[3] >> 31) + G[3]; G[3] = static_cast<std::int32_t>(G[6]) < static_cast<std::int32_t>(G[5]) ? 1u : 0u; G[9] = G[5]; G[11] = G[6]; G[10] = G[4]; G[12] = word(rt, G[7]); G[8] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); ctx.fpr[1] = float_at(rt, G[7] + 4u); if (G[3] != 0u) { G[2] = (G[8] << 3) + G[4]; ctx.fpr[0] = float_at(rt, G[2] + 4u); while (!(ctx.fpr[1] <= ctx.fpr[0])) { G[6] = word(rt, G[2] + 4u); G[7] = word(rt, G[2]); G[2] = G[8] - 1u; G[3] = (G[2] >> 31) + G[2]; G[4] = (G[9] << 3) + G[10]; G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[5] = static_cast<std::int32_t>(G[11]) < static_cast<std::int32_t>(G[8]) ? 1u : 0u; G[9] = G[8]; put(rt, G[4] + 4u, G[6]); G[2] = (G[3] << 3) + G[10]; put(rt, G[4], G[7]); if (G[5] == 0u) break; ctx.fpr[0] = float_at(rt, G[2] + 4u); if (ctx.fpr[1] <= ctx.fpr[0]) break; G[8] = G[3]; } } G[2] = (G[9] << 3) + G[10]; put_float(rt, G[2] + 4u, ctx.fpr[1]); put(rt, G[2], G[12]); }
void func_08C65E3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[2] = G[5]; G[11] = G[6] & 0xFFu; G[5] = frame.at(8u); G[6] = G[7]; G[3] = load8(G[2] + 4u); G[10] = word(rt, G[2]); G[2] = sext(G[8], 8); store8(frame.at(0xCu), G[3]); G[8] = G[9]; G[3] = G[7]; put(rt, frame.at(8u), G[10]); G[7] = G[2]; if (G[11] != 0u) call_here(rt, ctx, 0x08C6500Cu); else { G[6] = G[3]; G[8] = G[9]; call_here(rt, ctx, 0x08C65724u); } put(rt, frame.at(0x14u), G[3]); G[3] = load8(frame.at(0x14u)); put(rt, frame.at(0u), G[2]); store8(frame.at(4u), G[3]); G[16] = word(rt, frame.at(0u)); G[17] = word(rt, frame.at(4u)); put(rt, frame.at(0x10u), G[2]); G[2] = G[16]; G[3] = G[17]; } G[16] = s0; G[17] = s1; }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_215
} // namespace gt::game

#define HOT215(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_215::name, gt::ReturnKind::kind)
HOT215(0x0883DACCu, func_0883DACC, Word);
HOT215(0x08969438u, func_08969438, Word);
HOT215(0x08982268u, func_08982268, Word);
HOT215(0x08991794u, func_08991794, Word);
HOT215(0x089C85ACu, func_089C85AC, Word);
HOT215(0x089D4D6Cu, func_089D4D6C, Word);
HOT215(0x089FE04Cu, func_089FE04C, Word);
HOT215(0x089FEE9Cu, func_089FEE9C, Word);
HOT215(0x08A5D0BCu, func_08A5D0BC, Word);
HOT215(0x08A9B808u, func_08A9B808, Word);
HOT215(0x089DD580u, func_089DD580, Word);
HOT215(0x08A0E0F4u, func_08A0E0F4, Word);
// HOT215(0x08BF8858u, func_08BF8858, Word);  // no comparable synthetic case yet
// HOT215(0x08C5F8A8u, func_08C5F8A8, Word);  // no comparable synthetic case yet
HOT215(0x088402C8u, func_088402C8, Word);
HOT215(0x088406B8u, func_088406B8, Word);
HOT215(0x08A4B638u, func_08A4B638, Word);
HOT215(0x089FFB74u, func_089FFB74, Word);
HOT215(0x08982330u, func_08982330, Word);
HOT215(0x0899F764u, func_0899F764, Word);
HOT215(0x0899F82Cu, func_0899F82C, Word);
HOT215(0x089C84D8u, func_089C84D8, Word);
HOT215(0x089FEA10u, func_089FEA10, Word);
HOT215(0x08A7B358u, func_08A7B358, Word);
HOT215(0x08A8A720u, func_08A8A720, Word);
HOT215(0x08A906F8u, func_08A906F8, Word);
HOT215(0x089DE5C0u, func_089DE5C0, Word);
HOT215(0x089DF050u, func_089DF050, Word);
HOT215(0x08A0E1BCu, func_08A0E1BC, Word);
HOT215(0x08BFDD50u, func_08BFDD50, Word);
// HOT215(0x08C1370Cu, func_08C1370C, Word);  // no comparable synthetic case yet
HOT215(0x08C29D7Cu, func_08C29D7C, Word);
// HOT215(0x08C5F9A8u, func_08C5F9A8, Word);  // no comparable synthetic case yet
HOT215(0x0880DBCCu, func_0880DBCC, Word);
HOT215(0x0883D800u, func_0883D800, Word);
HOT215(0x08857E1Cu, func_08857E1C, Word);
HOT215(0x0886A074u, func_0886A074, Word);
HOT215(0x08878FF8u, func_08878FF8, Word);
HOT215(0x088A5F60u, func_088A5F60, Word);
HOT215(0x088AC10Cu, func_088AC10C, Word);
HOT215(0x088CF8B0u, func_088CF8B0, Float);
HOT215(0x088E8394u, func_088E8394, Word);
// HOT215(0x088EBAC8u, func_088EBAC8, Word);  // no comparable synthetic case yet
HOT215(0x088ECFB0u, func_088ECFB0, Word);
HOT215(0x088ED2ACu, func_088ED2AC, Word);
HOT215(0x088F9E38u, func_088F9E38, Word);
// HOT215(0x08908F70u, func_08908F70, DoubleWord);  // no comparable synthetic case yet
HOT215(0x08910D2Cu, func_08910D2C, Word);
// HOT215(0x08938BECu, func_08938BEC, Word);  // no comparable synthetic case yet
HOT215(0x0894C178u, func_0894C178, Float);
// HOT215(0x08978C74u, func_08978C74, Word);  // no comparable synthetic case yet
HOT215(0x08996F6Cu, func_08996F6C, Word);
// HOT215(0x089C677Cu, func_089C677C, Word);  // no comparable synthetic case yet
HOT215(0x089E126Cu, func_089E126C, Word);
HOT215(0x089E1334u, func_089E1334, Word);
HOT215(0x089E13FCu, func_089E13FC, Word);
// HOT215(0x089EF980u, func_089EF980, Word);  // no comparable synthetic case yet
HOT215(0x089FCD60u, func_089FCD60, Word);
HOT215(0x08A12B60u, func_08A12B60, Word);
HOT215(0x08A19728u, func_08A19728, Word);
HOT215(0x08A87DC4u, func_08A87DC4, Word);
// HOT215(0x08A8DFC8u, func_08A8DFC8, Word);  // no comparable synthetic case yet
HOT215(0x08A90888u, func_08A90888, Word);
HOT215(0x08A98B54u, func_08A98B54, Word);
// HOT215(0x08AA2F1Cu, func_08AA2F1C, Word);  // no comparable synthetic case yet
HOT215(0x08AC1364u, func_08AC1364, Word);
HOT215(0x08ACA880u, func_08ACA880, Word);
HOT215(0x08ADF54Cu, func_08ADF54C, Word);
HOT215(0x08B11080u, func_08B11080, DoubleWord);
// HOT215(0x08B126BCu, func_08B126BC, DoubleWord);  // no comparable synthetic case yet
HOT215(0x08B129F4u, func_08B129F4, Word);
HOT215(0x08B1928Cu, func_08B1928C, Word);
HOT215(0x08B1DEB4u, func_08B1DEB4, Word);
HOT215(0x08B27250u, func_08B27250, Word);
// HOT215(0x08B2EBE4u, func_08B2EBE4, Word);  // no comparable synthetic case yet
HOT215(0x08B39804u, func_08B39804, Word);
HOT215(0x08B47134u, func_08B47134, Word);
// HOT215(0x08B617E4u, func_08B617E4, Word);  // no comparable synthetic case yet
HOT215(0x08B618ACu, func_08B618AC, DoubleWord);
HOT215(0x08B62038u, func_08B62038, Word);
HOT215(0x08B659B4u, func_08B659B4, Word);
// HOT215(0x08B77654u, func_08B77654, Word);  // no comparable synthetic case yet
HOT215(0x08B94D30u, func_08B94D30, Word);
HOT215(0x08BAB48Cu, func_08BAB48C, Word);
HOT215(0x08BE7134u, func_08BE7134, Word);
HOT215(0x08BF981Cu, func_08BF981C, Word);
HOT215(0x08C013ACu, func_08C013AC, Word);
HOT215(0x08C1ED4Cu, func_08C1ED4C, Word);
// HOT215(0x08C215DCu, func_08C215DC, Word);  // no comparable synthetic case yet
// HOT215(0x08C216A4u, func_08C216A4, Word);  // no comparable synthetic case yet
HOT215(0x08C3483Cu, func_08C3483C, Word);
// HOT215(0x08C38048u, func_08C38048, Word);  // no comparable synthetic case yet
// HOT215(0x08C3E628u, func_08C3E628, Word);  // no comparable synthetic case yet
// HOT215(0x08C65E3Cu, func_08C65E3C, DoubleWord);  // no comparable synthetic case yet
