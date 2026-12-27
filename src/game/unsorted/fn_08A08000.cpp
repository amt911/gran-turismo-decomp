// Functions from 08A08000 on, in address order.
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A080F0u, func_08A080F0, Word, (Game &game, u32 out, Ptr<Object_08A080F0_1> source)) {
    Frame frame(game, 0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = func_08A06E50(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A0815Cu, func_08A0815C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08969190(game, a0, a1);
}

GT_FUNCTION(0x08A08164u, func_08A08164, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08969190(game, a0, a1);
}

GT_FUNCTION(0x08A0816Cu, func_08A0816C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08969180(game, a0, a1);
}

GT_FUNCTION(0x08A08174u, func_08A08174, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08969180(game, a0, a1);
}

GT_FUNCTION(0x08A08228u, func_08A08228, Void, (Game &game, u32 out, u32 source)) {
    func_08969190(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A0817C(game, out, source);
}

// 0x08A08268: call 0x08969190(a0, 0x08CF6ED8); tail 0x08A0817C(a0, a1).
GT_FUNCTION(0x08A08268u, func_08A08268, Word, (Game &game, u32 self, u32 other)) {
    {
        Frame frame(game, 0x10u);
        func_08969190(game, self, 0x08CF6ED8u);
    }
    return func_08A0817C(game, self, other);
}

// 0x08A083F0 (a0 = output, a2 = selector, a3 = pointer to the source object): selector > 0 takes the source's
// virtual slot 0x3C, else -1; the temporary at sp+4 then answers through its virtual slot 0x1B0 with that value and
// the result is turned into the output by 0x08A87EEC.
GT_FUNCTION(0x08A083F0u, MColorFace_getAlpha, Void, (Game &game, u32 out, u32 a1, u32 selector, Ptr<Object_08A083F0_3> source)) {
    Frame frame(game, 0x30u);
    const u32 sp = frame.at(0u);
    func_08A08228(game, sp + 4u, a1);
    u32 argument_value = 0xFFFFFFFFu;
    if (static_cast<s32>(selector) > 0) {
        const Ptr<Object_08A083F0_node> node = source->f0;
        if (node == 0u) gt_core_null_object_check(game);
        argument_value = call_pointer(game, node->f0->f3C, {node}).v0;
    }
    const Ptr<Object_08A083F0_object> object = word(game, sp + 4u);
    if (object == 0u) gt_core_null_object_check(game);
    const float answer = call_pointer(game, object->f0->f1B0, {object, argument_value}).f0;
    const float value = answer;
    (void)adhoc_new_float_object(game, sp, value);
    if (out != sp) gt_core_holder_reset(game, out, word(game, sp));
    gt_core_holder_destroy(game, sp);
    gt_core_holder_destroy(game, sp + 4u);
}

GT_FUNCTION(0x08A087A4u, func_08A087A4, Word, (Game &game, Ptr<Object_08A06ED8> a0, Ptr<Object_08A086B0_1> a1)) {
    return func_08A086B0(game, a0, a1, 0xFFFFFFFFu);
}

// Looks a value up through two temporary handles and applies it to the first.
GT_FUNCTION(0x08A087ACu, MColorFace_setColor, Void, (Game &game, u32, u32 a1, s32 count, Ptr<Object_08A087AC_3> key)) {
    Frame frame(game, 0x30u);
    const u32 sp = frame.at(0u);
    if (count <= 0) return;
    func_08A08228(game, sp, a1);
    func_08A03E58(game, sp + 4u, key);
    u32 value = 0xFFFFFFFFu;
    if (count >= 2) {
        const Ptr<Object_08A087AC_object> object = key->f4;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A087AC_table> table = object->f0;
        value = call_pointer(game, table->f3C, {object}).v0;
    }
    const Ptr<Object_08A06ED8> target = word(game, sp);
    Ptr<Object_08A087AC_source> source = word(game, sp + 4u);
    if (target == 0u) {
        gt_core_null_object_check(game);
        source = word(game, sp + 4u);
    }
    if (source == 0u) gt_core_null_object_check(game);
    func_08A086B0(game, target, address_of(source->f20), value);
    gt_core_holder_destroy(game, sp + 4u);
    gt_core_holder_destroy(game, sp);
}

GT_FUNCTION(0x08A0888Cu, func_08A0888C, Word, (Game &game, Ptr<Object_08A075E4> self, Ptr<Object_08A0888C_1> source)) {
    {
        Frame frame(game, 0x10u);
        const Ptr<Object_08A0888C_target> target = address_of(self->f130);
        if (target != source) {
            func_089641C4(game, target, source);
            target->f10 = source->f10;
        }
    }
    return func_08A075E4(game, self);
}

GT_FUNCTION(0x08A088E0u, func_08A088E0, Word, (Game &game, Ptr<Object_08A0761C> self, Ptr<Object_08A088E0_1> source)) {
    {
        Frame frame(game, 0x10u);
        const Ptr<Object_08A088E0_target> target = address_of(self->f160);
        if (target != source) {
            func_089641C4(game, target, source);
            target->f10 = source->f10;
        }
    }
    return func_08A0761C(game, self);
}

// func_08A08C20(this): constructor of a list panel — base func_0896BDF8, vtables 0x08CBC288 / 0x08CBC4C0,
// three empty vectors (+0xE8, +0xF4, +0x100), the member +0x10C (func_089FA09C) and its default layout.
GT_FUNCTION(0x08A08C20u, func_08A08C20, Void, (Game &game, Ptr<Object_089E1F4C> self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_0896BDF8(game, pointer_cast<Object_0896BABC>(self));
        self->f0 = 0x08CBC288u;
        self->f38 = 0x08CBC4C0u;
        for (const u32 at : {240u, 236u, 252u, 248u, 232u, 244u, 256u, 264u, 260u}) put(game, self + at, 0u);
        (void)func_089FA09C(game, address_of(self->f10C));
    }
    const u32 one = std::bit_cast<u32>(1.0f);
    const u32 half = std::bit_cast<u32>(0.5f);
    constexpr u32 kNone = 0xFFFFFFFFu;
    const u32 layout[][2] = {{284u, 0u},   {288u, 0u},   {304u, one},  {320u, kNone}, {308u, one},  {312u, one},
                                       {316u, 0u},   {336u, 0u},   {340u, 0u},   {344u, 0u},    {352u, half}, {360u, half},
                                       {364u, one},  {368u, kNone}, {356u, half}, {384u, 0u},   {400u, kNone}, {388u, 0u},
                                       {392u, 0u},   {396u, 0u}};
    for (const auto &field : layout) put(game, self + field[0], field[1]);
    self->f1A0 &= ~0xFFu;
}

GT_FUNCTION(0x08A08E08u, func_08A08E08, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_089E1F4C> object = func_08A5BC20(game, 0x1B0u, 0x4u);
    func_08A08D14(game, object);
    put(game, frame.at(0u), object);
    func_08969190(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A08E58u, func_08A08E58, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08A08E08(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x08A08EE8u, func_08A08EE8, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = word(game, 0x08D77074u + 0x8u);
    func_08BE9B60(game, 0x08D77074u, argument_value);
}

GT_FUNCTION(0x08A08F38u, func_08A08F38, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_0896BF44> list = func_08C12FF8(game);
    func_08BE9B60(game, list, pointer_cast<Object_08B5F174>(list->f4.f4.f0));
    list->f4.fC.f0 = address_of(list->f4);
    list->f4.f10.f0 = 0u;
    list->f4.f8.f0 = address_of(list->f4);
    list->f4.f4.f0 = 0u;
    return list + 4u;
}

// Registers the script callbacks and function tables on the object at self, replacing its weak reference at +0x38.
GT_FUNCTION(0x08A08F7Cu, func_08A08F7C, Word, (Game &game, Ptr<Object_08808D54> self)) {
    Frame frame(game, 0x70u);
    const u32 slot = frame.at(4u);
    const Ptr<Object_0880FA20_table> vtable = self->f0;
    const u32 setup = vtable->f108;
    func_08B85EB8(game, slot, 0x08CA90C0u, frame.at(1u));
    call_pointer(game, setup, {self, slot});
    const u32 data = word(game, slot);
    const u32 representation = data - 0xCu;
    if (representation != 0x08D74FD0u) {
        const s32 remaining = static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) func_08B8542C(game, representation);
    }
    const Ptr<Object_08808D54> handle = func_08965B18(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, handle);
    func_08B8850C(game, self, 0x08CF6F14u, 0x08A08E58u);
    func_08B878E8(game, self, 0x08CA9120u, 0x08A083F0u, 0x08A082A8u);
    func_08B87108(game, self, 0x08CA9128u, 0x08A083F0u);
    func_08B87108(game, self, 0x08CA9134u, 0x08A082A8u);
    func_08B87108(game, self, 0x08CA9140u, 0x08A084D4u);
    func_08B87108(game, self, 0x08CA914Cu, 0x08A087ACu);
    put(game, frame.at(0x50u), word(game, 0x08C8DEF0u));
    put(game, frame.at(0x54u), word(game, 0x08C8DEF4u));
    put(game, frame.at(0x48u), word(game, 0x08C8DEE8u));
    put(game, frame.at(0x4Cu), word(game, 0x08C8DEECu));
    func_08C12A8C(game, self, 0x08CA9158u, frame.at(0x50u), frame.at(0x48u));
    put(game, frame.at(0x40u), word(game, 0x08C8DEE0u));
    put(game, frame.at(0x44u), word(game, 0x08C8DEE4u));
    put(game, frame.at(0x38u), word(game, 0x08C8DED8u));
    put(game, frame.at(0x3Cu), word(game, 0x08C8DEDCu));
    func_08C12794(game, self, 0x08CA9164u, frame.at(0x40u), frame.at(0x38u));
    put(game, frame.at(0x30u), word(game, 0x08C8DED0u));
    put(game, frame.at(0x34u), word(game, 0x08C8DED4u));
    put(game, frame.at(0x28u), word(game, 0x08C8DEC8u));
    put(game, frame.at(0x2Cu), word(game, 0x08C8DECCu));
    func_08C12910(game, self, 0x08CA9174u, frame.at(0x30u), frame.at(0x28u));
    put(game, frame.at(0x20u), word(game, 0x08C8DEC0u));
    put(game, frame.at(0x24u), word(game, 0x08C8DEC4u));
    put(game, frame.at(0x18u), word(game, 0x08C8DEB8u));
    put(game, frame.at(0x1Cu), word(game, 0x08C8DEBCu));
    func_08C12794(game, self, 0x08CA9184u, frame.at(0x20u), frame.at(0x18u));
    put(game, frame.at(0x10u), word(game, 0x08C8DEB0u));
    put(game, frame.at(0x14u), word(game, 0x08C8DEB4u));
    put(game, frame.at(0x8u), word(game, 0x08C8DEA8u));
    put(game, frame.at(0xCu), word(game, 0x08C8DEACu));
    func_08C12794(game, self, 0x08CA9190u, frame.at(0x10u), frame.at(0x8u));
    func_08B878E8(game, self, 0x08CA91A0u, 0x08A085B0u, 0x08A085B0u);
    return func_08B878E8(game, self, 0x08CA8FB0u, 0x08A09274u, 0x08A09274u);
}

GT_FUNCTION(0x08A09510u, func_08A09510, Void, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08C12FF8(game);
    }
    func_08A093EC(game, object);
}

// Removes one row (index) from the grid of self: rebuilds its cell array with erase, allocation, init and copy.
GT_FUNCTION(0x08A09648u, func_08A09648, Void, (Game &game, Ptr<Object_08A09648> self, u32 index)) {
    Frame frame(game, 0x60u);
    const s32 outer = (static_cast<s32>(self->fE8.f4 - self->fE8.f0) >> 2) + 1;
    const s32 inner = (static_cast<s32>(self->fF8 - self->fF4) >> 2) + 1;
    put(game, frame.at(0x20u), static_cast<u32>(outer));
    func_08C12584(game, address_of(self->fE8), self->fE8.f0 + index * 4u);
    const s32 rows = (static_cast<s32>(self->fE8.f4 - self->fE8.f0) >> 2) + 1;
    put(game, frame.at(4u), 0u);
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0xCu), 0u);
    const u32 count = static_cast<u32>(inner) * static_cast<u32>(rows);
    const u32 bytes = count * 16u;
    const u32 cells = static_cast<u32>(gt_libc_memalign(game, 0x10u, bytes));
    put(game, frame.at(0xCu), cells + bytes);
    put(game, frame.at(4u), cells);
    put(game, frame.at(8u), cells);
    func_089FA09C(game, frame.at(0x10u));
    func_08C1251C(game, cells, count, frame.at(0x10u));
    func_089F9B74(game, frame.at(0x10u));
    put(game, frame.at(8u), bytes + word(game, frame.at(4u)));
    for (s32 i = 0; i < inner; ++i) {
        if (rows <= 0) continue;
        u32 destination = static_cast<u32>(i) * static_cast<u32>(rows) * 16u;
        const u32 base = static_cast<u32>(i) * word(game, frame.at(0x20u));
        u32 column = 0u;
        for (s32 j = 0; j < rows; ++j) {
            func_089FB570(game, word(game, frame.at(4u)) + destination, self->f100.f0 + ((column + base) << 4));
            column += (j == static_cast<s32>(index) ? 1u : 0u) + 1u;
            destination += 16u;
        }
    }
    if (self + 0x100u != frame.at(4u)) func_08C12E58(game, address_of(self->f100), frame.at(4u));
    func_08C12060(game, word(game, frame.at(4u)), word(game, frame.at(8u)));
    if (word(game, frame.at(4u)) != 0u) gt_libc_free(game, word(game, frame.at(4u)));
}

GT_FUNCTION(0x08A09824u, func_08A09824, Void, (Game &game, Ptr<Object_08A09824> self, float position)) {
    Frame frame(game, 0x70u);
    const Ptr<Object_08C13880> knots = address_of(self->fE8);
    const Ptr<float> begin = address_of(self->fE8.f0->f0);
    const u32 other_end = self->fF8;
    const Ptr<Object_08A09824_end> end = knots->f4;
    const u32 other_begin = self->fF4;
    put_float(game, frame.at(0x20u), position);
    const s32 count = static_cast<s32>(end - begin) >> 2;
    const s32 rows = (static_cast<s32>(other_end - other_begin) >> 2) + 1;
    const s32 columns = static_cast<s32>(static_cast<u32>(count) + 1u);
    if (position < 0.0f) put_float(game, frame.at(0x20u), 0.0f);
    if (1.0f < float_at(game, frame.at(0x20u))) put_float(game, frame.at(0x20u), 1.0f);

    float lower = 0.0f;
    s32 index = 0;
    bool found = false;
    if (count > 0) {
        const float value = float_at(game, frame.at(0x20u));
        do {
            const float upper = begin[index];
            if (lower <= value && value <= upper) {
                found = true;
                break;
            }
            ++index;
            lower = upper;
        } while (count != index);
    }
    if (found) {
        func_08C139E8(game, knots, knots->f0 + (static_cast<u32>(index) << 2), frame.at(0x20u));
    }
    if (count == index) {
        const float value = float_at(game, frame.at(0x20u));
        if (lower <= value && value <= 1.0f) {
            func_08C139E8(game, knots, knots->f0 + (static_cast<u32>(count) << 2), frame.at(0x20u));
        }
    }

    const Ptr<Object_08BEF140> new_begin = knots->f0;
    const Ptr<Object_08A09824_end> new_end = knots->f4;
    const u32 temporary = frame.at(0x10u);
    const u32 width = static_cast<u32>((static_cast<s32>(new_end - new_begin) >> 2) + 1);
    put(game, frame.at(0x4u), 0u);
    put(game, frame.at(0x24u), width);
    const u32 total = static_cast<u32>(rows) * width;
    const u32 bytes = total << 4;
    put(game, frame.at(0x8u), 0u);
    put(game, frame.at(0xCu), 0u);
    const u32 buffer = static_cast<u32>(gt_libc_memalign(game, 0x10u, bytes));
    put(game, frame.at(0xCu), buffer + bytes);
    put(game, frame.at(0x4u), buffer);
    put(game, frame.at(0x8u), buffer);
    func_089FA09C(game, temporary);  // a1 is what the allocation left
    func_08C1251C(game, buffer, total, temporary);
    func_089F9B74(game, temporary);  // a1 is what the fill call left, a2 / a3 are its arguments
    put(game, frame.at(0x8u), bytes + word(game, frame.at(0x4u)));

    if (rows > 0) {
        s32 row = 0;
        do {
            if (columns > 0) {
                u32 source = (static_cast<u32>(row) * static_cast<u32>(columns)) << 4;
                const u32 destination_row = static_cast<u32>(row) * word(game, frame.at(0x24u));
                u32 destination = 0u;
                s32 column = 0;
                do {
                    u32 base = self->f100.f0;
                    Ptr<Object_089F9B34> at = word(game, frame.at(0x4u)) + ((destination + destination_row) << 4);
                    func_089FB570(game, at, base + source);
                    if (index == column) {  // s7: the knot's slot, or the count when it was appended
                        ++destination;
                        base = self->f100.f0;
                        at = word(game, frame.at(0x4u)) + ((destination + destination_row) << 4);
                        func_089FB570(game, at, base + source);
                    }
                    ++column;
                    ++destination;
                    source += 0x10u;
                } while (columns != column);
            }
            ++row;
        } while (rows != row);
    }

    const Ptr<Object_089ACCA0_3> points = address_of(self->f100);
    if (points != frame.at(0x4u)) func_08C12E58(game, points, frame.at(0x4u));
    const u32 first = word(game, frame.at(0x4u));
    func_08C12060(game, first, word(game, frame.at(0x8u)));
    const u32 storage = word(game, frame.at(0x4u));
    if (storage != 0u) gt_libc_free(game, storage);
}

// Inserts a knot (clamped to 0..1) into the sorted knot vector at self+0xF4, then rebuilds the grid of 16-byte cells at self+0x100
// with one more column per row, the column at the insertion place being duplicated.
GT_FUNCTION(0x08A09AFCu, func_08A09AFC, Void, (Game &game, Ptr<Object_08A09AFC> self, float value)) {
    const Ptr<Object_08C13880> knots = address_of(self->fF4);
    Frame frame(game, 0x70u);
    const u32 position_at = frame.at(0x20u);
    const u32 rows_at = frame.at(0x24u);
    const u32 cells_at = frame.at(4u);
    const u32 end_at = frame.at(8u);

    const Ptr<Object_08A09824_end> knots_end = knots->f4;
    const Ptr<Object_08BEF140> first_knot = knots->f0;
    const s32 count = static_cast<s32>(knots_end - first_knot) >> 2;

    put_float(game, position_at, value);
    put(game, rows_at, static_cast<u32>((static_cast<s32>(self->fEC - self->fE8) >> 2) + 1));
    if (value < 0.0f) put_float(game, position_at, 0.0f);
    if (1.0f < float_at(game, position_at)) put_float(game, position_at, 1.0f);

    float previous = 0.0f;
    s32 place = 0;
    if (count > 0) {
        const float position = float_at(game, position_at);
        while (place != count) {
            const float knot = first_knot[place].f0;
            if (previous <= position && position <= knot) {
                func_08C139E8(game, knots, knots->f0 + static_cast<u32>(place) * 4u, position_at);
                break;
            }
            ++place;
            previous = knot;
        }
    }
    if (place == count) {
        const float position = float_at(game, position_at);
        if (previous <= position && position <= 1.0f) {
            func_08C139E8(game, knots, knots->f0 + static_cast<u32>(count) * 4u, position_at);
        }
    }

    const Ptr<Object_08BEF140> start = knots->f0;
    const u32 width = static_cast<u32>((static_cast<s32>(knots->f4 - start) >> 2) + 1);
    put(game, cells_at, 0u);
    const u32 row_count = word(game, rows_at);
    put(game, end_at, 0u);
    const u32 cell_count = row_count * width;
    put(game, frame.at(0xCu), 0u);
    const u32 bytes = cell_count << 4;
    const u32 cells = static_cast<u32>(gt_libc_memalign(game, 0x10u, bytes));
    put(game, frame.at(0xCu), cells + bytes);
    const u32 stride = word(game, rows_at) << 4;
    put(game, cells_at, cells);
    put(game, end_at, cells);
    const u32 blank = frame.at(0x10u);
    func_089FA09C(game, blank);
    func_08C1251C(game, cells, cell_count, blank);
    func_089F9B74(game, blank);
    put(game, end_at, bytes + word(game, cells_at));

    const s32 columns = count + 1;
    if (s32_at(game, rows_at) > 0) {
        u32 row = 0u;
        do {
            if (columns > 0) {
                u32 source = row << 4;
                u32 destination = source;
                for (s32 column = 0; column != columns; ++column) {
                    func_089FB570(game, word(game, cells_at) + destination, self->f100.f0 + source);
                    if (column == place) {
                        destination += stride;
                        func_089FB570(game, word(game, cells_at) + destination, self->f100.f0 + source);
                    }
                    source += stride;
                    destination += stride;
                }
            }
            ++row;
        } while (row != word(game, rows_at));
    }

    if (self + 0x100u != cells_at) func_08C12E58(game, address_of(self->f100), cells_at);
    func_08C12060(game, word(game, cells_at), word(game, end_at));
    if (word(game, cells_at) != 0u) gt_libc_free(game, word(game, cells_at));
}

// Removes column `index` from the table at `self`: erases its entry from the list at +0xF4 and rebuilds the cell array at +0x100
// (16-byte cells) without that column.
GT_FUNCTION(0x08A09DD0u, func_08A09DD0, Void, (Game &game, Ptr<Object_08A09DD0> self, u32 index)) {
    Frame frame(game, 0x60u);
    const Ptr<Object_08C12584> columns = address_of(self->fF4);
    const s32 outer = (static_cast<s32>(self->fEC - self->fE8) >> 2) + 1;
    func_08C12584(game, columns, columns->f0 + index * 4u);
    const s32 inner = (static_cast<s32>(self->fF4.f4 - self->fF4.f0) >> 2) + 1;
    put(game, frame.at(4u), 0u);
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0xCu), 0u);
    const u32 count = static_cast<u32>(outer) * static_cast<u32>(inner);
    const u32 bytes = count * 16u;
    put(game, frame.at(0x20u), count);
    const u32 cells = static_cast<u32>(gt_libc_memalign(game, 0x10u, bytes));
    put(game, frame.at(0xCu), cells + bytes);
    put(game, frame.at(4u), cells);
    put(game, frame.at(8u), cells);
    func_089FA09C(game, frame.at(0x10u));
    func_08C1251C(game, cells, word(game, frame.at(0x20u)), frame.at(0x10u));
    func_089F9B74(game, frame.at(0x10u));
    put(game, frame.at(8u), bytes + word(game, frame.at(4u)));

    for (s32 row = 0; row < outer; ++row) {
        if (inner <= 0) continue;
        u32 destination = static_cast<u32>(row) * 16u;
        u32 source = destination;
        for (s32 column = 0; column != inner; ++column) {
            func_089FB570(game, word(game, frame.at(4u)) + destination, self->f100.f0 + source);
            if (column == static_cast<s32>(index)) source += static_cast<u32>(outer) * 16u;
            destination += static_cast<u32>(outer) * 16u;
            source += static_cast<u32>(outer) * 16u;
        }
    }

    if (self + 0x100u != frame.at(4u)) func_08C12E58(game, address_of(self->f100), frame.at(4u));
    func_08C12060(game, word(game, frame.at(4u)), word(game, frame.at(8u)));
    if (word(game, frame.at(4u)) != 0u) gt_libc_free(game, word(game, frame.at(4u)));
}

