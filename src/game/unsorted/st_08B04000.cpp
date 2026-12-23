// Structured rewrites of functions from 08B04000 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B04000 {

using namespace gt::game::structured;

namespace {

// Writes the geometry of one 0x70-byte record: the point at +0, then three 8-byte members at +0xC, +0x18 and +0x24
// built from the point and the two side vectors. `pair` and `spare` are scratch words in the caller's frame.
static void write_record_geometry_625(Runtime &rt, AllegrexContext &ctx, u32 record, u32 point, u32 near_side,
                                      u32 far_side, u32 pair, u32 spare) {
    const u32 x = word(rt, point), y = word(rt, point + 4u), z = word(rt, point + 8u);
    put(rt, record, x);
    put(rt, record + 8u, z);
    put(rt, record + 4u, y);
    const auto near_pair = call_full(rt, ctx, 0x08BAE264u, {near_side, point});
    call(rt, ctx, 0x08BAE2B0u, {record + 0xCu, near_pair.v0, near_pair.v1});
    const u32 joined = call(rt, ctx, 0x08C46D64u, {point});
    call(rt, ctx, 0x08BAE364u, {record + 0x18u, joined});
    const auto far_pair = call_full(rt, ctx, 0x08BAE264u, {far_side, point});
    put(rt, pair + 4u, far_pair.v1);
    put(rt, pair, far_pair.v0);
    const u32 box = call(rt, ctx, 0x08C4ACC8u, {pair});
    call(rt, ctx, 0x08BAE2B0u, {spare, word(rt, box), word(rt, box + 4u)});
    call(rt, ctx, 0x08BAE364u, {record + 0x24u, spare});
}

// Ends a record: the float at +0x64 from 0x08B061D8, the word at +0x6C (0xFFF and two 10-bit fields), then 0x08B06978.
static void finish_record_625(Runtime &rt, AllegrexContext &ctx, u32 record, u32 first_other, u32 second_other,
                              u32 value, u32 field_low, u32 field_high, float scale, float bound, float offset) {
    const float amount =
        call_float(rt, ctx, 0x08B061D8u, {record, first_other, second_other}, {scale, bound, offset});
    put_float(rt, record + 0x64u, amount);
    u32 packed = with_bit_field(word(rt, record + 0x6Cu), 0xFFFu, 0u, 12u);
    packed = with_bit_field(packed, field_low, 12u, 10u);
    packed = with_bit_field(packed, field_high, 22u, 10u);
    put(rt, record + 0x6Cu, packed);
    call(rt, ctx, 0x08B06978u, {record, first_other, second_other, value});
}

} // namespace

