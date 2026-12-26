// Structured rewrites of functions from 08AC0AC4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AC0AC4 {

using namespace gt::game::structured;

// Constructor dispatch by phase (0 or 1) and priority: for priority 0xFFFF phase 1 tail-calls 0x08AC0E64 and phase 0
// tail-calls 0x08AC0EA4, both with the table 0x08CFFB80; otherwise gives 0xFFFF.
void func_08AC0AC4(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const u32 phase = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    if (phase == 1u) {
        give(ctx, 0xFFFFu);
        if (priority == 0xFFFFu) tail_call(ctx, 0x08AC0E64u, {0x08CFFB80u});
        return;
    }
    if (phase == 0u && priority == 0xFFFFu) {
        give(ctx, 0xFFFFu);
        tail_call(ctx, 0x08AC0EA4u, {0x08CFFB80u});
    }
    give(ctx, 0xFFFFu);
}

// Looks up a name in the record table a1 (+0 header word, +2 count): each record is read into a stack slot, a record
// whose key word is "NAME" goes through 0x08AC2730/0x08AC2864 into a second slot, and when that answers non-negative
// 0x08AC2900's node is the result. Nothing found answers 0.
void func_08AC1788(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    u32 cursor = table + u16_at(rt, table);
    u32 result = 0u;
    if (signed_of(u16_at(rt, table + 2u)) > 0) {
        s32 index = 0;
        for (;;) {
            call(rt, ctx, 0x08AC26A4u, {frame.at(0u), cursor});
            call(rt, ctx, 0x08AC2690u, {frame.at(0u)});
            ++index;
            bool found = false;
            if (given(ctx) == 0x4E414D45u) {  // "NAME"
                call(rt, ctx, 0x08AC2730u, {frame.at(4u), frame.at(0u), 0u});
                call(rt, ctx, 0x08AC2864u, {frame.at(4u)});
                if (signed_of(given(ctx)) < 0) {
                    call(rt, ctx, 0x08AC26DCu, {frame.at(4u)});
                } else {
                    call(rt, ctx, 0x08AC2900u, {frame.at(4u)});
                    result = given(ctx);
                    call(rt, ctx, 0x08AC26DCu, {frame.at(4u)});
                    call(rt, ctx, 0x08AC26B4u, {frame.at(0u)});
                    found = true;
                }
            }
            if (found) break;
            const u32 step = u8_at(rt, cursor + 6u);
            cursor += step;
            call(rt, ctx, 0x08AC26B4u, {frame.at(0u)});
            if (!(index < signed_of(u16_at(rt, table + 2u)))) break;
        }
    }
    give(ctx, result);
}

// Searches the entries of the table at self->+0x30 for the one whose slot (from the +0x34 offset array) gives a non-zero
// 0x08AC1788 result that 0x08B7B8C4 accepts for `wanted`; answers its index, or -1.
void func_08AC187C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = argument(ctx, 0);
    const u32 wanted = argument(ctx, 1);
    u32 table = word(rt, self + 0x30u);
    u32 index = 0xFFFFFFFFu;
    if (table != 0u && wanted != 0u && signed_of(u16_at(rt, table + 0x10u)) > 0) {
        index = 0u;
        for (;;) {
            const u32 slots = word(rt, self + 0x34u);
            const u32 slot = word(rt, slots + index * 4u);
            call(rt, ctx, 0x08AC1788u, {self, table + slot});
            if (given(ctx) != 0u) {
                call(rt, ctx, 0x08B7B8C4u, {given(ctx), wanted});
                if (given(ctx) == 0u) break;
            }
            const u32 next_table = word(rt, self + 0x30u);
            index += 1u;
            if (!(index < u16_at(rt, next_table + 0x10u))) {
                index = 0xFFFFFFFFu;
                break;
            }
            table = next_table;
        }
    }
    give(ctx, index);
}

// Stores a1 at a0 + 0xC, calls 0x08AC221C(a0, 0) and tail-calls 0x08AC223C(a0).
void func_08AC22F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self + 0xCu, value);
        call(rt, ctx, 0x08AC221Cu, {self, 0u});
    }
    tail_call(ctx, 0x08AC223Cu, {self});
}