// func_08A09F84(this, const source *other): func_0896E9F4(this, other); with other, its lists +0xE8 / +0xF4
// (func_08BEF574) and +0x100 (func_08C12E58) when flagged (0x20 of +0x1A0), the list +0x10C
// (func_089FB570), the floats +0x11C / +0x120 / +0x150..+0x158, the three colour blocks +0x130 / +0x160 /
// +0x180 (func_089641C4 and their +0x10) and the flag bits 0-7 of +0x1A0 are copied.
GT_FUNCTION(0x08A09F84u, func_08A09F84, Void, (Game &game, Ptr<Object_089E1F4C> self, Ptr<Object_0896E9F4_1> other)) {
    Frame frame(game, 0x20u);
    (void)func_0896E9F4(game, pointer_cast<Object_08808D54>(self), other);
    if (other == 0u) return;
    if ((other->fF0.fB0 & 32u) != 0u && self != other) {
        (void)func_08BEF574(game, address_of(self->fE8), address_of(other->fE8));
        (void)func_08BEF574(game, address_of(self->fF4), other + 244u);
        (void)func_08C12E58(game, address_of(self->f100), other + 256u);
    }
    (void)func_089FB570(game, address_of(self->f10C), other + 268u);
    const auto copy_block = [&](u32 at) {
        if (self == other) return;
        (void)func_089641C4(game, self + at, other + at);
        put(game, self + at + 16u, word(game, other + at + 16u));
    };
    u32 flags = self->f1A0;
    put(game, self + 284u, other->fF0.f2C);
    flags = (flags & ~0xC0u) | (other->fF0.fB0 & 0xC0u);
    self->f1A0 = flags;
    put(game, self + 288u, other->fF0.f30.f0[0u]);
    copy_block(304u);
    for (const u32 at : {336u, 340u, 344u}) put(game, self + at, word(game, other + at));
    copy_block(352u);
    copy_block(384u);
    flags = self->f1A0;
    for (unsigned bit = 0u; bit < 6u; ++bit) {
        flags = (flags & ~(1u << bit)) | (other->fF0.fB0 & (1u << bit));
        self->f1A0 = flags;
    }
}

