// Structured rewrites of functions from 08862A90 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08862A90 {

using namespace gt::game::structured;

// Sets up the screen of `self` from the two words at argument 1: restarts the object at self+0x98, builds a record on the
// stack for 0x0888A0F4 (and 0x08917060), then tells the listener at self+0x94 through its virtuals +0x30 and +0x14.
void func_08866B40(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 words = argument(ctx, 1);
    GuestFrame frame(ctx, 0x70u);
    const u32 name = self + 0x4524u;
    const u32 slot = self + 0x45D4u;
    const u32 record = frame.at(0x14u);
    const u32 first = word(rt, words);
    const u32 second = word(rt, words + 4u);
    call(rt, ctx, 0x0890B3D8u, {word(rt, self + 0x98u)});
    call(rt, ctx, 0x0890B56Cu, {word(rt, self + 0x98u)});
    call(rt, ctx, 0x0890B3E0u, {word(rt, self + 0x98u), second, 0u}, {1.0f});
    call(rt, ctx, 0x08AF2640u, {name});
    const u32 answer = call(rt, ctx, 0x08916C58u, {self + 0x45DCu, first});
    const u32 count = answer == 0u ? 0u : answer + 4u;
    put(rt, word(rt, self + 0x98u) + 0x30u, count);
    const u32 object = word(rt, self + 0x98u);
    const u32 field_28 = word(rt, object + 0x28u);
    const u32 field_e0 = word(rt, object + 0xE0u);
    const u32 field_20 = word(rt, object + 0x20u);
    const u32 field_8 = word(rt, object + 8u);
    const u32 field_10 = word(rt, object + 0x10u);
    const u32 field_18 = word(rt, object + 0x18u);
    put(rt, frame.at(0x18u), field_20);
    put(rt, frame.at(0x1Cu), field_8);
    put(rt, frame.at(0x20u), field_10);
    put(rt, frame.at(0x24u), field_18);
    put(rt, frame.at(0x28u), field_28);
    put(rt, frame.at(0x2Cu), count);
    put(rt, frame.at(0x38u), field_e0);
    put(rt, frame.at(0x14u), name);
    put(rt, frame.at(0x30u), 0u);
    put(rt, frame.at(0x34u), 0u);
    put8(rt, frame.at(0x3Cu), 0u);
    put(rt, frame.at(0x40u), 0u);
    call(rt, ctx, 0x0888A0F4u, {self + 0x4584u, record, slot, first});
    if (answer != 0u) call(rt, ctx, 0x08917060u, {answer, record, slot, first});
    // The fourth argument register still reaches the first virtual: `first`, or what 0x08917060 left there.
    const u32 fourth = answer != 0u ? argument(ctx, 3) : first;
    put(rt, word(rt, self + 0x98u) + 0x34u, name);
    const u32 head = word(rt, self + 0x3F98u);
    const u32 current = word(rt, self + 0x98u);
    const u32 listener = word(rt, self + 0x94u);
    put(rt, frame.at(0u), head);
    put(rt, frame.at(8u), current);
    put(rt, frame.at(4u), 0u);
    const u32 notify = word(rt, word(rt, listener) + 0x30u);
    const GuestResult notified = call_full(rt, ctx, notify, {listener, frame.at(0u), listener, fourth});
    const u32 other = word(rt, self + 0x94u);
    call_virtual(rt, ctx, other, 0x14u, {other, notified.a1});
}

} // namespace st_08862A90
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08862A90;

// Checks every item of the owner's group against the holder found for it in the table at word(owner)+0x5AC.
// Argument 0 is the owner; returns 1 when the counts agree and every item is accepted, else 0.
GT_FUNCTION(0x08862A90u, func_08862A90, Word, (Game &game, u32 owner)) {
    Frame frame(game, 0x30u);
    const u32 base = word(game, owner);
    const u32 group = base + 0x3F80u;
    const u32 table = word(game, base + 0x5ACu);
    if (func_08891608(game, group) == 0u || func_08891544(game, group) == 0u) {
        return 0u;
    }
    const u32 source = func_088915C8(game, group);
    const u32 scratch = frame.at(0u);
    func_088D65DC(game, scratch);
    func_08890478(game, source, scratch);
    u32 result = 0u;
    if (func_088D6114(game, table + 4u, scratch) != 0u) {
        const u32 raw = word(game, func_088915D4(game, group) + 0xD8u);
        const u32 count = __builtin_bswap32(raw);
        if (count == func_088DD870(game, table)) {
            if (signed_of(count) <= 0) {
                result = 1u;
            } else {
                const u32 item = frame.at(8u);
                u32 index = 0u;
                for (;;) {
                    func_088A79AC(game, item, 0u);
                    func_088902EC(game, source, index, item);
                    const u32 entry = func_088909BC(game, source, index);
                    const u32 key = __builtin_bswap32(word(game, entry));
                    ++index;
                    const u32 holder = func_088DCD90(game, table, key);
                    const bool accepted = holder != 0u && func_088A41CC(game, holder, item) != 0u;
                    func_088A7548(game, item);
                    if (!accepted) break;
                    if (count == index) {
                        result = 1u;
                        break;
                    }
                }
            }
        }
    }
    func_088D5CF0(game, scratch);
    return result;
}

