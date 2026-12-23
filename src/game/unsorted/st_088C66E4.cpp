// Structured rewrites of functions from 088C66E4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088C66E4 {

using namespace gt::game::structured;

namespace {

// Normalizes the 4-float vector at `source` in a scratch copy, rebuilds it on the stack, applies 0x08B4A6A0 with `scale`
// and hands `out` and the copy to 0x08B4A890.
static void rescale_vector_036(Runtime &rt, AllegrexContext &ctx, float scale) {
    const u32 source = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 work = frame.at(0x10u);
    const u32 result = frame.at(0x0u);
    const float w = float_at(rt, source + 0xCu);
    const float z = float_at(rt, source + 0x8u);
    const float y = float_at(rt, source + 0x4u);
    const float x = float_at(rt, source);
    put_float(rt, work + 0x8u, z);
    put_float(rt, work + 0xCu, w);
    put_float(rt, work + 0x4u, y);
    put_float(rt, work, x);
    call(rt, ctx, 0x08B4A8D4u, {work, work, out});
    const float squared = call_float(rt, ctx, 0x08B4A744u, {work});
    call(rt, ctx, 0x08B4A6A0u, {work}, {1.0f / std::sqrt(squared)});
    const float unit_x = float_at(rt, work);
    const float unit_y = float_at(rt, work + 0x4u);
    put_float(rt, result, unit_x);
    const float unit_z = float_at(rt, work + 0x8u);
    put_float(rt, result + 0x4u, unit_y);
    const float unit_w = float_at(rt, work + 0xCu);
    put_float(rt, result + 0x8u, unit_z);
    put_float(rt, result + 0xCu, unit_w);
    call(rt, ctx, 0x08B4A6A0u, {result}, {scale});
    call(rt, ctx, 0x08B4A890u, {out, out, result});
}

} // namespace

// Advances a 0..1 position by the shortest angle difference divided by `rate`. a0 = the object, a1 = the record,
// a2 = a pointer, f12 = angle, f13 = position, f14 = rate; returns the position unchanged when out of range or no node.
void func_088C66E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 pointer = argument(ctx, 2);
    const float angle = float_argument(ctx, 0);
    float position = float_argument(ctx, 1);
    const float rate = float_argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    const float height = float_at(rt, record + 0x18u);
    if (500.0f < height || height < -500.0f) {
        give_float(ctx, position);
        return;
    }
    call(rt, ctx, 0x088C64ACu, {record, pointer, frame.at(0x4u), 0u}, {position, position, rate});
    const u32 node = call_virtual(rt, ctx, object, 0x20u, {object});
    const float middle = float_at(rt, frame.at(0x8u));
    if (node == 0u) {
        give_float(ctx, position);
        return;
    }
    const float first = float_at(rt, frame.at(0x4u));
    const u32 extra_low = word(rt, record + 0x38u);
    const u32 extra_high = word(rt, record + 0x3Cu);
    put_float(rt, frame.at(0x18u), first);
    const float last = float_at(rt, frame.at(0xCu));
    put_float(rt, frame.at(0x20u), -middle);
    put(rt, frame.at(0x10u), extra_low);
    put(rt, frame.at(0x14u), extra_high);
    put_float(rt, frame.at(0x1Cu), last);
    const u32 node_method = word(rt, word(rt, node) + 0xCu);
    const float heading = call_float(rt, ctx, node_method,
                                     {node, frame.at(0x18u), frame.at(0x0u), 0u, extra_low, extra_high}, {angle});
    const u32 table = word(rt, object);
    const u32 step_method = word(rt, table + 0x14u);
    float difference = angle - heading;
    give(ctx, step_method);
    const float step = call_float(rt, ctx, step_method, {object, table});
    if (psp_mul(step, 0.5f) < difference) {
        difference = difference - step;
    } else if (difference < psp_mul(step, -0.5f)) {
        difference = difference + step;
    }
    position = position + difference / rate;
    if (1.0f < position) {
        position = 1.0f;
    } else if (position < 0.0f) {
        position = 0.0f;
    }
    give_float(ctx, position);
}

