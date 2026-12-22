// Hot batch 201: thirty-six-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_201 {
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
// `count == 1`: `first(frame +0, a1)` fills a scratch slot with a handle; the object at *a3 (0x08A5BB7C reports a null one, as it
// does for the handle) answers its virtual `slot`, and `receive(handle, answer)` takes it; the scratch is released (0x08A5B9EC).
void answer_into_handle(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 first, u32 handle_class, u32 object_class, u32 slot,
                        u32 receive) {
    const u32 key = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 list = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[2] = 1u;
    ctx.gpr[4] = frame.at(0u);
    if (count != 1u) return;
    call(rt, ctx, first, {frame.at(0u), key});
    const u32 handle = word(rt, frame.at(0u));
    ctx.gpr[4] = handle_class;
    if (handle == 0u) call(rt, ctx, 0x08A5BB7Cu, {handle_class});
    const u32 object = word(rt, list);
    ctx.gpr[4] = object_class;
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {object_class});
    const u32 answer = call_indirect(rt, ctx, word(rt, word(rt, object) + slot), {object});
    ctx.gpr[5] = answer;
    ctx.gpr[4] = handle;
    call(rt, ctx, receive, {handle, answer});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
// `count == 1`: `first(frame +4, a1)` fills a second scratch with a handle; 0x08A71E70(frame +0, a3) builds a string, which is
// copied into the handle's member at +0x14 (0x08A5BAD8) unless it is that member itself, and both scratches are released.
void string_into_handle(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 first, u32 klass) {
    const u32 key = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 list = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[2] = 1u;
    ctx.gpr[4] = frame.at(4u);
    if (count != 1u) return;
    call(rt, ctx, first, {frame.at(4u), key});
    const u32 handle = word(rt, frame.at(4u));
    ctx.gpr[4] = klass;
    if (handle == 0u) call(rt, ctx, 0x08A5BB7Cu, {klass});
    call(rt, ctx, 0x08A71E70u, {frame.at(0u), list});
    const u32 member = handle + 0x14u;
    ctx.gpr[2] = member;
    ctx.gpr[4] = member;
    if (member != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {member, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
}
// Module registration entry: phase a0 = 1 and a1 = 0xFFFF registers the module (0x08A92114 with its table), then tail calls
// `finish_when_registered` with `object2`; phase 0 and a1 = 0xFFFF tail calls the other finish.
void register_module(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 object, u32 klass, u32 size, u32 first, u32 second,
                     u32 third, u32 object2, u32 finish) {
    const u32 phase = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 1u;
        ctx.gpr[3] = argument;
        if (phase == 1u) {
            ctx.gpr[2] = 0xFFFFu;
            if (argument == 0xFFFFu) {
                call(rt, ctx, 0x08A92114u, {object, klass, size, first, second, third});
                ctx.gpr[4] = object2;
                target = finish;
            }
        } else if (phase == 0u) {
            ctx.gpr[2] = 0xFFFFu;
            ctx.gpr[4] = object2;
            if (argument == 0xFFFFu) target = 0x08B28DC4u;
        }
    }
    if (target != 0u) tail_call(ctx, target, {object2});
}
void drop_buffer_reference(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 buffer, u32 frame_slot) {
    const u32 body = buffer - 0xCu;
    ctx.gpr[2] = 0x08D74FD0u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = buffer - 4u;
    if (body == 0x08D74FD0u) return;
    const u32 references = call(rt, ctx, 0x08B60804u, {buffer - 4u, 0xFFFFFFFFu});
    ctx.gpr[4] = body;
    ctx.gpr[5] = frame_slot;
    if (static_cast<s32>(references) <= 0) call(rt, ctx, 0x08B8542Cu, {body, frame_slot});
}
// A destructor: vtable 0x08CD55E8, drop one reference of the counted buffer at +0x18, destroy the member at +0x10 (0x08A69D68), release the
// object at +0xC (0x08A5B930) when set, then 0x08A5BB5C(self).
void destroy_with_buffer(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[3] = 0x08CD55E8u;
    const u32 buffer = word(rt, self + 0x18u);
    put(rt, self, 0x08CD55E8u);
    drop_buffer_reference(rt, ctx, buffer, frame.at(0u));
    ctx.gpr[4] = self + 0x10u;
    call(rt, ctx, 0x08A69D68u, {self + 0x10u});
    const u32 owned = word(rt, self + 0xCu);
    ctx.gpr[4] = owned;
    if (owned != 0u) call(rt, ctx, 0x08A5B930u, {owned});
    ctx.gpr[4] = self;
    call(rt, ctx, 0x08A5BB5Cu, {self});
}
// a1 = destination string: the 64-bit value at +0x18 / +0x1C of self is or-ed with the pair the virtual at +0x50 of the object at *a3
// returns (v0 / v1; 0x08A5BB7C reports a null object), `build(frame, a1, low, high)` writes the string into a scratch, which is copied
// into a1 (0x08A5BAD8) unless it is a1 itself, then released.
void or_pair_into_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 klass, u32 build) {
    const u32 self = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    const u32 list = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const u32 object = word(rt, list);
    const u32 low = word(rt, self + 0x18u);
    const u32 high = word(rt, self + 0x1Cu);
    ctx.gpr[4] = klass;
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {klass});
    ctx.gpr[3] = word(rt, object);  // v1 = the vtable at the jalr: the high word of a slot that leaves v1 alone
    const u32 answer_low = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x50u), {object});
    const u32 answer_high = ctx.gpr[3];
    ctx.gpr[6] = low | answer_low;
    ctx.gpr[7] = high | answer_high;
    call(rt, ctx, build, {frame.at(0u), destination, low | answer_low, high | answer_high});
    ctx.gpr[4] = destination;
    if (destination != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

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
// `a0 == 1 && a1 == 0xFFFF` registers the module (0x08A92114 with its table) and tail calls 0x0897D534 with the second argument set;
// a0 == 1 alone answers 0xFFFF, any other phase 1 (v1 keeps a1).
void register_module_once(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 object, u32 klass, u32 size, u32 first,
                          u32 second, u32 third, u32 object2, u32 table_a, u32 table_b) {
    const u32 phase = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    bool jump_on = false;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[2] = 1u;
        ctx.gpr[3] = argument;
        if (phase == 1u) {
            ctx.gpr[2] = 0xFFFFu;
            if (argument == 0xFFFFu) {  // bne v1, v0 with v0 = 0xFFFF (0x0898DB00 / 0x089BE9BC)
                call_args(rt, ctx, 0x08A92114u, {object, klass, size, first, second, third});
                jump_on = true;
            }
        }
    }
    if (jump_on) {
        tail_call(ctx, 0x0897D534u, {object2, klass, table_a, table_b});
    }
}
// `count == 1`: `first(frame +0, a1)` fills a scratch slot with a handle; the object at *a3 (0x08A5BB7C reports a null one, as it
// does for the handle) answers its virtual `slot` as a float, `receive(handle)` takes it in f12; the scratch is released (0x08A5B9EC).
void float_answer_into_handle(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 handle_class, u32 receive) {
    const u32 key = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 list = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[2] = 1u;
    ctx.gpr[4] = frame.at(0u);
    if (count != 1u) return;
    call_args(rt, ctx, 0x0897DB50u, {frame.at(0u), key});
    const u32 handle = word(rt, frame.at(0u));
    ctx.gpr[4] = handle_class;
    if (handle == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    const u32 object = word(rt, list);
    ctx.gpr[4] = 0x08CA3300u;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    call_virtual(rt, ctx, word(rt, word(rt, object) + 0x54u), {object});
    ctx.fpr[12] = ctx.fpr[0];
    call_args(rt, ctx, receive, {handle});
    call_args(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
// A scaled call: 0x08AEB808 / 0x08AEB82C bracket `make(scratch, a0, 1)`, a scratch array of the library's count (0x08D4069C) words
// is carved off the stack for it, and 0x08ADF794(scratch, result, a1) gets the scale in f12.
void scratch_vector_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 make) {
    const u32 object = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const float scale = ctx.fpr[12];
    GuestFrame frame(ctx, 0x30u);
    call_here(rt, ctx, 0x08AEB808u);
    const u32 scratch_bytes = (word(rt, 0x08D4069Cu) * 4u + 0xFu) & ~0xFu;
    GuestFrame scratch(ctx, scratch_bytes);
    const u32 result = call_args(rt, ctx, make, {scratch.at(0u), object, 1u});
    call_here(rt, ctx, 0x08AEB82Cu);
    ctx.fpr[12] = scale;
    call_args(rt, ctx, 0x08ADF794u, {scratch.at(0u), result, argument});
}
// A destructor: vtable `vtable`, and when the byte at +0x43 is set the objects at +8, +0x14, +0x1C and +0x24 are released
// (0x08B61FC0); then 0x08B5C280(self) and a tail call of 0x08B64654(self).
void destroy_members_then_free(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 owns = rt.memory().load8(self + 0x43u);
        put(rt, self, vtable);
        if (owns != 0u) {
            for (const u32 offset : {0x8u, 0x14u, 0x1Cu, 0x24u}) {
                const u32 member = word(rt, self + offset);
                ctx.gpr[4] = member;
                if (member != 0u) call_args(rt, ctx, 0x08B61FC0u, {member});
            }
        }
        call_args(rt, ctx, 0x08B5C280u, {self});
    }
    tail_call(ctx, 0x08B64654u, {self});
}
// `result = make(frame +0x10, a1, &{a2, a3}, a3)` builds sixteen words in a scratch which are copied to a0 (v0 = a0): three groups of
// four, then the last three words (the load order of the last group is +8, +0, +4).
void copy_built_block(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 make) {
    const u32 out = ctx.gpr[4];
    const u32 context = ctx.gpr[5];
    const u32 low = ctx.gpr[6];
    const u32 high = ctx.gpr[7];
    GuestFrame frame(ctx, 0x60u);
    put(rt, frame.at(0u), low);
    put(rt, frame.at(4u), high);
    call_args(rt, ctx, make, {frame.at(0x10u), context, frame.at(0u), high});
    u32 source = frame.at(0x10u);
    u32 target = out;
    while (source != frame.at(0x40u)) {
        const u32 w0 = word(rt, source);
        const u32 w1 = word(rt, source + 4u);
        const u32 w2 = word(rt, source + 8u);
        const u32 w3 = word(rt, source + 0xCu);
        put(rt, target, w0);
        put(rt, target + 4u, w1);
        put(rt, target + 8u, w2);
        put(rt, target + 0xCu, w3);
        source += 0x10u;
        target += 0x10u;
    }
    const u32 w2 = word(rt, source + 8u);
    const u32 w0 = word(rt, source);
    const u32 w1 = word(rt, source + 4u);
    put(rt, target + 8u, w2);
    ctx.gpr[2] = out;
    put(rt, target, w0);
    put(rt, target + 4u, w1);
}
// f12 and f13 are two angles: half of each goes through 0x08B498AC (a pair of results each, into frame +0/+4 and +8/+0xC); the four
// products first*third (negated), first*fourth, third*second and fourth*second are stored at a0 + the four offsets, in that order.
void half_angle_products(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 at_a, u32 at_b, u32 at_c, u32 at_d) {
    const u32 out = ctx.gpr[4];
    const float half = std::bit_cast<float>(0x3F000000u);
    const float second_angle = ctx.fpr[13];
    GuestFrame frame(ctx, 0x30u);
    ctx.fpr[12] = ctx.fpr[12] * half;
    ctx.gpr[5] = frame.at(4u);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08B498ACu);
    ctx.fpr[12] = second_angle * half;
    ctx.gpr[4] = frame.at(8u);
    ctx.gpr[5] = frame.at(0xCu);
    call_here(rt, ctx, 0x08B498ACu);
    const float first = float_at(rt, frame.at(0u));
    const float third = float_at(rt, frame.at(8u));
    const float fourth = float_at(rt, frame.at(0xCu));
    const float second = float_at(rt, frame.at(4u));
    const float product_a = -(first * third);
    const float product_b = first * fourth;
    const float product_c = third * second;
    const float product_d = fourth * second;
    put_float(rt, out + at_b, product_b);
    put_float(rt, out + at_d, product_d);
    put_float(rt, out + at_a, product_a);
    put_float(rt, out + at_c, product_c);
}
// 0x08843D64, 0x08851390 and 0x08856CB0 (they differ only in the callees and the literal): `fetch` fills the frame's first word with a
// handle (a null one is reported by 0x08A5BB7C with `literal`); `convert(handle)` and then `wrap(result)` give the value that
// 0x08A85B1C stores at the frame's second word. The target is released to the second word when it differs (0x08A5BAD8), and both
// scratch words are released (0x08A5B9EC).
void convert_wrap_into_slot(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 fetch, u32 literal, u32 convert, u32 wrap) {
    const u32 target = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 slot = frame.at(4u);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, fetch);
    ctx.gpr[4] = literal;
    const u32 handle = word(rt, frame.at(0u));
    if (handle == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[4] = handle;
    call_here(rt, ctx, convert);
    ctx.gpr[4] = ctx.gpr[2];
    call_here(rt, ctx, wrap);
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08A85B1Cu);
    ctx.gpr[4] = target;
    if (target != slot) {
        ctx.gpr[5] = word(rt, frame.at(4u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
// 0x08A5EE14 and 0x08A83FB8 (they differ in the callees and the literal): the object whose pointer is at a3 (null: 0x08A5BB7C with
// `literal`) answers its virtual slot +0x50; its v0 and v1 are xored into the words at a0 +0x18 and +0x1C and passed to `combine` as
// a2 and a3. The frame's word is then released to a1 (0x08A5BAD8, when it differs) and the scratch is released (0x08A5B9EC).
void virtual_xor_combine(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 combine, u32 literal) {
    const u32 slot = ctx.gpr[5];
    const u32 handle = word(rt, ctx.gpr[7]);
    const u32 first_word = word(rt, ctx.gpr[4] + 0x18u);
    const u32 second_word = word(rt, ctx.gpr[4] + 0x1Cu);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[4] = literal;
    if (handle == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[3] = word(rt, handle);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x50u);
    ctx.gpr[4] = handle;
    call_here(rt, ctx, ctx.gpr[2]);
    ctx.gpr[6] = first_word ^ ctx.gpr[2];
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[7] = second_word ^ ctx.gpr[3];
    call_here(rt, ctx, combine);
    ctx.gpr[4] = slot;
    if (slot != frame.at(0u)) {
        ctx.gpr[5] = word(rt, frame.at(0u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
// Copies 0x10-byte blocks from `source` to `target` until source reaches `end` (at least one block); the last block's words are
// left in v0, v1, a0 and a1.
void copy_16_byte_blocks(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 source, u32 target, u32 end) {
    u32 w0 = 0u;
    u32 w1 = 0u;
    u32 w2 = 0u;
    u32 w3 = 0u;
    do {
        w0 = word(rt, source);
        w1 = word(rt, source + 4u);
        w2 = word(rt, source + 8u);
        w3 = word(rt, source + 0xCu);
        put(rt, target, w0);
        put(rt, target + 4u, w1);
        put(rt, target + 8u, w2);
        put(rt, target + 0xCu, w3);
        source += 0x10u;
        target += 0x10u;
    } while (source != end);
    ctx.gpr[2] = w0;
    ctx.gpr[3] = w1;
    ctx.gpr[4] = w2;
    ctx.gpr[5] = w3;
}
} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_08A5F8F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    answer_into_handle(rt, ctx, 0x08A5F8B0u, 0x08CB012Cu, 0x08CB00F8u, 0x4Cu, 0x08A5F504u);
}
// func_08A5F8F0 with other constants:
void func_08A99698(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    answer_into_handle(rt, ctx, 0x08A98674u, 0x08CB23CCu, 0x08CB2328u, 0x3Cu, 0x08A99680u);
}
void func_08ADF880(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    scratch_vector_call(rt, ctx, 0x08ADE328u);
}
void func_0897DDBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    float_answer_into_handle(rt, ctx, 0x08CA334Cu, 0x0897D7FCu);
}
// Resolves a handle from 0x088435A8 and converts it (0x08843404, then 0x088D46B8) into the slot (0x08A85B1C); releases the target and the scratch.
void func_08843D64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x088435A8u); G[4] = 0x08C9C7CCu; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08843404u); G[4] = G[2]; call_here(rt, ctx, 0x088D46B8u); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08C58F44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    destroy_members_then_free(rt, ctx, 0x08CDBAB8u);
}
void func_08B4C2E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    half_angle_products(rt, ctx, 0u, 4u, 8u, 0xCu);
}
// Builds sixteen words with 0x08B0EE34 (the shared copy_built_block shape) and copies them to a0; returns a0.
void func_08B0EF1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    copy_built_block(rt, ctx, 0x08B0EE34u);
}
void func_08A70FD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    answer_into_handle(rt, ctx, 0x08A70F28u, 0x08CB0A14u, 0x08CB098Cu, 0x3Cu, 0x08A70D40u);
}
void func_08A73208(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    answer_into_handle(rt, ctx, 0x08A73188u, 0x08CB0BDCu, 0x08CB0BA8u, 0x38u, 0x08A72E44u);
}
void func_08A85980(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    answer_into_handle(rt, ctx, 0x08A85940u, 0x08CB1850u, 0x08CB181Cu, 0x3Cu, 0x08A855D8u);
}
void func_08A95F7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    answer_into_handle(rt, ctx, 0x08A95EFCu, 0x08CB221Cu, 0x08CB21E8u, 0x34u, 0x08A95BB8u);
}
void func_08A9AB10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    answer_into_handle(rt, ctx, 0x08A98674u, 0x08CB23CCu, 0x08CB2328u, 0x3Cu, 0x08A9AAD4u);
}
void func_08AB00E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    answer_into_handle(rt, ctx, 0x08AB0068u, 0x08CB3AACu, 0x08CB3A78u, 0x48u, 0x08AAFD04u);
}
void func_08AB186C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    answer_into_handle(rt, ctx, 0x08AB17ECu, 0x08CB3B24u, 0x08CB3AF0u, 0x44u, 0x08AB1488u);
}
void func_08ADF94C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    scratch_vector_call(rt, ctx, 0x08ADE3A8u);
}
void func_08ADFACC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    scratch_vector_call(rt, ctx, 0x08ADE4ACu);
}
void func_0897DE4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    float_answer_into_handle(rt, ctx, 0x08CA334Cu, 0x0897D804u);
}
void func_0897DEDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    float_answer_into_handle(rt, ctx, 0x08CA334Cu, 0x0897D80Cu);
}
// Same chain as 0x08843D64, with the callees 0x088547C4, 0x08854678, 0x088A5A90 and the literal 0x08C9D3BC.
void func_08851390(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x088547C4u); G[4] = 0x08C9D3BCu; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[4] = G[2]; call_here(rt, ctx, 0x088A5A90u); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Same chain as 0x08851390, with the literal 0x08C9E188.
void func_08856CB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x088547C4u); G[4] = 0x08C9E188u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[4] = G[2]; call_here(rt, ctx, 0x088A5A90u); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08C590E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    destroy_members_then_free(rt, ctx, 0x08CDBAC8u);
}
void func_08B0F6F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    copy_built_block(rt, ctx, 0x08B0F608u);
}
void func_08B4C4D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    half_angle_products(rt, ctx, 4u, 0u, 8u, 0xCu);
}
void func_08AB58D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    string_into_handle(rt, ctx, 0x08AB57A4u, 0x08CB3ECCu);
}
// func_08AB58D8 with other constants:
void func_08A68FF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    string_into_handle(rt, ctx, 0x08A68F54u, 0x08CB041Cu);
}
void func_08AB2E20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    string_into_handle(rt, ctx, 0x08AB2D80u, 0x08CB3BA0u);
}
void func_08AAE874(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    destroy_with_buffer(rt, ctx);
}
// Virtual combine: the object's slot +0x50 answer is xored with a0's words +0x18/+0x1C into 0x08A5DEE8's arguments.
void func_08A5EE14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; G[16] = word(rt, G[7]); G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB0080u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x50u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[18] ^ G[2]; G[4] = frame.at(0u); G[7] = G[19] ^ G[3]; call_here(rt, ctx, 0x08A5DEE8u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A5ED84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    or_pair_into_string(rt, ctx, 0x08CB0080u, 0x08A5DEE8u);
}
void func_089944CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    register_module(rt, ctx, 0x08CF4454u, 0x08CA4180u, 0x120u, 0x0899449Cu, 0x08994F84u, 0x089944C0u, 0x08CF4470u, 0x08B28DCCu);
}
void func_0898DABC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    register_module_once(rt, ctx, 0x08CF435Cu, 0x08CA3C84u, 0x4D0u, 0x0898D824u, 0x089905C0u, 0x0898D848u, 0x08CF434Cu, 0x089909FCu, 0x0898FFC8u);
}
void func_08AB621C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    string_into_handle(rt, ctx, 0x08AB61DCu, 0x08CB4034u);
}
void func_08AAE904(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    destroy_with_buffer(rt, ctx);
}
// Same as 0x08A5EE14 with the callee 0x08A83160 and the literal 0x08CB168C.
void func_08A83FB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; G[16] = word(rt, G[7]); G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB168Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x50u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[18] ^ G[2]; G[4] = frame.at(0u); G[7] = G[19] ^ G[3]; call_here(rt, ctx, 0x08A83160u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A83F28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = G[4];
    const std::uint32_t destination = G[5];
    GuestFrame frame(ctx, 0x30u);
    const std::uint32_t scratch = frame.at(0u);
    const std::uint32_t object = word(rt, G[7]);
    const std::uint32_t low = word(rt, self + 0x18u);
    const std::uint32_t high = word(rt, self + 0x1Cu);
    G[4] = 0x08CB168Cu;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    G[3] = word(rt, object);
    G[2] = word(rt, G[3] + 0x50u);
    G[4] = object;
    call_here(rt, ctx, G[2]);
    G[6] = low | G[2];
    G[4] = scratch;
    G[7] = high | G[3];
    call_here(rt, ctx, 0x08A83160u);
    G[4] = destination;
    if (destination != scratch) {
        G[5] = word(rt, scratch);
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    G[4] = scratch;
    call_here(rt, ctx, 0x08A5B9ECu);
}
void func_089A698C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    register_module(rt, ctx, 0x08CF4978u, 0x08CA4F24u, 0x3Cu, 0x089A6934u, 0x089A79E8u, 0x089A6958u, 0x08CF4994u, 0x08B28DCCu);
}
void func_089BE978(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    register_module_once(rt, ctx, 0x08CF4D60u, 0x08CA5E74u, 0x2E0u, 0x089BE804u, 0x089C0D9Cu, 0x089BE828u, 0x08CF4D50u, 0x089C10A8u, 0x089C067Cu);
}
// Fetches a handle (0x0881BD98 into the scratch word, a null one reported by 0x08A5BB7C), converts it with 0x0881B068, releases the
// scratch (0x08A5B9EC), stores the result with 0x0881C89C(scratch, result, 0) and releases the target and the scratch.
void func_0881F048(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x0881BD98u); G[4] = 0x08C98F48u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x0881B068u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); G[5] = G[16]; G[6] = 0u; call_here(rt, ctx, 0x0881C89Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Chain as 0x08843D64 with 0x088547C4 / 0x08854678, then 0x088A5AE4 gives f0 which 0x08A87EEC takes as f12 with the slot in a0.
void func_088579E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[4] = frame.at(0u); G[17] = frame.at(4u); call_here(rt, ctx, 0x088547C4u); G[4] = 0x08C9E188u; G[16] = word(rt, frame.at(0u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[4] = G[2]; call_here(rt, ctx, 0x088A5AE4u); ctx.fpr[12] = ctx.fpr[0]; G[4] = G[17]; call_here(rt, ctx, 0x08A87EECu); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Calls 0x088DA588 when a2 (masked) is set, then the object's vtable +0x1C when that answer is non-null; tail-jumps to 0x0885F66C
// when a3 (masked) is set and a2 was set.
void func_0885F6EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    {
        const u32 self = ctx.gpr[4];
        const u32 slot = ctx.gpr[5];
        const bool tail_wanted = (ctx.gpr[7] & 0xFFu) != 0u;
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[6] &= 0xFFu;
        ctx.gpr[2] = word(rt, self);
        ctx.gpr[4] = word(rt, ctx.gpr[2] + 0x5ACu);
        if (ctx.gpr[6] != 0u) {
            call_here(rt, ctx, 0x088DA588u);
            ctx.gpr[4] = ctx.gpr[2];
            ctx.gpr[5] = 1u;
            if (ctx.gpr[2] != 0u) {
                ctx.gpr[2] = word(rt, ctx.gpr[2]);
                ctx.gpr[3] = word(rt, ctx.gpr[2] + 0x1Cu);
                call_here(rt, ctx, ctx.gpr[3]);
            }
            ctx.gpr[4] = self;
            ctx.gpr[5] = slot;
            tail = tail_wanted;
        }
    }
    if (tail) jump(ctx, 0x0885F66Cu);
}
void func_08869148(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; std::uint32_t target = 0u; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; for (const std::uint32_t vt : {0x30u, 0x10u}) { for (const std::uint32_t off : {0x1BCu, 0x1C0u}) { G[4] = word(rt, G[16] + off); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + vt); if (vt == 0x30u) G[5] = 0u; call_here(rt, ctx, G[2]); } } G[4] = word(rt, G[16] + 0x1BCu); G[3] = word(rt, G[4]); G[2] = word(rt, G[3]); call_here(rt, ctx, G[2]); G[4] = word(rt, G[16] + 0x1C0u); G[2] = word(rt, G[4]); G[25] = word(rt, G[2]); target = G[25]; } G[16] = s0; jump(ctx, target); }
// Constructor of the object at a0: clears its head words and the 0x80 flags at +0x83 (stride 0x84), calls 0x08875038 and 0x08B28DCC on its
// parts, sets the vtable 0x08CBF6C0 at +0x4240, then tail calls 0x0886AF48(+0x4238, +0x4240).
void func_0886A5C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0u);
        put(rt, self + 4u, 0u);
        call_args(rt, ctx, 0x08875038u, {self + 8u, self + 0x4238u});
        store16(self + 0x420Cu, 0u);
        store16(self + 0x420Eu, 0u);
        call_args(rt, ctx, 0x08B28DCCu, {self + 0x4210u});
        u32 flag = self + 0xCu;
        for (u32 i = 0u; i < 0x80u; ++i) {
            store8(flag + 0x83u, 0u);
            flag += 0x84u;
        }
        call_args(rt, ctx, 0x0886CE44u, {self + 0x4238u});
        put(rt, self + 0x4240u, 0x08CBF6C0u);
    }
    tail_call(ctx, 0x0886AF48u, {self + 0x4238u, self + 0x4240u});
}
void func_08875CD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x410u); G[16] = G[4]; call_here(rt, ctx, 0x08B796C4u); G[6] = word(rt, G[2] + 4u); G[4] = frame.at(0u); G[5] = 0x400u; call_here(rt, ctx, 0x08B78180u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08B35F60u); G[3] = frame.at(0u) + G[2]; G[2] = sext(load8(G[3]), 8); G[2] = static_cast<std::int32_t>(G[2]) < 0x21 ? 1u : 0u; const bool blank = G[2] != 0u; G[2] = frame.at(0u) < G[3] ? 1u : 0u; if (blank && G[2] != 0u) { for (;;) { store8(G[3], 0u); G[3] -= 1u; G[2] = sext(load8(G[3]), 8); G[2] = static_cast<std::int32_t>(G[2]) < 0x21 ? 1u : 0u; G[4] = frame.at(0u) < G[3] ? 1u : 0u; if (G[2] == 0u || G[4] == 0u) break; } } G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08875AD8u); } G[16] = s0; }
// Calls 0x088D08E0(a1, a2, 1); then when self's state at +0x1C is 1 and the flag (a3 low byte) is set, a value below the word at +0x230 of
// the object at word(word(self + 4) + 0x618) tail calls 0x088D2594(that object, value, 0). v0: 1, the object's +0x22C address, or 0 / 1.
void func_0888C228(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    const u32 value = ctx.gpr[6];
    const u32 flag = ctx.gpr[7] & 0xFFu;
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        call_args(rt, ctx, 0x088D08E0u, {object, value, 1u});
        ctx.gpr[2] = 1u;
        if (word(rt, self + 0x1Cu) == 1u) {
            const u32 base = word(rt, word(rt, self + 4u) + 0x618u);
            ctx.gpr[4] = base;
            ctx.gpr[2] = base + 0x22Cu;
            if (flag != 0u) {
                const u32 limit = word(rt, base + 0x230u);
                ctx.gpr[2] = value < limit ? 1u : 0u;
                tail = ctx.gpr[2] != 0u;
            }
        }
    }
    if (tail) tail_call(ctx, 0x088D2594u, {ctx.gpr[4], value, 0u});
}
// Calls 0x08893AC8 four times per round on three tables (a0+0x38, a0+0x184, a0+0x2D0), each advancing by 0x3E8; clears three words at a0+0x10000-0x7BB0.
// Clears the counters at +0x8450, +0x8454 and +0x8458 of a0, then four rows: 0x08893AC8 on the tables at +0x38, +0x184 and +0x2D0
// (each stepping 0x3E8 per row), so every row is initialised in turn.
void func_088931A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; G[2] = 0x10000u; { GuestFrame frame(ctx, 0x20u); G[2] = G[4] + G[2]; G[20] = 4u; G[19] = 0u; G[18] = G[4] + 0x38u; G[17] = G[4] + 0x2D0u; G[16] = G[4] + 0x184u; put(rt, G[2] - 0x7BA8u, 0u); put(rt, G[2] - 0x7BB0u, 0u); put(rt, G[2] - 0x7BACu, 0u); do { G[4] = G[18]; call_here(rt, ctx, 0x08893AC8u); G[4] = G[16]; call_here(rt, ctx, 0x08893AC8u); G[19] += 1u; G[4] = G[17]; call_here(rt, ctx, 0x08893AC8u); G[18] += 0x3E8u; G[16] += 0x3E8u; G[17] += 0x3E8u; } while (G[19] != G[20]); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// Copies the object at a1 into a0: two words, then four bytes at +0x8..+0x1B for each of four rows, then the tail (bytes +0x1C..+0x1F and the word at +0x20).
void func_08896E38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 source = ctx.gpr[5];
    const u32 target = ctx.gpr[4];
    const u32 first = word(rt, source);
    const u32 second = word(rt, source + 4u);
    put(rt, target, first);
    put(rt, target + 4u, second);
    for (u32 row = 0u; row < 4u; ++row) {
        u32 values[5];
        const u32 offsets[5] = {0xCu, 0x10u, 0x14u, 0x18u, 0x8u};
        for (int k = 0; k < 5; ++k) values[k] = load8(source + row + offsets[k]);
        for (int k = 0; k < 5; ++k) store8(target + row + offsets[k], values[k]);
    }
    const u32 tail_1c = load8(source + 0x1Cu);
    const u32 tail_1d = load8(source + 0x1Du);
    const u32 tail_1e = load8(source + 0x1Eu);
    const u32 tail_1f = load8(source + 0x1Fu);
    const u32 tail_word = word(rt, source + 0x20u);
    store8(target + 0x1Cu, tail_1c);
    store8(target + 0x1Du, tail_1d);
    put(rt, target + 0x20u, tail_word);
    store8(target + 0x1Eu, tail_1e);
    store8(target + 0x1Fu, tail_1f);
    ctx.gpr[2] = target;
    ctx.gpr[3] = tail_1d;
    ctx.gpr[4] = tail_word;
    ctx.gpr[5] = tail_1e;
    ctx.gpr[6] = tail_1f;
}
// Zeroes the two sub-objects at a0+0x10 and a0+0x44 (every word, the flag at +0x78) and stores the vtable 0x08CC27C0 at a0.
void func_088A0F44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 part_b = self + 0x10u;
    const u32 part_c = self + 0x44u;
    const u32 vtable = 0x08CC27C0u;
    put(rt, part_c, 0u);
    put(rt, part_b, 0u);
    put(rt, self, vtable);
    put(rt, part_c + 0x30u, 0u);
    put(rt, part_b + 0x30u, 0u);
    put(rt, self + 4u, 0u);
    put(rt, self + 8u, 0u);
    put(rt, self + 0xCu, 0u);
    store8(self + 0x78u, 0u);
    for (u32 offset = 4u; offset <= 0x2Cu; offset += 4u) put(rt, part_b + offset, 0u);
    for (u32 offset = 4u; offset <= 0x2Cu; offset += 4u) put(rt, part_c + offset, 0u);
    ctx.gpr[2] = vtable;
    ctx.gpr[3] = part_b;
    ctx.gpr[5] = part_c;
}
// func_088A0F44 with other constants:
void func_088A0EB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 part_b = self + 0x10u;
    const u32 part_c = self + 0x44u;
    const u32 vtable = 0x08CC27C0u;
    put(rt, part_c, 0u);
    put(rt, part_b, 0u);
    put(rt, self, vtable);
    put(rt, part_c + 0x30u, 0u);
    put(rt, part_b + 0x30u, 0u);
    put(rt, self + 4u, 0u);
    put(rt, self + 8u, 0u);
    put(rt, self + 0xCu, 0u);
    store8(self + 0x78u, 0u);
    for (u32 offset = 4u; offset <= 0x2Cu; offset += 4u) put(rt, part_b + offset, 0u);
    for (u32 offset = 4u; offset <= 0x2Cu; offset += 4u) put(rt, part_c + offset, 0u);
    ctx.gpr[2] = vtable;
    ctx.gpr[3] = part_b;
    ctx.gpr[5] = part_c;
}
// Calls 0x088B67DC for each entry of the table at a0+0xA4 (48 bytes each, count at a0+0x188) with (a1, a2) until one answers non-zero; v0 is 1 if one did.
void func_088B69AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 a1_value = ctx.gpr[5];
    const u32 a2_value = ctx.gpr[6];
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    bool hit = false;
    ctx.gpr[2] = word(rt, self + 0x188u);
    if (ctx.gpr[2] != 0u) {
        u32 index = 0u;
        u32 entry = self + 0xA4u;
        ctx.gpr[6] = entry;
        for (;;) {
            ctx.gpr[4] = a1_value;
            ctx.gpr[5] = a2_value;
            call_here(rt, ctx, 0x088B67DCu);
            index += 1u;
            entry += 0x48u;
            if (ctx.gpr[2] != 0u) {
                hit = true;
                break;
            }
            ctx.gpr[2] = word(rt, self + 0x188u);
            ctx.gpr[2] = index < ctx.gpr[2] ? 1u : 0u;
            ctx.gpr[6] = entry;
            if (ctx.gpr[2] == 0u) break;
        }
    }
    ctx.gpr[2] = hit ? 1u : 0u;
}
// Copies the block at a1 into a0+0x48 (0x40 bytes) and again into a0+8 from a1; stores a1 at a0, the masked a2 at +0x88; returns a0+0x48.
void func_088EEC88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 flag = ctx.gpr[6] & 0xFFu;
    const u32 inline_block = self + 0x48u;
    if (source != 0u) {
        copy_16_byte_blocks(rt, ctx, source, inline_block, source + 0x40u);
        copy_16_byte_blocks(rt, ctx, source, self + 8u, source + 0x40u);
    }
    ctx.gpr[2] = inline_block;
    put(rt, self, source);
    store8(self + 0x88u, flag);
}
// Stores a1 in the frame; when it is in range (signed, below the limit at a0+0xE0) it calls 0x08BB8A64 on a0+0xDC and clears the byte at +0xD4 + the saved value; then calls 0x088EFC00.
void func_088EFC74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 limit_slot = self + 0xDCu;
    GuestFrame frame(ctx, 0x20u);
    const u32 saved = frame.at(0u);
    put(rt, saved, ctx.gpr[5]);
    if (static_cast<s32>(ctx.gpr[5]) >= 0) {
        ctx.gpr[2] = static_cast<s32>(ctx.gpr[5]) < static_cast<s32>(word(rt, limit_slot + 4u)) ? 1u : 0u;
        ctx.gpr[6] = saved;
        if (ctx.gpr[2] != 0u) {
            ctx.gpr[4] = word(rt, self + 0xDCu);
            ctx.gpr[5] = word(rt, self + 0xE4u);
            call_here(rt, ctx, 0x08BB8A64u);
            put(rt, self + 0xE4u, ctx.gpr[2]);
            ctx.gpr[5] = ctx.gpr[2];
            ctx.gpr[2] = word(rt, limit_slot + 4u);
            ctx.gpr[3] = word(rt, self + 0xDCu);
            ctx.gpr[2] <<= 1;
            ctx.gpr[3] += ctx.gpr[2];
            ctx.gpr[4] = self;
            if (ctx.gpr[5] != ctx.gpr[3]) {
                ctx.gpr[2] = 0xFFFFFFFFu;
                store16(ctx.gpr[5], ctx.gpr[2]);
            }
            ctx.gpr[2] = word(rt, self + 0xD4u);
            ctx.gpr[3] = word(rt, saved);
            ctx.gpr[2] += ctx.gpr[3];
            store8(ctx.gpr[2], 0u);
            ctx.gpr[5] = word(rt, saved);
            call_here(rt, ctx, 0x088EFC00u);
        }
    }
}
void func_088FB5D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[7] = G[5]; G[3] = G[6]; G[6] = frame.at(8u); G[16] = G[4]; G[2] = word(rt, G[5] + 4u); G[5] = G[2]; if (G[2] != 0u) { ctx.fpr[0] = float_at(rt, G[3] + 4u); ctx.fpr[1] = float_at(rt, G[3]); put_float(rt, frame.at(0xCu), ctx.fpr[0]); put_float(rt, frame.at(8u), ctx.fpr[1]); call_here(rt, ctx, 0x08902884u); } else { G[2] = word(rt, G[7]); G[6] = frame.at(0u); G[5] = G[2]; if (G[2] != 0u) { ctx.fpr[0] = float_at(rt, G[3] + 4u); ctx.fpr[1] = float_at(rt, G[3]); put_float(rt, frame.at(4u), ctx.fpr[0]); put_float(rt, frame.at(0u), ctx.fpr[1]); call_here(rt, ctx, 0x08904A8Cu); } else { put(rt, G[4], 0u); put(rt, G[4] + 4u, 0u); put(rt, G[4] + 8u, 0u); } } G[2] = G[16]; } G[16] = s0; }
// Reads the pair at self+0xE0/+0xE4 and passes it through 0x089363FC and 0x089368DC; when that check is nonzero, 0x08936584
// fills two bytes of the frame, 0x089324EC runs with them and its byte goes to self+0x14E. Returns 1 when stored, else 0.
void func_08934090(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 first = word(rt, self + 0xE0u);
    const u32 second = word(rt, self + 0xE4u);
    call_here(rt, ctx, 0x089363FCu);
    G[4] = G[2];
    G[6] = first;
    G[7] = second;
    call_here(rt, ctx, 0x089368DCu);
    u32 result = 0u;
    if (G[2] != 0u) {
        call_here(rt, ctx, 0x089363FCu);
        G[4] = G[2];
        G[6] = first;
        G[7] = second;
        G[8] = frame.at(0u);
        call_here(rt, ctx, 0x08936584u);
        G[6] = load8(frame.at(7u));
        G[7] = load8(frame.at(8u));
        G[4] = self;
        G[5] = 1u;
        call_here(rt, ctx, 0x089324ECu);
        store8(self + 0x14Eu, G[2]);
        result = 1u;
    }
    G[2] = result;
    G[3] = result;
}
// Float table lookup: the entry for a1 >> 1 at a0 holds floats at +0x1384 (first) and +0x28 (second). When first is nonzero,
// second -= first * (1 - 0x08B499B8(0x08B4A430(a1-float, first))). Returns second, negated when a1 is even.
void func_0893D064(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 selector = G[5];
    const u32 entry = G[4] + (sra(selector, 1) << 2);
    GuestFrame frame(ctx, 0x20u);
    put_float(rt, frame.at(0x14u), ctx.fpr[21]);
    put_float(rt, frame.at(0x10u), ctx.fpr[20]);
    const float first = float_at(rt, entry + 0x1384u);
    float second = float_at(rt, entry + 0x28u);
    ctx.fpr[12] = ctx.fpr[13];
    ctx.fpr[13] = first;
    if (!(first == 0.0f)) {
        call_here(rt, ctx, 0x08B4A430u);
        ctx.fpr[12] = ctx.fpr[0];
        call_here(rt, ctx, 0x08B499B8u);
        second = second - first * (1.0f - ctx.fpr[0]);
    }
    if ((selector & 1u) == 0u) second = -second;
    ctx.fpr[0] = second;
}
// Mode 0: fills a scratch with the global at 0x08CF38F4 (0x08A85B1C), hands it to self (0x08A5BAD8, unless it is self) and
// releases it (0x08A5B9EC). Mode 1: calls the virtual at +0x3C of the object in *a2 (made with 0x08A5BB7C when null), stores
// the answer to the global 0x08CF38F4. Other modes return v0 = 1.
void func_0896429C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 mode = G[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 scratch = frame.at(0u);
    if (mode == 0u) {
        G[4] = scratch;
        G[5] = word(rt, 0x08CF38F4u);
        call_here(rt, ctx, 0x08A85B1Cu);
        G[4] = self;
        if (self != scratch) {
            G[5] = word(rt, scratch);
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        G[4] = scratch;
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        G[2] = 1u;
        if (mode == 1u) {
            const u32 object = word(rt, G[6]);
            G[4] = 0x08CA230Cu;
            if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
            G[3] = word(rt, object);
            G[2] = word(rt, G[3] + 0x3Cu);
            G[4] = object;
            call_here(rt, ctx, G[2]);
            G[3] = 0x08CF0000u;
            put(rt, 0x08CF38F4u, G[2]);
        }
    }
}
// With count > 0: fills a scratch through 0x089A354C and releases it (0x08A5B9EC), keeping its word as the key. Then fills a
// second scratch through 0x089AB370 from a1; its handle (made with 0x08A5BB7C when null) and the key go to 0x089AAB80.
void func_089ABA7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[17] = frame.at(4u); G[4] = G[17]; G[18] = 0u; G[16] = G[5]; G[5] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x089A354Cu); G[4] = G[17]; G[18] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5B9ECu); } G[5] = G[16]; G[4] = frame.at(0u); call_here(rt, ctx, 0x089AB370u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CA50C4u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; G[5] = G[18]; call_here(rt, ctx, 0x089AAB80u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089B3F78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CBB320u; G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CBB578u; put(rt, G[16] + 0x38u, G[2]); G[4] = G[4] + 0x120u; call_here(rt, ctx, 0x08B48804u); G[4] = G[16] + 0x11Cu; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, G[16] + 0x118u); G[2] = 0x08D74FD0u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08A0298Cu); } G[16] = s0; G[17] = s1; }
// Walks the list at self+0x84 along the link at +0x54. Each node: its virtual at +0x19C, then the one at +0x1B4 when self+0x60
// has bit 19 set, else the one at +0x1B0. Leaves v0 = 0 when the list was not empty.
void func_089B527C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    GuestFrame frame(ctx, 0x10u);
    u32 node = word(rt, self + 0x84u);
    if (node != 0u) {
        do {
            G[4] = node;
            call_here(rt, ctx, word(rt, word(rt, node) + 0x19Cu));
            G[4] = node;
            if ((word(rt, self + 0x60u) & 0x00080000u) != 0u) {
                call_here(rt, ctx, word(rt, word(rt, node) + 0x1B4u));
            } else {
                call_here(rt, ctx, word(rt, word(rt, node) + 0x1B0u));
            }
            node = word(rt, node + 0x54u);
        } while (node != 0u);
        G[2] = node;
    }
}
// Makes a 0x2C block (0x08A5BC20, align 4), fills it through 0x089C3684 with a1, a2 and the entry's float arguments, stores
// that result in the frame and calls 0x08965854(a0, frame) with the entry a0. Returns that call's v0.
// Allocates 0x2C bytes (0x08A5BC20), calls 0x089C3684(block, a1, a2) with f12 / f13 as they came in, then 0x08965854(a0, &result).
void func_089C3C04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x40u); put_float(rt, frame.at(0x34u), ctx.fpr[21]); ctx.fpr[21] = ctx.fpr[13]; put_float(rt, frame.at(0x30u), ctx.fpr[20]); ctx.fpr[20] = ctx.fpr[12]; G[19] = G[4]; G[4] = 0x2Cu; G[17] = G[5]; G[5] = 4u; G[18] = G[6]; call_here(rt, ctx, 0x08A5BC20u); ctx.fpr[12] = ctx.fpr[20]; ctx.fpr[13] = ctx.fpr[21]; G[4] = G[2]; G[5] = G[17]; G[6] = G[18]; G[16] = G[2]; call_here(rt, ctx, 0x089C3684u); G[4] = G[19]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08965854u); ctx.fpr[21] = float_at(rt, frame.at(0x34u)); ctx.fpr[20] = float_at(rt, frame.at(0x30u)); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_089D8C20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CBCDE0u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[3] = word(rt, G[4] + 0x78u); put(rt, G[16], G[2]); G[4] = G[3] - 4u; G[17] = G[3] - 0xCu; G[3] = 0x08CBCFCCu; G[2] = 0x08D74FD0u; put(rt, G[16] + 0x38u, G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08A101F8u); G[4] = G[16]; G[5] = 0xA8u; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); } G[16] = s0; G[17] = s1; }
// Key loop: while the key is nonzero, 0x08A00448(self, key) nonzero tail-calls 0x0896726C(key, a2, a3); otherwise
// 0x08968A38(key, key) gives the next key. Ends with v0 = 0 when the loop runs out.
void func_089FBB78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    u32 key = G[5];
    const u32 a2 = G[6];
    const u32 a3 = G[7];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x20u);
        while (key != 0u) {
            G[4] = self;
            G[5] = key;
            call_here(rt, ctx, 0x08A00448u);
            if (G[2] != 0u) {
                tail = true;
                break;
            }
            G[4] = key;
            G[5] = key;
            call_here(rt, ctx, 0x08968A38u);
            key = G[2];
        }
    }
    if (tail) tail_call(ctx, 0x0896726Cu, {key, a2, a3});
}
void func_08A13900(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4] + 0x10u; G[19] = G[4]; G[4] = G[18]; G[17] = G[7]; G[16] = G[6]; call_here(rt, ctx, 0x08B34888u); G[6] = G[16]; G[4] = G[19] + 0x240u; G[7] = G[17]; G[5] = 0u; call_here(rt, ctx, 0x08ACCE9Cu); G[16] = G[2]; G[4] = G[18]; G[2] = 1u; if (G[16] != 0u) { store8(G[19] + 0x1F8u, G[2]); put(rt, G[19] + 0x1FCu, 0u); store8(G[19] + 0x1F7u, G[2]); store8(G[19] + 0x1FAu, 0u); store8(G[19] + 0x1FBu, 0u); } call_here(rt, ctx, 0x08B34B24u); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A19698(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x90u); G[16] = 0x08CF0000u; G[3] = 0x08C90000u; G[2] = word(rt, 0x08CF63CCu); G[7] = 0x08C8E350u; G[5] = 0u; G[6] = 0x7Au; G[4] = frame.at(6u); G[17] = 0x08CF0000u; if (G[2] == 0u) { G[2] = load16(G[7] + 4u); G[3] = word(rt, 0x08C8E350u); store16(frame.at(4u), G[2]); put(rt, frame.at(0u), G[3]); call_here(rt, ctx, 0x08B36018u); G[6] = 0x08CA9CF8u; G[4] = frame.at(0u); G[5] = 0x80u; call_here(rt, ctx, 0x08A9FFD0u); G[6] = 0x08CA9D0Cu; G[4] = 0x08CF634Cu; G[5] = 0x80u; G[7] = frame.at(0u); call_here(rt, ctx, 0x08B3767Cu); G[2] = 0x08CF634Cu; put(rt, 0x08CF63CCu, G[2]); } } G[16] = s0; G[17] = s1; }
// With count > 0: takes the object at *a2 (made with 0x08A5BB7C when null), calls its virtual at +0x54 and passes the result
// and 0.5 as a float to 0x08A87EEC with a frame slot; that slot goes to self (0x08A5BAD8, unless it is self) and is released.
void func_08A25D14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    GuestFrame frame(ctx, 0x20u);
    if (static_cast<s32>(G[5]) <= 0) return;
    const u32 object = word(rt, G[6]);
    G[4] = 0x08CAAFBCu;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    G[3] = word(rt, object);
    G[2] = word(rt, G[3] + 0x54u);
    G[4] = object;
    call_here(rt, ctx, G[2]);
    ctx.fpr[12] = ctx.fpr[0];
    G[4] = 0x08D6950Cu;
    call_here(rt, ctx, 0x08B48F54u);
    ctx.fpr[12] = ctx.fpr[0] + 0.5f;
    G[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A87EECu);
    if (self != frame.at(0u)) {
        G[4] = self;
        G[5] = word(rt, frame.at(0u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    G[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
// Kind 0 or 1 with value 0xFFFF: kind 1 runs 0x08BDAFB4 and tail-calls 0x08C19C20; kind 0 runs 0x08C19C60 and tail-calls
// 0x08BDB080. Other kinds give v0 = 1; other values give v0 = 0xFFFF.
void func_08A29688(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 kind = G[4];
    const u32 value = G[5];
    if (kind != 0u && kind != 1u) {
        G[2] = 1u;
        return;
    }
    if (value != 0xFFFFu) {
        G[2] = 0xFFFFu;
        return;
    }
    if (kind == 1u) {
        {
            GuestFrame frame(ctx, 0x10u);
            G[4] = 0x08CF6558u;
            G[5] = 0x08CAB9E0u;
            G[6] = 0u;
            call_here(rt, ctx, 0x08BDAFB4u);
        }
        tail_call(ctx, 0x08C19C20u, {0x08CF6540u, 0x08CAB9ECu, 0u});
        return;
    }
    {
        GuestFrame frame(ctx, 0x10u);
        G[4] = 0x08CF6540u;
        call_here(rt, ctx, 0x08C19C60u);
    }
    tail_call(ctx, 0x08BDB080u, {0x08CF6558u});
}
// When the word at +0x14 is nonzero: 0x08A3A4CC runs first; then the float at +0x28 picks 0x08ABC9D0 (when it is above 0, with
// +0x28 as f12 and +0x20 as f13) or 0x08ABC990 (with +0x20 as f12). Its result goes to +0x18; a zero word returns v0 = 0.
void func_08A3A66C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 unit = G[5];
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, self + 0x14u) == 0u) {
        G[2] = 0u;
        return;
    }
    G[4] = self;
    ctx.fpr[12] = float_at(rt, self + 0x28u);
    call_here(rt, ctx, 0x08A3A4CCu);
    const float reach = float_at(rt, self + 0x28u);
    G[5] = unit;
    if (0.0f < reach) {
        ctx.fpr[12] = reach;
        G[4] = word(rt, self + 0x14u);
        G[6] = word(rt, self + 0x1Cu);
        ctx.fpr[13] = float_at(rt, self + 0x20u);
        G[7] = load8(self + 0x24u);
        call_here(rt, ctx, 0x08ABC9D0u);
    } else {
        ctx.fpr[12] = float_at(rt, self + 0x20u);
        G[4] = word(rt, self + 0x14u);
        G[6] = word(rt, self + 0x1Cu);
        G[7] = load8(self + 0x24u);
        call_here(rt, ctx, 0x08ABC990u);
    }
    put(rt, self + 0x18u, G[2]);
}
void func_08A5ECF4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = G[5]; G[16] = word(rt, G[7]); G[18] = word(rt, G[4] + 0x18u); G[19] = word(rt, G[4] + 0x1Cu); G[4] = 0x08CB0080u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x50u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[6] = G[18] & G[2]; G[4] = frame.at(0u); G[7] = G[19] & G[3]; call_here(rt, ctx, 0x08A5DEE8u); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Only when a2 == 0: 0x08A6C410 fills a scratch with a handle; 0x08A6BFCC(handle) gives a value that fills a second scratch
// through 0x08A85B1C. That one goes to self (0x08A5BAD8, unless it is self), and both are released (0x08A5B9EC).
void func_08A6C620(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    GuestFrame frame(ctx, 0x20u);
    G[4] = frame.at(0u);
    if (G[6] != 0u) return;
    call_here(rt, ctx, 0x08A6C410u);
    const u32 handle = word(rt, frame.at(0u));
    G[4] = 0x08CB0754u;
    if (handle == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    G[4] = handle;
    call_here(rt, ctx, 0x08A6BFCCu);
    G[4] = frame.at(4u);
    G[5] = G[2];
    call_here(rt, ctx, 0x08A85B1Cu);
    if (self != frame.at(4u)) {
        G[4] = self;
        G[5] = word(rt, frame.at(4u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    G[4] = frame.at(4u);
    call_here(rt, ctx, 0x08A5B9ECu);
    G[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
void func_08A886C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[16] = word(rt, G[7]); G[17] = G[5]; put_float(rt, frame.at(0x20u), ctx.fpr[20]); ctx.fpr[20] = float_at(rt, G[4] + 0x14u); G[4] = 0x08CB195Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = frame.at(0u); G[5] = ctx.fpr[20] <= ctx.fpr[0] ? 1u : 0u; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); ctx.fpr[20] = float_at(rt, frame.at(0x20u)); } G[16] = s0; G[17] = s1; }
// Walks the table at word(word(a0 + 0x30) + 0x1C) (a null owner first calls 0x08A5BB7C(0x08CB1E08)) from index a1 * 4 downward: each
// node's key (+4) >> 8 ends the walk when it is not 0, or after a1 steps. Returns that value.
void func_08A905B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 limit = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    u32 index = limit << 2;
    u32 count = 0u;
    u32 result = 0u;
    for (;;) {
        const u32 owner = word(rt, self + 0x30u);
        if (owner == 0u) {
            ctx.gpr[4] = 0x08CB1E08u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const u32 node = word(rt, word(rt, owner + 0x1Cu) + index);
        index -= 4u;
        result = word(rt, node + 4u) >> 8;
        if (limit == count) break;
        ++count;
        if (result != 0u) break;
    }
    ctx.gpr[2] = result;
}
void func_08A9D8AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[5] + 0x4Cu; G[17] = G[4]; G[4] = G[19]; G[18] = G[6]; G[16] = G[5]; call_here(rt, ctx, 0x08B344E0u); G[5] = 0x08CF6ED8u; G[4] = G[17]; call_here(rt, ctx, 0x08A76AB4u); G[16] = word(rt, G[16] + 0x38u); G[4] = 0x08CB2570u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[6] = G[18]; G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08A7BFD0u); G[4] = G[19]; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// a1 points at a pointer to an object: when its word at -0xC is 0 the call 0x08B88F44 is made and a0 is returned; otherwise a
// 0x2F-keyed length from 0x08B7C9E4 fills a scratch buffer through 0x08B7BB6C and 0x08B85EB8(a0, buffer, scratch). Returns a0.
void func_08AA4850(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 owner = word(rt, ctx.gpr[5]);
    GuestFrame frame(ctx, 0x420u);
    if (word(rt, owner - 0xCu) == 0u) {
        call_here(rt, ctx, 0x08B88F44u);
        ctx.gpr[2] = self;
        return;
    }
    const u32 length = call_args(rt, ctx, 0x08B7C9E4u, {owner, 0x2Fu});
    const u32 buffer = frame.at(1u);
    call_args(rt, ctx, 0x08B7BB6Cu, {buffer, length != 0u ? length + 1u : owner});
    call_args(rt, ctx, 0x08B85EB8u, {self, buffer, frame.at(0u)});
    ctx.gpr[2] = self;
}
// Fills a frame slot through 0x08AB3FC0; with a2 == 0 it takes the object there (0x08AB3DF0) and releases the frame's
// slots: 0x08A85B1C fills +0, 0x08A5BAD8 runs when a0 is not that slot, and 0x08A5B9EC releases +0 and +4.
void func_08AB4000(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 owner = ctx.gpr[4];
    const u32 flag = ctx.gpr[6];
    const u32 slot = frame.at(4u);
    ctx.gpr[4] = slot;
    if (flag != 0u) return;
    call_here(rt, ctx, 0x08AB3FC0u);
    const u32 object = word(rt, slot);
    ctx.gpr[4] = 0x08CB3D40u;
    if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
    ctx.gpr[4] = object;
    call_here(rt, ctx, 0x08AB3DF0u);
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A85B1Cu);
    ctx.gpr[4] = owner;
    if (owner != frame.at(0u)) {
        ctx.gpr[5] = word(rt, frame.at(0u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08A5B9ECu);
}
// Under the lock at a0+0xC (0x08B344E0 / 0x08B3457C): walks the list headed at a0+4 (node: value +0, next +8); for each node
// calls the callback a1 with the value, f12 = the float argument, between the lock calls. Ends with a tail call to 0x08B3457C.
void func_08ABFFA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[18] = G[4] + 0xCu; G[16] = G[4]; G[4] = G[18]; G[19] = G[5]; put_float(rt, frame.at(0x20u), ctx.fpr[20]); ctx.fpr[20] = ctx.fpr[12]; call_here(rt, ctx, 0x08B344E0u); G[2] = word(rt, G[16] + 4u); while (G[2] != 0u) { G[4] = G[18]; G[16] = word(rt, G[2]); G[17] = word(rt, G[2] + 8u); call_here(rt, ctx, 0x08B3457Cu); ctx.fpr[12] = ctx.fpr[20]; G[4] = G[16]; call_here(rt, ctx, G[19]); G[4] = G[18]; call_here(rt, ctx, 0x08B344E0u); G[2] = G[17]; } G[4] = G[18]; ctx.fpr[20] = float_at(rt, frame.at(0x20u)); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B3457Cu); }
// Under the lock at a0+0x18C: when the byte at +0x1B4 is set, the flag at +0x1B5 selects 0x08AC37C8 first; then, unless
// the word at +0 is non-negative, 0x08AC36E0 runs on (self, self+0x1B6) and its result is the answer (else 1). 0 when +0x1B4 is clear.
void func_08AC381C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 lock = self + 0x18Cu;
    ctx.gpr[4] = lock;
    call_here(rt, ctx, 0x08B344E0u);
    u32 answer = 0u;
    if (load8(self + 0x1B4u) != 0u) {
        answer = 1u;
        bool call_helper = true;
        if (load8(self + 0x1B5u) != 0u) {
            ctx.gpr[4] = self;
            call_here(rt, ctx, 0x08AC37C8u);
        } else {
            call_helper = static_cast<s32>(word(rt, self)) < 0;
        }
        if (call_helper) {
            ctx.gpr[4] = self;
            ctx.gpr[5] = self + 0x1B6u;
            call_here(rt, ctx, 0x08AC36E0u);
            answer = ctx.gpr[2];
        }
    }
    ctx.gpr[4] = lock;
    call_here(rt, ctx, 0x08B3457Cu);
    ctx.gpr[2] = answer;
}
// a1 < 0 or a2 == 0 gives 0x80001000. Otherwise 0x08C7A880 measures a1 (mode 2); when its v1 is not negative, the result is
// stored at a2 and 0x08C7A880 runs again on a1 (mode 0). The answer is 0x80001063 when that second v1 is negative, else 0.
void func_08ACAE20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 source = ctx.gpr[5];
    const u32 out = ctx.gpr[6];
    ctx.gpr[2] = 0x80001000u;
    if (static_cast<s32>(source) < 0) return;
    if (out == 0u) return;
    ctx.gpr[4] = source;
    ctx.gpr[6] = 0u;
    ctx.gpr[7] = 0u;
    ctx.gpr[8] = 2u;
    call_here(rt, ctx, 0x08C7A880u);
    const u32 first = ctx.gpr[2];
    ctx.gpr[2] = 0x80001063u;
    if (static_cast<s32>(ctx.gpr[3]) < 0) return;
    put(rt, out, first);
    ctx.gpr[4] = source;
    ctx.gpr[6] = 0u;
    ctx.gpr[7] = 0u;
    ctx.gpr[8] = 0u;
    call_here(rt, ctx, 0x08C7A880u);
    ctx.gpr[2] = static_cast<s32>(ctx.gpr[3]) < 0 ? 0x80001063u : 0u;
}
// Under the lock at +0x80: a pending object at +0xE8 (cleared) is released (0x08B344E0 / 0x08B3457C on the lock, 0x08B28C74 on
// +0x28, 0x08B1B99C on the object). Then 0x08AF07C8(0, 1); the object at +0xE4, if any, goes through 0x08B35254 and is cleared.
// v0 is that object when there is none.
void func_08ACDC00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5] + 0x80u; G[4] = G[17]; G[16] = G[5]; G[18] = word(rt, G[5] + 0xE8u); put(rt, G[5] + 0xE8u, 0u); if (G[18] != 0u) { call_here(rt, ctx, 0x08B344E0u); G[4] = G[17]; store8(G[16] + 0xEDu, 0u); call_here(rt, ctx, 0x08B3457Cu); G[4] = G[16] + 0x28u; call_here(rt, ctx, 0x08B28C74u); G[4] = G[18]; call_here(rt, ctx, 0x08B1B99Cu); } G[4] = 0u; G[5] = 1u; call_here(rt, ctx, 0x08AF07C8u); G[2] = word(rt, G[16] + 0xE4u); G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08B35254u); put(rt, G[16] + 0xE4u, 0u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// Looks up the entry 0x08AD9E74 gives for (a0, 0x08C90D1C, a2, a3, t0). With one, under the lock (0x08AEB808 / 0x08AEB82C)
// it stores a1, a2, t0 and a3 clamped to [0, the entry's word at +0x2C] at +0x48, +0x50, +0x4C, +0x54, then runs 0x08ADB03C on it.
void func_08ADAFAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 key = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 third = ctx.gpr[7];
    const u32 fourth = ctx.gpr[8];
    ctx.gpr[5] = 0x08C90D1Cu;
    call_here(rt, ctx, 0x08AD9E74u);
    const u32 entry = ctx.gpr[2];
    if (entry == 0u) return;
    const s32 limit = static_cast<s32>(word(rt, entry + 0x2Cu));
    const s32 bound = limit < static_cast<s32>(third) ? limit : static_cast<s32>(third);
    const u32 count = bound > 0 ? static_cast<u32>(bound) : 0u;
    call_here(rt, ctx, 0x08AEB808u);
    put(rt, entry + 0x48u, key);
    put(rt, entry + 0x50u, second);
    put(rt, entry + 0x4Cu, fourth);
    put(rt, entry + 0x54u, count);
    call_here(rt, ctx, 0x08AEB82Cu);
    ctx.gpr[4] = entry;
    call_here(rt, ctx, 0x08ADB03Cu);
}
// Gives the byte at +0x16 when it is positive; otherwise [+0x48] when that is 0, and 1 when [+0x54] < [+0x40]. Else it bumps
// the byte at +0x16 around the lock (0x08AEB808 / 0x08AEB82C), calls the callback [+0x48] with ([+0x50], [+0x4C]), and drops it again.
void func_08ADB03C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const s32 depth = static_cast<s32>(sext(load8(self + 0x16u), 8));
    ctx.gpr[2] = sext(load8(self + 0x16u), 8);
    if (depth > 0) return;
    ctx.gpr[2] = word(rt, self + 0x48u);
    if (ctx.gpr[2] == 0u) return;
    const u32 limit = word(rt, self + 0x40u);
    ctx.gpr[3] = limit;
    ctx.gpr[2] = static_cast<s32>(word(rt, self + 0x54u)) < static_cast<s32>(limit) ? 1u : 0u;
    if (ctx.gpr[2] != 0u) return;
    call_here(rt, ctx, 0x08AEB808u);
    ctx.gpr[2] = load8(self + 0x16u) + 1u;
    store8(self + 0x16u, ctx.gpr[2]);
    call_here(rt, ctx, 0x08AEB82Cu);
    const u32 callback = word(rt, self + 0x48u);
    ctx.gpr[2] = callback;
    ctx.gpr[4] = word(rt, self + 0x50u);
    ctx.gpr[5] = word(rt, self + 0x4Cu);
    call_here(rt, ctx, callback);
    call_here(rt, ctx, 0x08AEB808u);
    ctx.gpr[2] = load8(self + 0x16u) - 1u;
    store8(self + 0x16u, ctx.gpr[2]);
    call_here(rt, ctx, 0x08AEB82Cu);
}
// Takes the node 0x08AE2C98 returns (a1 = 0); when there is one, 0x08AE3BE8 runs on (self, 0x08CDFC6C) and the node is linked
// into the ring headed by the global 0x08D40944 (links at +0 / +4), its +0xC cleared. v0 is the node (0 when there is none).
void func_08AE2FE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    ctx.gpr[5] = 0u;
    call_here(rt, ctx, 0x08AE2C98u);
    const u32 node = ctx.gpr[2];
    ctx.gpr[4] = self;
    ctx.gpr[5] = 0x08CDFC6Cu;
    if (node == 0u) return;
    call_here(rt, ctx, 0x08AE3BE8u);
    const u32 next = word(rt, node);
    ctx.gpr[4] = next;
    ctx.gpr[5] = 0x08D40000u;
    ctx.gpr[6] = 0x08D40944u;
    put(rt, node + 0xCu, 0u);
    if (next != node) {
        const u32 after = word(rt, node + 4u);
        put(rt, next + 4u, after);
        put(rt, node + 4u, node);
        put(rt, after, next);
        put(rt, node, node);
    }
    ctx.gpr[3] = word(rt, 0x08D40944u);
    put(rt, node + 4u, ctx.gpr[6]);
    put(rt, ctx.gpr[3] + 4u, node);
    ctx.gpr[2] = word(rt, node + 4u);
    put(rt, node, ctx.gpr[3]);
    put(rt, ctx.gpr[2], node);
}
void func_08AE3678(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 value = static_cast<s32>(ctx.gpr[5]);
    GuestFrame frame(ctx, 0x10u);
    const u32 count = word(rt, self + 0x6Cu);
    if (static_cast<s32>(count) < 3) {
        const u32 entry = count + 1u;
        const u32 handle = word(rt, self + 0x48u);
        put(rt, self + 0x6Cu, entry);
        put(rt, self + entry * 4u + 0x74u, handle);
        store8(self + entry + 0x70u, value <= 0 ? 0xFFFFFFFFu : static_cast<u32>(value));
        ctx.gpr[2] = handle;
    } else {
        ctx.gpr[2] = 0x08CE0000u;
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) call_args(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C9145Cu, 0x265u, 0x08C914F8u});
    }
}
// Index a1 into the table at 0x08D4725C (count +0, limit +4; 48-byte entries from the object's +0x38). Out of range gives 1
// (or 1/0 below the limit); otherwise the entry's bit 9 decides with mode t0: mode 1 returns when it is set, mode 2 when it is
// clear, and the rest tail-call 0x08AF84B0 with a2 = [a0+0x94].
void func_08AF8500(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 0x08D40000u; G[3] = word(rt, 0x08D4725Cu); G[7] = 0x08D4725Cu; G[6] = G[5]; G[3] = static_cast<std::int32_t>(G[5]) < static_cast<std::int32_t>(G[3]) ? 1u : 0u; G[9] = G[4]; if (G[3] != 0u) return; G[2] = word(rt, G[7] + 4u); G[4] = G[5] << 6; G[3] = G[5] << 4; G[2] = static_cast<std::int32_t>(G[2]) < static_cast<std::int32_t>(G[6]) ? 1u : 0u; G[5] = 0u; G[7] = 0u; G[3] = G[4] - G[3]; if (G[2] != 0u) return; G[2] = word(rt, G[9] + 0x38u); G[2] += G[3]; G[4] = G[2]; bool tail = true; if (G[8] != 0u) { G[3] = word(rt, G[2]); G[2] = 1u; G[3] = (G[3] >> 9) & 1u; if (G[8] == G[2]) { if (G[3] != 0u) tail = false; } else { G[2] = 2u; if (G[8] == G[2] && G[3] == 0u) tail = false; } } if (!tail) return; G[6] = word(rt, G[9] + 0x94u); jump(ctx, 0x08AF84B0u); }
// Under the lock at +0x48 (0x08B344E0 / 0x08B3457C): walks the 16-slot ring at a0 from its index +4 toward the head +0, for
// a1 steps (none when a1 < 0). The value at +8 of the slot reached when the steps run out is the answer; 0 otherwise.
void func_08B0AA7C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 lock = self + 0x48u;
    s32 remaining = static_cast<s32>(ctx.gpr[5]);
    ctx.gpr[4] = lock;
    call_here(rt, ctx, 0x08B344E0u);
    u32 index = word(rt, self + 4u);
    const u32 head = word(rt, self);
    u32 result = 0u;
    if (index != head && remaining >= 0) {
        for (;;) {
            const u32 entry = self + index * 4u;
            index = (index + 1u) & 0xFu;
            if (remaining == 0) result = word(rt, entry + 8u);
            remaining -= 1;
            if (index == head) break;
            if (remaining < 0) break;
        }
    }
    ctx.gpr[4] = lock;
    call_here(rt, ctx, 0x08B3457Cu);
    ctx.gpr[2] = result;
}
// Calls 0x08B0F264 into a 0x50-byte frame scratch (its result sits at +0, 0x3C bytes), then copies those 0x3C bytes to a0.
// Returns a0.
// Calls 0x08B0F264 with a scratch block of the frame as a0 (a2 = 0, a3 = the old a2, t0 = the old a3, t1 = the old t0 & 0xFF),
// then copies the scratch's first 0x3C bytes to the destination a0 and returns it.
void func_08B0F4E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x50u); G[2] = G[7]; G[7] = G[6]; G[9] = G[8] & 0xFFu; G[16] = G[4]; G[8] = G[2]; G[6] = 0u; G[4] = frame.at(0u); call_here(rt, ctx, 0x08B0F264u); G[7] = frame.at(0u); G[6] = G[16]; G[8] = frame.at(0x30u); do { G[2] = word(rt, G[7]); G[3] = word(rt, G[7] + 4u); G[4] = word(rt, G[7] + 8u); G[5] = word(rt, G[7] + 0xCu); put(rt, G[6], G[2]); G[7] += 0x10u; G[6] += 0x10u; put(rt, G[6] - 0xCu, G[3]); put(rt, G[6] - 8u, G[4]); put(rt, G[6] - 4u, G[5]); } while (G[7] != G[8]); G[2] = word(rt, G[7] + 8u); G[3] = word(rt, G[7]); G[4] = word(rt, G[7] + 4u); put(rt, G[6] + 8u, G[2]); G[2] = G[16]; put(rt, G[6], G[3]); put(rt, G[6] + 4u, G[4]); } G[16] = s0; }
// Calls the object's slot +0x9C on (a0, a1, a2, a3) and passes the result through 0x08B17A98 and 0x08B35F60; when that answer is
// below a3 (unsigned), 0x08B7BB6C runs on (a2, the second answer) and the result is 1. Then 0x08B17AA8 on the first answer; v0 = that 0/1.
void func_08B11EA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = 0u; G[18] = G[6]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x9Cu); G[17] = G[7]; call_here(rt, ctx, G[2]); G[4] = G[2]; G[19] = G[2]; call_here(rt, ctx, 0x08B17A98u); G[4] = G[2]; G[16] = G[2]; call_here(rt, ctx, 0x08B35F60u); G[2] = G[2] < G[17] ? 1u : 0u; G[4] = G[18]; G[5] = G[16]; if (G[2] != 0u) { G[20] = 1u; call_here(rt, ctx, 0x08B7BB6Cu); } G[4] = G[19]; call_here(rt, ctx, 0x08B17AA8u); G[2] = G[20]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// Builds a 0x40-byte record on the stack (0x08CB4B88 / 0x08CB4BA0 through 0x08B1D7F0 and 0x08B1CBFC / 0x08B1CD8C), then
// finishes the object a0 with 0x08B23928 (0x08CB4BC0) and 0x08B23A70 (the record's first word). Returns a0.
void func_08B1262C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x60u);
    const u32 self = ctx.gpr[4];
    put(rt, frame.at(4u), 0x40u);
    put(rt, frame.at(0u), frame.at(0xCu));
    put(rt, frame.at(8u), 0u);
    store8(frame.at(0xCu), 0u);
    ctx.gpr[4] = 0x08CB4B88u;
    ctx.gpr[5] = 0u;
    call_here(rt, ctx, 0x08B1D7F0u);
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08B1CBFCu);
    ctx.gpr[4] = 0x08CB4BA0u;
    ctx.gpr[5] = 0u;
    call_here(rt, ctx, 0x08B1D7F0u);
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08B1CD8Cu);
    ctx.gpr[5] = 0x08CB4BC0u;
    ctx.gpr[4] = self;
    call_here(rt, ctx, 0x08B23928u);
    ctx.gpr[5] = word(rt, frame.at(0u));
    ctx.gpr[4] = self;
    call_here(rt, ctx, 0x08B23A70u);
    ctx.gpr[2] = self;
}
void func_08B18F18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 key = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    u32 node = word(rt, 0x08D688FCu);
    ctx.gpr[2] = 0u;
    while (node != 0u) {
        ctx.gpr[4] = node;
        const u32 id = call_virtual(rt, ctx, word(rt, word(rt, node) + 0x14u), {node});
        if (id == key) {
            ctx.gpr[2] = node;
            return;
        }
        node = word(rt, node + 4u);
        ctx.gpr[2] = 0u;
    }
}
// UTF-8 step over the text at *a0: the lead byte's length from the table at 0x08C9316C gives 1, 2 or 3 bytes and the code point
// is returned (v0). With a1 (low byte) nonzero the cursor *a0 advances by that length.
void func_08B1AE1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 cursor_slot = ctx.gpr[4];
    const u32 text = word(rt, cursor_slot);
    const u32 lead = load8(text);
    const u32 advance = ctx.gpr[5] & 0xFFu;
    const s32 length = static_cast<s32>(sext(load8(0x08C9316Cu + lead), 8));
    u32 code;
    if (length == 2) {
        code = ((lead & 0x1Fu) << 6) | (load8(text + 1u) & 0x3Fu);
    } else if (length == 3) {
        code = ((lead & 0xFu) << 12) | ((load8(text + 1u) & 0x3Fu) << 6) | (load8(text + 2u) & 0x3Fu);
    } else {
        code = length == 1 ? (lead & 0x7Fu) : 0u;
    }
    ctx.gpr[6] = static_cast<u32>(length);
    ctx.gpr[3] = text + static_cast<u32>(length);
    if (advance != 0u) put(rt, cursor_slot, ctx.gpr[3]);
    ctx.gpr[4] = code;
    ctx.gpr[2] = code;
}
// Inserts the node a0 into the ordered list whose head is at word(word(a0 + 8) + 0xC): the walk advances while
// 0x08B7B8C4(word(a0 + 4), word(node + 4)) > 0, then the node links in before the first node not below it (+0x10 prev, +0x14 next).
void func_08B1DE24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[4] + 8u); G[16] = word(rt, G[2] + 0xCu); G[17] = G[4]; bool head = true; G[18] = 0u; if (G[16] != 0u) { for (;;) { G[5] = word(rt, G[16] + 4u); G[4] = word(rt, G[17] + 4u); call_here(rt, ctx, 0x08B7B8C4u); if (static_cast<std::int32_t>(G[2]) <= 0) { head = G[18] == 0u; break; } G[2] = word(rt, G[16] + 0x14u); G[18] = G[16]; if (G[2] == 0u) { G[16] = 0u; head = false; break; } G[16] = G[2]; } } if (head) { G[2] = word(rt, G[17] + 8u); put(rt, G[2] + 0xCu, G[17]); } else put(rt, G[18] + 0x14u, G[17]); put(rt, G[17] + 0x14u, G[16]); put(rt, G[17] + 0x10u, G[18]); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Scans the count (+4) 8-byte entries from the array at +0 for the first one 0x08B35FD8 accepts with (its +4, a1). It returns
// 1 and, when a2 is set, stores that entry's +0 word through a2; otherwise 0.
void func_08B209C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    const u32 out = ctx.gpr[6];
    const u32 count = word(rt, self + 4u);
    u32 found = 0u;
    if (count != 0u) {
        u32 entry = word(rt, self);
        for (u32 index = 0u; index < count; ++index, entry += 8u) {
            ctx.gpr[4] = word(rt, entry + 4u);
            ctx.gpr[5] = key;
            call_here(rt, ctx, 0x08B35FD8u);
            if (ctx.gpr[2] == 0u) {
                if (out != 0u) put(rt, out, word(rt, entry));
                found = 1u;
                break;
            }
        }
    }
    ctx.gpr[2] = found;
    ctx.gpr[3] = found;
}
void func_08B32138(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0xB0u); G[4] = frame.at(0u); G[16] = G[5]; call_here(rt, ctx, 0x08C7AF10u); G[5] = frame.at(4u); G[6] = frame.at(0x8Cu); G[8] = G[16] + 4u; G[9] = G[16] + 0xCu; G[10] = 0u; if (static_cast<std::int32_t>(G[2]) >= 0) { auto st = [&](std::uint32_t a, std::uint32_t v) { for (std::uint32_t i = 0; i < 4u; ++i) store8(a + i, (v >> (8u * i)) & 0xFFu); }; G[2] = word(rt, G[5]); G[3] = word(rt, G[5] + 4u); G[4] = word(rt, G[6]); st(G[8], G[2]); G[10] = 1u; G[6] = word(rt, frame.at(0u)); G[7] = load8(frame.at(0x90u)); G[5] = load8(frame.at(0x91u)); st(G[9], G[4]); st(G[8] + 4u, G[3]); store8(G[9] + 5u, G[5]); put(rt, G[16], G[6]); store8(G[9] + 4u, G[7]); } G[2] = G[10]; } G[16] = s0; }
void func_08B42618(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x40u); G[19] = G[7] & 0xFFu; G[18] = G[4]; G[17] = G[6]; G[4] = word(rt, G[4] + 0xB0u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x3Cu); G[16] = G[5]; call_here(rt, ctx, G[2]); put(rt, G[17] + 8u, G[2]); G[5] = G[16] + 0x12u; G[4] = frame.at(0u); put(rt, G[17] + 0xCu, G[3]); call_here(rt, ctx, 0x08B3FF90u); G[4] = frame.at(0u); G[5] = 0x4E9Du; call_here(rt, ctx, 0x08B3FA3Cu); G[4] = word(rt, G[18] + 0xB0u); G[5] = G[17]; G[7] = G[19]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x64u); G[6] = frame.at(0u); call_here(rt, ctx, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08B48308(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 id = ctx.gpr[5] & 0xFFFFu;
    GuestFrame frame(ctx, 0x30u);
    bool ok = false;
    ctx.gpr[4] = frame.at(0u);
    if (word(rt, self + 0x38u) == 0u) {
        call_here(rt, ctx, 0x08B3FA98u);
        const u32 status = call_virtual(rt, ctx, word(rt, word(rt, self) + 0x54u), {self, id, frame.at(0u), 1u});
        ctx.gpr[5] = status;
        ctx.gpr[4] = self;
        if (static_cast<s32>(status) >= 0) {
            const u32 handle = call_virtual(rt, ctx, word(rt, word(rt, self) + 0x80u), {self});
            if (handle != 0u) {
                put(rt, self + 0x38u, handle);
                ok = true;
            }
        }
    }
    ctx.gpr[2] = ok ? 1u : 0u;
}
void func_08B55E30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[2] = ctx.fpr[12] - ctx.fpr[13]; ctx.fpr[3] = ctx.fpr[14] - ctx.fpr[15]; ctx.fpr[1] = ctx.fpr[16] - ctx.fpr[17]; ctx.fpr[0] = float_at(rt, 0x08CB61B0u); ctx.fpr[12] = ctx.fpr[12] + ctx.fpr[13]; ctx.fpr[14] = ctx.fpr[14] + ctx.fpr[15]; ctx.fpr[2] = ctx.fpr[0] / ctx.fpr[2]; ctx.fpr[3] = ctx.fpr[0] / ctx.fpr[3]; ctx.fpr[1] = ctx.fpr[0] / ctx.fpr[1]; ctx.fpr[16] = ctx.fpr[16] + ctx.fpr[17]; G[2] = 0x08CB0000u; ctx.fpr[4] = float_at(rt, 0x08CB61B4u); put_float(rt, G[4] + 0x3Cu, ctx.fpr[0]); for (const std::uint32_t off : {4u, 8u, 0xCu, 0x10u, 0x18u, 0x1Cu, 0x20u}) put(rt, G[4] + off, 0u); ctx.fpr[12] = psp_mul(ctx.fpr[2], ctx.fpr[12]); ctx.fpr[14] = psp_mul(ctx.fpr[3], ctx.fpr[14]); ctx.fpr[16] = psp_mul(ctx.fpr[1], ctx.fpr[16]); ctx.fpr[3] = psp_mul(ctx.fpr[3], ctx.fpr[4]); ctx.fpr[2] = psp_mul(ctx.fpr[2], ctx.fpr[4]); ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[1]; put_float(rt, G[4] + 0x30u, ctx.fpr[12]); put_float(rt, G[4], ctx.fpr[2]); put_float(rt, G[4] + 0x14u, ctx.fpr[3]); put_float(rt, G[4] + 0x28u, ctx.fpr[1]); put_float(rt, G[4] + 0x34u, ctx.fpr[14]); put_float(rt, G[4] + 0x38u, ctx.fpr[16]); put(rt, G[4] + 0x24u, 0u); put(rt, G[4] + 0x2Cu, 0u); }
void func_08B61718(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[21] = 0xFFFFFFFFu; G[20] = 4u; G[19] = G[4]; G[18] = G[5]; G[17] = G[6]; for (;;) { G[4] = G[19]; call_here(rt, ctx, 0x08B61664u); G[4] = G[2]; G[5] = G[18]; G[6] = G[17]; call_here(rt, ctx, 0x08B7E894u); G[16] = G[2]; if (G[2] != G[21]) break; call_here(rt, ctx, 0x08B77D40u); G[3] = word(rt, G[2]); if (G[3] != G[20]) break; } G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
// Takes the 0x200-byte block from 0x08C7AAD0 (tag 0x08CB5B6C) as node 0x08D721B8 and links it at the head of the list whose
// head word is 0x08CE1F30. An empty list first runs 0x08B77B1C, then the head is read again.
void func_08B641D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[4] = 0x08CB5B6Cu; G[17] = 0x08CE0000u; G[5] = 0x200u; G[6] = 0u; G[7] = 0u; G[16] = 0x08D70000u; call_here(rt, ctx, 0x08C7AAD0u); G[4] = 0x08B60000u; G[3] = word(rt, 0x08CE1F30u); G[4] = 0x08B64188u; put(rt, 0x08D721B8u, G[2]); if (G[3] == 0u) { call_here(rt, ctx, 0x08B77B1Cu); G[3] = word(rt, 0x08CE1F30u); } G[2] = 0x08D721B8u; put(rt, 0x08CE1F30u, G[2]); put(rt, G[2] + 4u, G[3]); } G[16] = s0; G[17] = s1; }
// Asks 0x08B796C4 for a handle from a0, then 0x08B82344(handle, halfword +0xE of the object, a1, a2). A result >= 0 is added
// to the word at +0x50 of the object; a negative one clears bit 12 of the halfword at +0xC. Returns the result.
void func_08B7B6F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4]; G[17] = G[6]; G[16] = G[5]; call_here(rt, ctx, 0x08B796C4u); G[5] = sext(load16(G[18] + 0xEu), 16); G[4] = G[2]; G[6] = G[16]; G[7] = G[17]; call_here(rt, ctx, 0x08B82344u); G[3] = G[2]; if (static_cast<std::int32_t>(G[2]) >= 0) { G[2] = word(rt, G[18] + 0x50u); G[2] = G[3] + G[2]; put(rt, G[18] + 0x50u, G[2]); } else { G[2] = load16(G[18] + 0xCu); G[2] &= ~(1u << 12); store16(G[18] + 0xCu, G[2]); } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// Calls 0x08B35F60(a1) into the object at a0, then sets its vtable word to 0x08D752A4 and runs three setup calls on it
// (0x08B951FC with the base from the vtable of a2, 0x08B952A8 with a1 and the call's result, 0x08B953B4 with a2). Returns a0.
void func_08B95484(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t s0 = ctx.gpr[16];
    const std::uint32_t s1 = ctx.gpr[17];
    const std::uint32_t s2 = ctx.gpr[18];
    const std::uint32_t s3 = ctx.gpr[19];
    {
        GuestFrame frame(ctx, 0x20u);
        const std::uint32_t self = ctx.gpr[4];
        const std::uint32_t source = ctx.gpr[5];
        const std::uint32_t third = ctx.gpr[6];
        ctx.gpr[19] = third;
        ctx.gpr[18] = source;
        ctx.gpr[16] = self;
        ctx.gpr[4] = source;
        call_here(rt, ctx, 0x08B35F60u);
        ctx.gpr[17] = ctx.gpr[2];
        ctx.gpr[2] = 0x08D752A4u;
        put(rt, self, ctx.gpr[2]);
        ctx.gpr[4] = self;
        ctx.gpr[2] = word(rt, third);
        ctx.gpr[5] = word(rt, ctx.gpr[2] - 0xCu);
        ctx.gpr[5] = ctx.gpr[17] + ctx.gpr[5];
        call_here(rt, ctx, 0x08B951FCu);
        ctx.gpr[4] = self;
        ctx.gpr[5] = source;
        ctx.gpr[6] = ctx.gpr[17];
        call_here(rt, ctx, 0x08B952A8u);
        ctx.gpr[4] = self;
        ctx.gpr[5] = third;
        call_here(rt, ctx, 0x08B953B4u);
        ctx.gpr[2] = self;
    }
    ctx.gpr[16] = s0;
    ctx.gpr[17] = s1;
    ctx.gpr[18] = s2;
    ctx.gpr[19] = s3;
}
void func_08BDEDEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x20u); G[21] = G[5]; G[17] = G[6]; if (G[5] != G[4]) { G[16] = G[4]; G[18] = G[4]; G[20] = G[6] + 4u; G[19] = G[6] + 0x10u; G[2] = word(rt, G[17]); for (;;) { G[4] = G[16] + 4u; G[5] = G[20]; put(rt, G[16], G[2]); call_here(rt, ctx, 0x08BDDFDCu); G[4] = G[16] + 0x10u; G[5] = G[19]; G[16] = G[18] + 0x1Cu; G[18] = G[16]; call_here(rt, ctx, 0x08BDEC3Cu); if (G[21] == G[16]) break; G[2] = word(rt, G[17]); } } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
// Copies 0x30-byte records from [src, end) to out onward. Each copy writes words +4..+0x2C of the record (loads and
// stores in the asm's order) and the vtable word 0x08CCDE00 at +0; a zero out copies nothing. Returns the output cursor.
std::uint32_t copy_vtable_records(psprecomp::Runtime &rt, std::uint32_t src, std::uint32_t end, std::uint32_t out) {
    if (src == end) return out;
    do {
        const std::uint32_t rec = src;
        src += 0x30u;
        if (out != 0u) {
            const std::uint32_t w4 = word(rt, rec + 0x4u);
            const std::uint32_t w8 = word(rt, rec + 0x8u);
            const std::uint32_t wc = word(rt, rec + 0xCu);
            const std::uint32_t w10 = word(rt, rec + 0x10u);
            const std::uint32_t w14 = word(rt, rec + 0x14u);
            const std::uint32_t w18 = word(rt, rec + 0x18u);
            const std::uint32_t w1c = word(rt, rec + 0x1Cu);
            put(rt, out + 0x4u, w4);
            put(rt, out + 0x8u, w8);
            put(rt, out + 0xCu, wc);
            put(rt, out + 0x10u, w10);
            put(rt, out + 0x14u, w14);
            put(rt, out + 0x18u, w18);
            put(rt, out + 0x1Cu, w1c);
            put(rt, out, 0x08CCDE00u);
            put(rt, out + 0x20u, word(rt, rec + 0x20u));
            put(rt, out + 0x24u, word(rt, rec + 0x24u));
            put(rt, out + 0x28u, word(rt, rec + 0x28u));
            put(rt, out + 0x2Cu, word(rt, rec + 0x2Cu));
        }
        out += 0x30u;
    } while (src != end);
    return out;
}
// Copies the 0x30-byte records in [a0, a1) to a2 onward (copy_vtable_records); v0 is the output cursor.
void func_08BE642C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[8] = G[6]; if (G[4] == G[5]) { G[2] = G[8]; return; } G[9] = 0x08CCDE00u; G[7] = G[4] + 0x2Cu; do { G[4] += 0x30u; if (G[8] != 0u) { ctx.fpr[0] = float_at(rt, G[7] - 0x20u); ctx.fpr[1] = float_at(rt, G[7] - 0x1Cu); G[2] = word(rt, G[7] - 0x28u); G[3] = word(rt, G[7] - 0x24u); ctx.fpr[2] = float_at(rt, G[7] - 0x18u); ctx.fpr[3] = float_at(rt, G[7] - 0x14u); ctx.fpr[4] = float_at(rt, G[7] - 0x10u); put(rt, G[6] + 4u, G[2]); put(rt, G[6] + 8u, G[3]); put_float(rt, G[6] + 0xCu, ctx.fpr[0]); put_float(rt, G[6] + 0x10u, ctx.fpr[1]); put_float(rt, G[6] + 0x14u, ctx.fpr[2]); put_float(rt, G[6] + 0x18u, ctx.fpr[3]); put_float(rt, G[6] + 0x1Cu, ctx.fpr[4]); put(rt, G[6], G[9]); ctx.fpr[0] = float_at(rt, G[7] - 0xCu); put_float(rt, G[6] + 0x20u, ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[7] - 0x8u); put_float(rt, G[6] + 0x24u, ctx.fpr[1]); ctx.fpr[0] = float_at(rt, G[7] - 0x4u); put_float(rt, G[6] + 0x28u, ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[7]); put_float(rt, G[6] + 0x2Cu, ctx.fpr[1]); } G[7] += 0x30u; G[8] += 0x30u; G[6] += 0x30u; } while (G[5] != G[4]); G[2] = G[8]; }
// The same record copy as func_08BE642C (the asm reads the records directly, with the same loads and stores).
void func_08BE64BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[8] = G[6]; if (G[4] == G[5]) { G[2] = G[8]; return; } G[9] = 0x08CCDE00u; G[7] = G[4]; do { G[4] += 0x30u; if (G[8] != 0u) { ctx.fpr[0] = float_at(rt, G[7] + 0xCu); ctx.fpr[1] = float_at(rt, G[7] + 0x10u); G[2] = word(rt, G[7] + 0x4u); G[3] = word(rt, G[7] + 0x8u); ctx.fpr[2] = float_at(rt, G[7] + 0x14u); ctx.fpr[3] = float_at(rt, G[7] + 0x18u); ctx.fpr[4] = float_at(rt, G[7] + 0x1Cu); put(rt, G[6] + 4u, G[2]); put(rt, G[6] + 8u, G[3]); put_float(rt, G[6] + 0xCu, ctx.fpr[0]); put_float(rt, G[6] + 0x10u, ctx.fpr[1]); put_float(rt, G[6] + 0x14u, ctx.fpr[2]); put_float(rt, G[6] + 0x18u, ctx.fpr[3]); put_float(rt, G[6] + 0x1Cu, ctx.fpr[4]); put(rt, G[6], G[9]); ctx.fpr[0] = float_at(rt, G[7] + 0x20u); put_float(rt, G[6] + 0x20u, ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[7] + 0x24u); put_float(rt, G[6] + 0x24u, ctx.fpr[1]); ctx.fpr[0] = float_at(rt, G[7] + 0x28u); put_float(rt, G[6] + 0x28u, ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[7] + 0x2Cu); put_float(rt, G[6] + 0x2Cu, ctx.fpr[1]); } G[7] = G[4]; G[8] += 0x30u; G[6] += 0x30u; } while (G[5] != G[4]); G[2] = G[8]; }
// Copies the 0x2C-byte records in [a0, a1) to a2 onward, each as 11 words (loads and stores in the asm's order);
// a zero output cursor copies nothing. v0 is the output cursor.
void func_08C15FE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = G[6]; if (G[4] == G[5]) { G[2] = G[7]; return; } G[6] = G[4]; do { G[8] = G[6] + 8u; G[9] = G[7] + 8u; G[10] = G[6] + 0x18u; G[11] = G[7] + 0x18u; G[4] += 0x2Cu; if (G[7] != 0u) { G[2] = word(rt, G[6]); G[3] = word(rt, G[6] + 4u); put(rt, G[7], G[2]); put(rt, G[7] + 4u, G[3]); ctx.fpr[2] = float_at(rt, G[8] + 0xCu); ctx.fpr[3] = float_at(rt, G[6] + 8u); ctx.fpr[0] = float_at(rt, G[8] + 4u); ctx.fpr[1] = float_at(rt, G[8] + 8u); put_float(rt, G[9] + 0xCu, ctx.fpr[2]); put_float(rt, G[9] + 4u, ctx.fpr[0]); put_float(rt, G[9] + 8u, ctx.fpr[1]); put_float(rt, G[7] + 8u, ctx.fpr[3]); ctx.fpr[0] = float_at(rt, G[10] + 0xCu); ctx.fpr[1] = float_at(rt, G[6] + 0x18u); ctx.fpr[2] = float_at(rt, G[10] + 4u); ctx.fpr[3] = float_at(rt, G[10] + 8u); put_float(rt, G[11] + 0xCu, ctx.fpr[0]); put_float(rt, G[11] + 4u, ctx.fpr[2]); put_float(rt, G[11] + 8u, ctx.fpr[3]); put_float(rt, G[7] + 0x18u, ctx.fpr[1]); G[2] = word(rt, G[6] + 0x28u); put(rt, G[7] + 0x28u, G[2]); } G[6] = G[4]; G[7] += 0x2Cu; } while (G[4] != G[5]); G[2] = G[7]; }
void func_08C2045C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[4] = frame.at(0u); G[18] = G[5]; G[5] = G[6]; G[17] = frame.at(4u); call_here(rt, ctx, 0x08A76ABCu); G[16] = frame.at(8u); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08BF7C60u); G[6] = G[17]; G[5] = G[18]; G[4] = G[16]; call_here(rt, ctx, 0x08A744F0u); G[5] = G[16]; G[4] = G[19]; call_here(rt, ctx, 0x08A7C5C8u); G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08C2E14C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[18] = G[5]; G[17] = G[6]; G[16] = G[4]; if (G[4] != G[5]) { G[19] = frame.at(0u); G[4] = frame.at(0u); do { G[5] = G[16]; call_here(rt, ctx, 0x08A76ABCu); G[4] = G[16]; if (G[16] != G[17]) { G[5] = word(rt, G[17]); call_here(rt, ctx, 0x08A5BAD8u); } G[16] += 4u; G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[19]; G[17] += 4u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); } while (G[16] != G[18]); } G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08C40A80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[5] = G[5] - G[4]; G[17] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 2); G[19] = G[4]; store8(frame.at(0u), G[7]); if (static_cast<std::int32_t>(G[17]) > 0) { G[20] = word(rt, G[6]); G[16] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[17]) >> 1); do { G[2] = G[16] << 2; G[18] = G[2] + G[19]; G[3] = word(rt, G[18]); G[5] = G[20]; G[4] = word(rt, G[3]); call_here(rt, ctx, 0x08B35FD8u); G[5] = G[17] - G[16]; G[17] = G[16]; if (static_cast<std::int32_t>(G[2]) < 0) { G[19] = G[18] + 4u; G[17] = G[5] - 1u; } G[16] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[17]) >> 1); } while (static_cast<std::int32_t>(G[17]) > 0); } G[2] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08C4F70C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[3] = word(rt, G[5] + 0x14u); G[2] = word(rt, G[5] + 4u); G[16] = G[4]; if (G[3] == G[2]) G[2] = 0u; else { G[4] = G[5] + 0x14u; call_here(rt, ctx, 0x08B1AC1Cu); G[5] = G[2]; if (G[2] == 0u) G[2] = 0u; else { G[3] = word(rt, G[16] + 8u); G[2] = word(rt, G[16] + 0xCu); G[2] -= G[3]; G[6] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 3); bool found = false; if (static_cast<std::int32_t>(G[6]) > 0) { G[4] = 0u; for (;;) { G[2] = word(rt, G[3]); G[2] = static_cast<std::int32_t>(G[5]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[4] += 1u; if (G[2] == 0u) { G[2] = word(rt, G[3] + 4u); G[2] = static_cast<std::int32_t>(G[2]) < static_cast<std::int32_t>(G[5]) ? 1u : 0u; if (G[2] == 0u) { found = true; break; } } G[3] += 8u; if (G[6] == G[4]) break; } } G[2] = load8(G[16] + 0x14u); if (!found) G[2] ^= 1u; } } } G[16] = s0; }
void func_08C758FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = sext(G[5] & 0xFFu, 8); G[17] = G[4]; G[6] = word(rt, G[4]); G[3] = word(rt, G[6] - 0xCu); G[2] = word(rt, G[6] - 8u); G[16] = G[3] + 1u; G[2] = G[2] < G[16] ? 1u : 0u; G[5] = G[16]; bool grow = G[2] != 0u; if (!grow) { G[2] = word(rt, G[6] - 4u); if (static_cast<std::int32_t>(G[2]) <= 0) G[2] = word(rt, G[6] - 0xCu); else grow = true; } if (grow) { call_here(rt, ctx, 0x08C75840u); G[6] = word(rt, G[17]); G[2] = word(rt, G[6] - 0xCu); } G[2] = G[6] + G[2]; store8(G[2], G[18]); G[2] = 0x08CE0000u; G[3] = word(rt, G[17]); put(rt, G[3] - 4u, 0u); G[4] = G[3] + G[16]; put(rt, G[3] - 0xCu, G[16]); G[3] = load8(0x08CDBE28u); store8(G[4], G[3]); } G[16] = s0; G[17] = s1; G[18] = s2; }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_201
} // namespace gt::game

