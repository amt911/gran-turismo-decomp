// shape_batch_37: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_37 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0 (and v1) as the callee did.
[[maybe_unused]] u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}

// The PSP FPU answers 0x7FC00000 for invalid operations, the host 0xFFC00000.
[[maybe_unused]] float psp_nan() { return std::bit_cast<float>(0x7FC00000u); }
[[maybe_unused]] float psp_add(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) != std::signbit(b)) return psp_nan();
    return a + b;
}
[[maybe_unused]] float psp_sub(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) == std::signbit(b)) return psp_nan();
    return a - b;
}
[[maybe_unused]] float psp_div(float a, float b) {
    if ((a == 0.0f && b == 0.0f) || (std::isinf(a) && std::isinf(b))) return psp_nan();
    return a / b;
}
[[maybe_unused]] float psp_sqrt(float a) { return a < 0.0f ? psp_nan() : std::sqrt(a); }
} // namespace

// Resets seven (0, 0, 1.0) triples.
void func_08915CF4(Runtime &rt, AllegrexContext &ctx) {
    u32 entry = ctx.gpr[4];
    for (u32 index = 0u; index < 7u; ++index) {
        put(rt, entry, 0u);
        put(rt, entry + 0x4u, 0u);
        put(rt, entry + 0x8u, 0x3F800000u);
        entry += 0xCu;
    }
    ctx.gpr[2] = 7u;
    ctx.gpr[3] = 7u;
}

// Clears the fields of a small record.
void func_08948CD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    rt.memory().store8(self + 0x13u, 0u);
    rt.memory().store8(self + 0x2u, 0u);
    rt.memory().store16(self + 0x4u, 0u);
    rt.memory().store8(self + 0x6u, 0u);
    rt.memory().store8(self + 0x7u, 0u);
    rt.memory().store16(self + 0x8u, 0u);
    rt.memory().store16(self + 0xAu, 0u);
    rt.memory().store16(self + 0xCu, 0u);
    rt.memory().store16(self + 0xEu, 0u);
    rt.memory().store16(self + 0x10u, 0u);
    rt.memory().store8(self + 0x12u, 0u);
}

// True when the member's state byte is 0 and its kind is 0 or 4.
void func_08955730(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = word(rt, ctx.gpr[4] + 0x8u);
    u32 result = 0u;
    if (rt.memory().load8(member + 0x2u) == 0u) {
        const s32 kind = static_cast<std::int8_t>(rt.memory().load8(member + 0x3u));
        if (kind == 0 || kind == 4) result = 1u;
    }
    ctx.gpr[2] = result;
}

// Element count of the vector picked by one flag bit.
void func_089DCAAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 which = (word(rt, self + 0x140u) >> 9) & 1u;
    const u32 list = self + which * 12u + 0x110u;
    const u32 begin = word(rt, list + 0xCu);
    const u32 end = word(rt, list + 0x10u);
    ctx.gpr[2] = static_cast<u32>(static_cast<s32>(end - begin) >> 4);
    ctx.gpr[3] = which * 12u + 0x110u;
}

// Element count of the vector picked by one flag bit.
void func_089DDE74(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 which = (word(rt, self + 0x140u) >> 8) & 1u;
    const u32 list = self + which * 12u + 0x100u;
    const u32 begin = word(rt, list + 0x4u);
    const u32 end = word(rt, list + 0x8u);
    ctx.gpr[2] = static_cast<u32>(static_cast<s32>(end - begin) >> 3);
    ctx.gpr[3] = which * 12u + 0x100u;
}

// Virtual call (slot +0x30) on the object a holder points to, or -1.
void func_08ABC5B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    ctx.gpr[6] = argument;
    const u32 object = holder != 0u ? word(rt, holder) : 0u;
    if (object == 0u) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    const u32 vtable = word(rt, object);
    const u32 method = word(rt, vtable + 0x30u);
    ctx.gpr[2] = vtable;
    gt::tail_call(ctx, method, {object, holder, argument});
}

// Steps through a range in blocks of 0x20 with a delay per block (only the registers change).
void func_08ACCDCC(Runtime &rt, AllegrexContext &ctx) {
    const s32 size = static_cast<s32>(ctx.gpr[5]);
    u32 offset = 0u;
    if (size > 0) {
        do {
            offset += 0x20u;
        } while (static_cast<s32>(offset) < size);
        ctx.gpr[2] = 0x20u;
    }
    ctx.gpr[3] = offset;
}

// Drops one entry of the 80-byte record list and passes the freed slot on.
void func_08AD1960(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    s32 count = static_cast<s32>(word(rt, self + 0x1C0u));
    if (count > 0) {
        --count;
        put(rt, self + 0x1C0u, static_cast<u32>(count));
    }
    const u32 index = static_cast<u32>(count);
    ctx.gpr[2] = index << 6;
    ctx.gpr[3] = self;
    gt::tail_call(ctx, 0x08B4E994u, {self, self + 0x40u, self + (index << 4) + (index << 6) + 0x80u});
}

