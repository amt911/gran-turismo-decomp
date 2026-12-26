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
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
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
void func_089DD580(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { bind_by_mode(rt, ctx, 0x089DCADCu, 0x089DCE68u); }
// 0x08BF8858: calls the method at this+0x14 of the object a1 (this+0x18 holds the this-adjustment; bit 0 says the slot is a vtable offset), takes the object it returns, makes a temporary from a2 with 0x08BF7C08, calls the member at +0x24/+0x28 of this on that object with the temporary, and releases it.
void func_08BF8858(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[6]; G[17] = G[4]; G[7] = word(rt, G[4] + 0x18u); G[5] = word(rt, G[5]); G[6] = word(rt, G[17] + 0x14u); G[4] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[7]) >> 1); G[3] = G[7] & 1u; G[2] = G[6]; if (G[3] != 0u) G[2] = word(rt, word(rt, G[4]) + G[6]); call_here(rt, ctx, G[2]); G[4] = G[2]; G[2] = word(rt, G[17] + 0x28u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[16] = G[4] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[17] + 0x24u); G[2] = word(rt, G[16]) + G[3]; G[17] = word(rt, G[2]); } else { G[17] = word(rt, G[17] + 0x24u); G[16] = G[3] + G[4]; } G[5] = G[18]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08BF7C08u); G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, G[17]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08C5F8A8 and 0x08C5F9A8 (identical code): stores the flag (a2 != 0) at self+4 and the word 0x08CDB7C0 at self, keeps the result of 0x08B5C230 at self+8, then stores 0x08CDBA98 at self and asks 0x08B35FD8 whether the value a1 is of the string 0x08CB57E4. When it is not, it asks the same with 0x08CB57E8; when both answer yes it calls 0x08B61BC8 on self+8 and 0x08B61B90 (a1 = value, a2 = 0) on it.
void func_08C5F8A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = 0x08CE0000u; G[6] = G[6] != 0u ? 1u : 0u; G[2] = 0x08CDB7C0u; G[17] = G[5]; G[16] = G[4]; put(rt, G[4] + 4u, G[6]); put(rt, G[4], G[2]); call_here(rt, ctx, 0x08B5C230u); put(rt, G[16] + 8u, G[2]); G[2] = 0x08CDBA98u; G[5] = 0x08CB57E4u; G[4] = G[17]; put(rt, G[16], G[2]); call_here(rt, ctx, 0x08B35FD8u); G[5] = 0x08CB0000u; if (G[2] != 0u) { G[5] = 0x08CB57E8u; G[4] = G[17]; call_here(rt, ctx, 0x08B35FD8u); if (G[2] != 0u) { G[18] = G[16] + 8u; G[4] = G[18]; call_here(rt, ctx, 0x08B61BC8u); G[4] = G[18]; G[5] = G[17]; G[6] = 0u; call_here(rt, ctx, 0x08B61B90u); } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_088402C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_slot_value(rt, ctx, 0x08C9BD48u, 0x0892C8A4u); }
void func_088406B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_slot_value(rt, ctx, 0x08C9BD48u, 0x0892C8DCu); }
void func_08A4B638(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { convert_slot_value(rt, ctx, 0x08CAED38u, 0x08B0F1F4u); }
void func_089DE5C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { bind_by_mode(rt, ctx, 0x089DDEA4u, 0x089DE324u); }
// 0x08C1370C: the same member-pointer chain as 0x08BF8858, with the temporary built by 0x08C0C3C4 and released by 0x089F9B74.
void func_08C1370C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[6]; G[17] = G[4]; G[7] = word(rt, G[4] + 0x18u); G[5] = word(rt, G[5]); G[6] = word(rt, G[17] + 0x14u); G[4] = G[5] + static_cast<std::uint32_t>(static_cast<std::int32_t>(G[7]) >> 1); G[3] = G[7] & 1u; G[2] = G[6]; if (G[3] != 0u) G[2] = word(rt, word(rt, G[4]) + G[6]); call_here(rt, ctx, G[2]); G[4] = G[2]; G[2] = word(rt, G[17] + 0x28u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[16] = G[4] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[17] + 0x24u); G[2] = word(rt, G[16]) + G[3]; G[17] = word(rt, G[2]); } else { G[17] = word(rt, G[17] + 0x24u); G[16] = G[3] + G[4]; } G[5] = G[18]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08C0C3C4u); G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, G[17]); G[4] = frame.at(0u); call_here(rt, ctx, 0x089F9B74u); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08C5F9A8: the same code as 0x08C5F8A8 (see there).
void func_08C5F9A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = 0x08CE0000u; G[6] = G[6] != 0u ? 1u : 0u; G[2] = 0x08CDB7C0u; G[17] = G[5]; G[16] = G[4]; put(rt, G[4] + 4u, G[6]); put(rt, G[4], G[2]); call_here(rt, ctx, 0x08B5C230u); put(rt, G[16] + 8u, G[2]); G[2] = 0x08CDBA98u; G[5] = 0x08CB57E4u; G[4] = G[17]; put(rt, G[16], G[2]); call_here(rt, ctx, 0x08B35FD8u); G[5] = 0x08CB0000u; if (G[2] != 0u) { G[5] = 0x08CB57E8u; G[4] = G[17]; call_here(rt, ctx, 0x08B35FD8u); if (G[2] != 0u) { G[18] = G[16] + 8u; G[4] = G[18]; call_here(rt, ctx, 0x08B61BC8u); G[4] = G[18]; G[5] = G[17]; G[6] = 0u; call_here(rt, ctx, 0x08B61B90u); } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x088EBAC8: the object at self + 0x538 gets 0x08B08754 and its method +0xD4 (a1 = 0x088EE14C). When self's byte +0x521 is set,
// self's method +0x10 runs on self, the object is released through 0x08B08544, 0x08B0859C and 0x08B085F4 (a1 = a2 = 0) and its
// method +0xF8 (a1 = a2 = 0), then the words at +0x578 / +0x57C / +0x580 become -1 and the byte at +0x588 is cleared. Always: the
// object's method +0xD8 is tail-called with the object in a0.
void func_088EBAC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[5] = 0x088EE14Cu; G[16] = G[4]; G[4] = word(rt, G[4] + 0x538u); call_here(rt, ctx, 0x08B08754u); G[4] = word(rt, G[16] + 0x538u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xD4u); call_here(rt, ctx, G[2]); G[2] = load8(G[16] + 0x521u); G[4] = G[16]; if (G[2] != 0u) { G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 0x10u); call_here(rt, ctx, G[3]); G[4] = word(rt, G[16] + 0x538u); G[5] = 0u; G[6] = 0u; call_here(rt, ctx, 0x08B08544u); G[4] = word(rt, G[16] + 0x538u); G[5] = 0u; G[6] = 0u; call_here(rt, ctx, 0x08B0859Cu); G[4] = word(rt, G[16] + 0x538u); G[5] = 0u; G[6] = 0u; call_here(rt, ctx, 0x08B085F4u); G[4] = word(rt, G[16] + 0x538u); G[5] = 0u; G[2] = word(rt, G[4]); G[3] = word(rt, G[2] + 0xF8u); G[6] = 0u; call_here(rt, ctx, G[3]); G[2] = 0xFFFFFFFFu; put(rt, G[16] + 0x580u, G[2]); put(rt, G[16] + 0x578u, G[2]); put(rt, G[16] + 0x57Cu, G[2]); store8(G[16] + 0x588u, 0u); } G[4] = word(rt, G[16] + 0x538u); G[2] = word(rt, G[4]); G[25] = word(rt, G[2] + 0xD8u); } G[16] = s0; jump(ctx, G[25]); }
// 0x08908F70: the entry with the smallest value among the entries of the list at word(a0 + 0x24) (count = halfword at a0 + 4, 0x10 bytes
// each). Each entry is measured by 0x08908DD0 (a0 = entry, a1 = the argument); the first strictly smaller value wins, starting from FLT_MAX.
// Returns the winning entry in v0 (0 when the list is empty) and the bit pattern of the smallest value in v1 (also stored at sp + 4).
void func_08908F70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s6 = G[22]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x40u); G[22] = 0u; G[19] = G[5]; G[1] = 0x7F7FFFFFu; ctx.fpr[20] = std::bit_cast<float>(G[1]); G[2] = load16(G[4] + 4u); G[17] = G[4]; if (static_cast<std::int32_t>(G[2]) > 0) { G[18] = 0u; G[3] = word(rt, G[17] + 0x24u); for (;;) { G[2] = G[18] << 4; G[5] = G[19]; G[16] = G[3] + G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08908DD0u); G[18] += 1u; if (ctx.fpr[0] < ctx.fpr[20]) { ctx.fpr[20] = ctx.fpr[0]; G[22] = G[16]; } G[2] = load16(G[17] + 4u); G[2] = static_cast<std::int32_t>(G[18]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; if (G[2] == 0u) break; G[3] = word(rt, G[17] + 0x24u); } } put_float(rt, frame.at(4u), ctx.fpr[20]); G[2] = G[22]; G[3] = word(rt, frame.at(4u)); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[22] = s6; ctx.fpr[20] = f20; }
// 0x08938BEC: a0 = self. Calls 0x08938DC8 on a 0x40-byte buffer at sp + 0x40, copies its three 16-byte entries to sp + 0 and its
// last entry's words 0-2 to sp + 0x30 (word 3 is not copied), then stores the words at sp + 0x20 and sp + 0x10 into self + 4 and
// self + 8. When the word at the pointer in sp + 0x20 is the tag 0x42445447, runs 0x08938AA4 (a1 = that pointer, a2 = sp + 0x30,
// a3 = -1), then 0x0893A31C on self + 0x28 with a1 = the callee's word at the object's +0xC and a2 = 3, and returns word(self + 8).
// Otherwise returns -1. v1 is the word of the tag pointer unless the last call left its own.
void func_08938BEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x90u); G[16] = frame.at(0x40u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08938DC8u); G[6] = frame.at(0u); G[7] = frame.at(0x70u); do { G[2] = word(rt, G[16]); G[3] = word(rt, G[16] + 4u); G[4] = word(rt, G[16] + 8u); G[5] = word(rt, G[16] + 0xCu); put(rt, G[6], G[2]); G[16] += 0x10u; G[6] += 0x10u; put(rt, G[6] - 0xCu, G[3]); put(rt, G[6] - 8u, G[4]); put(rt, G[6] - 4u, G[5]); } while (G[16] != G[7]); G[2] = word(rt, G[16] + 8u); G[3] = word(rt, G[16]); G[4] = word(rt, G[16] + 4u); put(rt, G[6] + 8u, G[2]); put(rt, G[6], G[3]); put(rt, G[6] + 4u, G[4]); G[5] = word(rt, frame.at(0x20u)); G[2] = word(rt, frame.at(0x10u)); put(rt, G[17] + 4u, G[5]); put(rt, G[17] + 8u, G[2]); G[2] = 0x42445447u; G[3] = word(rt, G[5]); G[7] = 0xFFFFFFFFu; if (G[3] == G[2]) { G[4] = G[17]; call_here(rt, ctx, 0x08938AA4u); G[2] = word(rt, G[17] + 4u); G[4] = G[17] + 0x28u; G[6] = 3u; G[5] = word(rt, G[2] + 0xCu); call_here(rt, ctx, 0x0893A31Cu); G[7] = word(rt, G[17] + 8u); } G[2] = G[7]; } G[16] = s0; G[17] = s1; }
// 0x08978C74: resets the object a0 (vtable 0x08CBB740) and its members: when self + 0x19C is set, 0x08A5B9EC runs on the four slots
// self + 0x1A8, 0x1A4, 0x1A0 and 0x19C; 0x08BEDDC4 on self + 0x18C and self + 0x184; when the pointer at self + 0x74 is set, 0x08A5BC54
// runs on it with a1 = (word(self + 0x84) - pointer) & ~3 and a2 = 4; then 0x08B28BE0 on self + 0x48, 0x08B28DC4 on self + 0x20,
// 0x08BEDD64 on self + 0x18 and 0x08A780B0 on self. Tail-calls 0x08A5BC54 on self with a1 = 0x210 and a2 = 4.
void func_08978C74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { G[2] = 0x08CBB740u; GuestFrame frame(ctx, 0x10u); G[3] = G[4] + 0x19Cu; G[17] = G[4]; put(rt, G[4], G[2]); if (G[3] != 0u) { G[16] = G[4] + 0x1ACu; G[18] = 4u; if (G[3] != G[16]) { G[16] -= 4u; do { G[18] -= 1u; G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[16] -= 4u; } while (G[18] != 0u); } } G[4] = G[17] + 0x18Cu; call_here(rt, ctx, 0x08BEDDC4u); G[4] = G[17] + 0x184u; call_here(rt, ctx, 0x08BEDDC4u); G[2] = word(rt, G[17] + 0x74u); G[3] = G[17] + 0x74u; if (G[2] != 0u) { G[5] = word(rt, G[3] + 0x10u); G[4] = G[2]; G[6] = 4u; G[5] = (G[5] - G[2]) & 0xFFFFFFFCu; call_here(rt, ctx, 0x08A5BC54u); } G[4] = G[17] + 0x48u; call_here(rt, ctx, 0x08B28BE0u); G[4] = G[17] + 0x20u; call_here(rt, ctx, 0x08B28DC4u); G[4] = G[17] + 0x18u; call_here(rt, ctx, 0x08BEDD64u); G[4] = G[17]; call_here(rt, ctx, 0x08A780B0u); G[4] = G[17]; G[5] = 0x210u; G[6] = 4u; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08A5BC54u); }
// 0x089C677C: 0x08B344E0 runs on 0x08CF4E98 first. Then the list from word(a0 + 0x54) is walked up to the end at a0 + 0x4C: for each
// node, 0x089F0B0C runs on word(node + 0x14) with a1 = word(a1) (a null item reports 0x08CA638C through 0x08A5BB7C first); a non-zero
// result ends the walk with 1; otherwise the next node comes from 0x08B5F100 (a0 = node) and reaching the end gives 0. Last, 0x08B3457C
// runs on 0x08CF4E98. Returns the walk's result in v0.
void func_089C677C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[21] = 0x08CF0000u; G[16] = G[4]; G[4] = 0x08CF4E98u; G[19] = G[5]; G[18] = G[16] + 0x4Cu; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[16] + 0x54u); G[16] = G[4]; if (G[4] == G[18]) G[16] = 0u; else { G[20] = 0x08CA0000u; for (;;) { G[17] = word(rt, G[4] + 0x14u); G[4] = 0x08CA638Cu; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = word(rt, G[19]); G[4] = G[17]; call_here(rt, ctx, 0x089F0B0Cu); G[4] = G[16]; if (G[2] != 0u) { G[16] = 1u; break; } call_here(rt, ctx, 0x08B5F100u); G[16] = G[2]; G[4] = G[2]; if (G[18] == G[2]) { G[16] = 0u; break; } } } G[4] = 0x08CF4E98u; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_089E1334(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { write_float_pair(rt, ctx, 0u, 3u); }
void func_089E13FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { write_float_pair(rt, ctx, 1u, 2u); }
// 0x089EF980: sets self's vtable to 0x08CBF080 and the word at +0x38 to 0x08CBF2BC, releases the slots at +0x244 and +0x240 (0x08A5B9EC),
// then releases the two strings held at +0x23C and +0x238: each one that is not the shared empty text is decremented through 0x08B60804
// (a1 = -1), and when the count drops to zero or below 0x08B8542C frees it (a0 = its representation, a1 = sp + 1 or sp + 0). Finally
// 0x089E2430 runs on self.
void func_089EF980(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { G[2] = 0x08CBF080u; GuestFrame frame(ctx, 0x20u); G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CBF2BCu; put(rt, G[16] + 0x38u, G[2]); G[4] += 0x244u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x240u; call_here(rt, ctx, 0x08A5B9ECu); G[18] = 0x08D74FD0u; G[2] = word(rt, G[16] + 0x23Cu); G[5] = 0xFFFFFFFFu; G[17] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[17] != G[18]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(1u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = word(rt, G[16] + 0x238u); G[5] = 0xFFFFFFFFu; G[17] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[17] != G[18]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x089E2430u); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08A8DFC8: a0 = self. The count at self + 0x48 drops by one entry; the object at word(self + 0x50) is released through 0x08C2BA70
// (a1 = its word + 8) and 0x08B64654 when it is set; then self + 0x50 takes the last entry (0 when the list is empty). When the entry's
// byte +0x20 was set and the list was not empty, 0x08A8BFE8 runs on self and 0x08A67DE4 on the object at self + 0x60's +8, and the
// function tail-calls 0x08A8C628; otherwise it tail-calls 0x08A8C688.
void func_08A8DFC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; std::uint32_t tail = 0x08A8C688u; { GuestFrame frame(ctx, 0x20u); G[18] = G[4] + 0x44u; G[17] = G[4]; G[3] = word(rt, G[18] + 4u); G[2] = word(rt, G[4] + 0x50u); G[3] -= 4u; G[19] = load8(G[2] + 0x20u); put(rt, G[18] + 4u, G[3]); G[16] = word(rt, G[4] + 0x50u); G[4] = G[16]; if (G[16] != 0u) { G[5] = word(rt, G[16] + 8u); call_here(rt, ctx, 0x08C2BA70u); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); G[3] = word(rt, G[18] + 4u); } G[2] = word(rt, G[17] + 0x44u); G[4] = G[17]; if (G[2] == G[3]) put(rt, G[17] + 0x50u, 0u); else { G[2] = word(rt, G[3] - 4u); put(rt, G[17] + 0x50u, G[2]); if (G[19] != 0u) { G[2] = word(rt, G[17] + 0x60u); G[16] = word(rt, G[2] + 8u); call_here(rt, ctx, 0x08A8BFE8u); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08A67DE4u); G[5] = G[2]; G[4] = G[17]; tail = 0x08A8C628u; } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, tail); }
// 0x08A98B54: sets the object's vtable to 0x08CB7108 and its list (self + 0x14, + 0x18, + 0x1C) to a block of index * 4 bytes from
// 0x08A5BC20. The block is filled through 0x08A76AA0 and 0x08B85AF4 (the frame's string at sp + 4), the list's end is set to
// the block's end, and the used size (the block size plus the word at self + 0x14) goes to self + 0x18. Clears the flag at self + 0x20.
// 0x08AA2F1C: reads the object at *a1 (a null one reports the text 0x08CB2B50 through 0x08A5BB7C). Asks it for a value through its
// vtable +0xC into the slot at sp + 4, converts that into the slot at sp + 8 (0x08A6D2D4), appends it to the list at self (0x08A76ABC),
// releases the slot (0x08A5B9EC) and drops the string held in the slot at sp + 4. Returns self.
void func_08AA2F1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[4] = 0x08CB2B50u; G[18] = frame.at(4u); G[16] = word(rt, G[5]); G[17] = frame.at(8u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0xCu); G[4] = G[18]; call_here(rt, ctx, G[2]); G[5] = G[18]; G[4] = G[17]; call_here(rt, ctx, 0x08A6D2D4u); G[5] = G[17]; G[4] = G[19]; call_here(rt, ctx, 0x08A76ABCu); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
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
void func_08B2EBE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x60u); G[19] = frame.at(4u); G[18] = 0x08D70000u; G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x08C7A9E8u); G[3] = 0x08D70000u; G[5] = word(rt, 0x08D690F0u); G[4] = G[19]; if (G[2] == G[5]) { G[4] = G[17]; if (G[16] != 0u) call_here(rt, ctx, G[16]); } else { call_here(rt, ctx, 0x08B28D34u); G[4] = 0x08D690C4u; put(rt, frame.at(0x30u), G[16]); put(rt, frame.at(0x34u), G[17]); call_here(rt, ctx, 0x08B34888u); G[2] = 0x08D70000u; G[3] = word(rt, 0x08D690C0u); G[4] = 0x08D690C4u; put(rt, 0x08D690C0u, frame.at(0u)); put(rt, frame.at(0u), G[3]); call_here(rt, ctx, 0x08B34B24u); G[4] = 0x08D690C4u; call_here(rt, ctx, 0x08B34888u); G[4] = 0x08D690C4u; call_here(rt, ctx, 0x08B34C1Cu); G[4] = 0x08D690C4u; call_here(rt, ctx, 0x08B34B24u); G[4] = G[19]; call_here(rt, ctx, 0x08B28C44u); G[4] = G[19]; call_here(rt, ctx, 0x08B28BE0u); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08B617E4: sums two counts. When a2 is non-zero, 0x08B61664 (self) gives a pointer, and 0x08B61484 (pointer, a1, a2) counts from it;
// when that count is not a2 it is the result. Otherwise (and after a count equal to a2) the same pair runs again with self, a3 and
// t0, and the two counts are added. Returns the sum (v0).
void func_08B617E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[21] = G[8]; G[20] = G[7]; G[19] = G[4]; G[18] = G[5]; G[17] = 0u; G[16] = G[6]; bool second = true; if (G[6] != 0u) { call_here(rt, ctx, 0x08B61664u); G[4] = G[2]; G[5] = G[18]; G[6] = G[16]; call_here(rt, ctx, 0x08B61484u); G[17] = G[2]; second = G[16] == G[2]; } if (second) { G[4] = G[19]; call_here(rt, ctx, 0x08B61664u); G[4] = G[2]; G[5] = G[20]; G[6] = G[21]; call_here(rt, ctx, 0x08B61484u); G[17] += G[2]; } G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
void func_08B77654(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08B80000u; G[3] = 0x08B79E68u; if (G[3] != 0u) { call_here(rt, ctx, 0x08B79E68u); G[16] = G[2]; call_here(rt, ctx, 0x08B796C4u); G[6] = 0x08C90000u; G[3] = 0x08C90000u; G[5] = 0x08C96B94u; G[4] = 0x08C96B9Cu; if (G[16] != G[2]) { call_here(rt, ctx, 0x08C7A960u); G[4] = G[17]; call_here(rt, ctx, 0x08C7AAA8u); } G[4] = G[16]; call_here(rt, ctx, 0x08B7AE14u); G[4] = G[16]; call_here(rt, ctx, 0x08B7A0A8u); G[16] = G[2]; call_here(rt, ctx, 0x08C7A8E0u); G[5] = 0u; G[6] = 0u; G[7] = frame.at(0u); G[8] = 0u; G[4] = G[16]; if (G[2] != G[16]) { call_here(rt, ctx, 0x08C7A8D0u); G[4] = G[16]; call_here(rt, ctx, 0x08C7A8C8u); G[4] = G[17]; call_here(rt, ctx, 0x08C7AAA8u); } } G[4] = 1u; G[5] = 0u; G[6] = 0u; G[7] = 0u; G[8] = 0u; call_here(rt, ctx, 0x08C7A908u); } G[16] = s0; G[17] = s1; }
// 0x08C215DC: looks up the entry for key a1 (0x08A6158C), calls its virtual +0x30 method on it (or on the text 0x08CB0284 through
// 0x08A5BB7C when there is none). A nonzero result takes the entry: 0x08A61DD4 (key, word(self + 8)), 0x08A85B1C (slot, flag 1),
// 0x08A61584 (key, slot), 0x08A5B9EC (slot). A zero result releases the frame slot instead: 0x08A85B1C (flag 0), 0x08A61584, 0x08A5B9EC.
void func_08C215DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[4] = G[5]; G[18] = frame.at(4u); G[17] = G[5]; call_here(rt, ctx, 0x08A6158Cu); G[4] = 0x08CB0284u; G[16] = word(rt, G[2]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x30u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = G[17]; G[5] = 0u; if (G[2] != 0u) { G[5] = word(rt, G[19] + 8u); call_here(rt, ctx, 0x08A61DD4u); G[4] = G[18]; G[5] = 1u; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, 0x08A61584u); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A61584u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08C216A4: as 0x08C215DC with the branch inverted: a zero result takes the entry (0x08A61DD4, 0x08A85B1C flag 0, 0x08A61584,
// 0x08A5B9EC on the slot); a nonzero one releases the frame slot (0x08A85B1C flag 1, 0x08A61584, 0x08A5B9EC).
void func_08C216A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[4] = G[5]; G[18] = frame.at(4u); G[17] = G[5]; call_here(rt, ctx, 0x08A6158Cu); G[4] = 0x08CB0284u; G[16] = word(rt, G[2]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x30u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = G[17]; G[5] = 1u; if (G[2] == 0u) { G[5] = word(rt, G[19] + 8u); call_here(rt, ctx, 0x08A61DD4u); G[4] = G[18]; G[5] = 0u; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, 0x08A61584u); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[4] = frame.at(0u); call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A61584u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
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
HOT215(0x089DD580u, func_089DD580, Word);
// HOT215(0x08BF8858u, func_08BF8858, Word);  // no comparable synthetic case yet
// HOT215(0x08C5F8A8u, func_08C5F8A8, Word);  // no comparable synthetic case yet
HOT215(0x088402C8u, func_088402C8, Word);
HOT215(0x088406B8u, func_088406B8, Word);
HOT215(0x08A4B638u, func_08A4B638, Word);
HOT215(0x089DE5C0u, func_089DE5C0, Word);
// HOT215(0x08C1370Cu, func_08C1370C, Word);  // no comparable synthetic case yet
// HOT215(0x08C5F9A8u, func_08C5F9A8, Word);  // no comparable synthetic case yet
// HOT215(0x088EBAC8u, func_088EBAC8, Word);  // no comparable synthetic case yet
// HOT215(0x08908F70u, func_08908F70, DoubleWord);  // no comparable synthetic case yet
// HOT215(0x08938BECu, func_08938BEC, Word);  // no comparable synthetic case yet
// HOT215(0x08978C74u, func_08978C74, Word);  // no comparable synthetic case yet
// HOT215(0x089C677Cu, func_089C677C, Word);  // no comparable synthetic case yet
HOT215(0x089E1334u, func_089E1334, Word);
HOT215(0x089E13FCu, func_089E13FC, Word);
// HOT215(0x089EF980u, func_089EF980, Word);  // no comparable synthetic case yet
// HOT215(0x08A8DFC8u, func_08A8DFC8, Word);  // no comparable synthetic case yet
// HOT215(0x08AA2F1Cu, func_08AA2F1C, Word);  // no comparable synthetic case yet
HOT215(0x08B11080u, func_08B11080, DoubleWord);
// HOT215(0x08B126BCu, func_08B126BC, DoubleWord);  // no comparable synthetic case yet
// HOT215(0x08B2EBE4u, func_08B2EBE4, Word);  // no comparable synthetic case yet
// HOT215(0x08B617E4u, func_08B617E4, Word);  // no comparable synthetic case yet
// HOT215(0x08B77654u, func_08B77654, Word);  // no comparable synthetic case yet
// HOT215(0x08C215DCu, func_08C215DC, Word);  // no comparable synthetic case yet
// HOT215(0x08C216A4u, func_08C216A4, Word);  // no comparable synthetic case yet
// HOT215(0x08C38048u, func_08C38048, Word);  // no comparable synthetic case yet
// HOT215(0x08C3E628u, func_08C3E628, Word);  // no comparable synthetic case yet
// HOT215(0x08C65E3Cu, func_08C65E3C, DoubleWord);  // no comparable synthetic case yet