// Finds the key interval around f12 in table a0, searching outwards from index a1; writes the upper index to a2 and the
// lower one to a3. Returns 1 below the first key, 2 at or above the last, 3 when found, 0 otherwise.
void func_088C6B34(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 start = argument(ctx, 1);
    const u32 upper_out = argument(ctx, 2);
    const u32 lower_out = argument(ctx, 3);
    const float value = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 count = word(rt, table);
    const u32 first_record = call(rt, ctx, 0x088C50C4u, {table, 0u});
    if (value < float_at(rt, first_record + 0x14u)) {
        put(rt, lower_out, count - 1u);
        put(rt, upper_out, 0u);
        give(ctx, 1u);
        return;
    }
    const u32 final_index = count - 1u;
    const u32 final_record = call(rt, ctx, 0x088C50C4u, {table, final_index});
    if (float_at(rt, final_record + 0x14u) <= value) {
        put(rt, lower_out, final_index);
        put(rt, upper_out, 0u);
        give(ctx, 2u);
        return;
    }
    if (signed_of(count) >= 0) {
        u32 position = start;
        u32 step = 0u;
        do {
            position += (step & 1u) != 0u ? step : 0u - step;
            ++step;
            u32 upper;
            if (signed_of(position) < 0) {
                upper = count + position;
            } else {
                upper = signed_of(position) < signed_of(count) ? position : position - count;
            }
            if (upper != 0u) {
                u32 lower = upper - 1u;
                if (signed_of(lower) < 0) lower += count;
                const u32 lower_record = call(rt, ctx, 0x088C50C4u, {table, lower});
                if (!(value < float_at(rt, lower_record + 0x14u))) {
                    const u32 upper_record = call(rt, ctx, 0x088C50C4u, {table, upper});
                    if (!(float_at(rt, upper_record + 0x14u) <= value)) {
                        put(rt, lower_out, lower);
                        put(rt, upper_out, upper);
                        give(ctx, 3u);
                        return;
                    }
                }
            }
        } while (!(signed_of(count) < signed_of(step)));
    }
    give(ctx, 0u);
}

// Relocates the block table of object a0 by amount a1, once. Each nonzero slot points at a counted list of 0x40-byte
// records, whose floats at +4 and +8 are negated and +0x24 gets pi added.
void func_088C75C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 amount = argument(ctx, 1);
    const u32 applied = word(rt, object + 0x4u);
    if (applied != 0u) {
        give(ctx, applied);
        return;
    }
    const u32 base = word(rt, object + 0x18u);
    u32 count = word(rt, object + 0x14u);
    put(rt, object + 0x4u, amount);
    u32 slot = base + amount;
    put(rt, object + 0x18u, slot);
    if (count == 0u) {
        give(ctx, slot);
        return;
    }
    u32 index = 0u;
    do {
        const u32 offset = word(rt, slot);
        if (offset != 0u) {
            const u32 block = offset + word(rt, object + 0x4u);
            put(rt, slot, block);
            const u32 records = word(rt, block);
            if (records == 0u) {
                put(rt, slot, 0u);
            } else if (signed_of(records) > 0) {
                u32 record = block + 0x40u;
                u32 done = 0u;
                do {
                    const float x = float_at(rt, record + 0x4u);
                    const float y = float_at(rt, record + 0x8u);
                    const float heading = float_at(rt, record + 0x24u);
                    ++done;
                    put_float(rt, record + 0x4u, -x);
                    put_float(rt, record + 0x8u, -y);
                    put_float(rt, record + 0x24u, heading + float_of(0x40490FDBu));
                    record += 0x40u;
                } while (records != done);
            }
            count = word(rt, object + 0x14u);
        }
        ++index;
        slot += 4u;
    } while (index < count);
    give(ctx, 0u);
}