// Signed half at +0x20 of the object found by name, or 0.
void func_08AE0B4C(Runtime &rt, AllegrexContext &ctx) {
    const GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, 0x08ADDCD4u, {ctx.gpr[4], 0x08C91208u});
    u32 result = 0u;
    if (found != 0u) result = static_cast<u32>(static_cast<std::int16_t>(rt.memory().load16(found + 0x20u)));
    ctx.gpr[2] = result;
    ctx.gpr[3] = result;
}

// Clears five global words.
void func_08AF7E54(Runtime &rt, AllegrexContext &ctx) {
    put(rt, 0x08D47290u, 0u);
    put(rt, 0x08D47278u, 0u);
    put(rt, 0x08D4727Cu, 0u);
    put(rt, 0x08D4728Cu, 0u);
    put(rt, 0x08D47288u, 0u);
}

// Gives a 12-byte slot a new key and refreshes it, unless it already has that key.
void func_08AF8858(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = ctx.gpr[6];
    const u32 slot = ctx.gpr[4] + ctx.gpr[5] * 12u;
    const u32 current = word(rt, slot);
    ctx.gpr[2] = current;
    ctx.gpr[3] = slot;
    ctx.gpr[4] = key;
    if (current == key) return;
    put(rt, slot + 0x4u, 0u);
    put(rt, slot, key);
    gt::tail_call(ctx, 0x08AF6CE0u, {key});
}

// Appends a node to the list at +0x1C and counts it.
void func_08B18E78(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 node = ctx.gpr[5];
    const u32 list = self + 0x1Cu;
    const u32 tail = word(rt, list + 0x4u);
    put(rt, list + 0x4u, node);
    if (tail != 0u) put(rt, tail, node);
    else put(rt, self + 0x1Cu, node);
    put(rt, node, 0u);
    const u32 count = word(rt, list + 0x8u) + 1u;
    put(rt, list + 0x8u, count);
    ctx.gpr[2] = count;
    ctx.gpr[3] = list;
}

// Inverts every word of the vector's storage.
void func_08B2A974(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 end = word(rt, self + 0x8u);
    u32 cursor = word(rt, self + 0x4u);
    const u32 last = end - 0x4u;
    while (!(last < cursor)) {
        put(rt, cursor, ~word(rt, cursor));
        cursor += 0x4u;
    }
    ctx.gpr[2] = self;
    ctx.gpr[3] = cursor;
}

// Copies four words, if there is a source.
void func_08B4CF50(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    if (source == 0u) return;
    const u32 x = word(rt, source);
    const u32 z = word(rt, source + 0x8u);
    const u32 y = word(rt, source + 0x4u);
    const u32 w = word(rt, source + 0xCu);
    put(rt, target, x);
    put(rt, target + 0xCu, w);
    put(rt, target + 0x8u, z);
    put(rt, target + 0x4u, y);
}

// Scales elements index and index + 2.
void func_08B4D15C(Runtime &rt, AllegrexContext &ctx) {
    const float scale = ctx.fpr[12];
    const u32 first = ctx.gpr[4] + (ctx.gpr[5] << 2);
    const float value = float_at(rt, first);
    const u32 second = first + 0x8u;
    put_float(rt, first, psp_mul(value, scale));
    put_float(rt, second, psp_mul(scale, float_at(rt, second)));
}

// Scales both floats of one pair.
void func_08B4D18C(Runtime &rt, AllegrexContext &ctx) {
    const float scale = ctx.fpr[12];
    const u32 first = ctx.gpr[4] + (ctx.gpr[5] << 3);
    const float value = float_at(rt, first);
    const u32 second = first + 0x4u;
    put_float(rt, first, psp_mul(value, scale));
    put_float(rt, second, psp_mul(scale, float_at(rt, second)));
}

// Counts the list nodes up to the given one whose first word is 1.
void func_08B5F7BC(Runtime &rt, AllegrexContext &ctx) {
    u32 node = ctx.gpr[4];
    const u32 last = ctx.gpr[5];
    u32 count = 0u;
    if (node != 0u) {
        for (;;) {
            if (word(rt, node) == 1u) ++count;
            if (node == last) break;
            node = word(rt, node + 0x4u);
        }
    }
    ctx.gpr[2] = count;
    ctx.gpr[3] = count;
}

