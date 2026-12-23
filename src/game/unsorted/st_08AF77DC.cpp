// Structured rewrites of functions from 08AF77DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AF77DC {

using namespace gt::game::structured;

namespace {

// Calls `object->virtual_40(object, 0, ...)`, then tail calls 0x08B52B00 on self + 0x2C with the same arguments and the answer in t1.
static void forward_through_virtual_114(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 fourth = argument(ctx, 4);
    const u32 object = argument(ctx, 5);
    const u32 sixth = argument(ctx, 6);
    const u32 seventh = argument(ctx, 7);
    u32 answer = 0u;
    {
        GuestFrame frame(ctx, 0x30u);
        // The caller's two stack arguments are put back after the virtual call.
        const u32 stacked_low = word(rt, frame.at(0x30u));
        const u32 stacked_high = word(rt, frame.at(0x34u));
        answer = call_virtual(rt, ctx, object, 0x40u, {object, 0u, second, third, fourth, object, sixth, seventh});
        put(rt, frame.at(0x30u), stacked_low);
        put(rt, frame.at(0x34u), stacked_high);
    }
    tail_call(ctx, 0x08B52B00u, {self + 0x2Cu, first, second, third, fourth, answer, sixth, seventh});
}

// Runs self's virtual +0x14, stores the count (0 when below 2) and the value, starts a query on self + 0x2C and, when it
// starts, keeps the two words and runs virtual +0x34. v0 = whether it started.
static void start_query_114(Runtime &rt, AllegrexContext &ctx, u32 query_t2, u32 query_t3, u32 stacked) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    const u32 count = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    call_virtual(rt, ctx, self, 0x14u, {self, first, second, value, count, argument(ctx, 5), argument(ctx, 6)});
    put(rt, self + 0x28u, signed_of(count) < 2 ? 0u : count);
    put(rt, self + 0xCu, value);
    put(rt, frame.at(0u), stacked);
    const u32 started =
        call(rt, ctx, 0x08B52B70u, {self + 0x2Cu, first, second, 0u, value, count, query_t2, query_t3}) != 0u ? 1u : 0u;
    if (started != 0u) {
        const u32 table = word(rt, self);
        put(rt, self + 4u, first);
        put(rt, self + 8u, second);
        call_pointer(rt, ctx, word(rt, table + 0x34u), {self, 0u, 0u, first, second});
    }
    give(ctx, started);
}

// Copies one 0x3C-byte record.
static void copy_record_114(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

} // namespace