// a0 = 1, a1 = 0xFFFF resets the table at 0x08CE30D4; a0 = 0, a1 = 0xFFFF tail calls 0x08B28DC4 on 0x08CE30F0;
// anything else does nothing.
void func_088C7C40(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 0);
    const u32 selector = argument(ctx, 1);
    if (mode == 1u && selector == 0xFFFFu) {
        GuestFrame frame(ctx, 0x10u);
        const u32 table = 0x08CE30D4u;
        put(rt, table + 0x10u, 0xFFFFFFFFu);
        put(rt, table + 0x18u, 0u);
        put(rt, table + 0x4u, 0u);
        put8(rt, table + 0x8u, 0u);
        put(rt, table + 0xCu, 0xFFFFFFFFu);
        put(rt, table + 0x14u, 0u);
        put(rt, table, 0u);
        give(ctx, table);
        call(rt, ctx, 0x08B28DCCu, {0x08CE30F0u, selector});
        // The original spins in empty delay loops here.
        put(rt, table + 0xAC8u, 1u);
        put(rt, table + 0xACCu, 0u);
        put(rt, table + 0xAC4u, 1u);
        give(ctx, table);
        return;
    }
    give(ctx, 0xFFFFu);
    if (mode == 0u && selector == 0xFFFFu) tail_call(ctx, 0x08B28DC4u, {0x08CE30F0u, selector});
}

// Normalizes the vector at a0 and applies it with factor 0.3 to the object at a1.
void func_088C8070(Runtime &rt, AllegrexContext &ctx) {
    rescale_vector_036(rt, ctx, float_of(0x3E99999Au));
}

// Builds and draws a strip of 0x13 vertex pairs from the points of object a0, relative to the point of key a1; pairs
// 0 to 0x11 get alpha 127, the first (counter -1) and the last (0x12) alpha 0.
void func_088C8130(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x70u);
    const u32 origin = frame.at(0x0u);
    const u32 scratch = frame.at(0x10u);
    const u32 projected = frame.at(0x20u);
    const u32 total_slot = frame.at(0x30u);
    const u32 pair_slot = frame.at(0x34u);
    const u32 block_slot = frame.at(0x38u);
    const u32 point = call(rt, ctx, 0x08AF26F0u, {key});
    const float x = float_at(rt, point);
    const float y = float_at(rt, point + 0x4u);
    const float z = float_at(rt, point + 0x8u);
    put_float(rt, origin, x);
    put_float(rt, origin + 0x4u, y);
    put_float(rt, origin + 0x8u, z);
    put_float(rt, origin + 0xCu, 1.0f);
    put(rt, pair_slot, 0xFFFFFFFFu);
    put(rt, total_slot, 0u);
    call(rt, ctx, 0x08B56A00u, {0u});
    const u32 block = call(rt, ctx, 0x08B550E0u, {0x280u});
    put(rt, block_slot, block);
    call(rt, ctx, 0x08B56A00u, {0u});
    u32 vertex = word(rt, block_slot);
    u32 group = object;
    u32 vertices;
    do {
        vertices = word(rt, total_slot);
        const u32 alpha = word(rt, pair_slot) < 0x12u ? 127u : 0u;
        const u32 colour = alpha << 24 | 0x00FFFFFFu;
        u32 source = group + 0x8E4u;
        u32 out = vertex;
        for (u32 side = 0u; side != 2u; ++side) {
            call(rt, ctx, 0x088C7920u, {source, scratch});
            call(rt, ctx, 0x088C8070u, {origin, scratch});
            call(rt, ctx, 0x08B5A7F0u, {projected, scratch});
            put(rt, out, colour);
            ++vertices;
            source += 0xCu;
            put_float(rt, out + 0x4u, float_at(rt, projected));
            put_float(rt, out + 0x8u, float_at(rt, projected + 0x4u));
            put_float(rt, out + 0xCu, float_at(rt, projected + 0x8u));
            out += 0x10u;
        }
        const u32 next_pair = word(rt, pair_slot) + 1u;
        const u32 next_total = word(rt, total_slot) + 2u;
        vertex += 0x20u;
        put(rt, pair_slot, next_pair);
        put(rt, total_slot, next_total);
        group += 0x18u;
    } while (word(rt, pair_slot) != 0x13u);
    call(rt, ctx, 0x08B569A0u);
    call(rt, ctx, 0x08B56510u);
    call(rt, ctx, 0x08B555F8u, {word(rt, block_slot)});
    call(rt, ctx, 0x08B556A0u, {0u, 0u, 0x103u, 0u, 3u, 0u});
    call(rt, ctx, 0x08B55588u, {4u, vertices});
    call(rt, ctx, 0x08B56940u);
}