// Updates the object's chain of 240-byte elements, then for each index in [+0x2C, +0x30) tries to merge the element
// with the later ones. v0 is the final cursor, or 0 when 0x08B023C4 or 0x08B02FD4 gives nothing.
void func_08B04000(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x60u);
    const s32 first_index = s16_at(rt, self + 0x1Cu);
    const u32 holder = word(rt, self + 0x24u);
    u32 element = 0u;
    if (first_index >= 0) element = word(rt, holder) + static_cast<u32>(first_index * 240);
    while (element != 0u) {
        if ((u16_at(rt, element + 0xE2u) & 0x80u) == 0u) {
            call(rt, ctx, 0x08B00DF0u, {element, self, self + 0x1Cu});
            const u32 flags = u16_at(rt, element + 0xE2u);
            bool keep_bit = false;
            if ((flags & 0x4u) != 0u && (flags & 0x4000u) != 0u) {
                const s32 entry_index = s16_at(rt, element + 0xEAu);
                const u32 entry = word(rt, self + 0x7Cu) + static_cast<u32>(entry_index * 6);
                keep_bit = bit_field(u16_at(rt, entry + 2u), 14u, 1u) != 0u;
            }
            if (!keep_bit) put16(rt, element + 0xE2u, with_bit_field(flags, 0u, 14u, 1u));
        }
        const s32 next_index = s16_at(rt, element + 0xE8u);
        if (next_index < 0) break;
        element = word(rt, holder) + static_cast<u32>(next_index * 240);
    }
    call(rt, ctx, 0x08B020ECu, {self});
    call(rt, ctx, 0x08B030A8u, {self, word(rt, self + 0xC0u)});
    call(rt, ctx, 0x08B0151Cu, {self});
    const u32 end = word(rt, self + 0x30u);
    u32 cursor = word(rt, self + 0x2Cu);
    while (cursor != end) {
        const s32 first_read = s16_at(rt, cursor);
        const u32 current = word(rt, self) + static_cast<u32>(first_read * 240);
        u32 found = call(rt, ctx, 0x08B023C4u, {self, current});
        if (found == 0u) return;
        u32 flags = u16_at(rt, current + 0xE2u);
        if ((flags & 0x4u) == 0u && (flags & 0x10u) == 0u) {
            const u32 first_answer =
                call(rt, ctx, 0x08AFE0C4u, {current, self, static_cast<u32>(s16_at(rt, cursor))});
            const s32 index = s16_at(rt, cursor);
            const u32 second_answer = call(rt, ctx, 0x08B00770u,
                                           {current, self, static_cast<u32>(index), u8_at(rt, self + 0xC4u)});
            flags = u16_at(rt, current + 0xE2u);
            put16(rt, current + 0xE6u, (first_answer | second_answer) != 0u ? 0u : 0x7FFFu);
        }
        u32 slot = word(rt, self + 0xC0u);
        const u32 next_cursor = cursor + 2u;
        const float probe = float_at(rt, current + slot * 4u + 0xA4u);
        for (u32 inner = next_cursor; inner != end; inner += 2u) {
            const s32 candidate_index = s16_at(rt, inner);
            const u32 elements = word(rt, self);
            // The first candidate uses the slot read above; later ones read it again.
            if (inner != next_cursor) slot = word(rt, self + 0xC0u);
            const u32 candidate = elements + static_cast<u32>(candidate_index * 240);
            if (probe < float_at(rt, candidate + slot * 4u + 0x98u)) break;
            if ((flags & 0x20u) != 0u && s16_at(rt, current + 0xE0u) == s16_at(rt, candidate + 0xE0u)) continue;
            if ((flags & 0x4u) != 0u && (u16_at(rt, candidate + 0xE2u) & 0x4u) != 0u) continue;
            if (call(rt, ctx, 0x08AFD540u, {current, candidate, flags}) == 0u) {
                flags = u16_at(rt, current + 0xE2u);
                continue;
            }
            const s32 index = s16_at(rt, cursor);
            const s32 inner_index = s16_at(rt, inner);
            if (call(rt, ctx, 0x08AFFA70u,
                     {self, current, static_cast<u32>(index), candidate, static_cast<u32>(inner_index)}) == 0u) {
                flags = u16_at(rt, current + 0xE2u);
                continue;
            }
            // Both elements drop bit 2 and hand each other their halfword at +0xE6.
            const u32 current_flags = u16_at(rt, current + 0xE2u);
            const s32 candidate_value = s16_at(rt, candidate + 0xE6u);
            put16(rt, current + 0xE2u, with_bit_field(current_flags, 0u, 2u, 1u));
            put16(rt, candidate + 0xE2u, with_bit_field(u16_at(rt, candidate + 0xE2u), 0u, 2u, 1u));
            call(rt, ctx, 0x08AFD524u, {current, static_cast<u32>(candidate_value)});
            call(rt, ctx, 0x08AFD524u, {candidate, static_cast<u32>(s16_at(rt, current + 0xE6u))});
            found = call(rt, ctx, 0x08B02FD4u, {self, found, current, candidate});
            if (found == 0u) return;
            const u32 current_object = word(rt, current + 0xDCu);
            if (current_object != 0u) {
                call_virtual(rt, ctx, current_object, 8u,
                             {current_object, static_cast<u32>(s16_at(rt, inner))});
            }
            const u32 candidate_object = word(rt, candidate + 0xDCu);
            if (candidate_object != 0u) {
                call_virtual(rt, ctx, candidate_object, 8u,
                             {candidate_object, static_cast<u32>(s16_at(rt, cursor))});
            }
            flags = u16_at(rt, current + 0xE2u);
        }
        if ((flags & 0x4u) == 0u) put16(rt, found + 2u, with_bit_field(u16_at(rt, found + 2u), 0u, 14u, 1u));
        call(rt, ctx, 0x08B00E90u, {current, self, flags});
        put16(rt, current + 0xE4u, 0xFFFFu);
        cursor = next_cursor;
        put(rt, current + 0xD4u, 0u);
    }
    give(ctx, cursor);
}

