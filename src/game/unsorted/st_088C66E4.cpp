// Structured rewrites of functions from 088C66E4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088C.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Normalizes the 4-float vector at `source` in a scratch copy, rebuilds it on the stack, applies 0x08B4A6A0 with `scale`
// and hands `out` and the copy to 0x08B4A890.
static void rescale_vector_036(Game &game, u32 source, u32 out, float scale) {
    Frame frame(game, 0x30u);
    const u32 work = frame.at(0x10u);
    const u32 result = frame.at(0x0u);
    const float w = float_at(game, source + 0xCu);
    const float z = float_at(game, source + 0x8u);
    const float y = float_at(game, source + 0x4u);
    const float x = float_at(game, source);
    put_float(game, work + 0x8u, z);
    put_float(game, work + 0xCu, w);
    put_float(game, work + 0x4u, y);
    put_float(game, work, x);
    func_08B4A8D4(game, work, work, out);
    const float squared = func_08B4A744(game, work);
    func_08B4A6A0(game, work, 1.0f / std::sqrt(squared));
    const float unit_x = float_at(game, work);
    const float unit_y = float_at(game, work + 0x4u);
    put_float(game, result, unit_x);
    const float unit_z = float_at(game, work + 0x8u);
    put_float(game, result + 0x4u, unit_y);
    const float unit_w = float_at(game, work + 0xCu);
    put_float(game, result + 0x8u, unit_z);
    put_float(game, result + 0xCu, unit_w);
    func_08B4A6A0(game, result, scale);
    func_08B4A890(game, out, out, result);
}

// Advances a 0..1 position by the shortest angle difference divided by `rate`. a0 = the object, a1 = the record,
// a2 = a pointer, f12 = angle, f13 = position, f14 = rate; returns the position unchanged when out of range or no node.
GT_FUNCTION(0x088C66E4u, func_088C66E4, Float, (Game &game, u32 object, u32 record, u32 pointer, float angle, float position, float rate)) {
    Frame frame(game, 0x50u);
    const float height = float_at(game, record + 0x18u);
    if (500.0f < height || height < -500.0f) {
        return position;
    }
    func_088C64AC(game, record, pointer, frame.at(0x4u), 0u, position);
    const u32 node = call_virtual(game, object, 0x20u, {object}).v0;
    const float middle = float_at(game, frame.at(0x8u));
    if (node == 0u) {
        return position;
    }
    const float first = float_at(game, frame.at(0x4u));
    const u32 extra_low = word(game, record + 0x38u);
    const u32 extra_high = word(game, record + 0x3Cu);
    put_float(game, frame.at(0x18u), first);
    const float last = float_at(game, frame.at(0xCu));
    put_float(game, frame.at(0x20u), -middle);
    put(game, frame.at(0x10u), extra_low);
    put(game, frame.at(0x14u), extra_high);
    put_float(game, frame.at(0x1Cu), last);
    const u32 node_method = word(game, word(game, node) + 0xCu);
    low_word_before(game, word(game, node));
    const float heading = call_address(game, node_method, {node, frame.at(0x18u), frame.at(0x0u), 0u, extra_low, extra_high}, {angle}).f0;
    const u32 table = word(game, object);
    const u32 step_method = word(game, table + 0x14u);
    float difference = angle - heading;
    low_word_before(game, step_method);
    const float step = call_pointer(game, step_method, {object, table}).f0;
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
    return position;
}

// Finds the key interval around f12 in table a0, searching outwards from index a1; writes the upper index to a2 and the
// lower one to a3. Returns 1 below the first key, 2 at or above the last, 3 when found, 0 otherwise.
GT_FUNCTION(0x088C6B34u, func_088C6B34, Word, (Game &game, u32 table, u32 start, u32 upper_out, u32 lower_out, float value)) {
    Frame frame(game, 0x40u);
    const u32 count = word(game, table);
    const u32 first_record = func_088C50C4(game, table, 0u);
    if (value < float_at(game, first_record + 0x14u)) {
        put(game, lower_out, count - 1u);
        put(game, upper_out, 0u);
        return 1u;
    }
    const u32 final_index = count - 1u;
    const u32 final_record = func_088C50C4(game, table, final_index);
    if (float_at(game, final_record + 0x14u) <= value) {
        put(game, lower_out, final_index);
        put(game, upper_out, 0u);
        return 2u;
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
                const u32 lower_record = func_088C50C4(game, table, lower);
                if (!(value < float_at(game, lower_record + 0x14u))) {
                    const u32 upper_record = func_088C50C4(game, table, upper);
                    if (!(float_at(game, upper_record + 0x14u) <= value)) {
                        put(game, lower_out, lower);
                        put(game, upper_out, upper);
                        return 3u;
                    }
                }
            }
        } while (!(signed_of(count) < signed_of(step)));
    }
    return 0u;
}

