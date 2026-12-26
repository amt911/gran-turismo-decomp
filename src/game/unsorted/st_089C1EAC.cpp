// Structured rewrites of functions from 089C1EAC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_089C1EAC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089C1EAC;

// Moves the float at a0 toward the float at a1 by the fraction f12, and snaps it to the target when closer than 0.01.
GT_FUNCTION(0x089C1EACu, func_089C1EAC, Void, (Game &game, u32 value_address, u32 target_address, float fraction)) {
    const float target = float_at(game, target_address);
    const float current = float_at(game, value_address);
    if (current == target) return;
    const float moved = add_ordered_r290(current, mul_ordered_r290(target - current, fraction));
    put_float(game, value_address, moved);
    const float target_again = float_at(game, target_address);
    if (std::fabs(moved - target_again) < float_of(0x3C23D70Au)) put_float(game, value_address, target_again);
}

// As 0x089C3CF0 with the offsets swapped: adds factor * (self[0xC], self[0x10]) to (self[0], self[4]); f0 = factor * y.
GT_FUNCTION(0x089C3D4Cu, func_089C3D4C, Void, (Game &game, u32 self, float f0)) {
    Frame frame(game, 0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const float scale = func_08B49F68(game, mul_ordered_r290(f0, float_of(0x3C8EFA35u)));
    const float x = float_at(game, self + 0xCu);
    const float y = float_at(game, self + 0x10u);
    const float vx = float_at(game, self);
    const float dx = mul_ordered_r290(scale, x);
    const float dy = mul_ordered_r290(scale, y);
    const float vy = float_at(game, self + 4u);
    put_float(game, self, add_ordered_r290(vx, dx));
    put_float(game, self + 4u, add_ordered_r290(vy, dy));
}

// Destructor part: stores the vtable 0x08CCD338, calls the first entry of the table held at this+0x240 (unless that member
// is the inline one at this+0x4D0), destroys this+0x208, then tail-calls 0x08978B04(this).
GT_FUNCTION(0x089C69FCu, func_089C69FC, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CCD338u);
        const u32 member = self + 0x240u;
        if (member != 0u && member != self + 0x4D0u) {
            const u32 table = word(game, member);
            low_word_before(game, table);
            call_address(game, word(game, table), {member});
        }
        func_08B22AF0(game, self + 0x208u);
    }
    return func_08978B04(game, self);
}

// Copies a 0xEC-byte record filled by 0x08B32FDC from the frame into a second stack buffer, then formats it with the
// virtual +0x10 of the global object 0x08D691B4 and the returned formatter, and hands the text (or the empty string
// 0x08C8CC2C) to 0x08B85EB8(object, text, buf). Returns `object`.
GT_FUNCTION(0x089C6BD8u, func_089C6BD8, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x210u);
    u32 from = frame.at(0x110u);
    const u32 source_end = frame.at(0x1F8u);
    func_08B32FDC(game, from, 0x08D691B4u);
    u32 to = frame.at(0x22u);
    u32 last = 0u;
    do {
        const u32 first = u16_at(game, from), second = u16_at(game, from + 0x2u);
        const u32 third = u16_at(game, from + 0x4u);
        last = u16_at(game, from + 0x6u);
        put16(game, to, first);
        put16(game, to + 0x2u, second);
        put16(game, to + 0x4u, third);
        put16(game, to + 0x6u, last);
        from += 0x8u;
        to += 0x8u;
    } while (from != source_end);
    const u32 tail_first = u16_at(game, from), tail_second = u16_at(game, from + 0x2u);
    put16(game, to, tail_first);
    put16(game, to + 0x2u, tail_second);
    put8(game, to + 0x4u, u8_at(game, from + 0x4u));
    const u32 half = u16_at(game, frame.at(0x24u));
    const u32 answer = call_virtual(game, 0x08D691B4u, 0x10u, {0x08D691B4u, last, to, source_end}).v0;
    const u32 text = call_pointer(game, answer, {half, frame.at(0x1u), 0x20u}).v0;
    func_08B85EB8(game, object, text != 0u ? text : 0x08C8CC2Cu, frame.at(0u));
    return object;
}

// (slot, name, record): resizes the slot's vector of 32-byte elements to one, copies the record into its first element
// and inserts (name, slot) into the registry's tree.
GT_FUNCTION(0x089FAFD4u, func_089FAFD4, Void, (Game &game, u32 slot, u32 name, u32 record)) {
    Frame frame(game, 0x90u);
    const u32 offset = slot * 12u;
    const u32 elements = word(game, func_089F9BFC(game)) + offset;
    put(game, frame.at(0x30u), 0xFFFFFFFFu);
    put_float(game, frame.at(0x20u), 1.0f);
    put_float(game, frame.at(0x2Cu), 1.0f);
    put_float(game, frame.at(0x28u), 1.0f);
    put_float(game, frame.at(0x24u), 1.0f);
    const u32 end = word(game, elements + 4u), begin = word(game, elements);
    const u32 count = static_cast<u32>(signed_of(end - begin) >> 5);
    if (count >= 2u) {
        func_08C0DBBC(game, elements, begin + 0x20u, end);
    } else {
        func_08C0E3B8(game, elements, end, 1u - count, frame.at(0x20u));
    }
    const u32 table = word(game, func_089F9BFC(game));
    const u32 element = word(game, table + offset);
    func_0896418C(game, frame.at(0x40u), record);
    const u32 extra = word(game, record + 0x10u);
    put(game, frame.at(0x50u), extra);
    if (element != frame.at(0x40u)) {
        func_089641C4(game, element, frame.at(0x40u));
        put(game, element + 0x10u, word(game, frame.at(0x50u)));
    }
    const u32 tree = func_089F9E54(game);
    func_08B88F44(game, frame.at(0xCu), name);
    put(game, frame.at(0x10u), slot);
    const u64 both = func_08C0DEF8(game, tree, frame.at(0xCu));
    const u32 node = static_cast<u32>(both);
    const u32 inserted = static_cast<u32>(both >> 32);
    const u32 text = word(game, frame.at(0xCu));
    put(game, frame.at(0x64u), inserted);
    const u32 flag = u8_at(game, frame.at(0x64u));
    put(game, frame.at(4u), node);
    put(game, frame.at(0x60u), node);
    put8(game, frame.at(8u), flag);
    if (text - 0xCu != 0x08D74FD0u) {
        const s32 references = signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu));
        if (references <= 0) func_08B8542C(game, text - 0xCu);
    }
}

// (self = a holder): the virtual +0x20 gives an object; when it exists the holder's +0x20 is cleared, the object
// released (0x08AF75A0) and, if the holder's byte +0x24 was set, freed and that byte cleared. v0 is 0 when nothing is
// left to free, else the result of the last call.
GT_FUNCTION(0x08A1256Cu, func_08A1256C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 object = call_virtual(game, self, 0x20u, {self}).v0;
    if (object == 0u) return;
    put(game, self + 0x20u, 0u);
    func_08AF75A0(game, object);
    const u32 owned = u8_at(game, self + 0x24u);
    if (owned == 0u) return;
    gt_libc_free(game, object);
    put8(game, self + 0x24u, 0u);
}

} // namespace gt::game