// Advances the stream a0 by count (a1) bytes: 0x08AC2230 first, then the +0x24 offset grows and the chunks (marker
// 0x454F434D at the head) are walked until one does not fit under the size at +0x28, handing the overflow to the +8
// listener between 0x08AC26A4 and 0x08AC26B4; finally stores the offset at +0x28.
void func_08AC2324(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (call(rt, ctx, 0x08AC2230u, {stream, count}) == 0u) return;

    const auto first_chunk = [&]() {
        const u32 head = word(rt, stream + 0xCu);
        return head + u16_at(rt, head + 4u);
    };
    u32 chunk = word(rt, stream + 0x10u);
    u32 offset = word(rt, stream + 0x24u);
    if (chunk == 0u) chunk = first_chunk();
    offset += count;
    put(rt, stream + 0x24u, offset);

    u32 magic;
    for (;;) {
        magic = word(rt, chunk);
        if (magic == 0x454F434Du) break;
        const u32 previous = offset;
        const u32 size = u16_at(rt, chunk + 4u) << 16;
        if (signed_of(word(rt, stream + 0x28u)) < signed_of(size)) {
            if (signed_of(offset) < signed_of(size)) {
                put(rt, stream + 0x28u, offset);
                give(ctx, 1u);
                return;
            }
            if (word(rt, stream + 8u) != 0u) {
                call(rt, ctx, 0x08AC26A4u, {frame.at(0u), chunk});
                const u32 listener = word(rt, stream + 8u);
                put(rt, stream + 0x14u, frame.at(0u));
                const u32 table = word(rt, listener);
                call_pointer(rt, ctx, word(rt, table + 0x1Cu), {listener, stream, frame.at(0u)});
                put(rt, stream + 0x14u, 0u);
                call(rt, ctx, 0x08AC26B4u, {frame.at(0u)});
                offset = word(rt, stream + 0x24u);
            }
        }
        if (previous == offset) {
            put(rt, stream + 0x10u, chunk);
            chunk += u8_at(rt, chunk + 6u);
        } else {
            chunk = first_chunk();
        }
    }
    put(rt, stream + 0x28u, offset);
    give(ctx, magic);
}

// Stores a2 at a1, asks 0x08AC287C what kind of value it is: kind 1 takes 0x08AC28B8(self) and kind 2 takes
// 0x08AC28D0(self, 0) into a1; answers whether one of the two was stored.
void func_08AC2964(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    put(rt, out, value);
    call(rt, ctx, 0x08AC287Cu, {self, out, value});
    const u32 kind = given(ctx);
    u32 answer = 0u;
    if (kind == 1u) {
        call(rt, ctx, 0x08AC28B8u, {self});
        put(rt, out, given(ctx));
        answer = 1u;
    } else if (kind == 2u) {
        call(rt, ctx, 0x08AC28D0u, {self, 0u});
        put(rt, out, given(ctx));
        answer = 1u;
    }
    give(ctx, answer);
}

// Pumps the stream *self through 0x08C7A858(self->stream, frame +0): a negative entry stores -1 in self->+4 and gives 0,
// the first empty one stores the cursor (+8) in +4 and +8 and gives 1.
void func_08AC2D6C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x170u);
    const u32 self = argument(ctx, 0);
    u32 stream = word(rt, self);
    u32 result = 0u;
    if (signed_of(stream) >= 0) {
        u32 cursor = word(rt, self + 8u);
        put(rt, frame.at(0x158u), 0u);
        for (;;) {
            call(rt, ctx, 0x08C7A858u, {stream, frame.at(0u)});
            const u32 entry = given(ctx);
            if (signed_of(entry) < 0) {
                put(rt, self + 4u, 0xFFFFFFFFu);
                result = 0u;
                break;
            }
            if (entry == 0u) {
                put(rt, self + 8u, cursor);
                put(rt, self + 4u, cursor);
                result = 1u;
                break;
            }
            stream = word(rt, self);
            cursor += 1u;
        }
    }
    give(ctx, result);
}

// Initialises the record at a0 (tag 0x53423031, flag bytes, -1 links, zeroed counters), clears 0x80 bytes at a0 + 0x18 with
// 0x08B36018 and tail-calls it again for 0x80 bytes at a0 + 0x98.
void func_08AC3030(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x53423031u);
        put8(rt, self + 0x15u, 0u);
        put8(rt, self + 0x14u, 1u);
        put(rt, self + 8u, 0xFFFFFFFFu);
        put(rt, self + 4u, 0xFFFFFFFFu);
        put(rt, self + 0xCu, 0u);
        put(rt, self + 0x10u, 0u);
        put8(rt, self + 0x16u, 0u);
        put8(rt, self + 0x17u, 0u);
        call(rt, ctx, 0x08B36018u, {self + 0x18u, 0u, 0x80u, self + 0x15u});
    }
    tail_call(ctx, 0x08B36018u, {self + 0x98u, 0u, 0x80u});
}