// 08A0A12C: four sub-objects; the first two calls are guarded by equality, the third path returns or tail-calls.
GT_FUNCTION(0x08A0A12Cu, func_08A0A12C, Word, (Game &game, Ptr<Object_08A0A12C> self, Ptr<Object_08A0A12C_1> a1, Ptr<Object_08A0A12C_1> a2, u32 a3)) {
    {
        Frame frame(game, 0x10u);
        if (self + 0xE8u != a1) {
            func_08BEF574(game, address_of(self->fE8), a1);
        }
        if (self + 0xF4u != a2) {
            func_08BEF574(game, address_of(self->fF4), a2);
        }
        if (self + 0x100u == a3) {
            return self + 0x100u;
        }
    }
    return func_08C12E58(game, address_of(self->f100), a3);
}

GT_FUNCTION(0x08A0AD70u, func_08A0AD70, Void, (Game &game, u32 a0, Ptr<Object_08A0AD70_1> a1)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        func_089F9ED4(game, self, a1->f10);
    }
}

// 0x08A0AE60 (the three floats at sp + 0/+4/+8 are read by 0x08A0AD9C(a0, sp, sp + 4, sp + 8); v0 = f0 = a fraction): a quarter of a value that
// takes the frame's word at +4 as a limit: below 0.25 it is 1 - the word at +8, else the word at 0 gains 1/3 (wrapped below 1 by one),
// is multiplied by 3 and has 1 added; the result is multiplied by 0.25 into f0.
GT_FUNCTION(0x08A0AE60u, func_08A0AE60, Float, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    func_08A0AD9C(game, a0, frame.at(0u), frame.at(0x4u), frame.at(0x8u));
    const float limit = float_at(game, frame.at(0x4u));
    const float third = float_at(game, frame.at(0x8u));
    float scaled;
    if (0.25f <= limit) {
        float advanced = float_at(game, frame.at(0u)) + std::bit_cast<float>(0x3EAAAAABu);
        put_float(game, frame.at(0u), advanced);
        if (1.0f < advanced) {
            advanced = advanced - 1.0f;
            put_float(game, frame.at(0u), advanced);
        }
        scaled = hot::psp_mul(advanced, 3.0f) + 1.0f;
    } else {
        scaled = 1.0f - third;
    }
    return hot::psp_mul(scaled, 0.25f);
}