// Normalizes the vector at a0 and applies it with factor 0.05 to the object at a1.
void func_088CA680(Runtime &rt, AllegrexContext &ctx) {
    rescale_vector_036(rt, ctx, float_of(0x3D4CCCCDu));
}

// Asks holder a1 for a placement and writes a 3-float position to a3, scaled by f12; a2, when not null, may adjust it
// (clearing the flag byte selects its own height). a0 = this.
void func_088CB668(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    const u32 adjuster = argument(ctx, 2);
    const u32 output = argument(ctx, 3);
    const float scale = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0xD0u);
    const u32 matrix = frame.at(0x10u);
    const u32 request = frame.at(0x48u);
    const u32 holder_table = word(rt, holder);
    const u32 field_5F0 = word(rt, self + 0x5F0u);
    const u32 field_5F4 = word(rt, self + 0x5F4u);
    const u32 lookup = word(rt, holder_table + 0x1Cu);
    const u32 object = call_pointer(rt, ctx, lookup, {holder, word(rt, self + 0x2Cu)});
    if (object == 0u) return;
    call_virtual(rt, ctx, object, 0x10u, {object, frame.at(0x0u)});
    const u32 kind = word(rt, self + 0x30u);
    const u32 state = word(rt, self + 0x63Cu);
    const u32 variant = kind == 4u ? 2u : 0u;
    put(rt, request + 0x4u, variant);
    put(rt, request + 0x8u, kind);
    put_float(rt, request + 0x10u, scale);
    put(rt, request, 3u);
    put(rt, request + 0xCu, 0u);
    put(rt, request + 0x14u, 0u);
    const u32 state_method = word(rt, word(rt, state) + 0x1Cu);
    const float lift = float_at(rt, frame.at(0x4u));
    const u32 inner = call_pointer(rt, ctx, state_method, {state, variant, kind, state});
    call_virtual(rt, ctx, inner, 0x8u, {inner, word(rt, self + 0x63Cu), request});
    const float depth = float_at(rt, request + 0x2Cu);
    const float across = float_at(rt, request + 0x28u);
    const float height = float_at(rt, request + 0x30u);
    call(rt, ctx, 0x089545BCu, {matrix});
    const float mirrored = -depth;
    const float raised = lift + 1.0f;
    put8(rt, frame.at(0x3Cu), 1u);
    put_float(rt, output, across);
    put_float(rt, output + 0x8u, mirrored);
    put_float(rt, matrix + 0x4u, raised);
    put(rt, frame.at(0x40u), field_5F0);
    put(rt, frame.at(0x44u), field_5F4);
    put_float(rt, matrix, across);
    put_float(rt, matrix + 0x8u, mirrored);
    if (adjuster != 0u) call_virtual(rt, ctx, adjuster, 0x18u, {adjuster, matrix});
    const u32 flag = u8_at(rt, frame.at(0x3Cu));
    give(ctx, flag);
    if (flag != 0u) {
        put_float(rt, output + 0x4u, height);
    } else {
        put_float(rt, output + 0x4u, float_at(rt, matrix + 0xCu));
    }
}

