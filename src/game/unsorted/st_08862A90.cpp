// Structured rewrites of functions from 08862A90 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08862A90 {

using namespace gt::game::structured;

// Checks every item of the owner's group against the holder found for it in the table at word(owner)+0x5AC.
// Argument 0 is the owner; returns 1 when the counts agree and every item is accepted, else 0.
void func_08862A90(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 base = word(rt, owner);
    const u32 group = base + 0x3F80u;
    const u32 table = word(rt, base + 0x5ACu);
    if (call(rt, ctx, 0x08891608u, {group}) == 0u || call(rt, ctx, 0x08891544u, {group}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 source = call(rt, ctx, 0x088915C8u, {group});
    const u32 scratch = frame.at(0u);
    call(rt, ctx, 0x088D65DCu, {scratch});
    call(rt, ctx, 0x08890478u, {source, scratch});
    u32 result = 0u;
    if (call(rt, ctx, 0x088D6114u, {table + 4u, scratch}) != 0u) {
        const u32 raw = word(rt, call(rt, ctx, 0x088915D4u, {group}) + 0xD8u);
        const u32 count = __builtin_bswap32(raw);
        if (count == call(rt, ctx, 0x088DD870u, {table})) {
            if (signed_of(count) <= 0) {
                result = 1u;
            } else {
                const u32 item = frame.at(8u);
                u32 index = 0u;
                for (;;) {
                    call(rt, ctx, 0x088A79ACu, {item, 0u});
                    call(rt, ctx, 0x088902ECu, {source, index, item});
                    const u32 entry = call(rt, ctx, 0x088909BCu, {source, index});
                    const u32 key = __builtin_bswap32(word(rt, entry));
                    ++index;
                    const u32 holder = call(rt, ctx, 0x088DCD90u, {table, key});
                    const bool accepted = holder != 0u && call(rt, ctx, 0x088A41CCu, {holder, item}) != 0u;
                    call(rt, ctx, 0x088A7548u, {item});
                    if (!accepted) break;
                    if (count == index) {
                        result = 1u;
                        break;
                    }
                }
            }
        }
    }
    call(rt, ctx, 0x088D5CF0u, {scratch});
    give(ctx, result);
}

// When 0x08891124(first, last) agrees, refreshes the owner's group and applies the range to it.
// Arguments: object, first, last; returns 1 when 0x08891798 accepted the range, else 0.
void func_08864AC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    u32 result = 0u;
    if (call(rt, ctx, 0x08891124u, {first, last, last}) != 0u) {
        call(rt, ctx, 0x08864A74u, {object});
        call(rt, ctx, 0x08891C54u, {word(rt, object) + 0x3F80u, last});
        if (call(rt, ctx, 0x08891798u, {word(rt, object) + 0x3F80u, first, last}) != 0u) {
            result = 1u;
        } else {
            call(rt, ctx, 0x088916C0u, {word(rt, object) + 0x3F80u});
        }
    }
    give(ctx, result);
}

// Lays out a menu screen from five sizes (arguments 1-5, a zero one takes the default of the table at word(self)), with
// the row count of the group (at least 3). Returns 1, or 0 when the group is not ready.
void func_08865A04(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 bottom = argument(ctx, 1);
    u32 row_height = argument(ctx, 2);
    u32 field_6c_value = argument(ctx, 3);
    u32 field_70_value = argument(ctx, 4);
    u32 field_74_value = argument(ctx, 5);
    GuestFrame frame(ctx, 0x30u);
    const u32 group = word(rt, self) + 0x3F80u;
    if (call(rt, ctx, 0x08891608u, {group}) == 0u || call(rt, ctx, 0x08891544u, {group}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 source = call(rt, ctx, 0x088915C8u, {group});
    s32 rows = signed_of(call(rt, ctx, 0x0888FDE4u, {source}));
    if (rows < 3) rows = 3;
    const u32 count = static_cast<u32>(rows);
    const u32 table = word(rt, self);
    if (bottom == 0u) bottom = word(rt, table + 0x68u);
    if (row_height == 0u) row_height = word(rt, table + 0x6Cu);
    if (field_6c_value == 0u) field_6c_value = word(rt, table + 0x70u);
    if (field_70_value == 0u) field_70_value = word(rt, table + 0x74u);
    if (field_74_value == 0u) field_74_value = word(rt, table + 0x88u);
    const u32 height = count * row_height;
    const u32 step = word(rt, table + 0x7Cu);
    const u32 field_80 = word(rt, table + 0x80u);
    const u32 field_78 = word(rt, table + 0x78u);
    const u32 field_84 = word(rt, table + 0x84u);
    const u32 extra = step * count;
    const u32 rest = field_78 - extra;
    const u32 top = bottom - height;
    call(rt, ctx, 0x088646E4u, {self, count, height, field_6c_value, extra, field_80});
    call(rt, ctx, 0x088659D0u, {self, count, field_70_value, field_84});
    call(rt, ctx, 0x088635CCu, {self, top, rest});
    call(rt, ctx, 0x088638A8u, {self, field_74_value});
    const u32 owner = word(rt, self);
    call(rt, ctx, 0x088D88A8u,
         {word(rt, owner + 0x5ACu), top, height, field_6c_value, field_70_value, field_74_value, count});
    call(rt, ctx, 0x088921D8u, {word(rt, self) + 0x3F80u});
    give(ctx, 1u);
}

// Lays out a list of `count` rows (argument 1); zero sizes (arguments 2-6) take the defaults of the table at word(self).
// A negative argument 7 is returned; otherwise it goes on to 0x0885E498(self, argument 7).
void func_08865B98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    u32 bottom = argument(ctx, 2);
    u32 row_height = argument(ctx, 3);
    u32 field_6c_value = argument(ctx, 4);
    u32 field_70_value = argument(ctx, 5);
    u32 field_74_value = argument(ctx, 6);
    const u32 selection = argument(ctx, 7);
    u32 kept = 0u;
    {
        GuestFrame frame(ctx, 0x40u);
        put(rt, frame.at(0u), selection);
        const u32 table = word(rt, self);
        if (bottom == 0u) bottom = word(rt, table + 0x68u);
        if (row_height == 0u) row_height = word(rt, table + 0x6Cu);
        if (field_6c_value == 0u) field_6c_value = word(rt, table + 0x70u);
        if (field_70_value == 0u) field_70_value = word(rt, table + 0x74u);
        if (field_74_value == 0u) field_74_value = word(rt, table + 0x88u);
        const u32 height = row_height * count;
        const u32 step = word(rt, table + 0x7Cu);
        const u32 field_80 = word(rt, table + 0x80u);
        const u32 field_78 = word(rt, table + 0x78u);
        const u32 field_84 = word(rt, table + 0x84u);
        const u32 extra = step * count;
        const u32 top = bottom - height;
        const u32 rest = field_78 - extra;
        call(rt, ctx, 0x088646E4u, {self, count, height, field_6c_value, extra, field_80});
        call(rt, ctx, 0x088659D0u, {self, count, field_70_value, field_84});
        call(rt, ctx, 0x088635CCu, {self, top, rest});
        call(rt, ctx, 0x088638A8u, {self, field_74_value});
        const u32 owner = word(rt, self);
        call(rt, ctx, 0x088D88A8u,
             {word(rt, owner + 0x5ACu), top, height, field_6c_value, field_70_value, field_74_value, count});
        kept = word(rt, frame.at(0u));
        give(ctx, kept);
        if (signed_of(kept) < 0) return;
    }
    tail_call(ctx, 0x0885E498u, {self, kept});
}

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

// When the object at self+0x5AC is set, builds a record on the stack from fields of `self` and the float argument and
// hands it to 0x08889F64 and 0x08916EFC.
void func_08866CD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float amount = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x60u);
    const u32 player = self + 0x458Cu;
    const u32 slot = self + 0x45D4u;
    const u32 owner = word(rt, self + 0x5ACu);
    if (owner == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 entry = word(rt, owner + 0x5C8u);
    const u32 handle = call(rt, ctx, 0x088FC1B4u, {player});
    put(rt, frame.at(0xCu), handle);
    const u32 record = entry + 0x1Cu;
    put(rt, frame.at(0u), self + 0x44A0u);
    put(rt, frame.at(4u), self + 0x44DCu);
    put(rt, frame.at(8u), self + 0x44BCu);
    put_float(rt, frame.at(0x1Cu), amount);
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x14u), 0u);
    put(rt, frame.at(0x18u), 0u);
    put(rt, frame.at(0x20u), 0u);
    put8(rt, frame.at(0x24u), 0u);
    put8(rt, frame.at(0x25u), 0u);
    const float level = call_float(rt, ctx, 0x088936C0u, {self + 0x600u, self + 0x44DCu, self + 0x44BCu});
    call(rt, ctx, 0x088FC13Cu, {player}, {level});
    call(rt, ctx, 0x08889F64u, {self + 0x4584u, frame.at(0u), slot});
    call(rt, ctx, 0x08916EFCu, {self + 0x45DCu, frame.at(0u), slot, record});
}