// Relocates the block table of object a0 by amount a1, once. Each nonzero slot points at a counted list of 0x40-byte
// records, whose floats at +4 and +8 are negated and +0x24 gets pi added.
GT_FUNCTION(0x088C75C4u, func_088C75C4, Void, (Game &game, u32 object, u32 amount)) {
    const u32 applied = word(game, object + 0x4u);
    if (applied != 0u) {
        return;
    }
    const u32 base = word(game, object + 0x18u);
    u32 count = word(game, object + 0x14u);
    put(game, object + 0x4u, amount);
    u32 slot = base + amount;
    put(game, object + 0x18u, slot);
    if (count == 0u) {
        return;
    }
    u32 index = 0u;
    do {
        const u32 offset = word(game, slot);
        if (offset != 0u) {
            const u32 block = offset + word(game, object + 0x4u);
            put(game, slot, block);
            const u32 records = word(game, block);
            if (records == 0u) {
                put(game, slot, 0u);
            } else if (signed_of(records) > 0) {
                u32 record = block + 0x40u;
                u32 done = 0u;
                do {
                    const float x = float_at(game, record + 0x4u);
                    const float y = float_at(game, record + 0x8u);
                    const float heading = float_at(game, record + 0x24u);
                    ++done;
                    put_float(game, record + 0x4u, -x);
                    put_float(game, record + 0x8u, -y);
                    put_float(game, record + 0x24u, heading + float_of(0x40490FDBu));
                    record += 0x40u;
                } while (records != done);
            }
            count = word(game, object + 0x14u);
        }
        ++index;
        slot += 4u;
    } while (index < count);
}

// a0 = 1, a1 = 0xFFFF resets the table at 0x08CE30D4; a0 = 0, a1 = 0xFFFF tail calls 0x08B28DC4 on 0x08CE30F0;
// anything else does nothing.
GT_FUNCTION(0x088C7C40u, func_088C7C40, Word, (Game &game, u32 mode, u32 selector)) {
    if (mode == 1u && selector == 0xFFFFu) {
        Frame frame(game, 0x10u);
        const u32 table = 0x08CE30D4u;
        put(game, table + 0x10u, 0xFFFFFFFFu);
        put(game, table + 0x18u, 0u);
        put(game, table + 0x4u, 0u);
        put8(game, table + 0x8u, 0u);
        put(game, table + 0xCu, 0xFFFFFFFFu);
        put(game, table + 0x14u, 0u);
        put(game, table, 0u);
        func_08B28DCC(game, 0x08CE30F0u);
        // The original spins in empty delay loops here.
        put(game, table + 0xAC8u, 1u);
        put(game, table + 0xACCu, 0u);
        put(game, table + 0xAC4u, 1u);
        return table;
    }
    if (mode == 0u && selector == 0xFFFFu) return func_08B28DC4(game, 0x08CE30F0u);
    return 0xFFFFu;
}

// Normalizes the vector at a0 and applies it with factor 0.3 to the object at a1.
GT_FUNCTION(0x088C8070u, func_088C8070, Void, (Game &game, u32 source, u32 out)) {
    rescale_vector_036(game, source, out, float_of(0x3E99999Au));
}