// Fills entry a3 (40 bytes each) of object a0 with a placement for mode a1 / word a2 (f12 = scale, f13 = height); t2,
// when not null, may adjust it. t0 and t1 are stored in the entry and returned.
void func_088CC988(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 mode = argument(ctx, 1);
    const u32 descriptor = argument(ctx, 2);
    const u32 index = argument(ctx, 3);
    u32 first_tag = argument(ctx, 4);
    u32 second_tag = argument(ctx, 5);
    const u32 adjuster = argument(ctx, 6);
    const float scale = float_argument(ctx, 0);
    const float height = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0xF0u);
    const u32 unit = frame.at(0x0u);
    const u32 matrix = frame.at(0x10u);
    const u32 request = frame.at(0x48u);
    const float raised = height + 1.0f;
    const u32 state = word(rt, object + 0x63Cu);
    put_float(rt, request + 0x10u, scale);
    put(rt, request + 0xCu, descriptor);
    put(rt, request + 0x8u, mode);
    put(rt, request, 3u);
    put(rt, request + 0x4u, mode == 4u ? 2u : 0u);
    put(rt, request + 0x14u, 0u);
    const u32 inner = call_virtual(rt, ctx, state, 0x1Cu, {state});
    call_virtual(rt, ctx, inner, 0x8u, {inner, word(rt, object + 0x63Cu), request});
    const float mirrored = -float_at(rt, request + 0x2Cu);
    const float across = float_at(rt, request + 0x28u);
    const float upward = float_at(rt, request + 0x30u);
    call(rt, ctx, 0x089545BCu, {matrix});
    const u32 offset = index * 40u;
    const u32 entry = object + offset + 0x30u;
    const u32 record = object + offset;
    const u32 position = entry + 0x8u;
    const u32 direction = entry + 0x14u;
    put8(rt, frame.at(0x3Cu), 1u);
    put_float(rt, matrix + 0x4u, raised);
    put_float(rt, matrix, across);
    put_float(rt, matrix + 0x8u, mirrored);
    put_float(rt, position, across);
    put_float(rt, position + 0x8u, mirrored);
    put_float(rt, record + 0x58u, scale);
    put(rt, frame.at(0x40u), first_tag);
    put(rt, frame.at(0x44u), second_tag);
    if (adjuster != 0u) call_virtual(rt, ctx, adjuster, 0x18u, {adjuster, matrix});
    if (u8_at(rt, frame.at(0x3Cu)) != 0u) {
        put_float(rt, position + 0x4u, upward);
        put(rt, record + 0x50u, first_tag);
        put(rt, record + 0x54u, second_tag);
        put(rt, direction, 0u);
        put_float(rt, direction + 0x4u, 1.0f);
        put(rt, direction + 0x8u, 0u);
    } else {
        put_float(rt, position + 0x4u, float_at(rt, matrix + 0xCu));
        first_tag = word(rt, frame.at(0x40u));
        second_tag = word(rt, frame.at(0x44u));
        const float y = float_at(rt, frame.at(0x2Cu));
        const float z = float_at(rt, frame.at(0x30u));
        const float x = float_at(rt, frame.at(0x28u));
        put(rt, record + 0x50u, first_tag);
        put(rt, record + 0x54u, second_tag);
        put_float(rt, direction, x);
        put_float(rt, direction + 0x4u, y);
        put_float(rt, direction + 0x8u, z);
        const float squared = call_float(rt, ctx, 0x08B4A720u, {direction});
        call(rt, ctx, 0x08B4A5E8u, {direction}, {1.0f / std::sqrt(squared)});
    }
    put_float(rt, unit, float_at(rt, direction));
    put_float(rt, unit + 0x4u, float_at(rt, direction + 0x4u));
    put_float(rt, unit + 0x8u, float_at(rt, direction + 0x8u));
    call(rt, ctx, 0x08B4A5E8u, {unit}, {float_of(0x3D23D70Au)});
    call(rt, ctx, 0x08B4AA34u, {position, position, unit});
    give_pair(ctx, first_tag, second_tag);
}

} // namespace st_088C66E4
} // namespace gt::game

GT_DECOMP(0x088C66E4u, gt::game::st_088C66E4::func_088C66E4, gt::ReturnKind::Word);
GT_DECOMP(0x088C6B34u, gt::game::st_088C66E4::func_088C6B34, gt::ReturnKind::Word);
GT_DECOMP(0x088C75C4u, gt::game::st_088C66E4::func_088C75C4, gt::ReturnKind::Word);
GT_DECOMP(0x088C7C40u, gt::game::st_088C66E4::func_088C7C40, gt::ReturnKind::Word);
GT_DECOMP(0x088C8070u, gt::game::st_088C66E4::func_088C8070, gt::ReturnKind::Word);
GT_DECOMP(0x088C8130u, gt::game::st_088C66E4::func_088C8130, gt::ReturnKind::Word);
GT_DECOMP(0x088CA680u, gt::game::st_088C66E4::func_088CA680, gt::ReturnKind::Word);
GT_DECOMP(0x088CB668u, gt::game::st_088C66E4::func_088CB668, gt::ReturnKind::Word);
GT_DECOMP(0x088CC988u, gt::game::st_088C66E4::func_088CC988, gt::ReturnKind::Word);