// 0x08A0AF00: 0x08B2A0EC(&x, &y, &z) fills three floats that are stored at self+0, self+4 and self+8, the old self+0xC float is
// repeated at self+0xC and self+0x10 becomes -1 (returned in v0).
GT_FUNCTION(0x08A0AF00u, func_08A0AF00, Word, (Game &game, Ptr<Object_08A0AF00> self, float f0, float f1, float f2)) {
    Frame frame(game, 0x30u);
    const float kept = self->fC;
    func_08B2A0EC(game, frame.at(0u), frame.at(4u), frame.at(8u), f0, f1, f2);
    const float x = float_at(game, frame.at(0u));
    const float y = float_at(game, frame.at(4u));
    const float z = float_at(game, frame.at(8u));
    self->f10 = 0xFFFFFFFFu;
    self->f0 = x;
    self->f4 = y;
    self->f8 = z;
    self->fC = kept;
    return 0xFFFFFFFFu;
}

// func_08A0B050(this, i): +0x10 = i and, for i >= 0, the block of entry i (func_089F9C6C) copied in
// (func_089641C4).
GT_FUNCTION(0x08A0B050u, func_08A0B050, Void, (Game &game, Ptr<Object_08A0B050> self, u32 i)) {
    self->f10 = i;
    if (static_cast<s32>(i) < 0) return;
    u32 block;
    {
        Frame frame(game, 0x10u);
        block = func_089F9C6C(game, i);
    }
    func_089641C4(game, self, block);
}