// Advances a runner by the frame delta (f12) over the 8-byte segments of the table at +8, forwards or backwards; a0 = its
// state block. +0x10 = distance in the segment, +0xC/+0xE = indices, +0x14 = settle count, +0x16 = direction, +1 = mode.
void func_08AF77DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    s32 settle = s16_at(rt, self + 0x14u);
    if (settle > 0) {
        give(ctx, static_cast<u32>(settle));
        return;
    }
    u32 index = u16_at(rt, self + 0xCu);
    const u32 table = word(rt, self + 8u);
    float last = float_at(rt, self + 0x10u);
    float remaining = last + float_argument(ctx, 0);
    put_float(rt, self + 0x10u, remaining);
    for (;;) {
        const float length = std::fabs(float_at(rt, table + (index & 0xFFFFu) * 8u));
        if (!(length <= remaining)) break;
        // The segment is used up: the next index becomes the current one and the mode picks the one after it.
        remaining -= length;
        index = u16_at(rt, self + 0xEu);
        const u32 mode = u8_at(rt, self + 1u);
        put_float(rt, self + 0x10u, remaining);
        put16(rt, self + 0xCu, index);
        if (mode == 1u) {
            if (index == 0u) {
                put8(rt, self + 0x16u, 1u);
            } else if (index == u16_at(rt, self + 4u) - 1u) {
                put8(rt, self + 0x16u, 0xFFFFFFFFu);
            }
            const s32 direction = s8_at(rt, self + 0x16u);
            put16(rt, self + 0xEu, u16_at(rt, self + 0xCu) + static_cast<u32>(direction));
        } else if (mode == 0u) {
            put16(rt, self + 0xEu, index == u16_at(rt, self + 4u) - 1u ? 0u : index + 1u);
        } else if (mode == 2u) {
            if (index == u16_at(rt, self + 4u) - 1u) {
                put_float(rt, self + 0x10u, 0.0f);
            } else {
                put16(rt, self + 0xEu, index + 1u);
            }
        }
        if (float_at(rt, table + (index & 0xFFFFu) * 8u) < 0.0f) {
            ++settle;
            put16(rt, self + 0x14u, static_cast<u32>(settle));
        }
        if (static_cast<s16>(settle) > 0) {
            remaining = 0.0f;
            put_float(rt, self + 0x10u, remaining);
        } else {
            remaining = float_at(rt, self + 0x10u);
        }
    }
    // Run backwards while the distance is negative.
    while (remaining < 0.0f) {
        if (float_at(rt, table + (index & 0xFFFFu) * 8u) < 0.0f && 0.0f <= last) {
            ++settle;
            put16(rt, self + 0x14u, static_cast<u32>(settle));
        }
        if (static_cast<s16>(settle) > 0) {
            put_float(rt, self + 0x10u, 0.0f);
            break;
        }
        const u32 mode = u8_at(rt, self + 1u);
        put16(rt, self + 0xEu, index);
        if (mode == 1u) {
            const u32 current = index & 0xFFFFu;
            if (current == 0u) {
                put8(rt, self + 0x16u, 0xFFFFFFFFu);
            } else if (current == u16_at(rt, self + 4u) - 1u) {
                put8(rt, self + 0x16u, 1u);
            }
            index -= static_cast<u32>(s8_at(rt, self + 0x16u));
            put16(rt, self + 0xCu, index);
        } else if (mode == 0u) {
            index = (index & 0xFFFFu) != 0u ? (index & 0xFFFFu) - 1u : u16_at(rt, self + 4u) - 1u;
            put16(rt, self + 0xCu, index);
        } else if (mode == 2u) {
            if ((index & 0xFFFFu) != 0u) {
                index = (index & 0xFFFFu) - 1u;
                put16(rt, self + 0xCu, index);
            } else {
                put16(rt, self + 0xEu, u16_at(rt, self + 4u) < 2u ? 0u : 1u);
                remaining = 0.0f;
                put_float(rt, self + 0x10u, remaining);
            }
        }
        remaining += std::fabs(float_at(rt, table + (index & 0xFFFFu) * 8u));
        put_float(rt, self + 0x10u, remaining);
        last = remaining;
    }
    put8(rt, self + 0x17u, 1u);
    give(ctx, 1u);
}

// For every entry (0x30 bytes, table at self + 0x30) runs 0x08AF6474 on its non-negative id number `kind` (a1).
// a0 = self, a2 = the source (nothing happens when null).
void func_08AF80BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 kind = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    if (source == 0u) return;
    const u32 field_64 = word(rt, self + 0x64u);
    give(ctx, field_64);
    put(rt, frame.at(0u), field_64);
    call(rt, ctx, 0x08AF80A8u, {frame.at(0u), source, source});
    u32 count = u16_at(rt, self + 0x10u);
    if (count == 0u) return;
    u32 index = 0u;
    do {
        const u32 entry = word(rt, self + 0x30u) + index * 0x30u;
        const s32 id = s32_at(rt, kind * 4u + entry + 0x20u);
        ++index;
        if (id >= 0) {
            call(rt, ctx, 0x08AF6474u, {frame.at(0u), static_cast<u32>(id), word(rt, source + 4u)});
            count = u16_at(rt, self + 0x10u);
        }
    } while (signed_of(index) < signed_of(count));
    give(ctx, 0u);
}

// Releases the object (a1) through 0x08B567F4; when the manager at 0x08D472AC is active it first locks it, drops the
// id of self's (a0) record number a2 (-1 when negative) and ends in 0x08B56940.
void func_08AF8590(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const s32 index = signed_of(argument(ctx, 2));
    bool active = false;
    {
        GuestFrame frame(ctx, 0x10u);
        give(ctx, self);
        active = u8_at(rt, 0x08D472ACu + 0x50u) != 0u;
        if (active) {
            s32 id = -1;
            if (index >= 0) {
                const u32 record = static_cast<u32>(index) * 128u + word(rt, self + 0x9Cu);
                give(ctx, record);
                id = s16_at(rt, record + 0xAu);
            }
            call(rt, ctx, 0x08B569A0u, {object, object, static_cast<u32>(index)});
            call(rt, ctx, 0x08AFBD3Cu, {0x08D472ACu, static_cast<u32>(id)});
            call(rt, ctx, 0x08B567F4u, {object});
        }
    }
    if (active) {
        tail_call(ctx, 0x08B56940u, {});
    } else {
        tail_call(ctx, 0x08B567F4u, {object});
    }
}