// Constructor: vtable, six zero words, then the member at +0x1C.
void func_08C72E34(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CDBDF0u;
    ctx.gpr[3] = self;
    put(rt, self, 0x08CDBDF0u);
    put(rt, self + 0x4u, 0u);
    put(rt, self + 0x8u, 0u);
    put(rt, self + 0xCu, 0u);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x18u, 0u);
    gt::tail_call(ctx, 0x08B5E0ECu, {self + 0x1Cu});
}
// func_08C72E34 with other constants:
void func_08C72E64(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = 0x08CDBDF0u;
    ctx.gpr[3] = self;
    put(rt, self, 0x08CDBDF0u);
    put(rt, self + 0x4u, 0u);
    put(rt, self + 0x8u, 0u);
    put(rt, self + 0xCu, 0u);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x18u, 0u);
    gt::tail_call(ctx, 0x08B5E0ECu, {self + 0x1Cu});
}

// True when the address lies outside the string's buffer.
void func_08C738E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 data = word(rt, ctx.gpr[4]);
    const u32 address = ctx.gpr[5];
    u32 outside = 0u;
    if (address < data || data + word(rt, data - 0xCu) < address) outside = 1u;
    ctx.gpr[2] = outside;
    ctx.gpr[3] = outside;
}

// Returns five constants of a table through pointers.
void func_08866980(Runtime &rt, AllegrexContext &ctx) {
    put(rt, ctx.gpr[5], word(rt, 0x08CE2DF4u));
    put(rt, ctx.gpr[6], word(rt, 0x08CE2DF8u));
    put(rt, ctx.gpr[7], word(rt, 0x08CE2DFCu));
    put(rt, ctx.gpr[8], word(rt, 0x08CE2E00u));
    put(rt, ctx.gpr[9], word(rt, 0x08CE2E04u));
}

// Clears two 16-byte blocks of the member at +0x5C.
void func_08872514(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = word(rt, self + 0x5Cu);
    put(rt, first + 0x110u, 0u);
    put(rt, first + 0x11Cu, 0u);
    put(rt, first + 0x114u, 0u);
    put(rt, first + 0x118u, 0u);
    const u32 second = word(rt, self + 0x5Cu);
    put(rt, second + 0x120u, 0u);
    put(rt, second + 0x12Cu, 0u);
    put(rt, second + 0x124u, 0u);
    put(rt, second + 0x128u, 0u);
}

// Virtual call (slot +0xF4) on the member at +0x538.
void func_088ECE04(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 0x538u);
    const u32 value = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 third = ctx.gpr[7];
    const u32 vtable = word(rt, object);
    const u32 method = word(rt, vtable + 0xF4u);
    const u32 mode = value == 0xFFFFFFFFu ? 0u : 2u;
    ctx.gpr[2] = method;
    ctx.gpr[3] = vtable;
    gt::tail_call(ctx, method, {object, mode, value, 0xDu, second, third});
}

// Float property of the member at +4 (virtual slot +0x40), with a constant when there is none.
void func_08917624(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = word(rt, ctx.gpr[4] + 0x4u);
    ctx.fpr[0] = std::bit_cast<float>(0x3A83126Fu);
    ctx.gpr[2] = member;
    if (member == 0u) return;
    const u32 vtable = word(rt, member);
    const u32 method = word(rt, vtable + 0x40u);
    ctx.gpr[2] = vtable;
    ctx.gpr[3] = method;
    gt::tail_call(ctx, method, {member});
}

// Float property of the member at +4 (virtual slot +0x44), with a constant when there is none.
void func_08917658(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = word(rt, ctx.gpr[4] + 0x4u);
    ctx.fpr[0] = std::bit_cast<float>(0x3CBF258Cu);
    ctx.gpr[2] = member;
    if (member == 0u) return;
    const u32 vtable = word(rt, member);
    const u32 method = word(rt, vtable + 0x44u);
    ctx.gpr[2] = vtable;
    ctx.gpr[3] = method;
    gt::tail_call(ctx, method, {member});
}

// Float property of the member at +4 (virtual slot +0x4C), with a constant when there is none.
void func_089176B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = word(rt, ctx.gpr[4] + 0x4u);
    ctx.fpr[0] = std::bit_cast<float>(0x45ABE000u);
    ctx.gpr[2] = member;
    if (member == 0u) return;
    const u32 vtable = word(rt, member);
    const u32 method = word(rt, vtable + 0x4Cu);
    ctx.gpr[2] = vtable;
    ctx.gpr[3] = method;
    gt::tail_call(ctx, method, {member});
}

// True when the id is below 29 and in the set 0x1FFC6C3E.
void func_0892FB54(Runtime &rt, AllegrexContext &ctx) {
    const u32 id = ctx.gpr[4];
    const u32 member = (1u << (id & 31u)) & 0x1FFC6C3Eu;
    ctx.gpr[2] = (id < 0x1Du && member != 0u) ? 1u : 0u;
    ctx.gpr[3] = member;
}
// func_0892FB54 with other constants:
void func_0892FB88(Runtime &rt, AllegrexContext &ctx) {
    const u32 id = ctx.gpr[4];
    const u32 member = (1u << (id & 31u)) & 0x18DC2000u;
    ctx.gpr[2] = (id < 0x1Du && member != 0u) ? 1u : 0u;
    ctx.gpr[3] = member;
}