// When 0x08891124(first, last) agrees, refreshes the owner's group and applies the range to it.
// Arguments: object, first, last; returns 1 when 0x08891798 accepted the range, else 0.
GT_FUNCTION(0x08864AC8u, func_08864AC8, Word, (Game &game, u32 object, u32 first, u32 last)) {
    Frame frame(game, 0x10u);
    u32 result = 0u;
    if (func_08891124(game, first) != 0u) {
        func_08864A74(game, object);
        func_08891C54(game, word(game, object) + 0x3F80u, last);
        if (func_08891798(game, word(game, object) + 0x3F80u, first, last) != 0u) {
            result = 1u;
        } else {
            func_088916C0(game, word(game, object) + 0x3F80u);
        }
    }
    return result;
}

// Lays out a menu screen from five sizes (arguments 1-5, a zero one takes the default of the table at word(self)), with
// the row count of the group (at least 3). Returns 1, or 0 when the group is not ready.
GT_FUNCTION(0x08865A04u, func_08865A04, Void,
            (Game &game, u32 self, u32 bottom, u32 row_height, u32 field_6c_value, u32 field_70_value, u32 field_74_value)) {
    Frame frame(game, 0x30u);
    const u32 group = word(game, self) + 0x3F80u;
    if (func_08891608(game, group) == 0u || func_08891544(game, group) == 0u) {
        return;
    }
    const u32 source = func_088915C8(game, group);
    s32 rows = signed_of(func_0888FDE4(game, source));
    if (rows < 3) rows = 3;
    const u32 count = static_cast<u32>(rows);
    const u32 table = word(game, self);
    if (bottom == 0u) bottom = word(game, table + 0x68u);
    if (row_height == 0u) row_height = word(game, table + 0x6Cu);
    if (field_6c_value == 0u) field_6c_value = word(game, table + 0x70u);
    if (field_70_value == 0u) field_70_value = word(game, table + 0x74u);
    if (field_74_value == 0u) field_74_value = word(game, table + 0x88u);
    const u32 height = count * row_height;
    const u32 step = word(game, table + 0x7Cu);
    const u32 field_80 = word(game, table + 0x80u);
    const u32 field_78 = word(game, table + 0x78u);
    const u32 field_84 = word(game, table + 0x84u);
    const u32 extra = step * count;
    const u32 rest = field_78 - extra;
    const u32 top = bottom - height;
    func_088646E4(game, self, count, height, field_6c_value, extra, field_80);
    func_088659D0(game, self, count, field_70_value, field_84);
    func_088635CC(game, self, top, rest);
    func_088638A8(game, self, field_74_value);
    const u32 owner = word(game, self);
    func_088D88A8(game, word(game, owner + 0x5ACu), top, height, field_6c_value, field_70_value, field_74_value, count);
    func_088921D8(game, word(game, self) + 0x3F80u);
}

// Lays out a list of `count` rows (argument 1); zero sizes (arguments 2-6) take the defaults of the table at word(self).
// A negative argument 7 is returned; otherwise it goes on to 0x0885E498(self, argument 7).
GT_FUNCTION(0x08865B98u, func_08865B98, Void,
            (Game &game, u32 self, u32 count, u32 bottom, u32 row_height, u32 field_6c_value, u32 field_70_value, u32 field_74_value, u32 selection)) {
    u32 kept = 0u;
    {
        Frame frame(game, 0x40u);
        put(game, frame.at(0u), selection);
        const u32 table = word(game, self);
        if (bottom == 0u) bottom = word(game, table + 0x68u);
        if (row_height == 0u) row_height = word(game, table + 0x6Cu);
        if (field_6c_value == 0u) field_6c_value = word(game, table + 0x70u);
        if (field_70_value == 0u) field_70_value = word(game, table + 0x74u);
        if (field_74_value == 0u) field_74_value = word(game, table + 0x88u);
        const u32 height = row_height * count;
        const u32 step = word(game, table + 0x7Cu);
        const u32 field_80 = word(game, table + 0x80u);
        const u32 field_78 = word(game, table + 0x78u);
        const u32 field_84 = word(game, table + 0x84u);
        const u32 extra = step * count;
        const u32 top = bottom - height;
        const u32 rest = field_78 - extra;
        func_088646E4(game, self, count, height, field_6c_value, extra, field_80);
        func_088659D0(game, self, count, field_70_value, field_84);
        func_088635CC(game, self, top, rest);
        func_088638A8(game, self, field_74_value);
        const u32 owner = word(game, self);
        func_088D88A8(game, word(game, owner + 0x5ACu), top, height, field_6c_value, field_70_value, field_74_value, count);
        kept = word(game, frame.at(0u));
        if (signed_of(kept) < 0) return;
    }
    func_0885E498(game, self, kept);
}

