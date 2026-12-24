// Structured rewrites of functions from 08BDE2F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BDE2F0 {

using namespace gt::game::structured;

namespace {

// Copy-constructs the vector of 2-byte elements {begin, end, capacity end} at `vector` from the one at `source`; `copy`
// (0x08BDD8D8 or 0x08BDD910) moves the elements and returns the new end, `scratch` is the callee's 1-byte scratch.
static void copy_vector_zr468(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 source, u32 copy, u32 scratch) {
    const u32 source_end = word(rt, source + 4u);
    const u32 source_begin = word(rt, source);
    put(rt, vector + 4u, 0u);
    const s32 count = signed_of(source_end - source_begin) >> 1;
    put(rt, vector, 0u);
    put(rt, vector + 8u, 0u);
    u32 bytes = 0u;
    u32 buffer = 0u;
    if (count != 0) {
        bytes = static_cast<u32>(count) * 2u;
        buffer = call(rt, ctx, guest::malloc, {bytes});
    }
    put(rt, vector + 4u, buffer);
    put(rt, vector, buffer);
    const u32 from = word(rt, source);
    const u32 to = word(rt, source + 4u);
    put(rt, vector + 8u, buffer + bytes);
    const u32 end = call(rt, ctx, copy, {from, to, buffer, scratch});
    put(rt, vector + 4u, end);
}

} // namespace

// Constructs `count` (a1) records of 0x1C bytes at `records` (a0) as copies of the record at `source` (a2): the word at +0,
// then the two vectors of 2-byte elements at +4 (copied with 0x08BDD8D8) and +0x10 (0x08BDD910). A null record is skipped.
void func_08BDE2F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 records = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0x10u), count);
    for (u32 index = 0u; index != count; ++index) {
        const u32 record = records + index * 0x1Cu;
        if (record != 0u) {
            put(rt, record, word(rt, source));
            copy_vector_zr468(rt, ctx, record + 4u, source + 4u, 0x08BDD8D8u, frame.at(1u));
            copy_vector_zr468(rt, ctx, record + 0x10u, source + 0x10u, 0x08BDD910u, frame.at(0u));
        }
    }
    if (count != 0u) give(ctx, word(rt, frame.at(0x10u)));
}

// Stores the float argument f12 at frame+0 and calls 0x0896A9C4(a0, 0, 0, frame+0, 0); returns what the call leaves.
void func_08BE96B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const float value = float_argument(ctx, 0);
    put_float(rt, frame.at(0u), value);
    call(rt, ctx, 0x0896A9C4u, {object, 0u, 0u, frame.at(0u), 0u}, {value});
}

// Calls two functions picked from the pairs at self +0x14/+0x18 and +0x1C/+0x20 (an odd member holds a table offset; the
// second call gets the first answer), then builds a holder from the result, assigns it to `output` and releases it.
void func_08BEB7BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    const u32 extra = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 member = word(rt, self + 0x18u);
    const u32 object = word(rt, holder);
    const u32 adjust = word(rt, self + 0x14u);
    const u32 target = object + static_cast<u32>(signed_of(member) >> 1);
    const u32 function = (member & 1u) != 0u ? word(rt, word(rt, target) + adjust) : adjust;
    const u32 answer = call_pointer(rt, ctx, function, {target, adjust, object, extra});
    const u32 second_member = word(rt, self + 0x20u);
    const u32 second_target = answer + static_cast<u32>(signed_of(second_member) >> 1);
    u32 second_function = 0u;
    if ((second_member & 1u) != 0u) {
        const u32 table = word(rt, second_target);
        second_function = word(rt, table + word(rt, self + 0x1Cu));
        give(ctx, second_target);
    } else {
        second_function = word(rt, self + 0x1Cu);
        give(ctx, 0u);
    }
    const u32 result = call(rt, ctx, second_function, {second_target, second_member, answer});
    call(rt, ctx, 0x08B88F44u, {frame.at(4u), result});
    call(rt, ctx, 0x08BE9EECu, {frame.at(8u), frame.at(4u)});
    if (output != frame.at(8u)) call(rt, ctx, 0x08A5BAD8u, {output, word(rt, frame.at(8u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    const u32 text = word(rt, frame.at(4u));
    give(ctx, 0x08D74FD0u);
    if (text - 0xCu != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu});
        if (signed_of(count) <= 0) call(rt, ctx, 0x08B8542Cu, {text - 0xCu, frame.at(0u)});
    }
}

// Drops the record at `buffer` from the vector at `container` (0x30-byte records, end at +4): the later records move
// down by one (the 0x2C bytes after +0), the end drops, the last record's destructor (vtable slot 0) runs; returns buffer.
void func_08BECA44(Runtime &rt, AllegrexContext &ctx) {
    const u32 container = argument(ctx, 0);
    const u32 buffer = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    u32 end = word(rt, container + 4u);
    if (buffer + 0x30u != end) {
        const s32 units = signed_of(end - (buffer + 0x30u)) >> 4;
        // Exact division by 3: the low word of the product with the inverse of 3.
        const s32 moved = signed_of(static_cast<u32>(units) * 0xAAAAAAABu);
        if (moved > 0) {
            u32 record = buffer;
            for (s32 index = 0; index != moved; ++index, record += 0x30u) {
                for (u32 offset = 4u; offset < 0x30u; offset += 4u) put(rt, record + offset, word(rt, record + 0x30u + offset));
            }
            end = word(rt, container + 4u);
        }
    }
    const u32 last = end - 0x30u;
    put(rt, container + 4u, last);
    const u32 table = word(rt, end - 0x30u);
    give(ctx, table);
    call(rt, ctx, word(rt, table), {last});
    give(ctx, buffer);
}

// Removes the record at `destination` from the vector at `self` (0x28-byte records, end at +4): the later records move
// down by one (the 0x24 bytes after +0), the end drops, the last record's destructor (vtable slot 0) runs; returns destination.
void func_08BF4814(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    u32 end = word(rt, self + 4u);
    if (destination + 0x28u != end) {
        const s32 units = signed_of(end - (destination + 0x28u)) >> 3;
        // Exact division by 5: the low word of the product with the inverse of 5.
        const s32 moved = signed_of(static_cast<u32>(units) * 0xCCCCCCCDu);
        if (moved > 0) {
            u32 record = destination;
            for (s32 index = 0; index != moved; ++index, record += 0x28u) {
                for (u32 offset = 4u; offset < 0x28u; offset += 4u) put(rt, record + offset, word(rt, record + 0x28u + offset));
            }
            end = word(rt, self + 4u);
        }
    }
    const u32 last = end - 0x28u;
    put(rt, self + 4u, last);
    const u32 table = word(rt, end - 0x28u);
    give(ctx, table);
    call(rt, ctx, word(rt, table), {last});
    give(ctx, destination);
}

} // namespace st_08BDE2F0
} // namespace gt::game

GT_DECOMP(0x08BDE2F0u, gt::game::st_08BDE2F0::func_08BDE2F0, gt::ReturnKind::Word);
GT_DECOMP(0x08BE96B0u, gt::game::st_08BDE2F0::func_08BE96B0, gt::ReturnKind::Word);
GT_DECOMP(0x08BEB7BCu, gt::game::st_08BDE2F0::func_08BEB7BC, gt::ReturnKind::Word);
GT_DECOMP(0x08BECA44u, gt::game::st_08BDE2F0::func_08BECA44, gt::ReturnKind::Word);
GT_DECOMP(0x08BF4814u, gt::game::st_08BDE2F0::func_08BF4814, gt::ReturnKind::Word);