// True when the member's kind byte is in the set 0x7A.
void func_0895DC78(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = word(rt, ctx.gpr[4] + 0x8u);
    const u32 kind = rt.memory().load8(member + 0x4u);
    const u32 bit = (1u << (kind & 31u)) & 0x7Au;
    ctx.gpr[2] = (kind < 7u && bit != 0u) ? 1u : 0u;
    ctx.gpr[3] = kind < 7u ? 1u : 0u;
}

// Releases the member at +0x70, then frees its 12 bytes.
void func_08A8C06C(Runtime &rt, AllegrexContext &ctx) {
    u32 member = 0u;
    {
        const GuestFrame frame(ctx, 0x10u);
        member = word(rt, ctx.gpr[4] + 0x70u);
        call(rt, ctx, 0x08B5C094u, {member});
    }
    gt::tail_call(ctx, 0x08A5BC54u, {member, 0xCu, 0x4u});
}

// Passes a copy of the pair a2 points to, after two zero words.
void func_08AC08A0(Runtime &rt, AllegrexContext &ctx) {
    const GuestFrame frame(ctx, 0x20u);
    const u32 pair = ctx.gpr[6];
    const u32 second = word(rt, pair + 0x4u);
    const u32 first = word(rt, pair);
    put(rt, frame.at(0xCu), second);
    put(rt, frame.at(0x8u), first);
    put(rt, frame.at(0x0u), 0u);
    put(rt, frame.at(0x4u), 0u);
    call(rt, ctx, 0x08AC0880u, {ctx.gpr[4], ctx.gpr[5], frame.at(0x0u)});
}

// Stores a1 at +0x1A4 of the object found by name.
void func_08ADBCF4(Runtime &rt, AllegrexContext &ctx) {
    const GuestFrame frame(ctx, 0x10u);
    const u32 value = ctx.gpr[5];
    const u32 found = call(rt, ctx, 0x08ADB278u, {ctx.gpr[4], 0x08C90E40u});
    if (found != 0u) put(rt, found + 0x1A4u, value);
}

// The looked-up value when its flag bit is set, else a default string.
void func_08ADDA2C(Runtime &rt, AllegrexContext &ctx) {
    const GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08ADD8D8u, {ctx.gpr[4], ctx.gpr[5], frame.at(0x0u)});
    const u32 flag = word(rt, frame.at(0x0u)) & 1u;
    const u32 value = word(rt, frame.at(0x4u));
    ctx.gpr[2] = flag != 0u ? value : 0x08C90E14u;
    ctx.gpr[3] = flag;
}

// Forwards three arguments with a fixed id and name.
void func_08ADF518(Runtime &rt, AllegrexContext &ctx) {
    const GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08ADEBA0u, {0x4u, 0xFFFFFFFFu, ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], 0x08C91108u});
}

// Appends a 16-byte record to the table of the object a0 points to.
void func_08AF2AEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, ctx.gpr[4]);
    const u32 count = word(rt, table + 0xA4u);
    const u32 slot = table + (count << 4) + 0x60u;
    put(rt, table + 0xA4u, count + 1u);
    put(rt, slot + 0x4u, ctx.gpr[5]);
    put(rt, slot + 0x10u, ctx.gpr[8]);
    put(rt, slot + 0x8u, ctx.gpr[6]);
    put(rt, slot + 0xCu, ctx.gpr[7]);
    ctx.gpr[2] = slot;
    ctx.gpr[3] = count + 1u;
}

// True when the value lies in the global range.
void func_08AF7C24(Runtime &rt, AllegrexContext &ctx) {
    const s32 high_side = static_cast<s32>(ctx.gpr[4]);
    const s32 low_side = static_cast<s32>(ctx.gpr[4]);
    u32 inside = 1u;
    if (low_side < static_cast<s32>(word(rt, 0x08D47264u))) inside = 0u;
    else if (static_cast<s32>(word(rt, 0x08D47268u)) < high_side) inside = 0u;
    ctx.gpr[2] = inside;
    ctx.gpr[3] = inside;
}

// True when the interval [a0, a1] touches the global range.
void func_08AF7C58(Runtime &rt, AllegrexContext &ctx) {
    const s32 high_side = static_cast<s32>(ctx.gpr[4]);
    const s32 low_side = static_cast<s32>(ctx.gpr[5]);
    u32 inside = 1u;
    if (low_side < static_cast<s32>(word(rt, 0x08D47264u))) inside = 0u;
    else if (static_cast<s32>(word(rt, 0x08D47268u)) < high_side) inside = 0u;
    ctx.gpr[2] = inside;
    ctx.gpr[3] = inside;
}