// When the object at self+0x5AC is set, builds a record on the stack from fields of `self` and the float argument and
// hands it to 0x08889F64 and 0x08916EFC.
GT_FUNCTION(0x08866CD0u, func_08866CD0, Word, (Game &game, u32 self, float amount)) {
    Frame frame(game, 0x60u);
    const u32 player = self + 0x458Cu;
    const u32 slot = self + 0x45D4u;
    const u32 owner = word(game, self + 0x5ACu);
    if (owner == 0u) {
        return 0u;
    }
    const u32 entry = word(game, owner + 0x5C8u);
    const u32 handle = func_088FC1B4(game, player);
    put(game, frame.at(0xCu), handle);
    const u32 record = entry + 0x1Cu;
    put(game, frame.at(0u), self + 0x44A0u);
    put(game, frame.at(4u), self + 0x44DCu);
    put(game, frame.at(8u), self + 0x44BCu);
    put_float(game, frame.at(0x1Cu), amount);
    put(game, frame.at(0x10u), 0u);
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x18u), 0u);
    put(game, frame.at(0x20u), 0u);
    put8(game, frame.at(0x24u), 0u);
    put8(game, frame.at(0x25u), 0u);
    const float level = func_088936C0(game, self + 0x600u);
    func_088FC13C(game, player, level);
    func_08889F64(game, self + 0x4584u, frame.at(0u), slot);
    return func_08916EFC(game, self + 0x45DCu, frame.at(0u), slot, record);
}

// Projects the 3-float point at argument 2 with the index-th matrices of `self`. Stores its depth at argument 4 (if set)
// and its screen position (0..1) at argument 3; returns 0 and a zero position when the depth is negative, else 1.
GT_FUNCTION(0x08867150u, func_08867150, Word, (Game &game, u32 self, u32 index, u32 source, u32 screen, u32 depth)) {
    Frame frame(game, 0x40u);
    const u32 point = frame.at(0u);
    const u32 middle = frame.at(0x10u);
    const u32 offset = index * 64u;
    const float source_x = float_at(game, source);
    const float source_y = float_at(game, source + 4u);
    const float source_z = float_at(game, source + 8u);
    put_float(game, point, source_x);
    put_float(game, point + 4u, source_y);
    put_float(game, point + 8u, source_z);
    put_float(game, point + 0xCu, 1.0f);
    func_08B4A774(game, middle, self + (offset + 0x4390u), point);
    func_08B4A774(game, point, self + (offset + 0x4290u), middle);
    const float z = float_at(game, point + 8u);
    const float w = float_at(game, point + 0xCu);
    const float x = float_at(game, point);
    const float y = float_at(game, point + 4u);
    if (depth != 0u) put_float(game, depth, z);
    if (z < 0.0f) {
        put_float(game, screen + 4u, 0.0f);
        put_float(game, screen, 0.0f);
        return 0u;
    }
    const float screen_x = (x / w) * 0.5f + 0.5f;
    const float screen_y = 0.5f - (y / w) * 0.5f;
    put_float(game, screen, screen_x);
    put_float(game, screen + 4u, screen_y);
    return 1u;
}

