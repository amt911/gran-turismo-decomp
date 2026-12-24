// Structured rewrites of functions from 08920064 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08920064 {

using namespace gt::game::structured;

namespace {

// A virtual call that answers with a float: `object->vtable[slot / 4](arguments...)`.
static float virtual_float_750(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments,
                               std::initializer_list<float> floats = {}) {
    return call_float(rt, ctx, word(rt, word(rt, object) + slot), arguments, floats);
}

} // namespace

// Arguments: a1 = an object, a2 = an index. When the index is not negative and 0x088DC90C(object, index) answers 1, goes on
// into 0x088DCD90(object, index); otherwise returns 0.
void func_08920064(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    const u32 index = argument(ctx, 2);
    bool forward = false;
    {
        GuestFrame frame(ctx, 0x10u);
        if (signed_of(index) >= 0) forward = call(rt, ctx, 0x088DC90Cu, {object, index}) == 1u;
    }
    if (forward) {
        tail_call(ctx, 0x088DCD90u, {object, index});
    } else {
        give(ctx, 0u);
    }
}

// Arguments: a0 = the owner, a1 = a kind. Without an object at owner+0x244 returns 0. Kinds 0x1A-0x1D, 0x1F and 0x20 ask that
// object (virtual +0xC0) and return whether the answer is nonzero; every other kind returns 1.
void func_089200F4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 owner = argument(ctx, 0);
    const u32 kind = argument(ctx, 1);
    const u32 object = word(rt, owner + 0x244u);
    if (object == 0u) {
        give(ctx, 0u);
        return;
    }
    if (kind - 0x1Au < 4u || kind == 0x1Fu || kind == 0x20u) {
        const u32 answer = call_virtual(rt, ctx, object, 0xC0u, {object});
        give(ctx, answer != 0u ? 1u : 0u);
        return;
    }
    give(ctx, 1u);
}

// Dead zone: f12 = value, f13 = gain, f14 = result inside the zone, f15 = half width of the zone. Outside it returns the
// excess over the edge, rescaled by 1 / (1 - width), times the gain.
void func_089202A0(Runtime &rt, AllegrexContext &ctx) {
    const float value = float_argument(ctx, 0);
    const float gain = float_argument(ctx, 1);
    const float inside = float_argument(ctx, 2);
    const float width = float_argument(ctx, 3);
    float excess;
    if (value < -width) {
        excess = width + value;
    } else if (width < value) {
        excess = value - width;
    } else {
        give_float(ctx, inside);
        return;
    }
    give_float(ctx, psp_mul(psp_mul(excess, 1.0f / (1.0f - width)), gain));
}

// Calls 0x08921944(1, 0xFFFF).
void func_089219DC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08921944u, {1u, 0xFFFFu});
}

// Fills the record a0 for the owner a1 and the kind a2, and returns the record. +0..+0x14 are six floats, +0x18 a scale,
// +0x1C a flags word; they come from the owner's object at +0x244 (virtual +0xC8) or from defaults.
void func_08921AF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    const u32 kind = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 default_flags = word(rt, 0x08C8A87Cu);
    for (u32 offset = 0u; offset < 0x18u; offset += 4u) put(rt, record + offset, 0u);
    put_float(rt, record + 0x18u, 50.0f);
    put(rt, record + 0x1Cu, default_flags);
    put(rt, record + 0x18u, word(rt, owner + 0x1F8u));
    const u32 state = call(rt, ctx, 0x0892074Cu, {owner, kind});
    const bool known_kind = signed_of(kind) < 30;
    if (state == 1u) {
        if (known_kind) {
            const u32 object = word(rt, owner + 0x244u);
            const u32 shape = frame.at(0u);
            call_virtual(rt, ctx, object, 0xC8u, {shape, object, kind});
            const u32 scale = word(rt, shape + 0x18u);
            const u32 third = word(rt, shape + 8u);
            const u32 fourth = word(rt, shape + 0xCu);
            const u32 fifth = word(rt, shape + 0x10u);
            const u32 sixth = word(rt, shape + 0x14u);
            const u32 first = word(rt, shape);
            const u32 second = word(rt, shape + 4u);
            put(rt, record + 8u, third);
            put(rt, record + 4u, second);
            put(rt, record + 0xCu, fourth);
            put(rt, record, first);
            put(rt, record + 0x14u, sixth);
            put(rt, record + 0x10u, fifth);
            put(rt, record + 0x18u, scale);
            if (kind == 6u) {
                const float height = float_at(rt, record + 8u);
                const float side = float_at(rt, record + 4u);
                put_float(rt, record + 0xCu, -0.1f);
                put_float(rt, record + 8u, height + 3.4f);
                put_float(rt, record + 4u, side + 0.8f);
            }
            if (float_at(rt, record + 0x18u) <= 0.0f) put(rt, record + 0x18u, word(rt, owner + 0x1F8u));
        }
    } else if (known_kind) {
        if (call(rt, ctx, 0x089200F4u, {owner, kind}) == 1u) {
            put_float(rt, record + 4u, 1.0f);
            put(rt, record + 0x1Cu, (default_flags & ~1u) | 0x14u);
            put(rt, record, 0u);
            put(rt, record + 8u, 0u);
        }
    }
    give(ctx, record);
}