// Sets the global range; -1 means unbounded on that side.
void func_08AF95B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 low = ctx.gpr[4] == 0xFFFFFFFFu ? 0x80000000u : ctx.gpr[4];
    const u32 high = ctx.gpr[5] == 0xFFFFFFFFu ? 0x7FFFFFFFu : ctx.gpr[5];
    put(rt, 0x08D47268u, high);
    put(rt, 0x08D47264u, low);
}

// Fills whichever of two signed words is negative from the other; true when the result is not negative.
void func_08B1BF4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 left = ctx.gpr[4];
    const u32 right = ctx.gpr[5];
    u32 first = word(rt, left);
    if (static_cast<s32>(first) < 0) {
        first = word(rt, right);
        put(rt, left, first);
    }
    if (static_cast<s32>(word(rt, right)) < 0) {
        put(rt, right, first);
        first = word(rt, left);
    }
    ctx.gpr[2] = (~first) >> 31;
    ctx.gpr[3] = first;
}

// Constructor from a pair of words.
void func_08B249A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    put(rt, self, 0x08CD9620u);
    put(rt, self + 0x4u, 0u);
    put(rt, self + 0x8u, 0u);
    put(rt, self + 0xCu, 0u);
    const u32 first = word(rt, source);
    put(rt, self + 0x14u, 1u);
    put(rt, self + 0x10u, first);
    const u32 second = word(rt, source + 0x4u);
    put(rt, self + 0x18u, second);
    ctx.gpr[2] = second;
    ctx.gpr[3] = first;
}
// func_08B249A4 with other constants:
void func_08B249D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    put(rt, self, 0x08CD9620u);
    put(rt, self + 0x4u, 0u);
    put(rt, self + 0x8u, 0u);
    put(rt, self + 0xCu, 0u);
    const u32 first = word(rt, source);
    put(rt, self + 0x14u, 1u);
    put(rt, self + 0x10u, first);
    const u32 second = word(rt, source + 0x4u);
    put(rt, self + 0x18u, second);
    ctx.gpr[2] = second;
    ctx.gpr[3] = first;
}

// Clamps the float at +8 to [f12, f13].
void func_08B28EA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    float value = float_at(rt, self + 0x8u);
    if (value < ctx.fpr[12]) {
        value = ctx.fpr[12];
        put_float(rt, self + 0x8u, ctx.fpr[12]);
    }
    if (ctx.fpr[13] < value) put_float(rt, self + 0x8u, ctx.fpr[13]);
    ctx.gpr[2] = self;
}

// Runs the three shutdown steps of a global object.
void func_08B2EA94(Runtime &rt, AllegrexContext &ctx) {
    {
        const GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B34888u, {0x08D690C4u});
        call(rt, ctx, 0x08B34C1Cu, {0x08D690C4u});
    }
    gt::tail_call(ctx, 0x08B34B24u, {0x08D690C4u});
}

// Adds a scalar to the four floats.
void func_08B4A638(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float scalar = ctx.fpr[12];
    const float x = float_at(rt, self);
    const float y = float_at(rt, self + 0x4u);
    const float z = float_at(rt, self + 0x8u);
    const float w = float_at(rt, self + 0xCu);
    const float new_x = psp_add(x, scalar);
    const float new_y = psp_add(scalar, y);
    const float new_w = psp_add(scalar, w);
    const float new_z = psp_add(scalar, z);
    put_float(rt, self, new_x);
    put_float(rt, self + 0xCu, new_w);
    put_float(rt, self + 0x4u, new_y);
    put_float(rt, self + 0x8u, new_z);
}

// Subtracts a scalar from the four floats.
void func_08B4A66C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float scalar = ctx.fpr[12];
    const float x = float_at(rt, self);
    const float y = float_at(rt, self + 0x4u);
    const float z = float_at(rt, self + 0x8u);
    const float w = float_at(rt, self + 0xCu);
    const float new_x = psp_sub(x, scalar);
    const float new_y = psp_sub(y, scalar);
    const float new_w = psp_sub(w, scalar);
    const float new_z = psp_sub(z, scalar);
    put_float(rt, self, new_x);
    put_float(rt, self + 0xCu, new_w);
    put_float(rt, self + 0x4u, new_y);
    put_float(rt, self + 0x8u, new_z);
}

// Component-wise product of two 3-vectors.
void func_08B4AA9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 left = ctx.gpr[5];
    const u32 right = ctx.gpr[6];
    const float right_x = float_at(rt, right);
    const float left_x = float_at(rt, left);
    put_float(rt, out, psp_mul(left_x, right_x));
    const float right_y = float_at(rt, right + 0x4u);
    const float left_y = float_at(rt, left + 0x4u);
    put_float(rt, out + 0x4u, psp_mul(left_y, right_y));
    const float left_z = float_at(rt, left + 0x8u);
    const float right_z = float_at(rt, right + 0x8u);
    put_float(rt, out + 0x8u, psp_mul(left_z, right_z));
}

