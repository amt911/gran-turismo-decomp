// Structured rewrites of functions from 089C1EAC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089C1EAC {

using namespace gt::game::structured;

namespace {

// The FPU's add and multiply keep the first operand's NaN (quieted) when both are NaN, so the host compiler must not commute them.
static float add_ordered_r290(float a, float b) { return std::isnan(a) ? float_of(bits_of(a) | 0x00400000u) : a + b; }
static float mul_ordered_r290(float a, float b) { return std::isnan(a) ? float_of(bits_of(a) | 0x00400000u) : psp_mul(a, b); }

} // namespace

// Moves the float at a0 toward the float at a1 by the fraction f12, and snaps it to the target when closer than 0.01.
void func_089C1EAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 value_address = argument(ctx, 0);
    const u32 target_address = argument(ctx, 1);
    const float fraction = float_argument(ctx, 0);
    const float target = float_at(rt, target_address);
    const float current = float_at(rt, value_address);
    if (current == target) return;
    const float moved = add_ordered_r290(current, mul_ordered_r290(target - current, fraction));
    put_float(rt, value_address, moved);
    const float target_again = float_at(rt, target_address);
    if (std::fabs(moved - target_again) < float_of(0x3C23D70Au)) put_float(rt, value_address, target_again);
}

// As 0x089C3CF0 with the offsets swapped: adds factor * (self[0xC], self[0x10]) to (self[0], self[4]); f0 = factor * y.
void func_089C3D4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const float scale = call_float(rt, ctx, 0x08B49F68u, {}, {mul_ordered_r290(float_argument(ctx, 0), float_of(0x3C8EFA35u))});
    const float x = float_at(rt, self + 0xCu);
    const float y = float_at(rt, self + 0x10u);
    const float vx = float_at(rt, self);
    const float dx = mul_ordered_r290(scale, x);
    const float dy = mul_ordered_r290(scale, y);
    const float vy = float_at(rt, self + 4u);
    put_float(rt, self, add_ordered_r290(vx, dx));
    put_float(rt, self + 4u, add_ordered_r290(vy, dy));
    give_float(ctx, dy);
}

// Destructor part: stores the vtable 0x08CCD338, calls the first entry of the table held at this+0x240 (unless that member
// is the inline one at this+0x4D0), destroys this+0x208, then tail-calls 0x08978B04(this).
void func_089C69FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CCD338u);
        give(ctx, 0x08CCD338u);
        const u32 member = self + 0x240u;
        if (member != 0u && member != self + 0x4D0u) {
            const u32 table = word(rt, member);
            give(ctx, table);
            call(rt, ctx, word(rt, table), {member});
        }
        call(rt, ctx, 0x08B22AF0u, {self + 0x208u});
    }
    tail_call(ctx, 0x08978B04u, {self});
}

// Copies a 0xEC-byte record filled by 0x08B32FDC from the frame into a second stack buffer, then formats it with the
// virtual +0x10 of the global object 0x08D691B4 and the returned formatter, and hands the text (or the empty string
// 0x08C8CC2C) to 0x08B85EB8(object, text, buf). Returns `object`.
void func_089C6BD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x210u);
    u32 from = frame.at(0x110u);
    const u32 source_end = frame.at(0x1F8u);
    call(rt, ctx, 0x08B32FDCu, {from, 0x08D691B4u});
    u32 to = frame.at(0x22u);
    u32 last = 0u;
    do {
        const u32 first = u16_at(rt, from), second = u16_at(rt, from + 0x2u);
        const u32 third = u16_at(rt, from + 0x4u);
        last = u16_at(rt, from + 0x6u);
        put16(rt, to, first);
        put16(rt, to + 0x2u, second);
        put16(rt, to + 0x4u, third);
        put16(rt, to + 0x6u, last);
        from += 0x8u;
        to += 0x8u;
    } while (from != source_end);
    const u32 tail_first = u16_at(rt, from), tail_second = u16_at(rt, from + 0x2u);
    put16(rt, to, tail_first);
    put16(rt, to + 0x2u, tail_second);
    put8(rt, to + 0x4u, u8_at(rt, from + 0x4u));
    const u32 half = u16_at(rt, frame.at(0x24u));
    call_virtual(rt, ctx, 0x08D691B4u, 0x10u, {0x08D691B4u, last, to, source_end});
    const u32 text = call_pointer(rt, ctx, given(ctx), {half, frame.at(0x1u), 0x20u});
    call(rt, ctx, 0x08B85EB8u, {object, text != 0u ? text : 0x08C8CC2Cu, frame.at(0u)});
    give(ctx, object);
}

