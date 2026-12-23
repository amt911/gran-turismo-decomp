// Structured rewrites of functions from 0882EB50 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0882EB50 {

using namespace gt::game::structured;

namespace {

// Boxes `number` in the holder at `temp`, assigns it to the array slot and releases the temporary.
static void store_integer_r501(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 number, u32 temp) {
    call(rt, ctx, 0x08A85B1Cu, {temp, number});
    if (slot != temp) call(rt, ctx, 0x08A5BAD8u, {slot, word(rt, temp)});
    call(rt, ctx, 0x08A5B9ECu, {temp});
}

// The integer of a script value (virtual +0x3C); a null value is reported first.
static u32 integer_of_r501(Runtime &rt, AllegrexContext &ctx, u32 value) {
    if (value == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CA54u});
    return call_virtual(rt, ctx, value, 0x3Cu, {value});
}

} // namespace

// (out, count, value): with count > 0 loads the spec of the car `value` names and puts into `out` a text: the default one, or the
// entry of a five-name table chosen by 0x08932890.
void func_0883C5BC(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 table = 0x08C8832Cu;
    constexpr u32 empty_text = 0x08D74FD0u;
    const u32 out = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 value = argument(ctx, 2);
    const u32 name0 = word(rt, table), name1 = word(rt, table + 4u), name2 = word(rt, table + 8u);
    const u32 name3 = word(rt, table + 0xCu), name4 = word(rt, table + 0x10u);
    GuestFrame frame(ctx, 0x1D0u);
    put(rt, frame.at(0x14u), name0);
    put(rt, frame.at(0x18u), name1);
    put(rt, frame.at(0x1Cu), name2);
    put(rt, frame.at(0x20u), name3);
    put(rt, frame.at(0x24u), name4);
    give(ctx, table);
    if (count <= 0) return;
    const u32 spec = frame.at(0x28u);
    call(rt, ctx, 0x0893600Cu, {spec});
    const u64 code = call_wide(rt, ctx, 0x0883B848u, {value});
    call(rt, ctx, 0x08935B10u, {spec, argument(ctx, 1), static_cast<u32>(code), static_cast<u32>(code >> 32)});
    u32 source, text, name, allocator, scratch;
    if (call(rt, ctx, 0x08932944u, {spec}) == 0u) {
        source = frame.at(0xCu);
        text = frame.at(0x10u);
        name = 0x08C9C45Cu;
        allocator = frame.at(3u);
        scratch = frame.at(1u);
    } else {
        const u32 kind = call(rt, ctx, 0x08932890u, {spec});
        source = frame.at(4u);
        text = frame.at(8u);
        name = word(rt, frame.at(0x14u) + kind * 4u);
        allocator = frame.at(2u);
        scratch = frame.at(0u);
    }
    call(rt, ctx, 0x08B85EB8u, {source, name, allocator});
    call(rt, ctx, 0x08A6D2D4u, {text, source});
    if (out != text) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, text)});
    call(rt, ctx, 0x08A5B9ECu, {text});
    const u32 data = word(rt, source);
    const u32 rep = data - 0xCu;
    give(ctx, empty_text);
    if (rep != empty_text) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {rep, scratch});
    }
    call(rt, ctx, 0x08932448u, {spec});
}

} // namespace st_0882EB50
} // namespace gt::game

GT_DECOMP(0x0883C5BCu, gt::game::st_0882EB50::func_0883C5BC, gt::ReturnKind::Word);