// Component-wise quotient of two 3-vectors. Plain division: the recompiled original keeps the host's NaN for 0/0.
void func_08B4AAD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 left = ctx.gpr[5];
    const u32 right = ctx.gpr[6];
    const float right_x = float_at(rt, right);
    const float left_x = float_at(rt, left);
    put_float(rt, out, left_x / right_x);
    const float right_y = float_at(rt, right + 0x4u);
    const float left_y = float_at(rt, left + 0x4u);
    put_float(rt, out + 0x4u, left_y / right_y);
    const float left_z = float_at(rt, left + 0x8u);
    const float right_z = float_at(rt, right + 0x8u);
    put_float(rt, out + 0x8u, left_z / right_z);
}

// Transposes the 3x3 part of a matrix with 4-word rows.
void func_08B4D400(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 at_0c = word(rt, self + 0xCu);
    const u32 at_18 = word(rt, self + 0x18u);
    const u32 at_1c = word(rt, self + 0x1Cu);
    const u32 at_04 = word(rt, self + 0x4u);
    const u32 at_08 = word(rt, self + 0x8u);
    const u32 at_14 = word(rt, self + 0x14u);
    put(rt, self + 0xCu, at_04);
    put(rt, self + 0x14u, at_1c);
    put(rt, self + 0x18u, at_08);
    put(rt, self + 0x4u, at_0c);
    put(rt, self + 0x1Cu, at_14);
    put(rt, self + 0x8u, at_18);
}

// Sets fields of the graphics state and hands it to the update routine.
void func_08B5946C(Runtime &rt, AllegrexContext &ctx) {
    const u32 flags = rt.memory().load16(0x08D6CE00u + 0xFF8u) | 0x7u;
    put(rt, 0x08D6CE00u + 0x6Cu, 0xFFFu);
    put(rt, 0x08D6CE00u + 0x44u, 0x0003FFFFu);
    rt.memory().store16(0x08D6CE00u + 0xFF8u, static_cast<std::uint16_t>(flags));
    ctx.gpr[2] = 0x0003FFFFu;
    ctx.gpr[3] = 0x08D6CE00u;
    gt::tail_call(ctx, 0x08B59118u, {0x08D6CE00u, 0xFFFu, 0xFFFu, flags});
}

// Constructor: base class, then the handler at +0x18.
void func_08C3C65C(Runtime &rt, AllegrexContext &ctx) {
    const GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08B0C304u, {self});
    put(rt, self + 0x18u, 0x08AC0290u);
    put(rt, self + 0x1Cu, 0u);
    ctx.gpr[2] = 0x08AC0290u;
}

// Next byte of a buffered stream; the virtual refill (slot +0x28) when it is empty.
void func_08C7303C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 cursor = word(rt, self + 0x8u);
    if (cursor < word(rt, self + 0xCu)) {
        ctx.gpr[2] = rt.memory().load8(cursor);
        put(rt, self + 0x8u, cursor + 1u);
        return;
    }
    const u32 vtable = word(rt, self);
    const u32 method = word(rt, vtable + 0x28u);
    ctx.gpr[2] = method;
    ctx.gpr[3] = vtable;
    gt::tail_call(ctx, method, {self, cursor, cursor + 1u});
}

// Counts a half-word counter up to the limit, wrapping to 0 if asked.
void func_0886B510(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = word(rt, ctx.gpr[4] + 0x4u) + (ctx.gpr[5] << 1);
    const u32 limit = ctx.gpr[6] & 0xFFFFu;
    const u32 wrap = ctx.gpr[7] & 0xFFu;
    const u32 count = rt.memory().load16(slot + 0x330u);
    if (count != limit) rt.memory().store16(slot + 0x330u, static_cast<std::uint16_t>(count + 1u));
    else if (wrap != 0u) rt.memory().store16(slot + 0x330u, 0u);
    ctx.gpr[2] = count;
    ctx.gpr[3] = count + 1u;
}

// Counts a half-word counter down to 0, wrapping to the limit if asked.
void func_0886B548(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = word(rt, ctx.gpr[4] + 0x4u) + (ctx.gpr[5] << 1);
    const u32 limit = ctx.gpr[6] & 0xFFFFu;
    const u32 wrap = ctx.gpr[7] & 0xFFu;
    const u32 count = rt.memory().load16(slot + 0x330u);
    if (count != 0u) rt.memory().store16(slot + 0x330u, static_cast<std::uint16_t>(count - 1u));
    else if (wrap != 0u) rt.memory().store16(slot + 0x330u, static_cast<std::uint16_t>(limit));
    ctx.gpr[2] = count - 1u;
    ctx.gpr[3] = count;
}

// a0[0x10] * |a1| / a2[0xC].
void func_088F6DC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = ctx.gpr[5];
    const float x = float_at(rt, vector);
    const float y = float_at(rt, vector + 0x4u);
    const float z = float_at(rt, vector + 0x8u);
    const float factor = float_at(rt, ctx.gpr[4] + 0x10u);
    const float divisor = float_at(rt, ctx.gpr[6] + 0xCu);
    const float length = psp_sqrt(psp_add(psp_add(psp_mul(x, x), psp_mul(y, y)), psp_mul(z, z)));
    ctx.fpr[0] = psp_mul(factor, length) / divisor;
}