// Walks a chain of 84-byte nodes of the object (a0) from the index at record(a3)+4 and reports each node of kind < 3
// to the listener (t0) through its virtual +8, with the word a1 and the 240-byte element number a2.
void func_08B047D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 slot = argument(ctx, 2);
    const u32 record = argument(ctx, 3);
    const u32 listener = argument(ctx, 4);
    GuestFrame frame(ctx, 0x60u);
    const s32 first = s16_at(rt, record + 4u);
    if (first < 0) {
        give(ctx, static_cast<u32>(first));
        return;
    }
    u32 node = word(rt, object + 0x60u) + static_cast<u32>(first * 84);
    const u32 element = word(rt, object) + slot * 240u;
    give(ctx, static_cast<u32>(first * 84));
    while (node != 0u) {
        if (u8_at(rt, node + 0x50u) < 3u) {
            call_virtual(rt, ctx, listener, 8u, {listener, value, element, node + 0xCu, node + 0x18u, node},
                         {float_at(rt, node + 0x34u), float_at(rt, node + 0x24u), float_at(rt, node + 0x2Cu)});
        }
        const s32 next = s16_at(rt, node + 0x52u);
        give(ctx, static_cast<u32>(next * 12));
        if (next < 0) break;
        const u32 nodes = word(rt, object + 0x60u);
        give(ctx, nodes);
        node = nodes + static_cast<u32>(next * 84);
    }
}

// The sum of four 0x08BBBEC4 results (the vectors of a0 against those of a1 and a2) minus f14, clamped to
// [-f13, f13], times f12.
void func_08B061D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    const u32 partner = argument(ctx, 2);
    const float scale = float_argument(ctx, 0);
    const float bound = float_argument(ctx, 1);
    const float offset = float_argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const float first = call_float(rt, ctx, 0x08BBBEC4u, {record, other + 0x38u});
    const float second = call_float(rt, ctx, 0x08BBBEC4u, {record + 0xCu, other + 0x50u});
    const float third = call_float(rt, ctx, 0x08BBBEC4u, {record + 0x18u, partner + 0x38u});
    const float fourth = call_float(rt, ctx, 0x08BBBEC4u, {record + 0x24u, partner + 0x50u});
    float clamped = -bound;
    if (!(offset < clamped)) clamped = offset;
    if (!(clamped < bound)) clamped = bound;
    give_float(ctx, ((first + second) + (third + fourth)) - psp_mul(clamped, scale));
}

