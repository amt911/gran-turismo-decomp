// New batch (main session, 936): the functions left over from main-session batch 8 plus the ones two drafters skipped, written
// as structured C from `tools.disasm`. Nothing here is verified yet: the synthetic cases and the differential gate come later.
//
// The batch is four repeated families and a few singletons:
//  - five insert-range helpers: mask the low one or two bits of (end - start), call one segment move with (start, end,
//    this->4 - end), call the family's own move with ((this->4 - end) + start, this->4, sp), subtract the masked size
//    from this->4 and return start;
//  - nine Adhoc comparison helpers: read `this + 0x14` (signed byte/half or a word), ask the object at a3[0] through its
//    vtable, compare (xor ==/!= for the equality ones, `>=` in the field's own signedness, or a signed product), build an
//    Adhoc bool/int/day object into a stack holder and reset the caller's holder from it;
//  - eleven "get an object, test one field, emit a bool/int into a holder" forwarders: an out/struct-return getter fills
//    a stack slot, one field of the answer is turned into 0/1 (or masked) and built into a holder, which is then assigned
//    to the caller's holder and both stack holders are destroyed;
//  - the 0x28-byte element copy (vtable word + two words + eight floats per element) and the 0x34-byte block copy.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_936 {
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

// A guest call with float arguments ($f12, $f13) and a float result ($f0); v0/v1/f0 stay in the registers as after the jal.
u32 call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

// The insert-range helper family (a0 = object, a1 = start, a2 = end). `mask_bits` is the width of the original's
// `ins $s0, $zero, 0, N` (N bits of end - start cleared); `move` is the family's own segment move.
void insert_range(Runtime &rt, AllegrexContext &ctx, u32 move, u32 mask_bits) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 start = ctx.gpr[5];
    const u32 end = ctx.gpr[6];
    const u32 masked = (end - start) & ~((1u << mask_bits) - 1u);
    const u32 tail = word(rt, self + 4u) - end;
    call(rt, ctx, 0x08B79BACu, {start, end, tail});
    call(rt, ctx, move, {tail + start, word(rt, self + 4u), frame.at(0u)});
    put(rt, self + 4u, word(rt, self + 4u) - masked);
    ctx.gpr[2] = start;
}

// 0x08BE6CC4 (a0 = first, a1 = end, a2 = destination): a linear copy of 0x28-byte elements, each with the vtable word
// 0x08CCE6E0 at +0 and the two words/four floats at +4..+0x24 copied. The destination pointer advances with the source and
// is what v0 ends as (so the empty range answers the destination it started from, a non-empty one destination + 0x28 * n).
void copy_elements_28(Runtime &rt, AllegrexContext &ctx) {
    u32 source = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    u32 destination = ctx.gpr[6];
    if (source == end) {
        ctx.gpr[2] = destination;
        return;
    }
    u32 out = destination;
    for (;;) {
        if (out != 0u) {
            const float f0 = float_at(rt, source + 0xCu);
            const float f1 = float_at(rt, source + 0x10u);
            const u32 word4 = word(rt, source + 4u);
            const u32 word8 = word(rt, source + 8u);
            const float f2 = float_at(rt, source + 0x14u);
            const float f3 = float_at(rt, source + 0x18u);
            const float f4 = float_at(rt, source + 0x1Cu);
            put(rt, out + 4u, word4);
            put(rt, out + 8u, word8);
            put_float(rt, out + 0xCu, f0);
            put_float(rt, out + 0x10u, f1);
            put_float(rt, out + 0x14u, f2);
            put_float(rt, out + 0x18u, f3);
            put_float(rt, out + 0x1Cu, f4);
            const float tail1 = float_at(rt, source + 0x24u);
            const float tail0 = float_at(rt, source + 0x20u);
            put(rt, out, 0x08CCE6E0u);
            put_float(rt, out + 0x20u, tail0);
            put_float(rt, out + 0x24u, tail1);
        }
        source += 0x28u;
        out += 0x28u;
        if (source == end) break;
    }
    ctx.gpr[2] = out;
}

// 0x08804028: the one-shot static initialiser. It returns early when the byte at 0x08CE1400 is set (v0 = that byte),
// otherwise it walks the constructor table the pointer at 0x08CDC504 walks (calling each entry, advancing the cursor
// before each call), then calls 0x08B76A84 with 0x08C7C430 and sets both the byte and v0 to 1.

// 0x0885BF5C (a0 = object): resets the object at a0->4, waits 0x493E0 cycles, writes -1 into a0->0's +0x10, then walks
// the entries of a0->4 until one answers 0 (the counter advances) or a non-zero one is found, whose index goes to +0x10.
// v0 = 1 on every non-faulting exit.

// 0x088A2A64 (a0 = object, a1 = source): locks a0->4 + 4, copies 0x34 bytes from a1 into this + 0x44, sets the byte at
// +0x78 and unlocks a0->4 + 4 in a tail call; v0 = 1.

// 0x088A5E5C (a0 = object, a1 = holder): resets the object at a0[0], starts a nine-entry walk on a1, then calls
// 0x0892C4B8 for each index with the word at a0[0] + 0x4C0, the index, index + 0x64 and -1; a tail call finishes with a0[0].

// 0x089A3FEC (a0 = output holder): the getter 0x089A354C fills sp + 4; bit 9 of the answer's +0x138 goes through
// 0x08A85B1C into sp, which is assigned to a0 when they differ; both holders are destroyed.