// Half-word of the indexed entry in the blob after the pointer table, or 0.
void func_08937D58(Runtime &rt, AllegrexContext &ctx) {
    const u32 blob = word(rt, ctx.gpr[4] + 0x4u);
    const u32 index = ctx.gpr[5];
    const u32 count = word(rt, blob + 0x4u);
    const u32 entry = blob + (index << 2);
    u32 result = 0u;
    if (index < count) {
        const u32 offset = (count << 2) + word(rt, entry + 0x10u);
        result = rt.memory().load16(blob + offset + 0x10u);
    }
    ctx.gpr[2] = result;
    ctx.gpr[3] = entry;
}

// Formats the object's 64-bit value.
void func_08985DE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    u32 low = 0u;
    u32 high = 0u;
    {
        const GuestFrame frame(ctx, 0x10u);
        low = call(rt, ctx, 0x08B70F28u, {object});
        high = ctx.gpr[3];
    }
    gt::tail_call(ctx, 0x089EC820u, {object, 0x08CA38E4u, low, high});
}

// Sets the two corners of a rectangle from position and size.
void func_089E0440(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float right = psp_add(ctx.fpr[12], ctx.fpr[14]);
    const float bottom = psp_add(ctx.fpr[13], ctx.fpr[15]);
    const float left = psp_add(ctx.fpr[12], 0.0f);
    const float top = psp_add(ctx.fpr[13], 0.0f);
    ctx.fpr[0] = 0.0f;
    ctx.fpr[12] = left;
    ctx.fpr[13] = top;
    ctx.fpr[14] = right;
    ctx.fpr[15] = bottom;
    put_float(rt, self + 0x1F8u, right);
    put_float(rt, self + 0x204u, bottom);
    put_float(rt, self + 0x1F4u, top);
    put_float(rt, self + 0x200u, left);
    put_float(rt, self + 0x1E8u, left);
    put_float(rt, self + 0x1ECu, top);
    put_float(rt, self + 0x1F0u, right);
    put_float(rt, self + 0x1FCu, bottom);
    gt::tail_call(ctx, 0x089E00E4u, {self});
}

// Pads the arena at a0 up to the requested alignment.
void func_08AD9074(Runtime &rt, AllegrexContext &ctx) {
    const GuestFrame frame(ctx, 0x10u);
    const u32 alignment = ctx.gpr[5];
    const u32 position = word(rt, ctx.gpr[4] + 0x4u);
    const u32 padding = ((position + alignment - 1u) & (0u - alignment)) - position;
    ctx.gpr[2] = 0u - alignment;
    ctx.gpr[3] = position;
    call(rt, ctx, 0x08AD8F88u, {ctx.gpr[4], 0u, padding});
}

// Word +0x8C of the entry (id, kind) of the global table; only kinds below 3 have one.
void func_08AE9728(Runtime &rt, AllegrexContext &ctx) {
    const u32 id = ctx.gpr[4];
    const u32 kind = ctx.gpr[5];
    u32 result = 0u;
    if (id < 0x20u) {
        const u32 offset = ((kind << 5) + id) << 4;
        ctx.gpr[3] = offset;
        if (kind < 3u) result = word(rt, offset + 0x08D40A38u + 0x8Cu);
    }
    ctx.gpr[2] = result;
}
// func_08AE9728 with other constants:
void func_08AE9760(Runtime &rt, AllegrexContext &ctx) {
    const u32 id = ctx.gpr[4];
    const u32 kind = ctx.gpr[5];
    u32 result = 0u;
    if (id < 0x20u) {
        const u32 offset = ((kind << 5) + id) << 4;
        ctx.gpr[3] = offset;
        if (kind < 3u) result = word(rt, offset + 0x08D40A38u + 0x90u);
    }
    ctx.gpr[2] = result;
}

// UTF-8 length of a UTF-16 string.
void func_08B1ADE4(Runtime &rt, AllegrexContext &ctx) {
    u32 text = ctx.gpr[4];
    u32 unit = rt.memory().load16(text);
    u32 length = 0u;
    while (unit != 0u) {
        text += 0x2u;
        const u32 bytes = 3u - (unit < 0x800u ? 1u : 0u) - (unit < 0x80u ? 1u : 0u);
        unit = rt.memory().load16(text);
        length += bytes;
    }
    ctx.gpr[2] = length;
}

