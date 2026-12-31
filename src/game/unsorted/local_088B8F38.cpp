// Functions that share the helpers of this file.
#include "gt/types/088B.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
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
    const u32 chunk = allocate_pool_block(game, bytes);
    put(game, chunk_slot, chunk);
    if (chunk == 0u) return;
    u32 finish = word(game, bin + 4u);
    if (finish == word(game, bin + 8u)) {
        insert_word_into_pool_vector(game, bin, finish, chunk_slot);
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
    const u32 inserted = insert_word_returning_slot(game, pool + 0x24u, position, node_slot);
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
    const u32 pool = get_size_class_pools(game);
    put(game, size_slot, 4u);
    u32 bin = word(game, pool + 0x30u);
    u32 grow_slot = chunk_slot;
    if (bin == 0u || word(game, bin + 0x10u) != 4u) {
        grow_slot = node_grow_slot;
        const u32 begin = word(game, pool + 0x24u);
        const u32 end = word(game, pool + 0x28u);
        const u32 found = find_upper_bound(game, begin, end, size_slot, 0x08BB1B40u);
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
    const u32 pool = get_size_class_pools(game);
    put(game, size_slot, size);
    u32 bin = word(game, pool + 0x34u);
    if (bin != 0u && word(game, bin + 0x10u) == size) return bin;
    const u32 found = find_upper_bound(game, word(game, pool + 0x24u), word(game, pool + 0x28u), size_slot, 0x08BB1B40u);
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
    release_node_chain(game, record);
    free_block(game, 0x14u, record, size_slot);
}

} // namespace

