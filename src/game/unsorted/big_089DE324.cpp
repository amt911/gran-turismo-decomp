// 0x089DE324: resizes one of two vectors of float pairs to an Adhoc list's length and fills it. Written by hand from tools.disasm.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089DE324 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using s32 = std::int32_t;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A `lw v1, 0(vtable); lw v0, slot(v1); jalr v0` call: v1 keeps the vtable and v0 the slot's address before the call,
// so a callee that never writes v0 answers its own address (as the original's caller then sees it).
GuestResult call_virtual_full(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    const u32 value = call_indirect(rt, ctx, function, arguments);
    return GuestResult{value, ctx.fpr[0], ctx.gpr[3], ctx.gpr[5]};
}
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    return call_virtual_full(rt, ctx, object, offset, arguments).v0;
}

// A virtual call whose answer is a float in $f0 (the slot the original then stores with swc1).
float call_virtual_value(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    (void)call_virtual(rt, ctx, object, offset, arguments);
    return ctx.fpr[0];
}

// ---- 0x089DE324 ----
// self = a0, holder = a1 (a pointer to the object). The bit is (self[0x140] ^ 0x100) >> 8 & 1, i.e. the selector between
// two 3-word vector blocks at self + 0x100 + 12 * bit: begin at +4, end at +8, capacity at +0xC. The object (asserted
// non-null through func_08A5BB7C) counts itself through its slot 0x7C; when that is 0 the vector is emptied (its three
// words moved to sp + 0x18 / 0x1C / 0x20, cleared in place, func_08BF0BF0(old begin, old end, sp) runs and a non-null old
// begin is freed by func_08B35254). Otherwise the vector is resized to that count (func_08BF1080(vector, begin + 8 *
// count) when it shrinks, else func_08BF1768(vector, count - elements, sp + 0x10)) and for every index i < count:
// object->slot0x84(sp + 0xC, object, i) and the object it hands back (sp + 0xC) -> slot0x84(sp + 8, it, 0), its
// slot0x54()'s float goes to entry[0] and func_08A5B9EC(sp + 8) releases it; then (sp + 0xC) -> slot0x84(sp + 4, it, 1),
// that one's slot0x54() float goes to entry[1] and func_08A5B9EC(sp + 4) and func_08A5B9EC(sp + 0xC) release both.
// entry = word(vector) + 8 * i, re-read from the vector each time.
void func_089DE324(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x70u);
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    put(rt, frame.at(0x30u), holder);
    const u32 bit = ((word(rt, self + 0x140u) ^ 0x100u) >> 8) & 1u;
    u32 object = word(rt, holder);
    if (object == 0u) (void)call(rt, ctx, 0x08A5BB7Cu, {0x08CA74F8u});
    const u32 count = call_virtual(rt, ctx, object, 0x7Cu, {object});
    const u32 base = self + 0x100u + bit * 12u;
    if (count == 0u) {
        put(rt, frame.at(0x18u), 0u);
        put(rt, frame.at(0x1Cu), 0u);
        put(rt, frame.at(0x20u), 0u);
        put(rt, frame.at(0x18u), word(rt, base + 4u));
        put(rt, base + 4u, 0u);
        put(rt, frame.at(0x1Cu), word(rt, base + 8u));
        put(rt, base + 8u, 0u);
        put(rt, frame.at(0x20u), word(rt, base + 0xCu));
        put(rt, base + 0xCu, 0u);
        ctx.gpr[2] = base; // the destroy loop leaves v0 alone for an empty range
        (void)call(rt, ctx, 0x08BF0BF0u, {word(rt, frame.at(0x18u)), word(rt, frame.at(0x1Cu)), frame.at(0u)});
        const u32 old_begin = word(rt, frame.at(0x18u));
        if (old_begin != 0u) (void)call(rt, ctx, 0x08B35254u, {old_begin});
        return;
    }
    const u32 vector = base + 4u;
    const u32 begin = word(rt, vector);
    // subu then sra by 3, but the count comparison the original makes is sltu
    const u32 elements = static_cast<u32>(static_cast<s32>(word(rt, vector + 4u) - begin) >> 3);
    if (count < elements)
        (void)call(rt, ctx, 0x08BF1080u, {vector, begin + count * 8u, word(rt, vector + 4u)});
    else
        (void)call(rt, ctx, 0x08BF1768u, {vector, word(rt, vector + 4u), count - elements, frame.at(0x10u)});
    for (u32 index = 0; index != count; ++index) {
        object = word(rt, word(rt, frame.at(0x30u)));
        if (object == 0u) (void)call(rt, ctx, 0x08A5BB7Cu, {0x08CA74F8u});
        (void)call_virtual(rt, ctx, object, 0x84u, {frame.at(0xCu), object, index});
        const u32 first_entry = word(rt, vector) + index * 8u;
        u32 current = word(rt, frame.at(0xCu));
        if (current == 0u) (void)call(rt, ctx, 0x08A5BB7Cu, {0x08CA74F8u});
        (void)call_virtual(rt, ctx, current, 0x84u, {frame.at(8u), current, 0u});
        const u32 value_holder = word(rt, frame.at(8u));
        if (value_holder == 0u) (void)call(rt, ctx, 0x08A5BB7Cu, {0x08CA74F8u});
        const float first_value = call_virtual_value(rt, ctx, value_holder, 0x54u, {value_holder});
        put_float(rt, first_entry, first_value);
        (void)call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
        const u32 second_entry = word(rt, vector) + index * 8u;
        const u32 writer = word(rt, frame.at(0xCu));
        if (writer == 0u) (void)call(rt, ctx, 0x08A5BB7Cu, {0x08CA74F8u});
        (void)call_virtual(rt, ctx, writer, 0x84u, {frame.at(4u), writer, 1u});
        const u32 second_holder = word(rt, frame.at(4u));
        if (second_holder == 0u) (void)call(rt, ctx, 0x08A5BB7Cu, {0x08CA74F8u});
        const float second_value = call_virtual_value(rt, ctx, second_holder, 0x54u, {second_holder});
        put_float(rt, second_entry + 4u, second_value);
        (void)call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
        (void)call(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
        ctx.gpr[2] = word(rt, frame.at(0x30u));  // the bne's delay slot: `lw v0, 0x30(sp)`, the holder
    }
}

} // namespace
} // namespace big_089DE324
} // namespace gt::game

GT_DECOMP(0x089DE324u, gt::game::big_089DE324::func_089DE324, gt::ReturnKind::Word);