// Projects the 3-float point at argument 2 with the index-th matrices of `self`. Stores its depth at argument 4 (if set)
// and its screen position (0..1) at argument 3; returns 0 and a zero position when the depth is negative, else 1.
void func_08867150(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 screen = argument(ctx, 3);
    const u32 depth = argument(ctx, 4);
    GuestFrame frame(ctx, 0x40u);
    const u32 point = frame.at(0u);
    const u32 middle = frame.at(0x10u);
    const u32 offset = index * 64u;
    const float source_x = float_at(rt, source);
    const float source_y = float_at(rt, source + 4u);
    const float source_z = float_at(rt, source + 8u);
    put_float(rt, point, source_x);
    put_float(rt, point + 4u, source_y);
    put_float(rt, point + 8u, source_z);
    put_float(rt, point + 0xCu, 1.0f);
    call(rt, ctx, 0x08B4A774u, {middle, self + (offset + 0x4390u), point});
    call(rt, ctx, 0x08B4A774u, {point, self + (offset + 0x4290u), middle});
    const float z = float_at(rt, point + 8u);
    const float w = float_at(rt, point + 0xCu);
    const float x = float_at(rt, point);
    const float y = float_at(rt, point + 4u);
    if (depth != 0u) put_float(rt, depth, z);
    if (z < 0.0f) {
        put_float(rt, screen + 4u, 0.0f);
        put_float(rt, screen, 0.0f);
        give(ctx, 0u);
        return;
    }
    const float screen_x = (x / w) * 0.5f + 0.5f;
    const float screen_y = 0.5f - (y / w) * 0.5f;
    put_float(rt, screen, screen_x);
    put_float(rt, screen + 4u, screen_y);
    give(ctx, 1u);
}