// Takes up to a1 bytes from a ring buffer's read position and returns how many.
void func_08B24B14(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 limit = word(rt, self + 0xCu);
    u32 position = word(rt, self + 0x8u);
    u32 amount = ctx.gpr[5];
    if (limit < amount) amount = limit;
    if (position < amount) position += word(rt, self + 0x18u);
    put(rt, self + 0x8u, position - amount);
    ctx.gpr[2] = amount;
    ctx.gpr[3] = position - amount;
}
} // namespace shape_batch_37
} // namespace gt::game

#define SHAPE37(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_37::name, gt::ReturnKind::kind)

SHAPE37(0x08915CF4u, func_08915CF4, Word);
SHAPE37(0x08948CD4u, func_08948CD4, Void);
SHAPE37(0x08955730u, func_08955730, Word);
SHAPE37(0x089DCAACu, func_089DCAAC, Word);
SHAPE37(0x089DDE74u, func_089DDE74, Word);
SHAPE37(0x08ABC5B0u, func_08ABC5B0, Word);
SHAPE37(0x08ACCDCCu, func_08ACCDCC, Word);
SHAPE37(0x08AD1960u, func_08AD1960, Word);
SHAPE37(0x08AE0B4Cu, func_08AE0B4C, Word);
SHAPE37(0x08AF7E54u, func_08AF7E54, Void);
SHAPE37(0x08AF8858u, func_08AF8858, Word);
SHAPE37(0x08B18E78u, func_08B18E78, Word);
SHAPE37(0x08B2A974u, func_08B2A974, Word);
SHAPE37(0x08B4CF50u, func_08B4CF50, Void);
SHAPE37(0x08B4D15Cu, func_08B4D15C, Void);
SHAPE37(0x08B4D18Cu, func_08B4D18C, Void);
SHAPE37(0x08B5F7BCu, func_08B5F7BC, Word);
SHAPE37(0x08C72E34u, func_08C72E34, Word);
SHAPE37(0x08C72E64u, func_08C72E64, Word);
SHAPE37(0x08C738E8u, func_08C738E8, Word);
SHAPE37(0x08866980u, func_08866980, Void);
SHAPE37(0x08872514u, func_08872514, Void);
SHAPE37(0x088ECE04u, func_088ECE04, Word);
SHAPE37(0x08917624u, func_08917624, Float);
SHAPE37(0x08917658u, func_08917658, Float);
SHAPE37(0x089176B8u, func_089176B8, Float);
SHAPE37(0x0892FB54u, func_0892FB54, Word);
SHAPE37(0x0892FB88u, func_0892FB88, Word);
SHAPE37(0x0895DC78u, func_0895DC78, Word);
SHAPE37(0x08A8C06Cu, func_08A8C06C, Word);
SHAPE37(0x08AC08A0u, func_08AC08A0, Word);
SHAPE37(0x08ADBCF4u, func_08ADBCF4, Word);
SHAPE37(0x08ADDA2Cu, func_08ADDA2C, Word);
SHAPE37(0x08ADF518u, func_08ADF518, Word);
SHAPE37(0x08AF2AECu, func_08AF2AEC, Word);
SHAPE37(0x08AF7C24u, func_08AF7C24, Word);
SHAPE37(0x08AF7C58u, func_08AF7C58, Word);
SHAPE37(0x08AF95B4u, func_08AF95B4, Void);
SHAPE37(0x08B1BF4Cu, func_08B1BF4C, Word);
SHAPE37(0x08B249A4u, func_08B249A4, Word);
SHAPE37(0x08B249D8u, func_08B249D8, Word);
SHAPE37(0x08B28EA0u, func_08B28EA0, Word);
SHAPE37(0x08B2EA94u, func_08B2EA94, Word);
SHAPE37(0x08B4A638u, func_08B4A638, Void);
SHAPE37(0x08B4A66Cu, func_08B4A66C, Void);
SHAPE37(0x08B4AA9Cu, func_08B4AA9C, Void);
SHAPE37(0x08B4AAD0u, func_08B4AAD0, Void);
SHAPE37(0x08B4D400u, func_08B4D400, Void);
SHAPE37(0x08B5946Cu, func_08B5946C, Word);
SHAPE37(0x08C3C65Cu, func_08C3C65C, Word);
SHAPE37(0x08C7303Cu, func_08C7303C, Word);
SHAPE37(0x0886B510u, func_0886B510, Word);
SHAPE37(0x0886B548u, func_0886B548, Word);
SHAPE37(0x088F6DC4u, func_088F6DC4, Float);
SHAPE37(0x08937D58u, func_08937D58, Word);
SHAPE37(0x08985DE4u, func_08985DE4, Word);
SHAPE37(0x089E0440u, func_089E0440, Word);
SHAPE37(0x08AD9074u, func_08AD9074, Word);
SHAPE37(0x08AE9728u, func_08AE9728, Word);
SHAPE37(0x08AE9760u, func_08AE9760, Word);
SHAPE37(0x08B1ADE4u, func_08B1ADE4, Word);
SHAPE37(0x08B24B14u, func_08B24B14, Word);
