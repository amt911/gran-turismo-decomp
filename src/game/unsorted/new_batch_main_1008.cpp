// Main batch 1008: re-drafts of functions earlier batches registered (and that mismatched the original in the gate) or
// skipped twice as too hard, plus one that was left for a route that reaches it. Written from tools.disasm; each comment
// says what the gate saw (or why it was skipped) and what the asm says instead.
#include "gt/fpu.hpp"
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1008 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A guest call that leaves v0/v1/f0 as the callee left them (several of these read the callee's v0 next).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order):
// what the callee does not take keeps the value the caller had.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments).v0;
}
// A `lw v0, slot(vtable); jalr v0` call: the callee starts with v0 = its own address (call_indirect's rule).
u32 call_slot(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    return call_indirect(rt, ctx, target, arguments);
}
s32 signed_of(u32 value) { return static_cast<s32>(value); }
void copy_words(Runtime &rt, u32 to, u32 from, u32 words) {
    for (u32 index = 0u; index != words; ++index) put(rt, to + 4u * index, word(rt, from + 4u * index));
}
// An intrusive counted reference: the atomic `ll / sc` counter at +offset drops by one, and the caller destroys the
// object when the old value was 1.
u32 drop_count(Runtime &rt, u32 object, u32 offset) {
    const u32 address = object + offset;
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    return old;
}
// The PSP float-to-integer sequence (trunc.w.s with the 2^31 fix-up).
u32 float_to_u32(float value) {
    if (value >= 2147483648.0f) return static_cast<u32>(gt::trunc_word(value - 2147483648.0f)) | 0x80000000u;
    return static_cast<u32>(gt::trunc_word(value));
}
// A vertex colour from a byte: 0x<byte>FFFFFF, anything from 0x100 up opaque white.
u32 pack_alpha(float value) {
    const u32 index = float_to_u32(value);
    return index < 0x100u ? ((index << 24u) | 0x00FFFFFFu) : 0xFFFFFFFFu;
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// 0x08BF1298 (a0 = vector, a1 = position, a2 = count, a3 = value): the libstdc++ vector<36-byte element>::_M_fill_insert
// (nothing for count 0). vector is {begin, end, capacity}. With room (spare elements from end to capacity >= count) the
// value is copied to a 36-byte frame temporary (sp + 0xC); when count is below the elements after `position` the last
// `count` elements are constructed past the end (func_08BF0F5C), the middle is moved backwards one element at a time
// (32 bytes of float pairs and the word at +0x20, i.e. the whole element) and func_08BF0E34 fills the gap; else the
// surplus copies of the value are constructed at the end (func_08BF0FB4), the tail moved there (func_08BF100C) and the
// old range filled. Full: a block of size + max(size, count) elements (func_08A5BC20, the length check
// func_08B5ADDC(0x08CA43C8) beyond 0x071C71C7) receives the prefix (func_08BF0E8C), count copies of the value
// (func_08BF0EF0) and the tail, the old range is destroyed (func_08BF0F4C) and freed (func_08A5BC54) and begin / end /
// capacity updated. v0 = the last call's answer, or block + bytes on the full path.
// The earlier draft's byte count was 32 - 4 per element (0x1C) where the original builds 32 + 4 (0x24), so the full
// path allocated a block 8 bytes short per element.

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// 0x08B70F70 (a0 = lhs, a1 = rhs, a2 = out): the soft-float double add over the library's records of 0x18 bytes
// {class, sign, exponent, -, mantissa low at +0x10, mantissa high at +0x14}, where class below 2 is a NaN, 2 zero,
// 3 normal and 4 infinity. v0 is a pointer: the NaN operand itself for a class below 2, the infinity of either operand,
// the NaN record 0x08C966B0 when two infinities of different signs meet, the zero operand unless both are zero (then
// `out` with class 2 and the sign the two share), and `out` for two normals. There the exponents are compared: a
// distance of 64 or more drops the smaller mantissa (the answer takes the larger exponent); otherwise the smaller
// mantissa is shifted right by the distance, keeping the bits it drops in bit 0 of the low word. Equal signs add the two
// 64-bit mantissas, different signs subtract the smaller from the larger and negate a negative difference; the result is
// stored with its sign and the larger exponent, then normalized left while the high word minus one plus the carry of a
// non-zero low word stays under 0x0FFFFFFF (when it lands exactly on the limit the loop shifts once more only while the
// shifted low word is non-zero), and one right shift with the dropped bit kept runs when the high word is above
// 0x1FFFFFFF. The earlier draft tested the carry as `low == 0` and reused a stale value as the shift carry.

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// 0x08B28768 (a0 = self): one read step of the platform's binary stream reader. self[0x98] is cleared and, with the
// pending flag self[0x56] set, the virtual self[0][8] runs and func_08B272A0(self). Then self[0x30] = the mode table
// 0x08C93798[self[4]], the buffer is self[0x88] and its end self[0x88] + self[0x8C], consumed = self[0x68], left =
// self[0x6C]. With the pending flag still set the state self[8] selects a record read into the buffer: 1 needs 0xA bytes
// (func_08B28704 with self[0xC]), 2 needs 2 (func_08B27E00), 3 needs 8 (func_08B286BC), each advancing the buffer; a
// short buffer runs the virtual self[0][0xC] and answers 0. The credit loop (self[0x60], clamped to 0xFFFF, against
// `left`) stores the progress in self[0x5C..0x7C], asks func_08B28524(self) and walks the buffer by each credit until
// `left` is used up, summing into self[0x70]; self[0x58] says whether a record was completed (self[0x57] and the credit
// test decide). A completed record then runs func_08B27874(self, 0) and func_08B2797C(self), and the state 1
// (func_08B29E88) / 2 (func_08B27E80) answer is stored at self[0xA0] / self[0x9C] and written into the buffer when
// self[0x58] is set (8 bytes, then 4 more of self[0x70] / 4 bytes), little-endian, the low byte first. The virtual
// self[0][0xC] runs once more when a record was written, then self[0x98] = 1, self[0x94] = the bytes written since
// self[0x88] and v0 = 1; the failure paths answer 0. The earlier draft wrote both record halves big-endian (the original
// stores the low byte at +0 and the top byte at +3).

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// 0x088871DC (a0 = collection, a1 = argument, a2 = source, a3 = key): walks the collection's items 0 .. count-1.
// count = collection->vtable[0x24](collection); each item is asked as (out = {object @ +0x10, counted @ +0x14}) through
// collection->vtable[0x28](&out, collection, index). With an object, source->vtable[0x18](source, index) gives an entry
// whose virtual 0xC and 0x10 must both answer non-zero; then source->vtable[0x20](source, index) must answer non-zero
// (a zero skips the item, with source->vtable[0x24] still stored at frame +0x28), the key's own virtual 0x64 yields a
// value compared with the index (frame +0x24), an optional holder at collection + 0x24 fills frame +0x20, and the
// object's virtual 0x10 runs with seven arguments (a1 = the call's a1, a2 = the 0x20 answer, a3 = the 0x24 answer,
// t0 = the key, t1 = +0x20, t2 = +0x24). A global object (0x08CFFAAC) then gets the item's pair by address through its
// virtual 0x1C, and both counted references (the copy and the item's) are released. v0 ends as the last value the
// final pass left there (a callee's answer, 1 after a counter drop, 0 for no object) or the count when not positive. The earlier draft ran the body even when the 0x20
// answer was zero.
void func_088871DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 collection = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    const u32 key = ctx.gpr[7];
    if (source == 0u || key == 0u) return;  // v0 untouched, as the original's early return
    GuestFrame frame(ctx, 0x60u);
    const u32 count =
        call_slot(rt, ctx, word(rt, word(rt, collection) + 0x24u), {collection, argument, source, key});
    if (signed_of(count) <= 0) return;  // v0 = the count
    // v0 follows the original: each `ll / sc` drop leaves 1 there, and the last bnel does not run its delay slot.
    const auto release_pair = [&](u32 object) {
        ctx.gpr[2] = 1u;
        if (drop_count(rt, object, 4u) != 1u) return;
        (void)call_slot(rt, ctx, word(rt, word(rt, object) + 8u), {object});
        ctx.gpr[2] = 1u;
        if (drop_count(rt, object, 8u) != 1u) return;
        (void)call_slot(rt, ctx, word(rt, word(rt, object) + 0xCu), {object});
    };
    u32 index = 0u;
    while (index != count) {
        (void)call_slot(rt, ctx, word(rt, word(rt, collection) + 0x28u), {frame.at(0x10u), collection, index, key});
        const u32 item = word(rt, frame.at(0x10u));
        bool body = false;
        if (item == 0u) {
            ctx.gpr[2] = 0u;
        } else {
            const u32 entry = call_slot(rt, ctx, word(rt, word(rt, source) + 0x18u), {source, index, index, key});
            if (call_slot(rt, ctx, word(rt, word(rt, entry) + 0xCu), {entry, index, index, key}) != 0u &&
                call_slot(rt, ctx, word(rt, word(rt, entry) + 0x10u), {entry, index, index, key}) != 0u)
                body = true;
        }
        if (body) {
            const u32 selected = call_slot(rt, ctx, word(rt, word(rt, source) + 0x20u), {source, index, index, key});
            const u32 selected_other =
                call_slot(rt, ctx, word(rt, word(rt, source) + 0x24u), {source, index, index, key});
            put(rt, frame.at(0x28u), selected_other);
            if (selected != 0u) {
                put(rt, frame.at(0x20u), 0u);
                const u32 kind = call_slot(rt, ctx, word(rt, word(rt, key) + 0x64u), {key});
                put(rt, frame.at(0x24u), (index ^ kind) < 1u ? 1u : 0u);
                const u32 holder = word(rt, collection + 0x24u);
                if (holder != 0u) {
                    (void)call_slot(rt, ctx, word(rt, word(rt, holder) + 0xCu), {frame.at(8u), holder, index});
                    put(rt, frame.at(0x20u), word(rt, frame.at(8u)));
                    const u32 temporary = word(rt, frame.at(0xCu));
                    if (temporary != 0u) release_pair(temporary);
                }
                const u32 first = word(rt, frame.at(0x10u));
                (void)call_slot(rt, ctx, word(rt, word(rt, first) + 0x10u),
                                {first, argument, selected, selected_other, key, word(rt, frame.at(0x20u)),
                                 word(rt, frame.at(0x24u))});
                const u32 manager = word(rt, 0x08CFFAACu);
                put(rt, frame.at(0u), word(rt, frame.at(0x10u)));
                put(rt, frame.at(4u), word(rt, frame.at(0x14u)));
                const u32 counted = word(rt, frame.at(4u));
                if (counted != 0u) put(rt, counted + 4u, word(rt, counted + 4u) + 1u);
                (void)call_slot(rt, ctx, word(rt, word(rt, manager) + 0x1Cu), {manager, frame.at(0u)});
                const u32 temporary = word(rt, frame.at(4u));
                if (temporary != 0u) release_pair(temporary);
            }
        }
        const u32 item_counted = word(rt, frame.at(0x14u));
        if (item_counted != 0u) release_pair(item_counted);
        ++index;
    }
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------------------------------------------

} // namespace
} // namespace new_batch_main_1008
} // namespace gt::game

#define NEWMAIN1008(address, name, kind)                                                                               \
    GT_DECOMP(address, gt::game::new_batch_main_1008::name, gt::ReturnKind::kind)
NEWMAIN1008(0x088871DCu, func_088871DC, Word);