// Creates the two objects of `owner` (+0x1BC and +0x1C0, 0x100 passed to 0x08ABF3CC) and starts them through their
// virtuals +0xC and +0x30.
GT_FUNCTION(0x08869254u, func_08869254, Void, (Game &game, u32 owner)) {
    u32 last = 0u;
    u32 target = 0u;
    {
        Frame frame(game, 0x10u);
        put(game, owner + 0x1BCu, func_08ABF3CC(game, 0x08C9F618u, 0x100u));
        const u32 created = func_08ABF3CC(game, 0x08C9F628u, 0x100u);
        const u32 first = word(game, owner + 0x1BCu);
        put(game, owner + 0x1C0u, created);
        call_virtual(game, first, 0xCu, {first, first});
        const u32 second = word(game, owner + 0x1C0u);
        call_virtual(game, second, 0xCu, {second});
        const u32 again = word(game, owner + 0x1BCu);
        call_virtual(game, again, 0x30u, {again, 0u});
        last = word(game, owner + 0x1C0u);
        const u32 table = word(game, last);
        target = word(game, table + 0x30u);
    }
    call_address(game, target, {last, 0u});
}

// Per-frame update of a menu object (argument 0, float argument = time step): updates its parts and the child at +0x1BC
// (virtuals +0x30, +0x20, and +0x14 under the heap lock), then goes on to 0x088B0520(self+0x28).
GT_FUNCTION(0x08869444u, func_08869444, Void, (Game &game, u32 self, float step)) {
    {
        Frame frame(game, 0x20u);
        const u32 name = self + 0x1A0u;
        func_08AF2640(game, name);
        put(game, self + 0xC4u, name);
        func_0886A280(game, self + 0x1B0u, step);
        func_0887AC3C(game, self + 0x74u, 0u, step);
        func_08B046B8(game, self + 0x80u, step);
        u32 child = word(game, self + 0x1BCu);
        call_virtual(game, child, 0x30u, {child, 0u});
        child = word(game, self + 0x1BCu);
        call_virtual(game, child, 0x20u, {child}, {step});
        gt_libc_page_heap_heap_lock(game, self);
        child = word(game, self + 0x1BCu);
        call_virtual(game, child, 0x14u, {child});
        gt_libc_page_heap_heap_unlock(game, self);
        child = word(game, self + 0x1BCu);
        call_virtual(game, child, 0x30u, {child, 0u});
    }
    func_088B0520(game, self + 0x28u);
}

// Builds a 0x34-byte description from 0x08AFAA04(self), hands a copy of it to the part at self+0x90 and calls the
// virtuals of the two objects in its first two words.
GT_FUNCTION(0x0886968Cu, func_0886968C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x90u);
    const u32 source = func_08AFAA04(game);
    const u32 built = frame.at(0x40u);
    const u32 copy = frame.at(0u);
    func_08AF4DF4(game, built, source, 0u);
    for (u32 offset = 0u; offset != 0x30u; offset += 0x10u) {
        const u32 word_0 = word(game, built + offset);
        const u32 word_1 = word(game, built + offset + 4u);
        const u32 word_2 = word(game, built + offset + 8u);
        const u32 word_3 = word(game, built + offset + 0xCu);
        put(game, copy + offset, word_0);
        put(game, copy + offset + 4u, word_1);
        put(game, copy + offset + 8u, word_2);
        put(game, copy + offset + 0xCu, word_3);
    }
    const u32 last = word(game, built + 0x30u);
    const u32 part = self + 0x90u;
    put(game, copy + 0x30u, last);
    func_0890B4FC(game);
    put(game, part + 0xE0u, 0u);
    func_08869514(game, self);
    const u32 skip = u8_at(game, self + 0x1C4u);
    if (skip == 0u) func_08AF12D0(game, word(game, part + 0x20u), 0u, 1u, 1u);
    func_0890B92C(game, part, copy, 0u);
    const u32 first = word(game, copy);
    call_virtual(game, first, 0x18u, {first});
    const u32 second = word(game, copy + 4u);
    if (second != 0u) call_virtual(game, second, 0x1Cu, {second});
    func_0886B600(game);
}

// Under the heap lock of `self`, looks up (argument 1, argument 2) in the list at self+0x1B0 and passes the float
// argument to 0x0887051C of the object behind member 4 of the entry.
GT_FUNCTION(0x08869BB4u, func_08869BB4, Void, (Game &game, u32 self, u32 key, u32 value, float amount)) {
    {
        Frame frame(game, 0x20u);
        gt_libc_page_heap_heap_lock(game, self);
        const u32 found = func_0886A020(game, self + 0x1B0u, key, value);
        if (found != 0u) {
            const u32 member = func_0886A9A0(game, found, 4u);
            const u32 object = func_08B93734(game, member);
            if (object != 0u) func_0887051C(game, object, 0.0f, amount, 0.0f);
        }
    }
    gt_libc_page_heap_heap_unlock(game, self);
}

} // namespace gt::game

GT_DECOMP(0x08866B40u, gt::game::st_08862A90::func_08866B40, gt::ReturnKind::Word);