// 0x089A4070 (a0 = object): constructs the member at +0x13C, self-links it, sets up the two-word virtual-call argument
// block on the stack, calls the object's vtable slot 0x134 with it, then 0x089A3130; a zero answer runs 0x089A3868 with
// 1 and two zero floats.

// 0x089D57EC (a0 = output holder): the getter 0x089D57AC fills sp, the byte at the answer's +0x3C becomes a bool through
// 0x08A85B1C into sp + 4, which is assigned to a0 when they differ; both holders are destroyed.

// 0x089D6070 (a0 = output holder): the same shape with the getter 0x089D5DF4 and the low nibble of the answer's +0x2C.

// 0x089FD8B0 (a0 = object): the destructor shape. Stores the vtable at +0, then walks the list whose head is the word at
// +0x10 and whose sentinel is this + 8: each node's object at +0x14 is released through its vtable slot 4 and the node
// itself through 0x08B5F100, which answers the next node. Ends in a tail call on this + 4 with this + 0xC.

// 0x08A122E0 / 0x08A12364 (a0 = output holder): the getter 0x08A12150 fills sp + 4; the byte at `offset` of the answer
// becomes a bool through 0x08A85B1C into sp, which is assigned to a0 when they differ; both holders are destroyed.
void forward_flag_byte(Runtime &rt, AllegrexContext &ctx, u32 offset) {
    GuestFrame frame(ctx, 0x20u);
    const u32 out = ctx.gpr[4];
    call(rt, ctx, 0x08A12150u, {frame.at(4u)});
    const u32 object = word(rt, frame.at(4u));
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA9930u});
    const u32 flag = rt.memory().load8(object + offset);
    call(rt, ctx, 0x08A85B1Cu, {frame.at(0u), flag != 0u ? 1u : 0u});
    if (out != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
}

// The Adhoc comparison family's field kinds and comparisons.
enum class Field { Byte, Half, Word };
enum class Compare { Equal, NotEqual, FieldAtLeast, ResultAtLeast, Product };

u32 load_field(Runtime &rt, u32 address, Field field) {
    switch (field) {
    case Field::Byte: return static_cast<u32>(signed_byte(rt, address));
    case Field::Half: return static_cast<u32>(signed_half(rt, address));
    case Field::Word: return word(rt, address);
    }
    return 0u;
}

// The Adhoc comparison family: `this + 0x14` holds the left operand (lb/lh sign-extended, lw as is), a3[0] is an object
// asked through its vtable slot `slot`, and a1 is the caller's holder. The comparison result goes through `emit` into a
// stack holder, which is then assigned to a1 and destroyed. `slot` 0x4C uses sltu, 0x38 slt (both halves sign-extended).
void compare_field(Runtime &rt, AllegrexContext &ctx, u32 slot, Field field, Compare op, u32 message, u32 emit) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 object = word(rt, ctx.gpr[7]);
    const u32 value = load_field(rt, self + 0x14u, field);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {message});
    const u32 table = word(rt, object);
    const u32 answer = call_indirect(rt, ctx, word(rt, table + slot), {object});
    u32 argument = 0u;
    const bool signed_order = field == Field::Half;
    switch (op) {
    case Compare::Equal: argument = (value ^ answer) == 0u ? 1u : 0u; break;
    case Compare::NotEqual: argument = (value ^ answer) != 0u ? 1u : 0u; break;
    case Compare::FieldAtLeast:
        argument = signed_order ? (static_cast<s32>(value) >= static_cast<s32>(answer) ? 1u : 0u)
                                : (value >= answer ? 1u : 0u);
        break;
    case Compare::ResultAtLeast:
        argument = signed_order ? (static_cast<s32>(answer) >= static_cast<s32>(value) ? 1u : 0u)
                                : (answer >= value ? 1u : 0u);
        break;
    case Compare::Product: argument = static_cast<u32>(static_cast<s32>(value) * static_cast<s32>(answer)); break;
    }
    call(rt, ctx, emit, {frame.at(0u), argument});
    if (out != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// 0x08A61E58 (a0 = output holder): the getter 0x08A61C18 fills sp, the word at the answer's +0x50 becomes a bool through
// 0x08A97A6C into sp + 4, which is assigned to a0 when they differ; both holders are destroyed.

// 0x08A78BE8 (a0 = output holder, a1 = holder): a1[0] is asked through its vtable slot 0x24, the answer goes on the stack
// and 0x08A924F0 builds into sp + 4 from it; that is assigned to a0 when they differ and destroyed.

// 0x08A815B8 (a0 = output holder): the getter 0x08A810F4 fills sp, `word(answer + 0x28) < 1` goes through 0x08A97A6C into
// sp + 4, which is assigned to a0 when they differ; both holders are destroyed.

// A derived constructor: two vtable stores, the base constructor on this + 4, an RTTI/offset word fix-up, then the second
// base's constructor on this + 0xA8 and a chain constructor in a tail call.

void func_08BBB908(Runtime &rt, AllegrexContext &ctx) { insert_range(rt, ctx, 0x08BBB8F8u, 2u); }
void func_08C49930(Runtime &rt, AllegrexContext &ctx) { insert_range(rt, ctx, 0x08C46F94u, 1u); }






} // namespace
} // namespace new_batch_main_936
} // namespace gt::game

#define NEW936(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_936::name, gt::ReturnKind::kind)
NEW936(0x08BBB908u, func_08BBB908, Word);
NEW936(0x08C49930u, func_08C49930, Word);