// Appends up to three 0x70-byte records to the table a0, shaped by a2; a1, a3, t0 go on to the helpers, t1 and t2 are
// packed into each record, f12 / f13 go to 0x08B061D8. v0 = the old count + 3, or + 2 when the reach (a2+0x30) is zero.
void func_08B07048(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 shape = argument(ctx, 2);
    const u32 first_other = argument(ctx, 3);
    const u32 second_other = argument(ctx, 4);
    const u32 field_low = argument(ctx, 5);
    const u32 field_high = argument(ctx, 6);
    const float scale = float_argument(ctx, 0);
    const float bound = float_argument(ctx, 1);
    const float lowest = float_of(0xFF7FFFFFu);
    GuestFrame frame(ctx, 0x160u);
    const u32 start_point = frame.at(0x7Cu), end_point = frame.at(0x88u);
    const u32 near_side = frame.at(0x94u), far_side = frame.at(0xA0u);
    const u32 direction = frame.at(0xACu), spare = frame.at(0xDCu);

    const u32 carried = call(rt, ctx, 0x08C4AC68u, {shape + 0x24u});
    const u32 count = call(rt, ctx, 0x08B06C10u,
                           {table, value, shape, first_other, second_other, field_low, field_high}, {scale, bound});
    const u32 appended = table + count * 0x70u;
    call(rt, ctx, 0x08B0562Cu, {shape, start_point, end_point});

    const auto near_edge = call_full(rt, ctx, 0x08BDCCB8u, {shape + 0xCu, shape});
    const u32 indexed = shape + count * 4u;
    call(rt, ctx, 0x08BAE2FCu, {near_side, near_edge.v0, near_edge.v1});
    const auto far_edge = call_full(rt, ctx, 0x08BDCCB8u, {shape + 0x18u, carried});
    call(rt, ctx, 0x08BAE2FCu, {far_side, far_edge.v0, far_edge.v1});

    const auto first_delta = call_full(rt, ctx, 0x08BDCCB8u, {far_side, second_other + 0x20u});
    put(rt, frame.at(0x54u), first_delta.v0);
    put(rt, frame.at(0x58u), first_delta.v1);
    const auto second_delta = call_full(rt, ctx, 0x08C4AC70u, {frame.at(0x54u), first_other + 0x20u});
    put(rt, frame.at(0x5Cu), second_delta.v0);
    put(rt, frame.at(0x60u), second_delta.v1);
    const auto boxed = call_full(rt, ctx, 0x08C4ACACu, {frame.at(0x5Cu), near_side});
    const u32 behind = word(rt, boxed.v0);
    call(rt, ctx, 0x08BAE2FCu, {spare, word(rt, behind), word(rt, behind + 4u)});
    call(rt, ctx, 0x08BAC428u, {frame.at(0xD0u), spare, word(rt, boxed.v0 + 4u)});
    call(rt, ctx, 0x08BAC428u, {direction, frame.at(0xD0u), boxed.v1});

    write_record_geometry_625(rt, ctx, appended, start_point, near_side, far_side, frame.at(0x44u), spare);
    float colour = float_at(rt, indexed + 0x34u);
    put_float(rt, appended + 0x68u, lowest);
    put_float(rt, appended + 0x60u, colour);
    float offset = call_float(rt, ctx, 0x08BBBEC4u, {direction, start_point});
    finish_record_625(rt, ctx, appended, first_other, second_other, value, field_low, field_high, scale, bound,
                      offset);

    const u32 second = appended + 0x70u;
    write_record_geometry_625(rt, ctx, second, end_point, near_side, far_side, frame.at(0x34u), spare);
    colour = float_at(rt, indexed + 0x38u);
    put_float(rt, second + 0x68u, lowest);
    put_float(rt, second + 0x60u, colour);
    offset = call_float(rt, ctx, 0x08BBBEC4u, {direction, end_point});
    finish_record_625(rt, ctx, second, first_other, second_other, value, field_low, field_high, scale, bound, offset);

    float reach = float_at(rt, shape + 0x30u);
    if (reach == 0.0f) {
        put_float(rt, shape + (count + 2u) * 4u + 0x34u, 0.0f);
        give(ctx, count + 2u);
        return;
    }
    const u32 side = frame.at(0xB8u), third_point = frame.at(0xC4u);
    const auto edge = call_full(rt, ctx, 0x08BDCCB8u, {shape + 0x18u, end_point});
    call(rt, ctx, 0x08BAE2FCu, {side, edge.v0, edge.v1});
    if (reach < 0.0f) {
        const u32 mirrored = call(rt, ctx, 0x08C46D64u, {start_point});
        reach = -reach;
        call(rt, ctx, 0x08BAE364u, {third_point, mirrored});
    } else {
        const u32 x = word(rt, start_point), z = word(rt, start_point + 8u);
        put(rt, third_point, x);
        const u32 y = word(rt, start_point + 4u);
        put(rt, third_point + 8u, z);
        put(rt, third_point + 4u, y);
    }
    const u32 third = appended + 0xE0u;
    write_record_geometry_625(rt, ctx, third, third_point, side, side, frame.at(0x1Cu), spare);
    colour = float_at(rt, indexed + 0x3Cu);
    put_float(rt, third + 0x60u, colour);
    put(rt, third + 0x68u, 0u);
    finish_record_625(rt, ctx, third, first_other, second_other, value, field_low, field_high, scale, bound, reach);
    give(ctx, count + 3u);
}

// Calls the object's virtual +0xD4, clears its 16 pairs of words from +0x2C, then tail-calls its virtual +0xD8.
void func_08B08450(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call_virtual(rt, ctx, object, 0xD4u, {object});
        for (u32 i = 0u; i < 16u; ++i) {
            put(rt, object + 0x2Cu + i * 8u, 0u);
            put(rt, object + 0x30u + i * 8u, 0u);
        }
    }
    const u32 methods = word(rt, object);
    give(ctx, methods);
    tail_call(ctx, word(rt, methods + 0xD8u), {object});
}

// For the object that the word at a0 points to (nothing when null): 0x08B09290 on its +0x10 part, then tail-calls
// 0x08B64654 on the object.
void func_08B088AC(Runtime &rt, AllegrexContext &ctx) {
    u32 object;
    {
        GuestFrame frame(ctx, 0x10u);
        object = word(rt, argument(ctx, 0));
        if (object == 0u) return;
        call(rt, ctx, 0x08B09290u, {object + 0x10u});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

} // namespace st_08B04000
} // namespace gt::game

GT_DECOMP(0x08B04000u, gt::game::st_08B04000::func_08B04000, gt::ReturnKind::Word);
GT_DECOMP(0x08B047D0u, gt::game::st_08B04000::func_08B047D0, gt::ReturnKind::Word);
GT_DECOMP(0x08B061D8u, gt::game::st_08B04000::func_08B061D8, gt::ReturnKind::Float);
GT_DECOMP(0x08B07048u, gt::game::st_08B04000::func_08B07048, gt::ReturnKind::Word);
GT_DECOMP(0x08B08450u, gt::game::st_08B04000::func_08B08450, gt::ReturnKind::Word);
GT_DECOMP(0x08B088ACu, gt::game::st_08B04000::func_08B088AC, gt::ReturnKind::Word);