// Runs 0x08AF9784(self, source, flag); with the flag set, fills self + 0x30 from the source and, when that is non-zero,
// passes it with the source's four words to 0x08B5379C.
void func_08AF9794(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    u32 value = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08AF9784u, {self, source, argument(ctx, 2)});
        if (flag == 0u) return;
        call(rt, ctx, 0x08C4199Cu, {source, self + 0x30u});
        value = word(rt, self + 0x30u);
        give(ctx, value);
        if (value == 0u) return;
    }
    tail_call(ctx, 0x08B5379Cu,
              {word(rt, source), value, word(rt, source + 4u), word(rt, source + 8u), word(rt, source + 0xCu)});
}

// Runs 0x08AF9E88 on every entry of the range 0x08AF9DF0 gives for self (a0), passing a2 and a3; v0 = whether any
// answered non-zero.
void func_08AF9FB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    u32 any = 0u;
    if (word(rt, self + 0x34u) != 0u) {
        const u64 range = call_wide(rt, ctx, 0x08AF9DF0u, {self, argument(ctx, 1), 0u, second});
        const u32 begin = static_cast<u32>(range);
        const u32 end = static_cast<u32>(range >> 32);
        put(rt, frame.at(0u), begin);
        put(rt, frame.at(4u), end);
        for (u32 entry = begin; entry != end; entry += 8u) {
            const u32 answer = call(rt, ctx, 0x08AF9E88u, {self, word(rt, entry + 4u), first, second});
            any = (any | answer) != 0u ? 1u : 0u;
        }
    }
    give(ctx, any);
}

// Runs 0x08AFA208(self, a1, flag, index, a3) for every index below the count at self + 0x10.
void func_08AFA364(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    const u32 extra = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    for (s32 index = 0; index < signed_of(u16_at(rt, self + 0x10u)); ++index) {
        call(rt, ctx, 0x08AFA208u, {self, source, flag, static_cast<u32>(index), extra});
    }
    give(ctx, 0u);
}

// Asks the object in t1 (virtual +0x40), then forwards all arguments, with the answer as t1, to 0x08B52B00 on self + 0x2C.
void func_08AFA4B8(Runtime &rt, AllegrexContext &ctx) {
    forward_through_virtual_114(rt, ctx);
}

// Asks the object in t1 (virtual +0x40), then forwards all arguments, with the answer as t1, to 0x08B52B00 on self + 0x2C.
void func_08AFA6CC(Runtime &rt, AllegrexContext &ctx) {
    forward_through_virtual_114(rt, ctx);
}

// Starts a query on self (a0) for the words a1/a2, with value a3, count t0, and t1/t2 handed on to 0x08B52B70.
void func_08AFA88C(Runtime &rt, AllegrexContext &ctx) {
    start_query_114(rt, ctx, 0u, argument(ctx, 5), argument(ctx, 6));
}

// Starts a query on self (a0) for the words a1/a2, with value a3, count t0, and t1 handed on to 0x08B52B70 (flag 1).
void func_08AFAE68(Runtime &rt, AllegrexContext &ctx) {
    start_query_114(rt, ctx, 1u, 0u, argument(ctx, 5));
}

