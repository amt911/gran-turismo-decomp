// Structured rewrites of functions from 08BFC9B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BFC9B0 {

using namespace gt::game::structured;

namespace {

// A pointer to member function bound to an object. The descriptor holds the code (or vtable offset) at +0 and, at +4,
// twice the this-adjustment plus the "virtual" flag. slot is the vtable entry's address, 0 for a non-virtual one.
struct Method_r517 {
    u32 object, code, adjust, slot, target;
};
static Method_r517 bind_method_r517(Runtime &rt, u32 descriptor, u32 base) {
    const u32 code = word(rt, descriptor);
    const u32 adjust = word(rt, descriptor + 4u);
    const u32 object = base + static_cast<u32>(signed_of(adjust) >> 1);
    if ((adjust & 1u) == 0u) return {object, code, adjust, 0u, code};
    const u32 slot = word(rt, object) + code;
    return {object, code, adjust, slot, word(rt, slot)};
}

} // namespace

// Calls the getter method at self+0x14 on base, then tail-calls the method at self+0x24 on what it returned, passing value.
void func_08BFC9B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 base = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    Method_r517 consumer;
    {
        GuestFrame frame(ctx, 0x10u);
        const Method_r517 getter = bind_method_r517(rt, self + 0x14u, base);
        const u32 result = call_pointer(rt, ctx, getter.target, {getter.object, base, getter.code, argument(ctx, 3)});
        consumer = bind_method_r517(rt, self + 0x24u, result);
    }
    give(ctx, consumer.slot);
    tail_call(ctx, consumer.target, {consumer.object, value});
}

// Chains the methods at self+0x14 (on *base_slot) and self+0x1C; 0x08B8C564 builds a local from the result,
// which is stored to out (unless out is the local itself) and then destroyed.
void func_08C00298(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 base_slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 base = word(rt, base_slot);
    const Method_r517 first = bind_method_r517(rt, self + 0x14u, base);
    const u32 middle = call_pointer(rt, ctx, first.target, {first.object, first.code, base, first.adjust});
    const Method_r517 second = bind_method_r517(rt, self + 0x1Cu, middle);
    const u32 result = call_pointer(rt, ctx, second.target, {second.object, middle});
    call(rt, ctx, 0x08B8C564u, {frame.at(0u), result});
    if (out != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// Calls the getter method at self+0x14 on *base_slot, converts source with 0x08B8C5D4 to a float and passes it
// to the method at self+0x24 of what the getter returned.
void func_08C05924(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 base_slot = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    Method_r517 setter;
    float converted = 0.0f;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 base = word(rt, base_slot);
        const Method_r517 getter = bind_method_r517(rt, self + 0x14u, base);
        const u32 result = call_pointer(rt, ctx, getter.target, {getter.object, base, getter.code, getter.adjust});
        setter = bind_method_r517(rt, self + 0x24u, result);
        give(ctx, setter.slot);
        converted = call_float(rt, ctx, 0x08B8C5D4u, {source});
    }
    call(rt, ctx, setter.target, {setter.object}, {converted});
}

// Calls the getter method at self+0x14 on *base_slot, converts source with 0x08B8C5D4 to a float and passes it
// to the method at self+0x24 of what the getter returned.
void func_08C0A1B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 base_slot = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    Method_r517 setter;
    float converted = 0.0f;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 base = word(rt, base_slot);
        const Method_r517 getter = bind_method_r517(rt, self + 0x14u, base);
        const u32 result = call_pointer(rt, ctx, getter.target, {getter.object, base, getter.code, getter.adjust});
        setter = bind_method_r517(rt, self + 0x24u, result);
        give(ctx, setter.slot);
        converted = call_float(rt, ctx, 0x08B8C5D4u, {source});
    }
    call(rt, ctx, setter.target, {setter.object}, {converted});
}

// Calls the getter method at self+0x14 on base, then tail-calls the method at self+0x1C on what it returned.
void func_08C104F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 base = argument(ctx, 1);
    u32 result = 0u;
    Method_r517 consumer;
    {
        GuestFrame frame(ctx, 0x10u);
        const Method_r517 getter = bind_method_r517(rt, self + 0x14u, base);
        give(ctx, getter.slot);
        result = call(rt, ctx, getter.target, {getter.object, base, getter.code, getter.target});
        consumer = bind_method_r517(rt, self + 0x1Cu, result);
    }
    give(ctx, consumer.target);
    tail_call(ctx, consumer.target, {consumer.object, result});
}

// Chains the methods at self+0x14 (on *base_slot) and self+0x1C; 0x08BE9040 builds a local from the result,
// which is stored to out (unless out is the local itself) and then destroyed.
void func_08C13EC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 base_slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 base = word(rt, base_slot);
    const Method_r517 first = bind_method_r517(rt, self + 0x14u, base);
    const u32 middle = call_pointer(rt, ctx, first.target, {first.object, first.code, base, first.adjust});
    const Method_r517 second = bind_method_r517(rt, self + 0x1Cu, middle);
    const u32 result = call_pointer(rt, ctx, second.target, {second.object, middle});
    call(rt, ctx, 0x08BE9040u, {frame.at(0u), result});
    if (out != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

} // namespace st_08BFC9B0
} // namespace gt::game

GT_DECOMP(0x08BFC9B0u, gt::game::st_08BFC9B0::func_08BFC9B0, gt::ReturnKind::Word);
GT_DECOMP(0x08C00298u, gt::game::st_08BFC9B0::func_08C00298, gt::ReturnKind::Word);
GT_DECOMP(0x08C05924u, gt::game::st_08BFC9B0::func_08C05924, gt::ReturnKind::Word);
GT_DECOMP(0x08C0A1B8u, gt::game::st_08BFC9B0::func_08C0A1B8, gt::ReturnKind::Word);
GT_DECOMP(0x08C104F0u, gt::game::st_08BFC9B0::func_08C104F0, gt::ReturnKind::Word);
GT_DECOMP(0x08C13EC0u, gt::game::st_08BFC9B0::func_08C13EC0, gt::ReturnKind::Word);