// (slot, name, record): resizes the slot's vector of 32-byte elements to one, copies the record into its first element
// and inserts (name, slot) into the registry's tree.
void func_089FAFD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 record = argument(ctx, 2);
    GuestFrame frame(ctx, 0x90u);
    const u32 offset = slot * 12u;
    const u32 elements = word(rt, call(rt, ctx, 0x089F9BFCu)) + offset;
    put(rt, frame.at(0x30u), 0xFFFFFFFFu);
    put_float(rt, frame.at(0x20u), 1.0f);
    put_float(rt, frame.at(0x2Cu), 1.0f);
    put_float(rt, frame.at(0x28u), 1.0f);
    put_float(rt, frame.at(0x24u), 1.0f);
    const u32 end = word(rt, elements + 4u), begin = word(rt, elements);
    const u32 count = static_cast<u32>(signed_of(end - begin) >> 5);
    if (count >= 2u) {
        call(rt, ctx, 0x08C0DBBCu, {elements, begin + 0x20u, end, frame.at(0x20u)});
    } else {
        call(rt, ctx, 0x08C0E3B8u, {elements, end, 1u - count, frame.at(0x20u)});
    }
    const u32 table = word(rt, call(rt, ctx, 0x089F9BFCu));
    const u32 element = word(rt, table + offset);
    call(rt, ctx, 0x0896418Cu, {frame.at(0x40u), record});
    const u32 extra = word(rt, record + 0x10u);
    put(rt, frame.at(0x50u), extra);
    give(ctx, extra);
    if (element != frame.at(0x40u)) {
        call(rt, ctx, 0x089641C4u, {element, frame.at(0x40u)});
        put(rt, element + 0x10u, word(rt, frame.at(0x50u)));
    }
    const u32 tree = call(rt, ctx, 0x089F9E54u);
    call(rt, ctx, 0x08B88F44u, {frame.at(0xCu), name});
    put(rt, frame.at(0x10u), slot);
    const u32 node = call(rt, ctx, 0x08C0DEF8u, {tree, frame.at(0xCu)});
    const u32 inserted = given_high(ctx);
    const u32 text = word(rt, frame.at(0xCu));
    put(rt, frame.at(0x64u), inserted);
    const u32 flag = u8_at(rt, frame.at(0x64u));
    put(rt, frame.at(4u), node);
    put(rt, frame.at(0x60u), node);
    put8(rt, frame.at(8u), flag);
    give(ctx, 0x08D74FD0u);
    if (text - 0xCu != 0x08D74FD0u) {
        const s32 references = signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu, text}));
        if (references <= 0) call(rt, ctx, 0x08B8542Cu, {text - 0xCu, frame.at(0u)});
    }
}

// (self = a holder): the virtual +0x20 gives an object; when it exists the holder's +0x20 is cleared, the object
// released (0x08AF75A0) and, if the holder's byte +0x24 was set, freed and that byte cleared. v0 is 0 when nothing is
// left to free, else the result of the last call.
void func_08A1256C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call_virtual(rt, ctx, self, 0x20u, {self});
    give(ctx, 0u);
    if (object == 0u) return;
    put(rt, self + 0x20u, 0u);
    call(rt, ctx, 0x08AF75A0u, {object});
    const u32 owned = u8_at(rt, self + 0x24u);
    give(ctx, owned);
    if (owned == 0u) return;
    call(rt, ctx, guest::free, {object});
    put8(rt, self + 0x24u, 0u);
}

} // namespace st_089C1EAC
} // namespace gt::game

GT_DECOMP(0x089C1EACu, gt::game::st_089C1EAC::func_089C1EAC, gt::ReturnKind::Word);
GT_DECOMP(0x089C3D4Cu, gt::game::st_089C1EAC::func_089C3D4C, gt::ReturnKind::Word);
GT_DECOMP(0x089C69FCu, gt::game::st_089C1EAC::func_089C69FC, gt::ReturnKind::Word);
GT_DECOMP(0x089C6BD8u, gt::game::st_089C1EAC::func_089C6BD8, gt::ReturnKind::Word);
GT_DECOMP(0x089FAFD4u, gt::game::st_089C1EAC::func_089FAFD4, gt::ReturnKind::Word);
GT_DECOMP(0x08A1256Cu, gt::game::st_089C1EAC::func_08A1256C, gt::ReturnKind::Word);