// Creates the two objects of `owner` (+0x1BC and +0x1C0, 0x100 passed to 0x08ABF3CC) and starts them through their
// virtuals +0xC and +0x30.
void func_08869254(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    u32 last = 0u;
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, owner + 0x1BCu, call(rt, ctx, 0x08ABF3CCu, {0x08C9F618u, 0x100u}));
        const u32 created = call(rt, ctx, 0x08ABF3CCu, {0x08C9F628u, 0x100u});
        const u32 first = word(rt, owner + 0x1BCu);
        put(rt, owner + 0x1C0u, created);
        call_virtual(rt, ctx, first, 0xCu, {first, first});
        const u32 second = word(rt, owner + 0x1C0u);
        call_virtual(rt, ctx, second, 0xCu, {second});
        const u32 again = word(rt, owner + 0x1BCu);
        call_virtual(rt, ctx, again, 0x30u, {again, 0u});
        last = word(rt, owner + 0x1C0u);
        const u32 table = word(rt, last);
        give(ctx, table);
        target = word(rt, table + 0x30u);
    }
    tail_call(ctx, target, {last, 0u});
}

// Per-frame update of a menu object (argument 0, float argument = time step): updates its parts and the child at +0x1BC
// (virtuals +0x30, +0x20, and +0x14 under the heap lock), then goes on to 0x088B0520(self+0x28).
void func_08869444(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float step = float_argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 name = self + 0x1A0u;
        call(rt, ctx, 0x08AF2640u, {name});
        put(rt, self + 0xC4u, name);
        call(rt, ctx, 0x0886A280u, {self + 0x1B0u}, {step});
        call(rt, ctx, 0x0887AC3Cu, {self + 0x74u, 0u}, {step});
        call(rt, ctx, 0x08B046B8u, {self + 0x80u}, {step});
        u32 child = word(rt, self + 0x1BCu);
        call_virtual(rt, ctx, child, 0x30u, {child, 0u});
        child = word(rt, self + 0x1BCu);
        call_virtual(rt, ctx, child, 0x20u, {child}, {step});
        call(rt, ctx, guest::heap_lock, {self});
        child = word(rt, self + 0x1BCu);
        call_virtual(rt, ctx, child, 0x14u, {child});
        call(rt, ctx, guest::heap_unlock, {self});
        child = word(rt, self + 0x1BCu);
        call_virtual(rt, ctx, child, 0x30u, {child, 0u});
    }
    tail_call(ctx, 0x088B0520u, {self + 0x28u});
}