// Updates the trail of `object` from the matrix applied to the points of `other`.
GT_FUNCTION(0x088B8F38u, update_trail_path, Void, (Game &game, Ptr<Object_088B5DA4> object, Ptr<Object_088B8F38_1> other)) {
    GT_FRAME(0x260u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08BB1FF0, local_8, 8u);
    GT_LOCAL(Object_08BB1FF0, local_C, 0xCu);
    GT_LOCAL(Object_088B6A3C, local_20, 0x20u);
    GT_LOCAL(Object_088B6A3C, local_28, 0x28u);
    GT_LOCAL(u32[8], local_40, 0x40u);

    // Reset the trail state; the count at +0x188 and the low flag of `other` gate the body.
    object->state = 0u;
    object->f194 = 0.0f;
    const u32 record_count = object->record_count;
    object->f190 = 0.0f;
    object->f198 = 0u;
    if (record_count == 0u) return;
    if ((other->flags & 1u) == 0u) return;

    // The points of `other` at +0x28 and +0x14 through the matrix of `object` at +0x40.
    const float end_x = other->end_x;
    const float end_y = other->end_y;
    const float end_z = other->end_z;
    const float start_x = other->start_x;
    const float start_y = other->start_y;
    const float start_z = other->start_z;
    const float right_x = object->right_x;
    const float right_y = object->right_y;
    const float up_x = object->up_x;
    const float up_y = object->up_y;
    const float back_x = object->back_x;
    const float back_y = object->back_y;
    const float origin_x = object->origin_x;
    const float origin_y = object->origin_y;
    // Some operands are matrix first: that decides which NaN survives in the original.
    const float head_x = psp_add(psp_add(psp_add(psp_times(end_x, right_x), psp_times(end_y, up_x)), psp_times(end_z, back_x)), origin_x);
    const float head_y = psp_add(origin_y, psp_add(psp_add(psp_times(end_x, right_y), psp_times(up_y, end_y)), psp_times(end_z, back_y)));
    const float tail_x = psp_add(psp_add(psp_add(psp_times(start_x, right_x), psp_times(start_y, up_x)), psp_times(back_x, start_z)), origin_x);
    const float tail_y = psp_add(psp_add(psp_add(psp_times(start_x, right_y), psp_times(start_y, up_y)), psp_times(back_y, start_z)), origin_y);
    local_20.x_coordinate = head_x;
    local_20.y_coordinate = head_y;
    put(game, frame.at(0x200u), object + 0x88u);
    // The segment the point falls in, then the snap onto it; object +0x88 / +0x8C.
    const u32 segment = find_polygon_containing_point(game, object, &local_20);
    range_through_polygon_nearest_2(game, object, static_cast<s32>(segment), pointer_cast<Object_088B6F80_2>(&local_20));
    object->f88.x = local_20.x_coordinate;
    put_float(game, word(game, frame.at(0x200u)) + 4u, local_20.y_coordinate);
    local_28.x_coordinate = tail_x;
    local_28.y_coordinate = tail_y;
    // The same for the second point, with the direction of object +0x80 / +0x84.
    const u32 tail_segment = find_polygon_containing_point(game, object, &local_28);
    const float low = object->high_bound;
    const float high = object->low_bound;
    const s32 direction = (low < high) ? -1 : 1;
    range_through_polygon_by_side_2(game, object, static_cast<s32>(tail_segment), direction, pointer_cast<Object_088B6F80_2>(&local_28));
    put(game, frame.at(0x204u), object + 0x90u);
    object->f90.x = local_28.x_coordinate;
    put_float(game, word(game, frame.at(0x204u)) + 4u, local_28.y_coordinate);

    // The vector of `other` at +0x40 through the same matrix (read again after the calls), at frame 0x30.
    const float dir_x = other->dir_x;
    const float dir_y = other->dir_y;
    const float dir_z = other->dir_z;
    const float turned_x = psp_add(psp_add(psp_times(dir_x, object->right_x), psp_times(dir_y, object->up_x)),
                                   psp_times(dir_z, object->back_x));
    const float turned_y = psp_add(psp_add(psp_times(dir_x, object->right_z), psp_times(dir_y, object->up_z)),
                                   psp_times(dir_z, object->back_z));
    const float turned_z = psp_add(psp_add(psp_times(dir_x, object->right_y), psp_times(dir_y, object->up_y)),
                                   psp_times(dir_z, object->back_y));
    // The 0x2C-byte container at frame 0x40: +8 / +0xC point at the block itself, the rest starts at 0.
    local_40[3] = address_of(local_40[0]);
    local_40[4] = 0u;
    put_float(game, frame.at(0x30u), turned_x);
    put_float(game, frame.at(0x34u), turned_y);
    put_float(game, frame.at(0x38u), turned_z);
    local_40[0] = 0u;
    local_40[1] = 0u;
    local_40[2] = address_of(local_40[0]);
    local_40[5] = 0u;
    local_40[6] = 0u;
    local_40[7] = 0u;
    put(game, frame.at(0x60u), 0u);
    put(game, frame.at(0x64u), 0u);
    put(game, frame.at(0x68u), 0u);
    put(game, frame.at(0x6Cu), 0u);
    // Word 0 of three 0x48-byte records is cleared.
    for (u32 i = 0u; i < 3u; ++i) put(game, frame.at(0x154u) + i * 0x48u, 0u);
    put(game, frame.at(0x1F8u), 0u);
    func_088B5D24(game, frame.at(0x70u));
    // The angle of the vector at frame 0x30, sign-extended; then the container at frame 0x3C.
    const u32 angle = static_cast<u32>(static_cast<s16>(get_xz_heading_as_short(game, frame.at(0x30u))));
    destroy_tree_container(game, frame.at(0x3Cu));

    // The first trail record (payload [-1, 0, angle]).
    const Ptr<Object_088B8F38_first> first = alloc_4(game, frame.at(0x1Cu), frame.at(0x18u), frame.at(0x18u), frame.at(0x14u));
    first->angle = angle;
    first->f0 = 0xFFFFFFFFu;
    first->f1 = 0u;
    create_pooled_counted_record(game, pointer_cast<Object_08BB515C>(&local_C), first);
    assign_counted_handle(game, frame.at(0x60u), pointer_cast<Object_08BB2660_1>(&local_C));
    release_node_chain(game, &local_C);
    // The second one (payload [-1, 1, 0]).
    const Ptr<Object_088B8F38_second> second = alloc_4(game, frame.at(0x14u), frame.at(0x18u), frame.at(0x18u), frame.at(0x1Cu));
    second->f0 = 0xFFFFFFFFu;
    second->f1 = 1u;
    second->f2 = 0u;
    create_pooled_counted_record(game, pointer_cast<Object_08BB515C>(&local_8), second);
    assign_counted_handle(game, frame.at(0x64u), pointer_cast<Object_08BB2660_1>(&local_8));
    release_node_chain(game, &local_8);

    // Copy the two 0x40-byte halves of the object and its positions into the frame; the state machine starts at 1.
    put(game, frame.at(0x6Cu), 1u);
    for (u32 i = 0u; i < 0x40u; i += 4u) put(game, frame.at(0x70u + i), word(game, object + i));
    for (u32 i = 0u; i < 0x40u; i += 4u) put(game, frame.at(0xB0u + i), word(game, object + 0x40u + i));
    put_float(game, frame.at(0xF0u), object->high_bound);
    put_float(game, frame.at(0xF4u), object->low_bound);
    put_float(game, frame.at(0xF8u), object->f88.x);
    put_float(game, frame.at(0xFCu), object->f88.y);
    put_float(game, frame.at(0x100u), object->f90.x);
    put_float(game, frame.at(0x104u), object->f90.y);
    put_float(game, frame.at(0x108u), object->f98);
    put_float(game, frame.at(0x10Cu), object->f9C);
    put_float(game, frame.at(0x110u), object->fA0);
    for (u32 i = 0u; i < 3u; ++i) {
        const Ptr<Object_088B67DC_2> source = address_of(object->polygon_records[i]);
        const u32 destination = frame.at(0x114u) + i * 0x48u;
        for (u32 j = 0u; j < 0x40u; j += 4u) put(game, destination + j, word(game, source + j));
        put(game, destination + 0x40u, source->count);
        put_float(game, destination + 0x44u, source->f44);
    }
    // object +0x17C..+0x188, then the distance of the two records.
    for (u32 i = 0u; i < 3u; ++i) put(game, frame.at(0x1ECu + i * 4u), object->f17C[i]);
    put(game, frame.at(0x1F8u), object->record_count);
    const Ptr<Object_088B8F38_first_record> first_record = word(game, frame.at(0x60u));
    const Ptr<Object_088B8F38_second_record> second_record = word(game, frame.at(0x64u));
    first_record->distance = compute_course_point_distance(game, first_record->course_point, second_record->course_point, object);
    assign_counted_handle(game, frame.at(0x68u), frame.at(0x60u));
    insert_by_float_key(game, frame.at(0x3Cu), frame.at(0x60u));

    // The state machine (1 = extend the trail, 2 = walk it, 3 = done).
    for (;;) {
        u32 state = word(game, frame.at(0x6Cu));
        if (state == 1u) {
            if (local_40[4] == 0u) {
                put(game, frame.at(0x6Cu), 3u);
                state = 3u;
            } else {
                const Ptr<Object_088B8F38_tail> tail = word(game, local_40[2] + 0x10u);
                tail->count += 1u;
                const Ptr<Object_08BB2660> latest = word(game, frame.at(0x64u));
                // The two payload halves decide between appending and replacing.
                if (func_088B5D80(game, tail->fC, latest->trail_path) != 0u) {
                    local_4 = tail;
                    tail->count += 1u;
                    expand_best_path_node(game, frame.at(0x3Cu), address_of(local_4));
                    release_record(game, local_4, frame.at(0x1Cu));
                } else {
                    assign_counted_handle(game, latest, pointer_cast<Object_08BB2660_1>(tail));
                    assign_counted_handle(game, frame.at(0x68u), frame.at(0x64u));
                    put(game, frame.at(0x6Cu), 2u);
                }
                release_record(game, tail, frame.at(0x1Cu));
                state = word(game, frame.at(0x6Cu));
                if (state == 1u) continue;
            }
        }
        object->state = state;  // stored for every state
        if (state != 2u) break;
        // Walk the record chain from frame 0x64, moving the last point of the object to the newest one
        // and pulling it 0.4 back when the trail turned the wrong way.
        const Ptr<Object_088B8F38_head> head = word(game, frame.at(0x64u));
        bits(local_28.x_coordinate) = head;  // stored even when 0
        if (head != 0u) head->counter += 1u;
        float previous_x = 0.0f;
        float previous_y = 0.0f;
        object->f198 = 0u;
        Ptr<Object_088B8F38_node> node = bits(local_28.x_coordinate);
        while (node != 0u) {
            const Ptr<Object_088B8F38_payload> payload = node->payload;
            put8(game, frame.at(0x10u), payload->f0);
            put8(game, frame.at(0x11u), payload->f1);
            put16(game, frame.at(0x12u), payload->f2);
            const Ptr<Object_088B8F38_point> point = get_table_entry_2(game, object, frame.at(0x10u));
            const float x = point->x;
            const float y = point->y;
            assign_counted_handle(game, pointer_cast<Object_08BB2660>(&local_28), pointer_cast<Object_08BB2660_1>(node));
            node = bits(local_28.x_coordinate);
            if (node == 0u) break;
            previous_y = object->f194;
            previous_x = object->f190;
            object->f190 = x;
            object->f194 = y;
            object->f198 += 1u;
        }
        if (object->f198 >= 2u) {
            const float last_x = object->f190;
            const float last_y = object->f194;
            const float turn = psp_mul(last_y - previous_y, head_x - previous_x) - psp_mul(last_x - previous_x, head_y - previous_y);
            object->f190 = ((0.0f < turn) ? 0.4f : -0.4f) + last_x;
        }
        release_node_chain(game, pointer_cast<Object_08BB1FF0>(&local_28));
        break;
    }

    // Tear the container and the three record slots down.
    destroy_tree_container(game, frame.at(0x3Cu));
    release_record(game, word(game, frame.at(0x68u)), frame.at(0x1Cu));
    release_record(game, word(game, frame.at(0x64u)), frame.at(0x1Cu));
    release_record(game, word(game, frame.at(0x60u)), frame.at(0x1Cu));
    release_object_range(game, local_40[5], local_40[6]);
    if (local_40[5] != 0u) free_heap_block_2(game, local_40[5]);
    destroy_binary_tree_subtree(game, frame.at(0x3Cu), local_40[1]);
}

} // namespace gt::game