// Builds and draws a strip of 0x13 vertex pairs from the points of object a0, relative to the point of key a1; pairs
// 0 to 0x11 get alpha 127, the first (counter -1) and the last (0x12) alpha 0.
GT_FUNCTION(0x088C8130u, func_088C8130, Void, (Game &game, u32 object, u32 key)) {
    Frame frame(game, 0x70u);
    const u32 origin = frame.at(0x0u);
    const u32 scratch = frame.at(0x10u);
    const u32 projected = frame.at(0x20u);
    const u32 total_slot = frame.at(0x30u);
    const u32 pair_slot = frame.at(0x34u);
    const u32 block_slot = frame.at(0x38u);
    const u32 point = func_08AF26F0(game, key);
    const float x = float_at(game, point);
    const float y = float_at(game, point + 0x4u);
    const float z = float_at(game, point + 0x8u);
    put_float(game, origin, x);
    put_float(game, origin + 0x4u, y);
    put_float(game, origin + 0x8u, z);
    put_float(game, origin + 0xCu, 1.0f);
    put(game, pair_slot, 0xFFFFFFFFu);
    put(game, total_slot, 0u);
    func_08B56A00(game, 0u);
    const u32 block = func_08B550E0(game, 0x280u);
    put(game, block_slot, block);
    func_08B56A00(game, 0u);
    u32 vertex = word(game, block_slot);
    u32 group = object;
    u32 vertices;
    do {
        vertices = word(game, total_slot);
        const u32 alpha = word(game, pair_slot) < 0x12u ? 127u : 0u;
        const u32 colour = alpha << 24 | 0x00FFFFFFu;
        u32 source = group + 0x8E4u;
        u32 out = vertex;
        for (u32 side = 0u; side != 2u; ++side) {
            func_088C7920(game, source, scratch);
            func_088C8070(game, origin, scratch);
            func_08B5A7F0(game, projected, scratch);
            put(game, out, colour);
            ++vertices;
            source += 0xCu;
            put_float(game, out + 0x4u, float_at(game, projected));
            put_float(game, out + 0x8u, float_at(game, projected + 0x4u));
            put_float(game, out + 0xCu, float_at(game, projected + 0x8u));
            out += 0x10u;
        }
        const u32 next_pair = word(game, pair_slot) + 1u;
        const u32 next_total = word(game, total_slot) + 2u;
        vertex += 0x20u;
        put(game, pair_slot, next_pair);
        put(game, total_slot, next_total);
        group += 0x18u;
    } while (word(game, pair_slot) != 0x13u);
    func_08B569A0(game);
    func_08B56510(game);
    func_08B555F8(game, word(game, block_slot));
    func_08B556A0(game, 0u, 0u, 0x103u, 0u, 3u, 0u);
    func_08B55588(game, 4u, vertices);
    func_08B56940(game);
}

// Normalizes the vector at a0 and applies it with factor 0.05 to the object at a1.
GT_FUNCTION(0x088CA680u, func_088CA680, Void, (Game &game, u32 source, u32 out)) {
    rescale_vector_036(game, source, out, float_of(0x3D4CCCCDu));
}

// Asks holder a1 for a placement and writes a 3-float position to a3, scaled by f12; a2, when not null, may adjust it
// (clearing the flag byte selects its own height). a0 = this.
GT_FUNCTION(0x088CB668u, func_088CB668, Void, (Game &game, u32 self, u32 holder, u32 adjuster, u32 output, float scale)) {
    Frame frame(game, 0xD0u);
    const u32 matrix = frame.at(0x10u);
    const u32 request = frame.at(0x48u);
    const u32 holder_table = word(game, holder);
    const u32 field_5F0 = word(game, self + 0x5F0u);
    const u32 field_5F4 = word(game, self + 0x5F4u);
    const u32 lookup = word(game, holder_table + 0x1Cu);
    const u32 object = call_pointer(game, lookup, {holder, word(game, self + 0x2Cu)}).v0;
    if (object == 0u) return;
    call_virtual(game, object, 0x10u, {object, frame.at(0x0u)});
    const u32 kind = word(game, self + 0x30u);
    const u32 state = word(game, self + 0x63Cu);
    const u32 variant = kind == 4u ? 2u : 0u;
    put(game, request + 0x4u, variant);
    put(game, request + 0x8u, kind);
    put_float(game, request + 0x10u, scale);
    put(game, request, 3u);
    put(game, request + 0xCu, 0u);
    put(game, request + 0x14u, 0u);
    const u32 state_method = word(game, word(game, state) + 0x1Cu);
    const float lift = float_at(game, frame.at(0x4u));
    const u32 inner = call_pointer(game, state_method, {state, variant, kind, state}).v0;
    call_virtual(game, inner, 0x8u, {inner, word(game, self + 0x63Cu), request});
    const float depth = float_at(game, request + 0x2Cu);
    const float across = float_at(game, request + 0x28u);
    const float height = float_at(game, request + 0x30u);
    func_089545BC(game, matrix);
    const float mirrored = -depth;
    const float raised = lift + 1.0f;
    put8(game, frame.at(0x3Cu), 1u);
    put_float(game, output, across);
    put_float(game, output + 0x8u, mirrored);
    put_float(game, matrix + 0x4u, raised);
    put(game, frame.at(0x40u), field_5F0);
    put(game, frame.at(0x44u), field_5F4);
    put_float(game, matrix, across);
    put_float(game, matrix + 0x8u, mirrored);
    if (adjuster != 0u) call_virtual(game, adjuster, 0x18u, {adjuster, matrix});
    const u32 flag = u8_at(game, frame.at(0x3Cu));
    if (flag != 0u) {
        put_float(game, output + 0x4u, height);
    } else {
        put_float(game, output + 0x4u, float_at(game, matrix + 0xCu));
    }
}

} // namespace gt::game