// Builds a 0x34-byte description from 0x08AFAA04(self), hands a copy of it to the part at self+0x90 and calls the
// virtuals of the two objects in its first two words.
void func_0886968C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x90u);
    const u32 source = call(rt, ctx, 0x08AFAA04u, {self});
    const u32 built = frame.at(0x40u);
    const u32 copy = frame.at(0u);
    call(rt, ctx, 0x08AF4DF4u, {built, source, 0u});
    for (u32 offset = 0u; offset != 0x30u; offset += 0x10u) {
        const u32 word_0 = word(rt, built + offset);
        const u32 word_1 = word(rt, built + offset + 4u);
        const u32 word_2 = word(rt, built + offset + 8u);
        const u32 word_3 = word(rt, built + offset + 0xCu);
        put(rt, copy + offset, word_0);
        put(rt, copy + offset + 4u, word_1);
        put(rt, copy + offset + 8u, word_2);
        put(rt, copy + offset + 0xCu, word_3);
    }
    const u32 last = word(rt, built + 0x30u);
    const u32 part = self + 0x90u;
    put(rt, copy + 0x30u, last);
    give(ctx, last);
    call(rt, ctx, 0x0890B4FCu, {part});
    put(rt, part + 0xE0u, 0u);
    call(rt, ctx, 0x08869514u, {self});
    const u32 skip = u8_at(rt, self + 0x1C4u);
    give(ctx, skip);
    if (skip == 0u) call(rt, ctx, 0x08AF12D0u, {word(rt, part + 0x20u), 0u, 1u, 1u});
    call(rt, ctx, 0x0890B92Cu, {part, copy, 0u, 0u});
    const u32 first = word(rt, copy);
    call_virtual(rt, ctx, first, 0x18u, {first});
    const u32 second = word(rt, copy + 4u);
    if (second != 0u) call_virtual(rt, ctx, second, 0x1Cu, {second});
    call(rt, ctx, 0x0886B600u, {second});
}

// Under the heap lock of `self`, looks up (argument 1, argument 2) in the list at self+0x1B0 and passes the float
// argument to 0x0887051C of the object behind member 4 of the entry.
void func_08869BB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    const float amount = float_argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, guest::heap_lock, {self});
        const u32 found = call(rt, ctx, 0x0886A020u, {self + 0x1B0u, key, value});
        if (found != 0u) {
            const u32 member = call(rt, ctx, 0x0886A9A0u, {found, 4u});
            const u32 object = call(rt, ctx, 0x08B93734u, {member});
            if (object != 0u) call(rt, ctx, 0x0887051Cu, {object}, {0.0f, amount, 0.0f});
        }
    }
    tail_call(ctx, guest::heap_unlock, {self});
}

} // namespace st_08862A90
} // namespace gt::game

GT_DECOMP(0x08862A90u, gt::game::st_08862A90::func_08862A90, gt::ReturnKind::Word);
GT_DECOMP(0x08864AC8u, gt::game::st_08862A90::func_08864AC8, gt::ReturnKind::Word);
GT_DECOMP(0x08865A04u, gt::game::st_08862A90::func_08865A04, gt::ReturnKind::Word);
GT_DECOMP(0x08865B98u, gt::game::st_08862A90::func_08865B98, gt::ReturnKind::Word);
GT_DECOMP(0x08866B40u, gt::game::st_08862A90::func_08866B40, gt::ReturnKind::Word);
GT_DECOMP(0x08866CD0u, gt::game::st_08862A90::func_08866CD0, gt::ReturnKind::Word);
GT_DECOMP(0x08867150u, gt::game::st_08862A90::func_08867150, gt::ReturnKind::Word);
GT_DECOMP(0x08869254u, gt::game::st_08862A90::func_08869254, gt::ReturnKind::Word);
GT_DECOMP(0x08869444u, gt::game::st_08862A90::func_08869444, gt::ReturnKind::Word);
GT_DECOMP(0x0886968Cu, gt::game::st_08862A90::func_0886968C, gt::ReturnKind::Word);
GT_DECOMP(0x08869BB4u, gt::game::st_08862A90::func_08869BB4, gt::ReturnKind::Word);