// Formats a name from a1/a2, builds a record from it and the source (a3); if that leaves no error, builds a second one
// from the source, a0 and a1 * a2 * 12 bytes. v0 = 1 when the record ends as zero.
void func_08AFC55C(Runtime &rt, AllegrexContext &ctx) {
    const u32 data = argument(ctx, 0);
    const u32 width = argument(ctx, 1);
    const u32 height = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    GuestFrame frame(ctx, 0x360u);
    const u32 name = frame.at(0xC0u);
    const u32 status = frame.at(0x80u);
    call(rt, ctx, guest::sprintf,
         {name, 0x08CB4AC4u, width, height, argument(ctx, 4), argument(ctx, 5), argument(ctx, 6), argument(ctx, 7)});
    call(rt, ctx, 0x08B0CE58u, {status});
    const u32 length = call(rt, ctx, guest::strlen, {name});
    call(rt, ctx, 0x08B0F6F0u, {frame.at(0x2C0u), source, name, length});
    copy_record_114(rt, frame.at(0x40u), frame.at(0x2C0u));
    copy_record_114(rt, status, frame.at(0x40u));
    if (word(rt, status) != 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x08B0EF1Cu, {frame.at(0x300u), source, data, width * height * 12u});
    copy_record_114(rt, frame.at(0u), frame.at(0x300u));
    copy_record_114(rt, status, frame.at(0u));
    give(ctx, word(rt, status) == 0u ? 1u : 0u);
}

// Copies self's (a0) 16 bytes to a2, then writes to a1 what 0x08BAC428 makes from the vector at self[0xD8] + 0x24 and the
// object at self + 0x20.
void func_08AFD67C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 copy = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    const u32 position = frame.at(0x10u);
    const u32 result = frame.at(0x1Cu);
    const u32 field_4 = word(rt, self + 4u);
    const u32 field_8 = word(rt, self + 8u);
    const u32 field_0 = word(rt, self);
    const u32 field_c = word(rt, self + 0xCu);
    put(rt, copy + 4u, field_4);
    put(rt, copy + 8u, field_8);
    put(rt, copy, field_0);
    put(rt, copy + 0xCu, field_c);
    const u32 vector = word(rt, self + 0xD8u) + 0x24u;
    put(rt, position, word(rt, vector));
    put(rt, position + 4u, word(rt, vector + 4u));
    put(rt, position + 8u, word(rt, vector + 8u));
    const u64 pair = call_wide(rt, ctx, 0x08BAE278u, {self, position, copy, field_4, field_8});
    put(rt, frame.at(0u), static_cast<u32>(pair));
    put(rt, frame.at(4u), static_cast<u32>(pair >> 32));
    const u64 found = call_wide(rt, ctx, 0x08C45F80u, {self + 0x20u, frame.at(0u)});
    const u32 entry = static_cast<u32>(found >> 32);
    put(rt, frame.at(8u), static_cast<u32>(found));
    put(rt, frame.at(0xCu), entry);
    const u32 high = word(rt, entry + 4u);
    const u32 low = word(rt, entry);
    call(rt, ctx, 0x08BAC284u, {result, low, high});
    call(rt, ctx, 0x08BAC428u, {out, word(rt, frame.at(8u)), result});
}

} // namespace st_08AF77DC
} // namespace gt::game

GT_DECOMP(0x08AF77DCu, gt::game::st_08AF77DC::func_08AF77DC, gt::ReturnKind::Word);
GT_DECOMP(0x08AF80BCu, gt::game::st_08AF77DC::func_08AF80BC, gt::ReturnKind::Word);
GT_DECOMP(0x08AF8590u, gt::game::st_08AF77DC::func_08AF8590, gt::ReturnKind::Word);
GT_DECOMP(0x08AF9794u, gt::game::st_08AF77DC::func_08AF9794, gt::ReturnKind::Word);
GT_DECOMP(0x08AF9FB0u, gt::game::st_08AF77DC::func_08AF9FB0, gt::ReturnKind::Word);
GT_DECOMP(0x08AFA364u, gt::game::st_08AF77DC::func_08AFA364, gt::ReturnKind::Word);
GT_DECOMP(0x08AFA4B8u, gt::game::st_08AF77DC::func_08AFA4B8, gt::ReturnKind::Word);
GT_DECOMP(0x08AFA6CCu, gt::game::st_08AF77DC::func_08AFA6CC, gt::ReturnKind::Word);
GT_DECOMP(0x08AFA88Cu, gt::game::st_08AF77DC::func_08AFA88C, gt::ReturnKind::Word);
GT_DECOMP(0x08AFAE68u, gt::game::st_08AF77DC::func_08AFAE68, gt::ReturnKind::Word);
GT_DECOMP(0x08AFC55Cu, gt::game::st_08AF77DC::func_08AFC55C, gt::ReturnKind::Word);
GT_DECOMP(0x08AFD67Cu, gt::game::st_08AF77DC::func_08AFD67C, gt::ReturnKind::Word);