#define HOT201(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_201::name, gt::ReturnKind::kind)
HOT201(0x08A5F8F0u, func_08A5F8F0, Word);
HOT201(0x08A99698u, func_08A99698, Word);
HOT201(0x08ADF880u, func_08ADF880, Word);
HOT201(0x0897DDBCu, func_0897DDBC, Word);
// HOT201(0x08843D64u, func_08843D64, Word);  // no comparable synthetic case yet
HOT201(0x08C58F44u, func_08C58F44, Word);
HOT201(0x08B4C2E4u, func_08B4C2E4, Word);
HOT201(0x08B0EF1Cu, func_08B0EF1C, Word);
HOT201(0x08A70FD4u, func_08A70FD4, Word);
HOT201(0x08A73208u, func_08A73208, Word);
HOT201(0x08A85980u, func_08A85980, Word);
HOT201(0x08A95F7Cu, func_08A95F7C, Word);
HOT201(0x08A9AB10u, func_08A9AB10, Word);
HOT201(0x08AB00E8u, func_08AB00E8, Word);
HOT201(0x08AB186Cu, func_08AB186C, Word);
HOT201(0x08ADF94Cu, func_08ADF94C, Word);
HOT201(0x08ADFACCu, func_08ADFACC, Word);
HOT201(0x0897DE4Cu, func_0897DE4C, Word);
HOT201(0x0897DEDCu, func_0897DEDC, Word);
// HOT201(0x08851390u, func_08851390, Word);  // no comparable synthetic case yet
// HOT201(0x08856CB0u, func_08856CB0, Word);  // no comparable synthetic case yet
HOT201(0x08C590E4u, func_08C590E4, Word);
HOT201(0x08B0F6F0u, func_08B0F6F0, Word);
HOT201(0x08B4C4D0u, func_08B4C4D0, Word);
HOT201(0x08AB58D8u, func_08AB58D8, Word);
HOT201(0x08A68FF4u, func_08A68FF4, Word);
HOT201(0x08AB2E20u, func_08AB2E20, Word);
HOT201(0x08AAE874u, func_08AAE874, Word);
// HOT201(0x08A5EE14u, func_08A5EE14, Word);  // no comparable synthetic case yet
HOT201(0x08A5ED84u, func_08A5ED84, Word);
HOT201(0x089944CCu, func_089944CC, Word);
HOT201(0x0898DABCu, func_0898DABC, Word);
HOT201(0x08AB621Cu, func_08AB621C, Word);
HOT201(0x08AAE904u, func_08AAE904, Word);
// HOT201(0x08A83FB8u, func_08A83FB8, Word);  // no comparable synthetic case yet
HOT201(0x08A83F28u, func_08A83F28, Word);
HOT201(0x089A698Cu, func_089A698C, Word);
HOT201(0x089BE978u, func_089BE978, Word);
// HOT201(0x0881F048u, func_0881F048, Word);  // no comparable synthetic case yet
// HOT201(0x088579E8u, func_088579E8, Word);  // no comparable synthetic case yet
HOT201(0x0885F6ECu, func_0885F6EC, Word);
// HOT201(0x08869148u, func_08869148, Word);  // no comparable synthetic case yet
HOT201(0x0886A5C8u, func_0886A5C8, Word);
// HOT201(0x08875CD0u, func_08875CD0, Word);  // no comparable synthetic case yet
HOT201(0x0888C228u, func_0888C228, Word);
HOT201(0x088931A0u, func_088931A0, Word);
HOT201(0x08896E38u, func_08896E38, Word);
HOT201(0x088A0F44u, func_088A0F44, Word);
HOT201(0x088A0EB4u, func_088A0EB4, Word);
HOT201(0x088B69ACu, func_088B69AC, Word);
HOT201(0x088EEC88u, func_088EEC88, Word);
HOT201(0x088EFC74u, func_088EFC74, Word);
// HOT201(0x088FB5D8u, func_088FB5D8, Word);  // no comparable synthetic case yet
HOT201(0x08934090u, func_08934090, Word);
HOT201(0x0893D064u, func_0893D064, Float);
HOT201(0x0896429Cu, func_0896429C, Word);
// HOT201(0x089ABA7Cu, func_089ABA7C, Word);  // no comparable synthetic case yet
// HOT201(0x089B3F78u, func_089B3F78, Word);  // no comparable synthetic case yet
HOT201(0x089B527Cu, func_089B527C, Word);
HOT201(0x089C3C04u, func_089C3C04, Word);
// HOT201(0x089D8C20u, func_089D8C20, Word);  // no comparable synthetic case yet
HOT201(0x089FBB78u, func_089FBB78, Word);
// HOT201(0x08A13900u, func_08A13900, Word);  // no comparable synthetic case yet
HOT201(0x08A19698u, func_08A19698, Word);
HOT201(0x08A25D14u, func_08A25D14, Word);
HOT201(0x08A29688u, func_08A29688, Word);
HOT201(0x08A3A66Cu, func_08A3A66C, Word);
// HOT201(0x08A5ECF4u, func_08A5ECF4, Word);  // no comparable synthetic case yet
HOT201(0x08A6C620u, func_08A6C620, Word);
// HOT201(0x08A886C8u, func_08A886C8, Word);  // no comparable synthetic case yet
HOT201(0x08A905B4u, func_08A905B4, Word);
// HOT201(0x08A9D8ACu, func_08A9D8AC, Word);  // no comparable synthetic case yet
HOT201(0x08AA4850u, func_08AA4850, Word);
HOT201(0x08AB4000u, func_08AB4000, Word);
// HOT201(0x08ABFFA0u, func_08ABFFA0, Word);  // no comparable synthetic case yet
HOT201(0x08AC381Cu, func_08AC381C, Word);
HOT201(0x08ACAE20u, func_08ACAE20, Word);
// HOT201(0x08ACDC00u, func_08ACDC00, Word);  // no comparable synthetic case yet
HOT201(0x08ADAFACu, func_08ADAFAC, Word);
HOT201(0x08ADB03Cu, func_08ADB03C, Word);
HOT201(0x08AE2FE8u, func_08AE2FE8, Word);
HOT201(0x08AE3678u, func_08AE3678, Word);
// HOT201(0x08AF8500u, func_08AF8500, Word);  // no comparable synthetic case yet
HOT201(0x08B0AA7Cu, func_08B0AA7C, Word);
HOT201(0x08B0F4E0u, func_08B0F4E0, Word);
// HOT201(0x08B11EA0u, func_08B11EA0, Word);  // no comparable synthetic case yet
HOT201(0x08B1262Cu, func_08B1262C, Word);
HOT201(0x08B18F18u, func_08B18F18, Word);
HOT201(0x08B1AE1Cu, func_08B1AE1C, Word);
HOT201(0x08B1DE24u, func_08B1DE24, Word);
HOT201(0x08B209C4u, func_08B209C4, Word);
// HOT201(0x08B32138u, func_08B32138, Word);  // no comparable synthetic case yet
// HOT201(0x08B42618u, func_08B42618, Word);  // no comparable synthetic case yet
HOT201(0x08B48308u, func_08B48308, Word);
HOT201(0x08B55E30u, func_08B55E30, Word);
HOT201(0x08B61718u, func_08B61718, Word);
// HOT201(0x08B641D0u, func_08B641D0, Word);  // no comparable synthetic case yet
HOT201(0x08B7B6F0u, func_08B7B6F0, Word);
HOT201(0x08B95484u, func_08B95484, Word);
HOT201(0x08BDEDECu, func_08BDEDEC, Word);
// HOT201(0x08BE642Cu, func_08BE642C, Word);  // no comparable synthetic case yet
HOT201(0x08BE64BCu, func_08BE64BC, Word);
HOT201(0x08C15FE4u, func_08C15FE4, Word);
// HOT201(0x08C2045Cu, func_08C2045C, Word);  // no comparable synthetic case yet
HOT201(0x08C2E14Cu, func_08C2E14C, Word);
HOT201(0x08C40A80u, func_08C40A80, Word);
HOT201(0x08C4F70Cu, func_08C4F70C, Word);
HOT201(0x08C758FCu, func_08C758FC, Word);
