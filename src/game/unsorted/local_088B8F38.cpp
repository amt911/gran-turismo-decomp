// Functions that share the helpers of this file.
#include "gt/functions/088B.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// The FPU product, with the same care for which NaN survives.
float psp_times(float a, float b) {
    if (std::isnan(a)) return float_of(bits_of(a) | 0x00400000u);
    if (std::isnan(b)) return float_of(bits_of(b) | 0x00400000u);
    return psp_mul(a, b);
}
// The sum with the NaN of the first operand kept, whatever order the compiler gives the host addition.
float psp_add(float a, float b) {
    if (std::isnan(a)) return float_of(bits_of(a) | 0x00400000u);
    if (std::isnan(b)) return float_of(bits_of(b) | 0x00400000u);
    return a + b;
}
void bin_grow(Game &game, u32 bin, u32 chunk_slot) {
    const u32 size = word(game, bin + 0x10u);
    const u32 capacity = word(game, bin + 0x14u);
    const u32 stride = ((size - 1u) & ~3u) + 4u;
    const u32 bytes = stride * capacity;
    const u32 chunk = func_08BB6964(game, bytes);
    put(game, chunk_slot, chunk);
    if (chunk == 0u) return;
    u32 finish = word(game, bin + 4u);
    if (finish == word(game, bin + 8u)) {
        func_08BB3B64(game, bin, finish, chunk_slot);
    } else {
        if (finish != 0u) {
            put(game, finish, chunk);
            finish = word(game, bin + 4u);
        }
        put(game, bin + 4u, finish + 4u);
    }
    const u32 count = word(game, bin + 0x14u);
    put(game, bin + 0x18u, word(game, bin + 0x18u) + count);
    put(game, bin + 0xCu, word(game, chunk_slot));
    put(game, bin + 0x14u, count + (count >> 1));

    // Thread the new chunk's blocks into a free list, last one first.
    const u32 steps = stride == 0u ? 0xFFFFFFFFu : (bytes - stride) / stride;
    const u32 last = word(game, chunk_slot) + steps * stride;
    put(game, last, 0u);
    if (last == word(game, chunk_slot)) return;
    u32 current = last - stride;
    put(game, current, last);
    if (word(game, chunk_slot) == current) return;
    for (;;) {
        const u32 next = current - stride;
        put(game, next, current);
        if (word(game, chunk_slot) == next) return;
        current = next;
    }
}
u32 make_bin(Game &game, u32 pool, u32 position, u32 size_slot, u32 node_slot, u32 grow_slot) {
    if (word(game, pool + 0xCu) == 0u) bin_grow(game, pool, grow_slot);
    const u32 node = word(game, pool + 0xCu);
    if (node != 0u) put(game, pool + 0xCu, word(game, node));
    const u32 used = word(game, pool + 0x1Cu) + 1u;
    put(game, pool + 0x1Cu, used);
    if (word(game, pool + 0x20u) < used) put(game, pool + 0x20u, used);
    put(game, node_slot, node);
    if (node == 0u) return 0u;
    put(game, node + 0x14u, word(game, pool + 0x38u));
    put(game, node + 0x20u, 0u);
    put(game, node + 0x10u, word(game, size_slot));
    put(game, node + 0x00u, 0u);
    put(game, node + 0x04u, 0u);
    put(game, node + 0x08u, 0u);
    put(game, node + 0x0Cu, 0u);
    put(game, node + 0x18u, 0u);
    put(game, node + 0x1Cu, 0u);
    const u32 inserted = func_08BB3AE4(game, pool + 0x24u, position, node_slot);
    const u32 bin = word(game, inserted);
    put(game, pool + 0x34u, word(game, word(game, pool + 0x24u)));
    put(game, pool + 0x30u, bin);
    return bin;
}
u32 bin_take(Game &game, u32 bin, u32 chunk_slot) {
    if (word(game, bin + 0xCu) == 0u) bin_grow(game, bin, chunk_slot);
    const u32 block = word(game, bin + 0xCu);
    if (block != 0u) put(game, bin + 0xCu, word(game, block));
    const u32 used = word(game, bin + 0x1Cu) + 1u;
    put(game, bin + 0x1Cu, used);
    if (word(game, bin + 0x20u) < used) put(game, bin + 0x20u, used);
    return block;
}
// A 4-byte block from the pool of its size; 0x08BB1B40 compares bins by size.
u32 alloc_4(Game &game, u32 size_slot, u32 chunk_slot, u32 node_slot, u32 node_grow_slot) {
    const u32 pool = func_08BB1F48(game);
    put(game, size_slot, 4u);
    u32 bin = word(game, pool + 0x30u);
    u32 grow_slot = chunk_slot;
    if (bin == 0u || word(game, bin + 0x10u) != 4u) {
        grow_slot = node_grow_slot;
        const u32 begin = word(game, pool + 0x24u);
        const u32 end = word(game, pool + 0x28u);
        const u32 found = func_08BB1D0C(game, begin, end, size_slot, 0x08BB1B40u);
        if (found != word(game, pool + 0x28u)) {
            bin = word(game, found);
            if (word(game, bin + 0x10u) == word(game, size_slot)) {
                put(game, pool + 0x30u, bin);
            } else {
                bin = make_bin(game, pool, found, size_slot, node_slot, node_grow_slot);
            }
        } else {
            bin = make_bin(game, pool, found, size_slot, node_slot, node_grow_slot);
        }
    }
    if (bin == 0u) return 0u;
    return bin_take(game, bin, grow_slot);
}
u32 free_bin(Game &game, u32 size, u32 size_slot) {
    const u32 pool = func_08BB1F48(game);
    put(game, size_slot, size);
    u32 bin = word(game, pool + 0x34u);
    if (bin != 0u && word(game, bin + 0x10u) == size) return bin;
    const u32 found = func_08BB1D0C(game, word(game, pool + 0x24u), word(game, pool + 0x28u), size_slot, 0x08BB1B40u);
    bin = word(game, found);
    put(game, pool + 0x34u, bin);
    return bin;
}
void free_block(Game &game, u32 size, u32 block, u32 size_slot) {
    const u32 bin = free_bin(game, size, size_slot);
    if (block == 0u) return;
    put(game, bin + 0x1Cu, word(game, bin + 0x1Cu) - 1u);
    put(game, block, word(game, bin + 0xCu));
    put(game, bin + 0xCu, block);
}
void release_record(Game &game, u32 record, u32 size_slot) {
    if (record == 0u) return;
    const u32 remaining = word(game, record + 0x10u) - 1u;
    put(game, record + 0x10u, remaining);
    if (remaining != 0u) return;
    const u32 payload = word(game, record + 0xCu);
    free_block(game, 4u, payload, size_slot);
    put(game, record + 0xCu, 0u);
    func_08BB1FF0(game, record);
    free_block(game, 0x14u, record, size_slot);
}

} // namespace

