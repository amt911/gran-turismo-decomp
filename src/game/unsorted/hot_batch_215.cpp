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
    if (!(value >= -2157483648.0f && value < 2157483648.0f)) return 0x7FFFFFFF;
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
void func_08969438(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); G[16] = G[7]; if (G[6] == 0u) { call_here(rt, ctx, 0x08969244u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CA2880u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16] + 0x84u; call_here(rt, ctx, 0x089B8BA0u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; G[4] = frame.at(0u); G[17] = frame.at(4u); if (G[6] == G[2]) { call_here(rt, ctx, 0x08969244u); G[5] = G[16]; G[4] = G[17]; call_here(rt, ctx, 0x089AB370u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CA2880u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = word(rt, frame.at(4u)); G[2] = word(rt, G[3] + 0x1D0u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } } G[16] = s0; G[17] = s1; }
void func_08982268(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { run_component_handler(rt, ctx, 0x1F4u); }
// 0x08991794: replace_member_object with label 0x08CA3FBC and creator 0x08A76A94 (see above).
void func_08991794(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { replace_member_object(rt, ctx, 0x08CA3FBCu, 0x08A76A94u); }
void func_089DD580(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { bind_by_mode(rt, ctx, 0x089DCADCu, 0x089DCE68u); }
void func_08A0E0F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(4u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0xCu), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0x10u), G[2]); G[2] = 0x08CCD978u; put(rt, frame.at(0x14u), G[3]); put(rt, frame.at(0x8u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(0x8u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0xCu)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(0x8u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[16] = word(rt, frame.at(4u)); G[4] = G[18]; G[5] = G[16]; call_here(rt, ctx, 0x08A0D4F8u); G[4] = G[18]; G[5] = G[16]; call_here(rt, ctx, 0x08A0D024u); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08BF8858: calls the method at this+0x14 of the object a1 (this+0x18 holds the this-adjustment; bit 0 says the slot is a vtable offset), takes the object it returns, makes a temporary from a2 with 0x08BF7C08, calls the member at +0x24/+0x28 of this on that object with the temporary, and releases it.
void func_08BF8858(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[6]; G[17] = G[4]; G[7] = word(rt, G[4] + 0x18u); G[5] = word(rt, G[5]); G[6] = word(rt, G[17] + 0x14u); G[4] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[7]) >> 1); G[3] = G[7] & 1u; G[2] = G[6]; if (G[3] != 0u) G[2] = word(rt, word(rt, G[4]) + G[6]); call_here(rt, ctx, G[2]); G[4] = G[2]; G[2] = word(rt, G[17] + 0x28u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[16] = G[4] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[17] + 0x24u); G[2] = word(rt, G[16]) + G[3]; G[17] = word(rt, G[2]); } else { G[17] = word(rt, G[17] + 0x24u); G[16] = G[3] + G[4]; } G[5] = G[18]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08BF7C08u); G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, G[17]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08C5F8A8 and 0x08C5F9A8 (identical code): stores the flag (a2 != 0) at self+4 and the word 0x08CDB7C0 at self, keeps the result of 0x08B5C230 at self+8, then stores 0x08CDBA98 at self and asks 0x08B35FD8 whether the value a1 is of the string 0x08CB57E4. When it is not, it asks the same with 0x08CB57E8; when both answer yes it calls 0x08B61BC8 on self+8 and 0x08B61B90 (a1 = value, a2 = 0) on it.
void func_08C5F8A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = 0x08CE0000u; G[6] = G[6] != 0u ? 1u : 0u; G[2] = 0x08CDB7C0u; G[17] = G[5]; G[16] = G[4]; put(rt, G[4] + 4u, G[6]); put(rt, G[4], G[2]); call_here(rt, ctx, 0x08B5C230u); put(rt, G[16] + 8u, G[2]); G[2] = 0x08CDBA98u; G[5] = 0x08CB57E4u; G[4] = G[17]; put(rt, G[16], G[2]); call_here(rt, ctx, 0x08B35FD8u); G[5] = 0x08CB0000u; if (G[2] != 0u) { G[5] = 0x08CB57E8u; G[4] = G[17]; call_here(rt, ctx, 0x08B35FD8u); if (G[2] != 0u) { G[18] = G[16] + 8u; G[4] = G[18]; call_here(rt, ctx, 0x08B61BC8u); G[4] = G[18]; G[5] = G[17]; G[6] = 0u; call_here(rt, ctx, 0x08B61B90u); } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_088402C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_slot_value(rt, ctx, 0x08C9BD48u, 0x0892C8A4u); }
void func_088406B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_slot_value(rt, ctx, 0x08C9BD48u, 0x0892C8DCu); }
void func_08A4B638(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_slot_value(rt, ctx, 0x08CAED38u, 0x08B0F1F4u); }
// 0x089FFB74: the same mode dispatcher as 0x08969438 with the constants of its own: mode 0 uses member +0x78, mode 1 the virtual +0x1D4; the first call is 0x089FF65C.
void func_089FFB74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); G[16] = G[7]; if (G[6] == 0u) { call_here(rt, ctx, 0x089FF65Cu); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CA8A30u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16] + 0x78u; call_here(rt, ctx, 0x089B8BA0u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; G[4] = frame.at(0u); G[17] = frame.at(4u); if (G[6] == G[2]) { call_here(rt, ctx, 0x089FF65Cu); G[5] = G[16]; G[4] = G[17]; call_here(rt, ctx, 0x089AB370u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CA8A30u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = word(rt, frame.at(4u)); G[2] = word(rt, G[3] + 0x1D4u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } } G[16] = s0; G[17] = s1; }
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
void func_0886A074(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; std::uint32_t tail; { GuestFrame frame(ctx, 0x20u); G[6] &= 0xFFu; G[16] = G[5]; if (G[6] != 0u) { G[2] = word(rt, G[4] + 4u); G[19] = G[2] + 0x4210u; G[17] = G[2] + 0xCu; G[4] = G[19]; call_here(rt, ctx, 0x08B344E0u); G[3] = load16(G[17] + 0x4200u); G[7] = load16(G[17] + 0x4202u); G[5] = G[16]; G[4] = G[3] << 7; G[2] = G[3] << 2; G[2] += G[4]; G[3] += 1u; G[16] = G[17] + G[2]; G[18] = G[3] & 0x7Fu; G[4] = G[16] + 5u; G[6] = 0x7Eu; if (G[7] != G[18]) { G[2] = 1u; store8(G[16] + 4u, G[2]); call_here(rt, ctx, 0x08B7C830u); G[4] = G[19]; put(rt, G[16], 0u); store16(G[17] + 0x4200u, G[18]); } else G[4] = G[19]; tail = 0x08B3457Cu; } else { G[4] = word(rt, G[4] + 4u) + 8u; tail = 0x088750C8u; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, tail); }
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
void func_088AC10C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { ctx.fpr[0] = float_at(rt, G[4] + 0x1Cu); GuestFrame frame(ctx, 0x10u); G[1] = 0x40C90FDBu; ctx.fpr[3] = std::bit_cast<float>(G[1]); G[16] = G[5]; G[3] = G[5] + 0x20u; ctx.fpr[2] = 0.0f; put_float(rt, G[5], ctx.fpr[0]); ctx.fpr[5] = ctx.fpr[3]; ctx.fpr[1] = float_at(rt, G[4] + 0x20u); put_float(rt, G[5] + 0x4u, ctx.fpr[1]); ctx.fpr[0] = float_at(rt, G[4] + 0x24u); put_float(rt, G[5] + 0x8u, ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[4] + 0x3Cu); put_float(rt, G[5] + 0xCu, ctx.fpr[1]); ctx.fpr[0] = float_at(rt, G[4] + 0x40u); put_float(rt, G[5] + 0x10u, ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[4] + 0x44u); put_float(rt, G[5] + 0x14u, ctx.fpr[1]); G[1] = 0x40490FDBu; ctx.fpr[1] = std::bit_cast<float>(G[1]); ctx.fpr[4] = float_at(rt, G[4] + 0x28u); ctx.fpr[0] = std::fabs(ctx.fpr[4]); ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[1]; const bool neg = ctx.fpr[4] < ctx.fpr[2]; ctx.fpr[0] = ctx.fpr[0] / ctx.fpr[3]; G[5] = trunc_w_s(ctx.fpr[0]); ctx.fpr[1] = std::bit_cast<float>(G[5]); G[2] = static_cast<std::int32_t>(G[5]) < 8 ? 1u : 0u; ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(G[5])); if (G[2] == 0u) { if (neg) ctx.fpr[0] = psp_mul(ctx.fpr[5], ctx.fpr[0]); else { G[1] = 0xC0C90FDBu; ctx.fpr[5] = std::bit_cast<float>(G[1]); ctx.fpr[0] = psp_mul(ctx.fpr[5], ctx.fpr[0]); } ctx.fpr[4] = ctx.fpr[4] + ctx.fpr[0]; } put_float(rt, G[3], ctx.fpr[4]); ctx.fpr[12] = float_at(rt, G[4] + 0x48u); call_here(rt, ctx, 0x088AC0C4u); put_float(rt, G[16] + 0x2Cu, ctx.fpr[0]); } G[16] = s0; }
void func_088CF8B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = word(rt, G[4] + 0xC0u); G[5] = sext(load16(G[4] + 0x4Eu), 16); G[2] = static_cast<std::int32_t>(G[3]) < static_cast<std::int32_t>(G[5]) ? 1u : 0u; if (G[2] == 0u) ctx.fpr[0] = float_at(rt, G[4] + 0x58u); else { G[6] = sext(load16(G[4] + 0x4Cu), 16); G[2] = G[3] - G[6]; G[5] = G[5] - G[6]; ctx.fpr[3] = static_cast<float>(static_cast<std::int32_t>(G[2])); G[2] = static_cast<std::int32_t>(G[3]) < static_cast<std::int32_t>(G[6]) ? 1u : 0u; ctx.fpr[2] = static_cast<float>(static_cast<std::int32_t>(G[5])); if (G[2] == 0u) { ctx.fpr[1] = float_at(rt, G[4] + 0x54u); ctx.fpr[0] = float_at(rt, G[4] + 0x58u); ctx.fpr[0] = ctx.fpr[0] - ctx.fpr[1]; ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[3]); ctx.fpr[0] = ctx.fpr[0] / ctx.fpr[2]; ctx.fpr[0] = ctx.fpr[1] + ctx.fpr[0]; } else { G[2] = sext(load16(G[4] + 0x4Au), 16); G[1] = 0x3F800000u; ctx.fpr[5] = std::bit_cast<float>(G[1]); G[5] = G[3] - G[2]; ctx.fpr[4] = static_cast<float>(static_cast<std::int32_t>(G[3])); G[6] = G[6] - G[2]; ctx.fpr[3] = static_cast<float>(static_cast<std::int32_t>(G[5])); const std::uint32_t lo = G[2]; G[2] = static_cast<std::int32_t>(G[2]) < static_cast<std::int32_t>(G[3]) ? 1u : 0u; ctx.fpr[2] = static_cast<float>(static_cast<std::int32_t>(G[6])); ctx.fpr[1] = static_cast<float>(static_cast<std::int32_t>(lo)); ctx.fpr[0] = std::bit_cast<float>(lo); if (G[2] != 0u) { ctx.fpr[1] = float_at(rt, G[4] + 0x50u); ctx.fpr[0] = float_at(rt, G[4] + 0x54u); ctx.fpr[0] = ctx.fpr[0] - ctx.fpr[1]; ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[3]); ctx.fpr[0] = ctx.fpr[0] / ctx.fpr[2]; ctx.fpr[0] = ctx.fpr[1] + ctx.fpr[0]; } else { ctx.fpr[0] = float_at(rt, G[4] + 0x50u); ctx.fpr[0] = ctx.fpr[0] - ctx.fpr[5]; ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[4]); ctx.fpr[0] = ctx.fpr[0] / ctx.fpr[1]; ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[5]; } } } }
void func_088E8394(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[5]; G[16] = word(rt, G[4] + 0x2E4u); G[17] = G[4]; G[2] = 0u; if (G[16] != 0u) { G[18] = word(rt, G[4] + 4u); G[2] = 3u; if (G[18] == G[2]) G[2] = 0u; else { G[3] = sext(load8(G[16]), 8); G[2] = 0xFFFFFFFFu; if (G[3] == G[2]) G[2] = 0u; else { G[2] = sext(load8(G[16] + 0x37u), 8); if (G[2] == 0u) G[2] = 0u; else { call_here(rt, ctx, 0x088E7EA0u); G[4] = G[2]; if (G[2] == 0u) G[2] = 0u; else { G[2] = sext(load8(G[2] + 5u), 8); if (G[2] == 0u) G[2] = 0u; else { G[2] = word(rt, G[16] + 0x14u); G[3] = word(rt, G[4]); if (G[3] != G[2]) G[2] = 0u; else if (G[18] != G[3]) { G[2] = 1u; put(rt, G[19], G[3]); if (G[3] == G[2]) { G[2] = word(rt, G[17] + 0x2E4u); G[4] = load8(G[4] + 4u); G[3] = sext(load8(G[2] + 0x3Fu), 8); G[2] = G[4] == G[3] ? 1u : 0u; } } } } } } } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_088EBAC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[5] = 0x088EE14Cu; G[16] = G[4]; G[4] = word(rt, G[4] + 0x538u); call_here(rt, ctx, 0x08B08754u); G[4] = word(rt, G[16] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xD4u); call_here(rt, ctx, G[2]); G[2] = load8(G[16] + 0x521u); G[4] = G[16]; if (G[2] != 0u) { G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 0x10u); call_here(rt, ctx, G[3]); G[4] = word(rt, G[16] + 0x538u); G[5] = 0u; G[6] = 0u; call_here(rt, ctx, 0x08B08544u); G[4] = word(rt, G[16] + 0x538u); G[5] = 0u; G[6] = 0u; call_here(rt, ctx, 0x08B0859Cu); G[4] = word(rt, G[16] + 0x538u); G[5] = 0u; G[6] = 0u; call_here(rt, ctx, 0x08B085F4u); G[4] = word(rt, G[16] + 0x538u); G[5] = 0u; G[2] = word(rt, G[4]); G[3] = word(rt, G[2] + 0xF8u); G[6] = 0u; call_here(rt, ctx, G[3]); G[2] = 0xFFFFFFFFu; put(rt, G[16] + 0x580u, G[2]); put(rt, G[16] + 0x578u, G[2]); put(rt, G[16] + 0x57Cu, G[2]); store8(G[16] + 0x588u, 0u); } G[4] = word(rt, G[16] + 0x538u); G[2] = word(rt, G[4]); G[25] = word(rt, G[2] + 0xD8u); } G[16] = s0; jump(ctx, G[25]); }
void func_088ECFB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; std::uint32_t tail = 0u; { G[2] = G[5] << 7; G[5] <<= 4; G[5] += G[2]; GuestFrame frame(ctx, 0x10u); G[5] += G[4]; G[17] = G[5] + 0x218u; G[3] = word(rt, G[4] + 0x51Cu); G[2] = word(rt, G[17] + 0x84u); G[16] = G[4]; if (G[3] == G[2]) { G[2] = sext(load8(G[17] + 0x88u), 8); G[18] = G[4] + 0x1C8u; G[5] = G[17]; if (G[2] != 0u) { G[2] = word(rt, G[4]); G[25] = word(rt, G[2] + 0x78u); tail = G[25]; } else { G[4] = G[18]; call_here(rt, ctx, 0x08B344E0u); G[2] = sext(load8(G[17] + 0x89u), 8); G[4] = G[18]; if (G[2] != 0u) { G[2] = word(rt, G[16] + 0x1F8u); G[4] = G[17]; if (G[2] != 0u) { G[5] = word(rt, G[16] + 0x1FCu); call_here(rt, ctx, G[2]); } store8(G[17] + 0x89u, 0u); G[4] = G[18]; } tail = 0x08B3457Cu; } } } G[16] = s0; G[17] = s1; G[18] = s2; if (tail != 0u) jump(ctx, tail); }
void func_088ED2AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[2] = 0x08CC3970u; G[4] = word(rt, G[4] + 0x120u); put(rt, G[17], G[2]); if (G[4] != 0u) call_here(rt, ctx, 0x08B61FC0u); G[4] = word(rt, G[17] + 0x544u); if (G[4] != 0u) call_here(rt, ctx, 0x08B61FC0u); G[16] = word(rt, G[17] + 0x118u); if (G[16] != 0u) { G[4] = G[16]; call_here(rt, ctx, 0x088EF034u); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[4] = word(rt, G[17] + 0x114u); if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 4u); call_here(rt, ctx, G[2]); } G[16] = word(rt, G[17] + 0xACu); if (G[16] != 0u) { G[4] = G[16]; call_here(rt, ctx, 0x088EF428u); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[4] = G[17] + 0x1C8u; call_here(rt, ctx, 0x08B28DC4u); G[4] = G[17] + 0xECu; call_here(rt, ctx, 0x08B28DC4u); G[4] = G[17] + 0xC4u; call_here(rt, ctx, 0x08B28DC4u); G[4] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }
void func_088F9E38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[7] = word(rt, G[4]); G[16] = word(rt, G[7] + 4u); G[6] = word(rt, G[7] + 8u); G[17] = G[4]; bool found = false; if (G[16] != G[6]) { for (;;) { G[2] = sext(load16(G[16]), 16); G[3] = G[16] + 4u; G[4] = G[3]; if (G[2] == G[5]) { found = true; break; } if (G[3] == G[6]) break; G[16] = G[3]; } } if (found) { G[4] = word(rt, G[7] + 0x1Cu); call_here(rt, ctx, 0x08B03A04u); G[4] = word(rt, G[17]) + 4u; G[5] = G[16]; call_here(rt, ctx, 0x08BBBC8Cu); G[3] = word(rt, G[17]); G[4] = G[2]; G[2] = 0x08BBB694u; G[5] = word(rt, G[3] + 8u); G[6] = frame.at(0u); put(rt, frame.at(0u), G[2]); put(rt, frame.at(4u), 0u); call_here(rt, ctx, 0x08BBB790u); put(rt, frame.at(8u), G[2]); put(rt, frame.at(0xCu), G[3]); put(rt, frame.at(0x10u), G[2]); put(rt, frame.at(0x14u), G[3]); } } G[16] = s0; G[17] = s1; }
void func_08908F70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s6 = G[22]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x40u); G[22] = 0u; G[19] = G[5]; G[1] = 0x7F7FFFFFu; ctx.fpr[20] = std::bit_cast<float>(G[1]); G[2] = load16(G[4] + 4u); G[17] = G[4]; if (static_cast<std::int32_t>(G[2]) > 0) { G[18] = 0u; G[3] = word(rt, G[17] + 0x24u); for (;;) { G[2] = G[18] << 4; G[5] = G[19]; G[16] = G[3] + G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08908DD0u); G[18] += 1u; if (ctx.fpr[0] < ctx.fpr[20]) { ctx.fpr[20] = ctx.fpr[0]; G[22] = G[16]; } G[2] = load16(G[17] + 4u); G[2] = static_cast<std::int32_t>(G[18]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; if (G[2] == 0u) break; G[3] = word(rt, G[17] + 0x24u); } } put_float(rt, frame.at(4u), ctx.fpr[20]); G[2] = G[22]; G[3] = word(rt, frame.at(4u)); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[22] = s6; ctx.fpr[20] = f20; }
void func_08910D2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4] + 0x10u; G[16] = G[4]; G[19] = 1u; G[17] = G[16] + 0x18u; call_here(rt, ctx, 0x08910C84u); if (G[18] != 0u) { while (G[17] != G[18]) { G[17] -= 8u; G[16] = word(rt, G[17] + 4u); if (G[16] == 0u) continue; G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] != G[19]) continue; G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] != G[19]) continue; G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[16]; call_here(rt, ctx, G[2]); } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08938BEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x90u); G[16] = frame.at(0x40u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08938DC8u); G[6] = frame.at(0u); G[7] = frame.at(0x70u); do { G[2] = word(rt, G[16]); G[3] = word(rt, G[16] + 4u); G[4] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 0xCu); put(rt, G[6], G[2]); G[16] += 0x10u; G[6] += 0x10u; put(rt, G[6] - 0xCu, G[3]); put(rt, G[6] - 8u, G[4]); put(rt, G[6] - 4u, G[5]); } while (G[16] != G[7]); G[2] = word(rt, G[16] + 8u); G[3] = word(rt, G[16]); G[4] = word(rt, G[16] + 4u); put(rt, G[6] + 8u, G[2]); put(rt, G[6], G[3]); put(rt, G[6] + 4u, G[4]); G[5] = word(rt, frame.at(0x20u)); G[2] = word(rt, frame.at(0x10u)); put(rt, G[17] + 4u, G[5]); put(rt, G[17] + 8u, G[2]); G[2] = 0x42445447u; G[3] = word(rt, G[5]); G[7] = 0xFFFFFFFFu; if (G[3] == G[2]) { G[4] = G[17]; call_here(rt, ctx, 0x08938AA4u); G[2] = word(rt, G[17] + 4u); G[4] = G[17] + 0x28u; G[6] = 3u; G[5] = word(rt, G[2] + 0xCu); call_here(rt, ctx, 0x0893A31Cu); G[7] = word(rt, G[17] + 8u); } G[2] = G[7]; } G[16] = s0; G[17] = s1; }
void func_0894C178(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; const float f20 = ctx.fpr[20]; const float f21 = ctx.fpr[21]; { GuestFrame frame(ctx, 0x40u); ctx.fpr[20] = 0.0f; ctx.fpr[21] = ctx.fpr[20]; G[21] = 2u; G[20] = G[4]; G[19] = frame.at(0u); G[18] = 0u; G[17] = G[7]; G[16] = G[4]; store16(frame.at(0u), G[5]); store16(frame.at(2u), G[6]); put_float(rt, G[7], ctx.fpr[20]); put_float(rt, G[7] + 4u, ctx.fpr[20]); do { ctx.fpr[0] = float_at(rt, G[16] + 0xE4u); G[6] = G[18]; G[4] = G[20]; const bool zero = ctx.fpr[0] == ctx.fpr[21]; G[18] += 1u; G[16] += 4u; if (!zero) { G[5] = sext(load16(G[19]), 16); call_here(rt, ctx, 0x0894C07Cu); ctx.fpr[20] = ctx.fpr[20] + ctx.fpr[0]; put_float(rt, G[17], ctx.fpr[0]); } G[19] += 2u; G[17] += 4u; } while (G[18] != G[21]); G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[0] = ctx.fpr[20] + ctx.fpr[0]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; ctx.fpr[20] = f20; ctx.fpr[21] = f21; }
void func_08978C74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { G[2] = 0x08CBB740u; GuestFrame frame(ctx, 0x10u); G[3] = G[4] + 0x19Cu; G[17] = G[4]; put(rt, G[4], G[2]); if (G[3] != 0u) { G[16] = G[4] + 0x1ACu; G[18] = 4u; if (G[3] != G[16]) { G[16] -= 4u; do { G[18] -= 1u; G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[16] -= 4u; } while (G[18] != 0u); } } G[4] = G[17] + 0x18Cu; call_here(rt, ctx, 0x08BEDDC4u); G[4] = G[17] + 0x184u; call_here(rt, ctx, 0x08BEDDC4u); G[2] = word(rt, G[17] + 0x74u); G[3] = G[17] + 0x74u; if (G[2] != 0u) { G[5] = word(rt, G[3] + 0x10u); G[4] = G[2]; G[6] = 4u; G[5] = (G[5] - G[2]) & 0xFFFFFFFCu; call_here(rt, ctx, 0x08A5BC54u); } G[4] = G[17] + 0x48u; call_here(rt, ctx, 0x08B28BE0u); G[4] = G[17] + 0x20u; call_here(rt, ctx, 0x08B28DC4u); G[4] = G[17] + 0x18u; call_here(rt, ctx, 0x08BEDD64u); G[4] = G[17]; call_here(rt, ctx, 0x08A780B0u); G[4] = G[17]; G[5] = 0x210u; G[6] = 4u; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08A5BC54u); }
void func_08996F6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[16] = G[7]; if (G[6] == 0u) { G[4] = frame.at(0u); call_here(rt, ctx, 0x08996570u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08CA43BCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08995DA8u); if (G[2] != G[17]) { G[5] = word(rt, G[2]); G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x08996570u); G[5] = G[16]; G[4] = G[17]; call_here(rt, ctx, 0x08A76ABCu); G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) { G[4] = 0x08CA43BCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08996F50u); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } } G[16] = s0; G[17] = s1; }
void func_089C677C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[21] = 0x08CF0000u; G[16] = G[4]; G[4] = 0x08CF4E98u; G[19] = G[5]; G[18] = G[16] + 0x4Cu; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[16] + 0x54u); G[16] = G[4]; if (G[4] == G[18]) G[16] = 0u; else { G[20] = 0x08CA0000u; for (;;) { G[17] = word(rt, G[4] + 0x14u); G[4] = 0x08CA638Cu; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = word(rt, G[19]); G[4] = G[17]; call_here(rt, ctx, 0x089F0B0Cu); G[4] = G[16]; if (G[2] != 0u) { G[16] = 1u; break; } call_here(rt, ctx, 0x08B5F100u); G[16] = G[2]; G[4] = G[2]; if (G[18] == G[2]) { G[16] = 0u; break; } } } G[4] = 0x08CF4E98u; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_089E126C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x30u); G[4] = frame.at(0u); G[16] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x089E1104u); G[16] = word(rt, G[16]); G[4] = 0x08CA7770u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[16] = word(rt, frame.at(0u)); G[1] = 0x3F800000u; ctx.fpr[1] = std::bit_cast<float>(G[1]); G[4] = 0x08CA77A4u; put_float(rt, frame.at(0xCu), ctx.fpr[1]); put_float(rt, frame.at(0x10u), ctx.fpr[0]); put(rt, frame.at(4u), 0u); put_float(rt, frame.at(8u), ctx.fpr[0]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; G[5] = 3u; G[6] = frame.at(4u); call_here(rt, ctx, 0x089E0550u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CA77A4u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; G[5] = 2u; G[6] = frame.at(0xCu); call_here(rt, ctx, 0x089E0550u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; }
void func_089E1334(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { write_float_pair(rt, ctx, 0u, 3u); }
void func_089E13FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { write_float_pair(rt, ctx, 1u, 2u); }
void func_089EF980(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { G[2] = 0x08CBF080u; GuestFrame frame(ctx, 0x20u); G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CBF2BCu; put(rt, G[16] + 0x38u, G[2]); G[4] += 0x244u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x240u; call_here(rt, ctx, 0x08A5B9ECu); G[18] = 0x08D74FD0u; G[2] = word(rt, G[16] + 0x23Cu); G[5] = 0xFFFFFFFFu; G[17] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[17] != G[18]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(1u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = word(rt, G[16] + 0x238u); G[5] = 0xFFFFFFFFu; G[17] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[17] != G[18]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x089E2430u); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089FCD60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[5]; G[17] = frame.at(4u); G[16] = G[4]; call_here(rt, ctx, 0x089BB804u); G[2] = 0x08CC7808u; put(rt, G[16], G[2]); G[2] = 0x08CC79A4u; put(rt, G[16] + 0x38u, G[2]); G[6] = frame.at(2u); G[4] = G[16] + 0x64u; G[5] = G[18]; call_here(rt, ctx, 0x08B85EB8u); G[5] = 0x08CF6ED8u; G[4] = G[16] + 0x68u; call_here(rt, ctx, 0x08A5D414u); G[5] = G[18]; G[6] = frame.at(1u); G[4] = G[17]; call_here(rt, ctx, 0x08B85EB8u); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x089FCA70u); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A12B60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4] + 0x240u; G[7] = frame.at(4u); G[17] = G[4]; G[6] = frame.at(0u); G[5] = 0u; G[4] = G[18]; call_here(rt, ctx, 0x08ACCB50u); G[4] = G[17] + 0x140u; G[16] = word(rt, G[4] + 8u); call_here(rt, ctx, 0x08A197F0u); G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); bool one = true; if (G[16] != 0u) { G[1] = 0x3B000000u; ctx.fpr[3] = std::bit_cast<float>(G[1]); if (G[2] != 0u) { one = false; ctx.fpr[0] = float_at(rt, frame.at(0u)); ctx.fpr[1] = float_at(rt, frame.at(4u)); ctx.fpr[2] = static_cast<float>(static_cast<std::int32_t>(std::bit_cast<std::uint32_t>(ctx.fpr[0]))); ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(std::bit_cast<std::uint32_t>(ctx.fpr[1]))); ctx.fpr[2] = psp_mul(ctx.fpr[2], ctx.fpr[3]); ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[3]); put_float(rt, G[17] + 0x1B0u, ctx.fpr[2]); put_float(rt, G[17] + 0x1B4u, ctx.fpr[0]); } } if (one) { put_float(rt, G[17] + 0x1B4u, ctx.fpr[0]); put_float(rt, G[17] + 0x1B0u, ctx.fpr[0]); } G[4] = G[18]; G[5] = 0u; call_here(rt, ctx, 0x08ACCB98u); G[4] = G[17] + 0x1E0u; G[5] = 0x3E9u; G[6] = 0x7530u; call_here(rt, ctx, 0x08A128E0u); G[4] = G[17] + 0x1CCu; G[5] = 0x3E9u; G[6] = 0xEA60u; call_here(rt, ctx, 0x08A128E0u); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A19728(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[21] = G[7]; G[20] = G[6]; G[19] = G[8]; G[18] = G[5]; if (G[8] == 0u) { G[2] = 0x08CB0000u; G[19] = 0x08CA9D14u; } call_here(rt, ctx, 0x08A19698u); G[4] = G[2]; G[17] = G[2]; call_here(rt, ctx, 0x08B35F60u); G[4] = G[21]; G[16] = G[2]; call_here(rt, ctx, 0x08B35F60u); G[4] = G[19]; G[16] += G[2]; call_here(rt, ctx, 0x08B35F60u); G[16] += G[2]; G[16] = G[16] < G[20] ? 1u : 0u; G[5] = G[17]; G[4] = G[18]; G[2] = 0u; if (G[16] != 0u) { store8(G[18], 0u); call_here(rt, ctx, 0x08B7B9ACu); G[4] = G[18]; G[5] = G[21]; call_here(rt, ctx, 0x08B7B9ACu); G[4] = G[18]; G[5] = G[19]; call_here(rt, ctx, 0x08B7B9ACu); G[2] = 1u; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_08A87DC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[2] = 1u; G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; G[16] = G[7]; if (G[6] == G[2]) { call_here(rt, ctx, 0x08A87CD8u); G[19] = word(rt, frame.at(4u)); G[4] = 0x08CB19C4u; if (G[19] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16]); G[4] = 0x08CB195Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); ctx.fpr[12] = ctx.fpr[0]; G[4] = G[19]; call_here(rt, ctx, 0x08A87814u); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A76AA0u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A8DFC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; std::uint32_t tail = 0x08A8C688u; { GuestFrame frame(ctx, 0x20u); G[18] = G[4] + 0x44u; G[17] = G[4]; G[3] = word(rt, G[18] + 4u); G[2] = word(rt, G[4] + 0x50u); G[3] -= 4u; G[19] = load8(G[2] + 0x20u); put(rt, G[18] + 4u, G[3]); G[16] = word(rt, G[4] + 0x50u); G[4] = G[16]; if (G[16] != 0u) { G[5] = word(rt, G[16] + 8u); call_here(rt, ctx, 0x08C2BA70u); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); G[3] = word(rt, G[18] + 4u); } G[2] = word(rt, G[17] + 0x44u); G[4] = G[17]; if (G[2] == G[3]) put(rt, G[17] + 0x50u, 0u); else { G[2] = word(rt, G[3] - 4u); put(rt, G[17] + 0x50u, G[2]); if (G[19] != 0u) { G[2] = word(rt, G[17] + 0x60u); G[16] = word(rt, G[2] + 8u); call_here(rt, ctx, 0x08A8BFE8u); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08A67DE4u); G[5] = G[2]; G[4] = G[17]; tail = 0x08A8C628u; } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, tail); }
void func_08A90888(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = frame.at(4u); G[17] = G[4]; G[18] = G[17] + 0x30u; G[16] = word(rt, G[4] + 0x30u); G[4] = 0x08CB1E08u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[16] + 0x20u); G[5] = 4u; G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2] - G[3]) >> 2); G[4] = 0x3Cu; if (G[2] != 0u) { call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[16] = G[2]; call_here(rt, ctx, 0x08AB50FCu); G[4] = G[19]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A5BAB8u); G[4] = G[18]; if (G[18] != G[19]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } G[2] = word(rt, G[17] + 0x14u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); put(rt, G[17] + 0x14u, 0u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A98B54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x30u); G[21] = G[5]; G[19] = G[21] << 2; G[18] = G[4]; G[20] = G[18] + 0x14u; G[17] = frame.at(4u); call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CB7108u; put(rt, G[18], G[2]); G[4] = G[19]; G[5] = 4u; put(rt, G[18] + 0x14u, 0u); put(rt, G[20] + 4u, 0u); put(rt, G[20] + 8u, 0u); call_here(rt, ctx, 0x08A5BC20u); G[16] = G[2]; G[2] += G[19]; put(rt, G[20] + 8u, G[2]); G[4] = G[17]; put(rt, G[18] + 0x14u, G[16]); put(rt, G[20] + 4u, G[16]); call_here(rt, ctx, 0x08A76AA0u); G[4] = G[16]; G[5] = G[21]; G[6] = G[17]; G[7] = frame.at(0u); call_here(rt, ctx, 0x08B85AF4u); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[2] = word(rt, G[18] + 0x14u); G[19] += G[2]; put(rt, G[20] + 4u, G[19]); store8(G[18] + 0x20u, 0u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_08AA2F1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[4] = 0x08CB2B50u; G[18] = frame.at(4u); G[16] = word(rt, G[5]); G[17] = frame.at(8u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0xCu); G[4] = G[18]; call_here(rt, ctx, G[2]); G[5] = G[18]; G[4] = G[17]; call_here(rt, ctx, 0x08A6D2D4u); G[5] = G[17]; G[4] = G[19]; call_here(rt, ctx, 0x08A76ABCu); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08AC1364(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD6530u; G[18] = G[4]; G[5] = word(rt, G[4] + 0x38u); put(rt, G[4], G[2]); if (G[5] != 0u) { G[2] = load16(G[4] + 0x3Eu) & 1u; if (G[2] != 0u) put(rt, G[18] + 0x38u, 0u); else { G[2] = word(rt, G[5] - 4u); G[4] = G[2] << 2; G[3] = G[2] << 4; G[3] -= G[4]; G[3] -= G[2]; G[3] <<= 2; G[16] = G[5] + G[3]; G[3] = G[16] - 0x2Cu; G[17] = G[3]; if (G[5] != G[16]) { do { G[2] = word(rt, G[17]); G[16] = G[3]; G[4] = G[3]; G[3] = word(rt, G[2]); G[17] -= 0x2Cu; call_here(rt, ctx, G[3]); G[2] = word(rt, G[18] + 0x38u); G[3] = G[16] - 0x2Cu; } while (G[2] != G[16]); } G[4] = G[16] - 4u; call_here(rt, ctx, 0x08B61FC0u); put(rt, G[18] + 0x38u, 0u); } } store16(G[18] + 0x3Cu, 0u); G[4] = G[18] + 4u; call_here(rt, ctx, 0x08AC2680u); G[2] = 0x08CD6578u; put(rt, G[18], G[2]); G[4] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B64654u); }
void func_08ACA880(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = G[8]; G[18] = G[5]; G[17] = G[6]; if (static_cast<std::int32_t>(G[5]) < 0 || G[6] == 0u || G[7] == 0u) G[2] = 0x80001000u; else { G[16] = G[7]; G[19] = 0u; if (G[8] == 0u) G[2] = 0x80001000u; else { for (;;) { G[2] = G[16] < 0x4001u ? 1u : 0u; G[6] = 0x4000u; if (G[2] != 0u) G[6] = G[16]; G[5] = G[17]; G[4] = G[18]; call_here(rt, ctx, 0x08C7A830u); G[16] -= G[2]; G[17] += G[2]; if (G[2] == 0u) { G[2] = 0u; put(rt, G[20], G[19]); break; } if (static_cast<std::int32_t>(G[2]) < 0) { G[4] = G[2]; call_here(rt, ctx, 0x08ACA144u); put(rt, G[20], G[19]); break; } G[19] += G[2]; if (G[16] == 0u) { G[2] = 0u; put(rt, G[20], G[19]); break; } } } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08ADF54C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[7] = frame.at(8u); G[17] = G[6]; G[8] = frame.at(0xCu); G[6] = frame.at(4u); G[16] = G[5]; put(rt, frame.at(0u), G[4]); if (static_cast<std::int32_t>(G[4]) < 0) { G[4] = G[5]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08ADC764u); } else { G[6] = frame.at(4u); G[7] = frame.at(8u); G[8] = frame.at(0xCu); call_here(rt, ctx, 0x08ADC4E0u); } G[4] = word(rt, frame.at(4u)); if (G[2] != 0u) { G[5] = word(rt, frame.at(0u)); G[6] = word(rt, frame.at(8u)); G[7] = word(rt, frame.at(0xCu)); G[8] = G[17]; G[9] = G[16]; call_here(rt, ctx, 0x08ADEBA0u); } else { G[2] = 0x08CE0000u; G[3] = word(rt, 0x08CDFB3Cu) & 1u; G[5] = 0x08C90FE4u; G[7] = 0x08C91114u; G[8] = G[16]; G[6] = 0x49Du; if (G[3] != 0u) { G[2] = 0x08CE0000u; G[4] = word(rt, 0x08CDFB40u); call_here(rt, ctx, 0x08AD83B8u); } G[2] = 0xFFFFFFFEu; } } G[16] = s0; G[17] = s1; }
void func_08B11080(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[21] = 0x08D40000u; G[20] = G[4]; G[4] = 0x08D47468u; G[19] = 0u; G[18] = 0u; call_here(rt, ctx, 0x08B34888u); G[2] = 0x08D40000u; G[17] = word(rt, 0x08D47460u); while (G[17] != 0u) { G[16] = word(rt, G[17]); G[5] = G[20]; G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x1Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = G[16]; if (G[2] != 0u) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x20u); call_here(rt, ctx, G[2]); G[18] = G[2]; G[2] |= G[3]; G[19] = G[3]; if (G[2] != 0u) break; } G[2] = word(rt, G[17] + 8u); G[17] = G[2]; } G[4] = 0x08D47468u; call_here(rt, ctx, 0x08B34B24u); G[2] = G[18]; G[3] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_08B126BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0xA0u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xD0u); call_here(rt, ctx, G[2]); G[4] = 0x100000u; G[16] = G[2] + G[4]; G[6] = G[16] < G[2] ? 1u : 0u; G[2] = frame.at(0xCu); G[4] = frame.at(0u); put(rt, frame.at(0u), G[2]); G[2] = 0x80u; G[17] = G[6] + G[3]; put(rt, frame.at(4u), G[2]); put(rt, frame.at(8u), 0u); store8(frame.at(0xCu), 0u); call_here(rt, ctx, 0x08B1262Cu); G[5] = 0x08CB4BD4u; G[4] = G[2]; call_here(rt, ctx, 0x08B23A70u); G[4] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08B122C4u); G[6] = 0u; G[7] = 0u; if (static_cast<std::int32_t>(G[3]) >= 0) { G[6] = G[2]; G[7] = G[3]; } G[4] = G[16] - G[6]; G[2] = G[16] < G[4] ? 1u : 0u; G[5] = G[17] - G[7]; G[3] = G[7] < G[17] ? 1u : 0u; G[5] -= G[2]; bool pos = G[3] != 0u; if (!pos) { G[2] = 0u; G[3] = 0u; G[8] = G[6] < G[16] ? 1u : 0u; pos = G[7] == G[17] && G[8] != 0u; } if (pos) { G[2] = G[4]; G[3] = G[5]; } } G[16] = s0; G[17] = s1; }
void func_08B129F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; bool tail = false; { GuestFrame frame(ctx, 0x20u); G[19] = G[5]; G[18] = G[4]; G[17] = G[6]; if (static_cast<std::int32_t>(G[6]) <= 0) { if (static_cast<std::int32_t>(G[6]) < 0) { G[4] = G[18]; G[5] = G[19]; tail = true; } } else { G[16] = word(rt, G[5] + 0x10u); G[4] = word(rt, G[16]); if (static_cast<std::int32_t>(G[4]) >= 0) call_here(rt, ctx, 0x08B33A24u); G[2] = word(rt, G[16] + 0x10u); G[3] = word(rt, G[16] + 4u); if (static_cast<std::int32_t>(G[2]) < 0) { G[2] = word(rt, G[18] + 0x254u); G[3] -= G[2]; put(rt, G[16] + 4u, G[3]); } G[6] = word(rt, G[16] + 8u); put(rt, G[16] + 0x10u, G[17]); G[4] = G[18]; G[6] = G[3] + G[6]; G[5] = G[18] + 0x12Cu; call_here(rt, ctx, 0x08B11F8Cu); put(rt, G[16], G[2]); if (static_cast<std::int32_t>(G[2]) < 0) { G[4] = G[18]; G[5] = G[19]; tail = true; } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; if (tail) jump(ctx, 0x08B1297Cu); }
// func_08B1928C: the parent-scope lookup is a tail call to itself in the original (08B19328 j 0x08B1928C); here a
// loop, since a decompiled tail call to its own entry reads as a return (ctx.pc == entry: tools/self_tail_audit.py).
void func_08B1928C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { for (;;) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; bool tail = false; { GuestFrame frame(ctx, 0x20u); G[19] = G[6] & 0xFFu; G[18] = G[4]; G[17] = G[5]; G[2] = word(rt, G[4] + 0xCu); G[16] = G[2]; G[3] = G[2]; bool found = false; if (G[2] == 0u) { found = true; /* an empty list: v0 = 0 at once, no parent lookup (08B192C0 j 08B19338) */ } else { for (;;) { G[4] = word(rt, G[3] + 8u); G[5] = G[17]; call_here(rt, ctx, 0x08B35FD8u); if (G[2] == 0u) { G[2] = G[16]; found = G[16] != 0u; break; } G[2] = G[16] + 4u; G[16] = word(rt, G[2]); G[3] = G[16]; if (G[16] == 0u) break; } } if (!found) { G[2] = 0u; if (G[19] != 0u) { G[4] = word(rt, G[18] + 0x30u); G[5] = G[17]; if (G[4] != 0u) { G[6] = 1u; tail = true; } } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; if (!tail) return; } }
void func_08B1DEB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x60u); G[16] = G[5]; G[5] = 0x2Fu; G[19] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08B35ED0u); G[17] = G[2] - G[16]; G[18] = G[2]; G[2] = G[17] < 0x40u ? 1u : 0u; if (G[2] == 0u) G[16] = 0u; else { G[5] = G[16]; G[4] = frame.at(0u); G[6] = G[17]; call_here(rt, ctx, 0x08B7C830u); G[16] = word(rt, G[19] + 0xCu); G[2] = frame.at(0u) + G[17]; store8(G[2], 0u); bool done = false; while (G[16] != 0u) { G[5] = word(rt, G[16] + 4u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08B7B8C4u); if (static_cast<std::int32_t>(G[2]) > 0) { G[16] = word(rt, G[16] + 0x14u); continue; } if (G[2] != 0u) { G[2] = 0x2Fu; break; } G[2] = 0x2Fu; G[3] = sext(load8(G[18]), 8); if (G[3] != G[2]) { G[2] = G[16]; done = true; break; } G[4] = G[16]; G[5] = G[18] + 1u; call_here(rt, ctx, 0x08B1DEB4u); G[16] = G[2]; done = true; break; } if (!done) G[16] = 0u; } G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08B27250(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 0x08CD9660u; put(rt, G[4], G[2]); jump(ctx, 0x08B27198u); }
void func_08B2EBE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x60u); G[19] = frame.at(4u); G[18] = 0x08D70000u; G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x08C7A9E8u); G[3] = 0x08D70000u; G[5] = word(rt, 0x08D690F0u); G[4] = G[19]; if (G[2] == G[5]) { G[4] = G[17]; if (G[16] != 0u) call_here(rt, ctx, G[16]); } else { call_here(rt, ctx, 0x08B28D34u); G[4] = 0x08D690C4u; put(rt, frame.at(0x30u), G[16]); put(rt, frame.at(0x34u), G[17]); call_here(rt, ctx, 0x08B34888u); G[2] = 0x08D70000u; G[3] = word(rt, 0x08D690C0u); G[4] = 0x08D690C4u; put(rt, 0x08D690C0u, frame.at(0u)); put(rt, frame.at(0u), G[3]); call_here(rt, ctx, 0x08B34B24u); G[4] = 0x08D690C4u; call_here(rt, ctx, 0x08B34888u); G[4] = 0x08D690C4u; call_here(rt, ctx, 0x08B34C1Cu); G[4] = 0x08D690C4u; call_here(rt, ctx, 0x08B34B24u); G[4] = G[19]; call_here(rt, ctx, 0x08B28C44u); G[4] = G[19]; call_here(rt, ctx, 0x08B28BE0u); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08B39804(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[5]; G[16] = G[5]; put(rt, G[5] + 4u, G[6]); put(rt, G[5] + 8u, G[6]); call_here(rt, ctx, 0x08B39148u); G[4] = G[18]; G[5] = G[16]; G[6] = frame.at(0u); put(rt, frame.at(0u), G[2]); call_here(rt, ctx, 0x08B396D4u); G[3] = word(rt, frame.at(0u)); G[2] = 0xDu; G[4] = 0x08CB55DCu; if (G[3] != G[2]) { call_here(rt, ctx, 0x08B388D4u); G[3] = 0x08CDA908u; put(rt, G[17], G[3]); put(rt, G[17] + 4u, 0u); } else { G[3] = word(rt, frame.at(8u)); G[2] = 0x08CDA8F8u; put(rt, G[17], G[2]); put(rt, G[17] + 4u, G[3]); if (G[3] != 0u) { G[2] = word(rt, G[3] + 4u) + 1u; put(rt, G[3] + 4u, G[2]); } G[2] = 0x08CDA908u; put(rt, G[17], G[2]); } G[4] = G[18]; call_here(rt, ctx, 0x08C50CCCu); G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B47134(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[3] = G[4]; G[21] = G[7] & 0xFFu; G[20] = G[5]; G[16] = G[6]; G[2] = load8(G[4] + 0x8Cu); G[4] = G[6]; if (G[2] == 0u) G[3] = 0u; else { G[2] = word(rt, G[3] + 0x38u); G[19] = word(rt, G[2]); call_here(rt, ctx, 0x08B3F8A8u); G[4] = G[16]; G[18] = G[2]; call_here(rt, ctx, 0x08B3FA54u); G[5] = 0u; G[4] = G[20]; G[17] = G[2]; call_here(rt, ctx, 0x08B47BC0u); G[4] = G[20]; G[16] = G[2]; call_here(rt, ctx, 0x08B47BB4u); G[9] = 0xF4240u; G[4] = G[19]; G[5] = G[18]; G[6] = G[17] & 0xFFFFu; G[7] = G[16]; G[8] = G[2]; G[10] = G[21]; call_here(rt, ctx, 0x08C7AE48u); G[3] = static_cast<std::int32_t>(G[2]) >= 0 ? 1u : 0u; } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_08B617E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[21] = G[8]; G[20] = G[7]; G[19] = G[4]; G[18] = G[5]; G[17] = 0u; G[16] = G[6]; bool second = true; if (G[6] != 0u) { call_here(rt, ctx, 0x08B61664u); G[4] = G[2]; G[5] = G[18]; G[6] = G[16]; call_here(rt, ctx, 0x08B61484u); G[17] = G[2]; second = G[16] == G[2]; } if (second) { G[4] = G[19]; call_here(rt, ctx, 0x08B61664u); G[4] = G[2]; G[5] = G[20]; G[6] = G[21]; call_here(rt, ctx, 0x08B61484u); G[17] += G[2]; } G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_08B618AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[7]; G[7] = 0xFFFFFFFFu; G[18] = G[8]; G[16] = G[6]; G[6] = 0xFFFFFFFFu; bool go = false; if (static_cast<std::int32_t>(G[17]) <= 0) { G[2] = static_cast<std::int32_t>(G[17]) < -1 ? 1u : 0u; if (G[17] == 0u) { if (static_cast<std::int32_t>(G[16]) >= 0) { G[2] = 0u; go = true; } } else if (G[2] == 0u) { G[3] = 0x80000000u; G[2] = 0xFFFFFFFFu; G[3] = G[16] < G[3] ? 1u : 0u; if (G[17] != G[2]) go = true; else go = G[3] == 0u; } else G[3] = 0x80000000u; if (go) { G[2] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B61664u); G[4] = G[2]; G[6] = G[18]; G[5] = G[16]; call_here(rt, ctx, 0x08B7E88Cu); G[7] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 31); G[6] = G[2]; } } G[2] = G[6]; G[3] = G[7]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B62038(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = 0x08D70000u; G[2] = sext(load8(0x08D721B0u), 8); if (G[2] == 0u) { call_here(rt, ctx, 0x08C7A888u); G[4] = G[2]; G[2] = 0x08D721B0u; G[3] = load8(G[2] + 1u) + 1u; G[16] = sext(G[3], 8); G[3] = 1u; store8(G[2] + 1u, G[16]); if (G[16] == G[3]) { call_here(rt, ctx, 0x08C7A8A8u); call_here(rt, ctx, 0x08B6202Cu); store8(0x08D721B0u, G[16]); } else { call_here(rt, ctx, 0x08C7A8A8u); G[2] = sext(load8(0x08D721B0u), 8); if (G[2] == 0u) { for (;;) { G[4] = 0x64u; call_here(rt, ctx, 0x08C7A988u); G[3] = sext(load8(0x08D721B0u), 8); if (G[3] != 0u) break; G[4] = 0x64u; call_here(rt, ctx, 0x08C7A988u); G[3] = sext(load8(0x08D721B0u), 8); if (G[3] != 0u) break; } } } } G[2] = 0x08CE0000u; G[3] = word(rt, 0x08CE0E04u); G[4] = static_cast<std::int32_t>(G[3]) < 0 ? 1u : 0u; if (G[4] != 0u) G[3] = 0u; put(rt, 0x08CE0E04u, G[3]); } G[16] = s0; G[17] = s1; }
void func_08B659B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = word(rt, G[4] + 0xCu); G[2] = 0x25u; store8(G[5], G[2]); G[3] = G[7] & 0x800u; G[6] = sext(G[6], 8); G[4] = G[5] + 1u; if (G[3] != 0u) { G[2] = 0x2Bu; store8(G[5] + 1u, G[2]); G[4] = G[5] + 2u; } G[2] = G[7] & 0x400u; if (G[2] != 0u) { G[2] = 0x23u; store8(G[4], G[2]); G[4] += 1u; } G[2] = 0x2Eu; store8(G[4], G[2]); G[2] = 0x2Au; G[5] = G[4] + 2u; store8(G[4] + 1u, G[2]); if (G[6] != 0u) { store8(G[4] + 2u, G[6]); G[5] = G[4] + 3u; } G[3] = G[7] & 0x104u; G[2] = 4u; if (G[3] == G[2]) { G[4] = G[5] + 1u; G[2] = 0x66u; store8(G[5], G[2]); store8(G[4], 0u); } else { G[2] = 0x100u; if (G[3] == G[2]) { G[4] = 0x65u; G[2] = G[7] & 0x4000u; G[3] = 0x45u; } else { G[4] = 0x67u; G[2] = G[7] & 0x4000u; G[3] = 0x47u; } if (G[2] == 0u) G[3] = G[4]; G[4] = G[5] + 1u; store8(G[5], G[3]); store8(G[4], 0u); } }
void func_08B77654(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08B80000u; G[3] = 0x08B79E68u; if (G[3] != 0u) { call_here(rt, ctx, 0x08B79E68u); G[16] = G[2]; call_here(rt, ctx, 0x08B796C4u); G[6] = 0x08C90000u; G[3] = 0x08C90000u; G[5] = 0x08C96B94u; G[4] = 0x08C96B9Cu; if (G[16] != G[2]) { call_here(rt, ctx, 0x08C7A960u); G[4] = G[17]; call_here(rt, ctx, 0x08C7AAA8u); } G[4] = G[16]; call_here(rt, ctx, 0x08B7AE14u); G[4] = G[16]; call_here(rt, ctx, 0x08B7A0A8u); G[16] = G[2]; call_here(rt, ctx, 0x08C7A8E0u); G[5] = 0u; G[6] = 0u; G[7] = frame.at(0u); G[8] = 0u; G[4] = G[16]; if (G[2] != G[16]) { call_here(rt, ctx, 0x08C7A8D0u); G[4] = G[16]; call_here(rt, ctx, 0x08C7A8C8u); G[4] = G[17]; call_here(rt, ctx, 0x08C7AAA8u); } } G[4] = 1u; G[5] = 0u; G[6] = 0u; G[7] = 0u; G[8] = 0u; call_here(rt, ctx, 0x08C7A908u); } G[16] = s0; G[17] = s1; }
void func_08B94D30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = 0x18u; G[20] = G[6]; G[19] = G[18] + 4u; G[17] = G[7]; G[21] = 1u; if (G[5] == 0u && G[6] != G[19]) { G[2] = word(rt, G[7]); G[3] = word(rt, G[6] + 0x10u); G[21] = static_cast<std::int32_t>(G[2]) < static_cast<std::int32_t>(G[3]) ? 1u : 0u; } G[4] = 0x18u; call_here(rt, ctx, 0x08B35DA0u); G[16] = G[2]; G[2] += 0x10u; G[5] = G[17] + 4u; G[4] = G[16] + 0x14u; if (G[2] != 0u) { G[2] = word(rt, G[17]); put(rt, G[16] + 0x10u, G[2]); call_here(rt, ctx, 0x08B9432Cu); } G[4] = G[21]; G[6] = G[20]; G[7] = G[19]; G[5] = G[16]; call_here(rt, ctx, 0x08B5F2B8u); G[3] = word(rt, G[18] + 0x14u); G[2] = G[16]; G[3] += 1u; put(rt, G[18] + 0x14u, G[3]); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_08BAB48C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { G[2] = 0x08CC1A10u; GuestFrame frame(ctx, 0x20u); G[3] = G[4] + 0x10u; G[18] = G[4]; put(rt, G[4], G[2]); if (G[3] != 0u) { G[16] = G[4] + 0x100u; G[17] = 3u; if (G[3] != G[16]) { for (;;) { G[16] -= 0x50u; G[4] = word(rt, G[16] + 0x40u); G[5] = word(rt, G[16] + 0x44u); G[6] = frame.at(0u); call_here(rt, ctx, 0x08BAA4E0u); G[2] = word(rt, G[16] + 0x40u); G[4] = G[2]; G[17] -= 1u; if (G[2] != 0u) call_here(rt, ctx, 0x08B35254u); if (G[17] == 0u) break; } } } G[16] = G[18] + 8u; G[4] = word(rt, G[16] + 4u); if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3]); G[5] = word(rt, G[18] + 8u); call_here(rt, ctx, G[2]); put(rt, G[16] + 4u, 0u); put(rt, G[18] + 8u, 0u); } G[2] = 0x08CBF368u; put(rt, G[18], G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08BE7134(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x40u); G[18] = G[4] + 0xA8u; G[16] = G[4]; G[4] = frame.at(0u); G[17] = G[5]; call_here(rt, ctx, 0x089D76A8u); G[2] = 0xCCCCCCCDu; G[6] = word(rt, G[16] + 0xA8u); G[8] = word(rt, G[18] + 4u); G[4] = G[17] << 5; G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[8] - G[6]) >> 3); { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int32_t>(G[2]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[5] = G[17] << 3; G[16] = 0x08CD0000u; G[5] += G[4]; G[2] = 0x08CCE6E0u; G[9] = ctx.lo; G[3] = G[17] < G[9] ? 1u : 0u; G[5] = G[6] + G[5]; G[4] = G[18]; G[6] = G[8]; G[7] = frame.at(0u); put(rt, frame.at(0u), G[2]); put(rt, frame.at(0x20u), 0u); put(rt, frame.at(0x24u), 0u); if (G[3] != 0u) call_here(rt, ctx, 0x08BE5DC0u); else { G[6] = G[17] - G[9]; G[4] = G[18]; G[5] = G[8]; call_here(rt, ctx, 0x08BE6DB8u); } G[2] = 0x08CCE6E0u; G[4] = frame.at(0u); put(rt, frame.at(0u), G[2]); call_here(rt, ctx, 0x089D6684u); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08BF981C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[19] = G[4]; G[4] = 0x18u; G[20] = G[7]; G[18] = G[6]; G[17] = G[19] + 4u; G[21] = 1u; if (G[5] == 0u && G[6] != G[17]) { G[2] = word(rt, G[7]); G[3] = word(rt, G[6] + 0x10u); G[21] = G[2] < G[3] ? 1u : 0u; } G[5] = 4u; call_here(rt, ctx, 0x08A5BC20u); G[8] = G[2] + 0x10u; G[16] = G[2]; G[4] = G[21]; G[6] = G[18]; G[7] = G[17]; G[5] = G[2]; if (G[8] != 0u) { G[3] = word(rt, G[20] + 4u); G[2] = word(rt, G[20]); put(rt, G[16] + 0x10u, G[2]); put(rt, G[8] + 4u, G[3]); } call_here(rt, ctx, 0x08B5F2B8u); G[3] = word(rt, G[19] + 0x14u); G[2] = G[16]; G[3] += 1u; put(rt, G[19] + 0x14u, G[3]); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_08C013AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = 0x18u; G[20] = G[6]; G[19] = G[18] + 4u; G[17] = G[7]; G[21] = 1u; if (G[5] == 0u && G[6] != G[19]) { G[2] = word(rt, G[7]); G[3] = word(rt, G[6] + 0x10u); G[21] = G[2] < G[3] ? 1u : 0u; } G[4] = 0x18u; G[5] = 4u; call_here(rt, ctx, 0x08A5BC20u); G[16] = G[2]; G[2] += 0x10u; G[5] = G[17] + 4u; G[4] = G[16] + 0x14u; if (G[2] != 0u) { G[2] = word(rt, G[17]); put(rt, G[16] + 0x10u, G[2]); call_here(rt, ctx, 0x08B88F44u); } G[4] = G[21]; G[6] = G[20]; G[7] = G[19]; G[5] = G[16]; call_here(rt, ctx, 0x08B5F2B8u); G[3] = word(rt, G[18] + 0x14u); G[2] = G[16]; G[3] += 1u; put(rt, G[18] + 0x14u, G[3]); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_08C1ED4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[19] = G[4]; G[4] = 0x18u; G[20] = G[7]; G[18] = G[6]; G[17] = G[19] + 4u; G[21] = 1u; if (G[5] == 0u && G[6] != G[17]) { G[2] = word(rt, G[7]); G[3] = word(rt, G[6] + 0x10u); G[21] = static_cast<std::int32_t>(G[2]) < static_cast<std::int32_t>(G[3]) ? 1u : 0u; } G[5] = 4u; call_here(rt, ctx, 0x08A5BC20u); G[8] = G[2] + 0x10u; G[16] = G[2]; G[4] = G[21]; G[6] = G[18]; G[7] = G[17]; G[5] = G[2]; if (G[8] != 0u) { G[3] = word(rt, G[20] + 4u); G[2] = word(rt, G[20]); put(rt, G[16] + 0x10u, G[2]); put(rt, G[8] + 4u, G[3]); } call_here(rt, ctx, 0x08B5F2B8u); G[3] = word(rt, G[19] + 0x14u); G[2] = G[16]; G[3] += 1u; put(rt, G[19] + 0x14u, G[3]); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_08C215DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[4] = G[5]; G[18] = frame.at(4u); G[17] = G[5]; call_here(rt, ctx, 0x08A6158Cu); G[4] = 0x08CB0284u; G[16] = word(rt, G[2]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x30u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = G[17]; G[5] = 0u; if (G[2] != 0u) { G[5] = word(rt, G[19] + 8u); call_here(rt, ctx, 0x08A61DD4u); G[4] = G[18]; G[5] = 1u; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, 0x08A61584u); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A61584u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08C216A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[4] = G[5]; G[18] = frame.at(4u); G[17] = G[5]; call_here(rt, ctx, 0x08A6158Cu); G[4] = 0x08CB0284u; G[16] = word(rt, G[2]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x30u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = G[17]; G[5] = 1u; if (G[2] == 0u) { G[5] = word(rt, G[19] + 8u); call_here(rt, ctx, 0x08A61DD4u); G[4] = G[18]; G[5] = 0u; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, 0x08A61584u); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A61584u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08C3483C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x30u); G[21] = G[5]; G[18] = word(rt, G[4] + 8u); G[20] = G[4] + 4u; if (G[18] != 0u) { G[19] = word(rt, G[5] + 4u); do { G[2] = word(rt, G[18] + 0x14u); G[3] = G[2] < G[19] ? 1u : 0u; G[2] = G[19] < G[2] ? 1u : 0u; bool left; if (G[2] != 0u) left = true; else if (G[3] != 0u) left = false; else { G[4] = word(rt, G[21]); G[16] = word(rt, G[4] - 0xCu); put(rt, frame.at(0u), G[16]); G[2] = word(rt, G[18] + 0x10u); G[17] = word(rt, G[2] - 0xCu); G[2] = frame.at(4u); G[3] = G[17] < G[16] ? 1u : 0u; put(rt, frame.at(4u), G[17]); if (G[3] == 0u) G[2] = frame.at(0u); G[16] -= G[17]; G[6] = word(rt, G[2]); G[5] = word(rt, G[18] + 0x10u); call_here(rt, ctx, 0x08B36170u); if (G[2] != 0u) G[16] = G[2]; left = static_cast<std::int32_t>(G[16]) < 0; } if (left) { G[2] = word(rt, G[18] + 8u); G[20] = G[18]; } else G[2] = word(rt, G[18] + 0xCu); G[18] = G[2]; } while (G[2] != 0u); } G[2] = G[20]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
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