// Forwards to 0x08922DF4 with the member at a0+0x200 as the second argument.
void func_08922EB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    tail_call(ctx, 0x08922DF4u, {object, object + 0x200u});
}

// Clears the bits of the mask a1 in the words +0x30 and +0x38 of the object a0; returns the new +0x30.
void func_08925BCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 kept = ~argument(ctx, 1);
    const u32 low = word(rt, object + 0x30u) & kept;
    const u32 high = word(rt, object + 0x38u) & kept;
    put(rt, object + 0x38u, high);
    put(rt, object + 0x30u, low);
    give(ctx, low);
}

// Calls 0x08B2213C(element, a1, index) for the current element (0x268 bytes each, array at a0+4, index at a0+0xC).
void func_08925CA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 base = word(rt, self + 4u);
    const u32 index = word(rt, self + 0xCu);
    call(rt, ctx, 0x08B2213Cu, {base + index * 0x268u, argument(ctx, 1), index});
}

// Returns the low byte of 0x08B21410(part+0xF4, a1, part, index), where part is at +0x60 of the current element (0x268 bytes
// each, array at a0+4, index at a0+0xC).
void func_08925CD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 base = word(rt, self + 4u);
    const u32 index = word(rt, self + 0xCu);
    const u32 part = word(rt, base + index * 0x268u + 0x60u);
    const u32 result = call(rt, ctx, 0x08B21410u, {word(rt, part + 0xF4u), argument(ctx, 1), part, index});
    give(ctx, result & 0xFFu);
}

// Calls 0x08926454(1, 0xFFFF).
void func_0892647C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08926454u, {1u, 0xFFFFu});
}

// Adds one to the counter at 0x08CF28BC and returns the value it had.
void func_08927128(Runtime &rt, AllegrexContext &ctx) {
    const u32 before = word(rt, 0x08CF28BCu);
    put(rt, 0x08CF28BCu, before + 1u);
    give(ctx, before);
}

} // namespace st_08920064
} // namespace gt::game

GT_DECOMP(0x08920064u, gt::game::st_08920064::func_08920064, gt::ReturnKind::Word);
GT_DECOMP(0x089200F4u, gt::game::st_08920064::func_089200F4, gt::ReturnKind::Word);
GT_DECOMP(0x089202A0u, gt::game::st_08920064::func_089202A0, gt::ReturnKind::Float);
GT_DECOMP(0x089219DCu, gt::game::st_08920064::func_089219DC, gt::ReturnKind::Word);
GT_DECOMP(0x08921AF0u, gt::game::st_08920064::func_08921AF0, gt::ReturnKind::Word);
GT_DECOMP(0x08922EB0u, gt::game::st_08920064::func_08922EB0, gt::ReturnKind::Word);
GT_DECOMP(0x08925BCCu, gt::game::st_08920064::func_08925BCC, gt::ReturnKind::Word);
GT_DECOMP(0x08925CA0u, gt::game::st_08920064::func_08925CA0, gt::ReturnKind::Word);
GT_DECOMP(0x08925CD4u, gt::game::st_08920064::func_08925CD4, gt::ReturnKind::Word);
GT_DECOMP(0x0892647Cu, gt::game::st_08920064::func_0892647C, gt::ReturnKind::Word);
GT_DECOMP(0x08927128u, gt::game::st_08920064::func_08927128, gt::ReturnKind::Word);