// Updates the trail of `object` from the matrix applied to the points of `other`.
GT_FUNCTION(0x088B8F38u, func_088B8F38, Void, (Game &game, u32 object, u32 other)) {
    Frame frame(game, 0x260u);

    // Reset the trail state; the count at +0x188 and the low flag of `other` gate the body.
    put(game, object + 0x18Cu, 0u);
    put(game, object + 0x194u, 0u);
    const u32 record_count = word(game, object + 0x188u);
    put(game, object + 0x190u, 0u);
    put(game, object + 0x198u, 0u);
    if (record_count == 0u) return;
    if ((word(game, other) & 1u) == 0u) return;

    // The points of `other` at +0x28 and +0x14 through the matrix of `object` at +0x40.
    const float end_x = float_at(game, other + 0x28u);
    const float end_y = float_at(game, other + 0x2Cu);
    const float end_z = float_at(game, other + 0x30u);
    const float start_x = float_at(game, other + 0x14u);
    const float start_y = float_at(game, other + 0x18u);
    const float start_z = float_at(game, other + 0x1Cu);
    const float right_x = float_at(game, object + 0x40u);
    const float right_y = float_at(game, object + 0x48u);
    const float up_x = float_at(game, object + 0x50u);
    const float up_y = float_at(game, object + 0x58u);
    const float back_x = float_at(game, object + 0x60u);
    const float back_y = float_at(game, object + 0x68u);
    const float origin_x = float_at(game, object + 0x70u);
    const float origin_y = float_at(game, object + 0x78u);
    // Some operands are matrix first: that decides which NaN survives in the original.
    const float head_x = psp_add(psp_add(psp_add(psp_times(end_x, right_x), psp_times(end_y, up_x)), psp_times(end_z, back_x)), origin_x);
    const float head_y = psp_add(origin_y, psp_add(psp_add(psp_times(end_x, right_y), psp_times(up_y, end_y)), psp_times(end_z, back_y)));
    const float tail_x = psp_add(psp_add(psp_add(psp_times(start_x, right_x), psp_times(start_y, up_x)), psp_times(back_x, start_z)), origin_x);
    const float tail_y = psp_add(psp_add(psp_add(psp_times(start_x, right_y), psp_times(start_y, up_y)), psp_times(back_y, start_z)), origin_y);
    put_float(game, frame.at(0x20u), head_x);
    put_float(game, frame.at(0x24u), head_y);
    put(game, frame.at(0x200u), object + 0x88u);
    // The segment the point falls in, then the snap onto it; object +0x88 / +0x8C.
    const u32 segment = func_088B6AC8(game, object, frame.at(0x20u));
    func_088B6F80(game, object, static_cast<s32>(segment), frame.at(0x20u));
    put_float(game, object + 0x88u, float_at(game, frame.at(0x20u)));
    put_float(game, word(game, frame.at(0x200u)) + 4u, float_at(game, frame.at(0x24u)));
    put_float(game, frame.at(0x28u), tail_x);
    put_float(game, frame.at(0x2Cu), tail_y);
    // The same for the second point, with the direction of object +0x80 / +0x84.
    const u32 tail_segment = func_088B6AC8(game, object, frame.at(0x28u));
    const float low = float_at(game, object + 0x80u);
    const float high = float_at(game, object + 0x84u);
    const s32 direction = (low < high) ? -1 : 1;
    func_088B70DC(game, object, static_cast<s32>(tail_segment), direction, frame.at(0x28u));
    put(game, frame.at(0x204u), object + 0x90u);
    put_float(game, object + 0x90u, float_at(game, frame.at(0x28u)));
    put_float(game, word(game, frame.at(0x204u)) + 4u, float_at(game, frame.at(0x2Cu)));

    // The vector of `other` at +0x40 through the same matrix (read again after the calls), at frame 0x30.
    const float dir_x = float_at(game, other + 0x40u);
    const float dir_y = float_at(game, other + 0x44u);
    const float dir_z = float_at(game, other + 0x48u);
    const float turned_x = psp_add(psp_add(psp_times(dir_x, float_at(game, object + 0x40u)), psp_times(dir_y, float_at(game, object + 0x50u))),
                                   psp_times(dir_z, float_at(game, object + 0x60u)));
    const float turned_y = psp_add(psp_add(psp_times(dir_x, float_at(game, object + 0x44u)), psp_times(dir_y, float_at(game, object + 0x54u))),
                                   psp_times(dir_z, float_at(game, object + 0x64u)));
    const float turned_z = psp_add(psp_add(psp_times(dir_x, float_at(game, object + 0x48u)), psp_times(dir_y, float_at(game, object + 0x58u))),
                                   psp_times(dir_z, float_at(game, object + 0x68u)));
    // The 0x2C-byte container at frame 0x40: +8 / +0xC point at the block itself, the rest starts at 0.
    put(game, frame.at(0x4Cu), frame.at(0x40u));
    put(game, frame.at(0x50u), 0u);
    put_float(game, frame.at(0x30u), turned_x);
    put_float(game, frame.at(0x34u), turned_y);
    put_float(game, frame.at(0x38u), turned_z);
    put(game, frame.at(0x40u), 0u);
    put(game, frame.at(0x44u), 0u);
    put(game, frame.at(0x48u), frame.at(0x40u));
    put(game, frame.at(0x54u), 0u);
    put(game, frame.at(0x58u), 0u);
    put(game, frame.at(0x5Cu), 0u);
    put(game, frame.at(0x60u), 0u);
    put(game, frame.at(0x64u), 0u);
    put(game, frame.at(0x68u), 0u);
    put(game, frame.at(0x6Cu), 0u);
    // Word 0 of three 0x48-byte records is cleared.
    for (u32 i = 0u; i < 3u; ++i) put(game, frame.at(0x154u) + i * 0x48u, 0u);
    put(game, frame.at(0x1F8u), 0u);
    func_088B5D24(game, frame.at(0x70u));
    // The angle of the vector at frame 0x30, sign-extended; then the container at frame 0x3C.
    const u32 angle = static_cast<u32>(static_cast<s16>(func_088B5DE0(game, frame.at(0x30u))));
    func_08BB2FB4(game, frame.at(0x3Cu));

    // The first trail record (payload [-1, 0, angle]).
    const u32 first = alloc_4(game, frame.at(0x1Cu), frame.at(0x18u), frame.at(0x18u), frame.at(0x14u));
    put16(game, first + 2u, angle);
    put8(game, first, 0xFFFFFFFFu);
    put8(game, first + 1u, 0u);
    func_08BB515C(game, frame.at(0xCu), first);
    func_08BB2660(game, frame.at(0x60u), frame.at(0xCu));
    func_08BB1FF0(game, frame.at(0xCu));
    // The second one (payload [-1, 1, 0]).
    const u32 second = alloc_4(game, frame.at(0x14u), frame.at(0x18u), frame.at(0x18u), frame.at(0x1Cu));
    put8(game, second, 0xFFFFFFFFu);
    put8(game, second + 1u, 1u);
    put16(game, second + 2u, 0u);
    func_08BB515C(game, frame.at(8u), second);
    func_08BB2660(game, frame.at(0x64u), frame.at(8u));
    func_08BB1FF0(game, frame.at(8u));

    // Copy the two 0x40-byte halves of the object and its positions into the frame; the state machine starts at 1.
    put(game, frame.at(0x6Cu), 1u);
    for (u32 i = 0u; i < 0x40u; i += 4u) put(game, frame.at(0x70u + i), word(game, object + i));
    for (u32 i = 0u; i < 0x40u; i += 4u) put(game, frame.at(0xB0u + i), word(game, object + 0x40u + i));
    put_float(game, frame.at(0xF0u), float_at(game, object + 0x80u));
    put_float(game, frame.at(0xF4u), float_at(game, object + 0x84u));
    put_float(game, frame.at(0xF8u), float_at(game, object + 0x88u));
    put_float(game, frame.at(0xFCu), float_at(game, object + 0x8Cu));
    put_float(game, frame.at(0x100u), float_at(game, object + 0x90u));
    put_float(game, frame.at(0x104u), float_at(game, object + 0x94u));
    put_float(game, frame.at(0x108u), float_at(game, object + 0x98u));
    put_float(game, frame.at(0x10Cu), float_at(game, object + 0x9Cu));
    put_float(game, frame.at(0x110u), float_at(game, object + 0xA0u));
    for (u32 i = 0u; i < 3u; ++i) {
        const u32 source = object + 0xA4u + i * 0x48u;
        const u32 destination = frame.at(0x114u) + i * 0x48u;
        for (u32 j = 0u; j < 0x40u; j += 4u) put(game, destination + j, word(game, source + j));
        put(game, destination + 0x40u, word(game, source + 0x40u));
        put_float(game, destination + 0x44u, float_at(game, source + 0x44u));
    }
    // object +0x17C..+0x188, then the distance of the two records.
    for (u32 i = 0u; i < 3u; ++i) put(game, frame.at(0x1ECu + i * 4u), word(game, object + 0x17Cu + i * 4u));
    put(game, frame.at(0x1F8u), word(game, object + 0x188u));
    const u32 first_record = word(game, frame.at(0x60u));
    const u32 second_record = word(game, frame.at(0x64u));
    put_float(game, first_record + 8u,
              func_088B6B48(game, word(game, first_record + 0xCu), word(game, second_record + 0xCu), object));
    func_08BB2660(game, frame.at(0x68u), frame.at(0x60u));
    func_08BB4368(game, frame.at(0x3Cu), frame.at(0x60u));

    // The state machine (1 = extend the trail, 2 = walk it, 3 = done).
    for (;;) {
        u32 state = word(game, frame.at(0x6Cu));
        if (state == 1u) {
            if (word(game, frame.at(0x50u)) == 0u) {
                put(game, frame.at(0x6Cu), 3u);
                state = 3u;
            } else {
                const u32 tail = word(game, word(game, frame.at(0x48u)) + 0x10u);
                put(game, tail + 0x10u, word(game, tail + 0x10u) + 1u);
                const u32 latest = word(game, frame.at(0x64u));
                // The two payload halves decide between appending and replacing.
                if (func_088B5D80(game, word(game, tail + 0xCu), word(game, latest + 0xCu)) != 0u) {
                    put(game, frame.at(4u), tail);
                    put(game, tail + 0x10u, word(game, tail + 0x10u) + 1u);
                    func_08BB6D50(game, frame.at(0x3Cu), frame.at(4u));
                    release_record(game, word(game, frame.at(4u)), frame.at(0x1Cu));
                } else {
                    func_08BB2660(game, latest, tail);
                    func_08BB2660(game, frame.at(0x68u), frame.at(0x64u));
                    put(game, frame.at(0x6Cu), 2u);
                }
                release_record(game, tail, frame.at(0x1Cu));
                state = word(game, frame.at(0x6Cu));
                if (state == 1u) continue;
            }
        }
        put(game, object + 0x18Cu, state);  // stored for every state
        if (state != 2u) break;
        // Walk the record chain from frame 0x64, moving the last point of the object to the newest one
        // and pulling it 0.4 back when the trail turned the wrong way.
        const u32 head = word(game, frame.at(0x64u));
        put(game, frame.at(0x28u), head);  // stored even when 0
        if (head != 0u) put(game, head + 0x10u, word(game, head + 0x10u) + 1u);
        float previous_x = 0.0f;
        float previous_y = 0.0f;
        put(game, object + 0x198u, 0u);
        u32 node = word(game, frame.at(0x28u));
        while (node != 0u) {
            const u32 payload = word(game, node + 0xCu);
            put8(game, frame.at(0x10u), u8_at(game, payload));
            put8(game, frame.at(0x11u), u8_at(game, payload + 1u));
            put16(game, frame.at(0x12u), u16_at(game, payload + 2u));
            const u32 point = func_088B6698(game, object, frame.at(0x10u));
            const float x = float_at(game, point);
            const float y = float_at(game, point + 4u);
            func_08BB2660(game, frame.at(0x28u), node);
            node = word(game, frame.at(0x28u));
            if (node == 0u) break;
            previous_y = float_at(game, object + 0x194u);
            previous_x = float_at(game, object + 0x190u);
            put_float(game, object + 0x190u, x);
            put_float(game, object + 0x194u, y);
            put(game, object + 0x198u, word(game, object + 0x198u) + 1u);
        }
        if (word(game, object + 0x198u) >= 2u) {
            const float last_x = float_at(game, object + 0x190u);
            const float last_y = float_at(game, object + 0x194u);
            const float turn = psp_mul(last_y - previous_y, head_x - previous_x) - psp_mul(last_x - previous_x, head_y - previous_y);
            put_float(game, object + 0x190u, ((0.0f < turn) ? 0.4f : -0.4f) + last_x);
        }
        func_08BB1FF0(game, frame.at(0x28u));
        break;
    }

    // Tear the container and the three record slots down.
    func_08BB2FB4(game, frame.at(0x3Cu));
    release_record(game, word(game, frame.at(0x68u)), frame.at(0x1Cu));
    release_record(game, word(game, frame.at(0x64u)), frame.at(0x1Cu));
    release_record(game, word(game, frame.at(0x60u)), frame.at(0x1Cu));
    func_08BB2340(game, word(game, frame.at(0x54u)), word(game, frame.at(0x58u)));
    if (word(game, frame.at(0x54u)) != 0u) func_08BB6BFC(game, word(game, frame.at(0x54u)));
    func_08BB2CFC(game, frame.at(0x3Cu), word(game, frame.at(0x44u)));
}

} // namespace gt::game