// When the ready byte at self + 4 is clear, registers the callback pair (0x08AC3DD4, self) through 0x08B1B96C, stores the
// handle at self, and on success initialises the record at self + 0xC94 and sets the ready byte; answers whether ready.
void func_08AC31B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    u32 ready = 1u;
    if (u8_at(rt, self + 4u) == 0u) {
        put8(rt, self + 5u, 0u);
        put(rt, frame.at(0u), 0x08AC3DD4u);
        put(rt, frame.at(4u), self);
        call(rt, ctx, 0x08B1B96Cu, {frame.at(0u), 0u, 0u});
        const u32 handle = given(ctx);
        put(rt, self, handle);
        ready = 0u;
        if (handle != 0u) {
            call(rt, ctx, 0x08AC3030u, {self + 0xC94u});
            put8(rt, self + 4u, 1u);
            ready = 1u;
        }
    }
    give(ctx, ready);
}

// (a0 = the object, a1 = a destination, a2 = a flag byte, f12 / f13 = two floats): when word(a0 + 4) is set, calls the
// virtual of word(a0): with byte +8 set (cleared first) its +0x30 and the function returns 1; otherwise its +0x34, then
// its +0x38 with the +4 word, and +4 is cleared. Then stores 0x08AB9EF0(0x08CB46F8) at a0 and, when set, calls its +0x28
// virtual with (destination, flag, 0) and stores the result at +4. Returns whether that result is set.
void func_08AC338C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 object = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    const float first = float_argument(ctx, 0);
    const float second = float_argument(ctx, 1);
    u32 result = 0u;
    bool tail = true;
    const u32 count = word(rt, object + 4u);
    if (count != 0u) {
        if (u8_at(rt, object + 8u) != 0u) {
            const u32 owner = word(rt, object);
            put8(rt, object + 8u, 0u);
            call_virtual(rt, ctx, owner, 0x30u, {owner, count, 0u}, {0.0f});
            result = 1u;
            tail = false;
        } else {
            const u32 first_owner = word(rt, object);
            call_virtual(rt, ctx, first_owner, 0x34u, {first_owner, count, 0u}, {0.0f});
            const u32 owner = word(rt, object);
            const u32 pending = word(rt, object + 4u);
            call_virtual(rt, ctx, owner, 0x38u, {owner, pending, 0u});
            put(rt, object + 4u, 0u);
        }
    }
    if (tail) {
        const u32 made = call(rt, ctx, 0x08AB9EF0u, {0x08CB46F8u}, {first, second});
        put(rt, object, made);
        if (made != 0u) {
            const u32 value = call_virtual(rt, ctx, made, 0x28u, {made, destination, flag, 0u}, {first, second});
            put(rt, object + 4u, value);
            result = value != 0u ? 1u : 0u;
        }
    }
    give(ctx, result);
}

} // namespace st_08AC0AC4
} // namespace gt::game

GT_DECOMP(0x08AC0AC4u, gt::game::st_08AC0AC4::func_08AC0AC4, gt::ReturnKind::Word);
GT_DECOMP(0x08AC1788u, gt::game::st_08AC0AC4::func_08AC1788, gt::ReturnKind::Word);
GT_DECOMP(0x08AC187Cu, gt::game::st_08AC0AC4::func_08AC187C, gt::ReturnKind::Word);
GT_DECOMP(0x08AC22F4u, gt::game::st_08AC0AC4::func_08AC22F4, gt::ReturnKind::Word);
GT_DECOMP(0x08AC2324u, gt::game::st_08AC0AC4::func_08AC2324, gt::ReturnKind::Word);
GT_DECOMP(0x08AC2964u, gt::game::st_08AC0AC4::func_08AC2964, gt::ReturnKind::Word);
GT_DECOMP(0x08AC2D6Cu, gt::game::st_08AC0AC4::func_08AC2D6C, gt::ReturnKind::Word);
GT_DECOMP(0x08AC3030u, gt::game::st_08AC0AC4::func_08AC3030, gt::ReturnKind::Word);
GT_DECOMP(0x08AC31B4u, gt::game::st_08AC0AC4::func_08AC31B4, gt::ReturnKind::Word);
GT_DECOMP(0x08AC338Cu, gt::game::st_08AC0AC4::func_08AC338C, gt::ReturnKind::Word);