GT_FUNCTION(0x08A0B114u, func_08A0B114, Word, (Game &game, u32 a0, u32 a1)) {
    float kept_f0 = 0.0f;
    float kept_f1 = 0.0f;
    for (u32 off = 0u; off < 0x10u; off += 4u) { kept_f1 = float_at(game, a0 + off); kept_f0 = float_at(game, a1 + off); if (off == 8u) {} if (!(kept_f1 == kept_f0)) { return 0u;  } }
    return 1u;
}

GT_FUNCTION(0x08A0B180u, func_08A0B180, Word, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    {
      Frame frame(game, 0x10u);
      {
          const u32 result = func_08A0B114(game, a0, a1);
          answer = result;
      }
  }
    return (answer ^ 1u) & 0xFFu;
}

// 0x08A0B1A4 (a0 and a1 = two ranges, begin at +0 and end at +4): 1 when both hold as many 0x20-byte elements and
// 0x08A0B180 answers 0 for every pair of them, 0 otherwise.
GT_FUNCTION(0x08A0B1A4u, func_08A0B1A4, Word, (Game &game, Ptr<Object_08A0B1A4> left, Ptr<Object_08A0B1A4_1> right)) {
    Frame frame(game, 0x20u);
    const u32 left_first = left->f0;
    const u32 right_first = right->f0;
    const s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>((left->f4 - left_first)) >> 5));
    const s32 other_count = static_cast<s32>(static_cast<u32>(static_cast<s32>((right->f4 - right_first)) >> 5));
    bool equal = false;
    if (count == other_count) {
        equal = true;
        for (s32 index = 0; index < count; ++index) {
            const u32 offset = static_cast<u32>(index) * 0x20u;
            if (func_08A0B180(game, left_first + offset, right_first + offset) != 0u) {
                equal = false;
                break;
            }
        }
    }
    return equal ? 1u : 0u;
}

// 0x08A0B240: the same shape over func_08A0B1A4.
GT_FUNCTION(0x08A0B240u, func_08A0B240, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 answer = func_08A0B1A4(game, a0, a1);
    return (answer ^ 1u) & 0xFFu;
}

GT_FUNCTION(0x08A0B9B8u, func_08A0B9B8, Word, (Game &game)) {
    return word(game, 0x08CF5FD8u);
}

GT_FUNCTION(0x08A0B9C4u, func_08A0B9C4, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF5FD8u, answer);
    return result;
}

GT_FUNCTION(0x08A0B9E8u, func_08A0B9E8, Word, (Game &game)) {
    put(game, 0x08CF5FD8u, 0u);
    return ((0x08CF5FD8u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A0B9F4u, func_08A0B9F4, Word, (Game &game)) {
    return func_08A0B9B8(game);
}

GT_FUNCTION(0x08A0B9FCu, func_08A0B9FC, Word, (Game &game, Ptr<Object_08A0B9FC> self, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    func_08965984(game, pointer_cast<Object_08965984>(self), a1, a2);
    self->f0 = 0x08CC7070u;
    return 0x08CC7070u;
}

GT_FUNCTION(0x08A0BA2Cu, func_08A0BA2C, Void, (Game &game, Ptr<Object_08A0B9FC> self, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    func_08965984(game, pointer_cast<Object_08965984>(self), a1, a2);
    self->f0 = 0x08CC7070u;
}

GT_FUNCTION(0x08A0BADCu, func_08A0BADC, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF5FC4u, 0x08CA9280u, 0x24u, 0x08A0B9C4u, 0x08A0C054u, 0x08A0B9E8u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A0BB38u, func_08A0BB38, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08965844(game, a0, a1);
}

GT_FUNCTION(0x08A0BB40u, func_08A0BB40, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08965844(game, a0, a1);
}

GT_FUNCTION(0x08A0BB48u, func_08A0BB48, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08965854(game, a0, a1);
}

GT_FUNCTION(0x08A0BB50u, func_08A0BB50, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08965854(game, a0, a1);
}

GT_FUNCTION(0x08A0BB58u, func_08A0BB58, Word, (Game &game, u32 out, Ptr<Object_08A0BB58_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_08A0B9F4(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return 1u;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08A76AA0(game, made);
    u32 holds = 0u;
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, made);
    return holds;
}

GT_FUNCTION(0x08A0BC04u, func_08A0BC04, Void, (Game &game, u32 out, u32 source)) {
    func_08965854(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A0BB58(game, out, source);
}

// 0x08A0BD2C: call 0x08965854(a0, 0x08CF6ED8); tail 0x08A0BB58(a0, a1).
GT_FUNCTION(0x08A0BD2Cu, func_08A0BD2C, Word, (Game &game, u32 self, u32 other)) {
    {
        Frame frame(game, 0x10u);
        func_08965854(game, self, 0x08CF6ED8u);
    }
    return func_08A0BB58(game, self, other);
}

// 0x08A0BDD8: the same shape as 0x089F5A00 with the builder 0x08A0BA2C and the receiver 0x08965854.
GT_FUNCTION(0x08A0BDD8u, func_08A0BDD8, Word, (Game &game, u32 self, u32 second, u32 third)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_08A0B9FC> record = func_08A5BC20(game, 0x24u, 4u);
    func_08A0BA2C(game, record, second, third);
    put(game, frame.at(0u), record);
    return func_08965854(game, self, frame.at(0u));
}

// 0x08A0BE48(slot, 0, 0) into a slot at sp + 0; then 0x08A5BAD8(self, word(slot)) unless self is the slot, then 0x08A5B9EC(slot).
GT_FUNCTION(0x08A0BEB8u, func_08A0BEB8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0u);
    func_08A0BE48(game, slot, 0u, 0u);
    if (self != slot) gt_core_holder_reset(game, self, word(game, slot));
    return gt_core_holder_destroy(game, slot);
}

GT_FUNCTION(0x08A0BF00u, func_08A0BF00, Word, (Game &game, Ptr<Object_08A0B9FC> self)) {
    self->f0 = 0x08CC7070u;
    return func_08965A3C(game, pointer_cast<Object_08965984>(self));
}

GT_FUNCTION(0x08A0BF10u, func_08A0BF10, Word, (Game &game, Ptr<Object_08A0B9FC> self)) {
    self->f0 = 0x08CC7070u;
    return func_08965A3C(game, pointer_cast<Object_08965984>(self));
}

GT_FUNCTION(0x08A0BF20u, func_08A0BF20, Void, (Game &game, Ptr<Object_08A0B9FC> self)) {
    self->f0 = 0x08CC7070u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08965A3Cu, {self});
    }
    func_08A5BC54(game, self);
}

} // namespace gt::game
