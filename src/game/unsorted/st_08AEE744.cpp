// Structured rewrites of functions from 08AEE744 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C91.hpp"
#include "gt/globals/08C92.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D41.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/08AE.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/files.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Opens the file `path`, retrying until it works or *stop turns non-zero. handle_out gets the handle (or the negative error, -1 to start),
// size_out gets the file size (0 to start).
GT_FUNCTION(0x08AEE744u, open_file_with_retry, Void, (Game &game, Ptr<Object_08838DA8_1> path, Ptr<u32> handle_out, Ptr<u32> size_out, Ptr<Object_08AEE6E0> stop)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08AEE744_state> state = pointer_cast<Object_08AEE744_state>(&g_08D41AD0);
    *handle_out = 0xFFFFFFFFu;
    *size_out = 0u;
    const u32 stopped = stop->stop_flag;
      // the address load in the delay slot of the stop test
    if (stopped != 0u) return;
    for (;;) {
        if (matches_six_byte_prefix(game, path) != 0u) {
            if (wait_for_disc_ready(game) == 0u) return;
        }
        const u32 flags = state->flags;
        const s32 handle = platform::open(game, path, flags | 1u, 0);
        s32 answer = handle;
        if (handle >= 0) {
            // Seek to the end for the size, then back to the start.
            const s32 size = signed_of(static_cast<u32>(platform::lseek(game, handle, 0u, 2)));
            *size_out = static_cast<u32>(size);
            if (size < 0) {
                platform::close(game, handle);
                answer = signed_of(*size_out);
            } else {
                const s32 position = signed_of(static_cast<u32>(platform::lseek(game, handle, 0u, 0)));
                if (position < 0) {
                    platform::close(game, handle);
                    answer = position;
                }
            }
        }
        *handle_out = static_cast<u32>(answer);
        if (answer >= 0) return;
        if ((g_log_flags->flags & 1u) != 0u) {
            log_formatted_message(game, g_logger->log_handle, text_08C91F50, 0xBFEu, text_08C924E4, path);
        }
        wait_for_nonzero_word(game, stop);
        const u32 stop_now = stop->stop_flag;
        if (stop_now != 0u) return;
    }
}

// Updates `target` from `record`: when byte +0x14 of the record is set it builds a key in the stack frame and applies it in two steps,
// otherwise 0x08AF23C0 does the whole job.
GT_FUNCTION(0x08AF23FCu, Class_08CD70B0_apply_keyed_record_to_target, Word, (Game &game, Ptr<Object_08AF23FC> record, Ptr<Object_08AF1068_1> target)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08AF2B70, local_0, 0u);
    func_08AF29B8(game, target, record->f15 ^ 1u);
    if (record->f14 == 0u) {
        return Class_08CD70B0_call_first_method_on_list(game, pointer_cast<Object_08AF23C0>(record), target);
    }
    set_target_and_clear_elements(game, &local_0, target);
    const u32 field_8 = record->f8;
    const u32 field_4 = record->f4;
    put(game, frame.at(8u), field_8);
    put(game, frame.at(0xCu), field_4);
    put(game, frame.at(0x10u), 0u);
    put(game, frame.at(4u), 0u);
    call_fourth_method_on_nodes(game, frame.at(0xCu), frame.at(4u), address_of(local_0));
    const Ptr<Object_08AF10C4> first_part = func_08AF296C(game, target);
    sort_by_float_key(game, first_part);
    const u32 second_part = func_08AF296C(game, target);
    return call_entries_by_mode(game, second_part, target, record->f15);
}

// Sets up `self` from `source` and then moves its position (+0x14..+0x1C) back by `scale` times the vector at source +0x20,
// handing the result to 0x08AF430C.
GT_FUNCTION(0x08AF4478u, set_look_at_pulled_back, Void, (Game &game, Ptr<Object_08872548_1> self, Ptr<Object_0886CBE8_1> source, float scale)) {
    float x, y, z;
    {
        GT_FRAME(0x20u);
        func_08B507B8(game, source);
        set_position_3(game, pointer_cast<Object_08AF43B4>(self), address_of(source->rotation_vector));
        set_up_vector(game, pointer_cast<Object_08AF43EC>(self), address_of(source->row_1));
        x = self->f14.x - source->m20 * scale;
        y = self->f14.y - scale * source->m21;
        z = self->f14.z - scale * source->m22;
    }
    func_08AF430C(game, self, x, y, z);
}

// Walks node `index` of the tree (0x80-byte nodes at tree +0x9C): builds its 0x40-byte result in `work`, copies it to
// out[index] and recurses into the children at +8 (before) and +6 (after). `keys` has 24 bytes per node.
GT_FUNCTION(0x08AF5A4Cu, build_node_tree_matrices, Word, (Game &game, Ptr<Object_08AF5A4C> tree, u32 index, Ptr<u8> work, Ptr<Object_08AF5A4C_3> out, Ptr<Object_08AF5830_1> keys)) {
    GT_FRAME(0xB0u);
    GT_LOCAL(u8, local_0, 0u);
    GT_LOCAL(u8, local_40, 0x40u);
    const Ptr<Object_08AF5A4C_node> node = tree->nodes + index * 128u;
    const s32 first_child = node->first_child;
    const Ptr<Object_08AF5830_1> key = index * 24u + keys;
    if (first_child >= 0) {
        copy_matrix4_vfpu(game, address_of(local_40), work);
        build_node_tree_matrices(game, tree, static_cast<u32>(first_child), &local_40, out, keys);
    }
    build_transform_matrix_3(game, work, key, address_of(node->vector), key + 0xCu, node->rotation_order);
    const u32 result = gt_libc_memmove(game, address_of(out[index].f0), work, 0x40u);
    const s32 second_child = node->second_child;
    if (second_child >= 0) {
        copy_matrix4_vfpu(game, address_of(local_0), work);
        return build_node_tree_matrices(game, tree, static_cast<u32>(second_child), &local_0, out, keys);
    }
    return result;
}

// Walks node `index` of the object's tree (0x80-byte nodes at +0x9C) with the matrix `matrix`: applies the node, recurses into the
// children at +8 and +6, and when +0xA names an output slot copies the matrix to that 0x48-byte entry of the array at +0x50.
GT_FUNCTION(0x08AF5BF0u, update_node_tree_matrices, Void, (Game &game, Ptr<Object_088853F0_1> object, u32 index, Ptr<u8> matrix)) {
    GT_FRAME(0xA0u);
    GT_LOCAL(u8, local_0, 0u);
    GT_LOCAL(u8, local_40, 0x40u);
    const Ptr<Object_08AF5BF0_node> node = object->nodes + index * 128u;
    const s32 first_child = node->first_child;
    if (first_child >= 0) {
        copy_matrix4_vfpu(game, address_of(local_40), matrix);
        update_node_tree_matrices(game, object, static_cast<u32>(first_child), &local_40);
    }
    build_transform_matrix_3(game, matrix, address_of(node->position), address_of(node->f40), node + 0x5Cu, node->rotation_order);
    const s32 second_child = node->second_child;
    if (second_child >= 0) {
        copy_matrix4_vfpu(game, address_of(local_0), matrix);
        update_node_tree_matrices(game, object, static_cast<u32>(second_child), &local_0);
    }
    const s32 slot = node->slot;
    if (slot < 0) {
        return;
    }
    func_08B507B8(game, pointer_cast<Object_0886CBE8_1>(matrix));
    const u32 slot_again = static_cast<u32>(node->slot);
    const Ptr<Object_08AF5BF0_entry> entry = object->node_entries + slot_again * 0x48u;
    gt_libc_memmove(game, address_of(entry->matrix), matrix, 0x40u);
}

// Walks node `index` of the object's tree (0x80-byte nodes at +0x9C) with a quaternion `rotation` (4 floats) and a `position` (3 floats):
// combines them with the node's 0x20-byte local entry, publishes the result to output[index] and recurses into the children at +8 and +6.
GT_FUNCTION(0x08AF5D60u, compose_node_tree_transforms, Void, (Game &game, Ptr<Object_08AF5D60> object, u32 index, Ptr<Vector4> rotation, Ptr<float> position, Ptr<Object_08AF5D60_4> output, Ptr<Object_08AF5D60_4> locals)) {
    GT_FRAME(0x90u);
    GT_LOCAL(Object_08C3FBBC_1, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_14, 0x14u);
    GT_LOCAL(Object_08B4BA68_1, local_20, 0x20u);
    GT_LOCAL(Vector4, local_2C, 0x2Cu);
    GT_LOCAL(Vector4, local_3C, 0x3Cu);
    GT_LOCAL(Vector4, local_4C, 0x4Cu);
    // Copies `count` words, reading them all before the first store.
    const auto copy = [&game](Ptr<u32> to, Ptr<u32> from, u32 count) {
        u32 words[4];
        for (u32 i = 0u; i < count; ++i) words[i] = from[i];
        for (u32 i = 0u; i < count; ++i) to[i] = words[i];
    };
    const Ptr<Object_08AF5D60_node> node = object->f9C + index * 128u;
    const s32 first_child = node->first_child;
    if (first_child >= 0) {
        copy(pointer_cast<u32>(&local_3C), pointer_cast<u32>(rotation), 4u);
        copy(pointer_cast<u32>(&local_14), pointer_cast<u32>(position), 3u);
        compose_node_tree_transforms(game, object, static_cast<u32>(first_child), &local_3C, &local_14, output, locals);
    }
    const Ptr<Object_08AF5D60_4> local = index * 32u + locals;
    if (local->accepted != 0u) {
        // The entry is already absolute.
        copy(pointer_cast<u32>(rotation), pointer_cast<u32>(local), 4u);
        copy(pointer_cast<u32>(position), local + 0x10u, 3u);
    } else {
        copy(pointer_cast<u32>(&local_4C), pointer_cast<u32>(local), 4u);
        copy(pointer_cast<u32>(&local_20), local + 0x10u, 3u);
        func_08B4BAA8(game, rotation, &local_20);
        add_vector3(game, position, position, &local_20.vector.x);
        func_08B4B858(game, rotation, &local_4C);
    }
    const Ptr<Object_08AF5D60_4> result = index * 32u + output;
    local_4.rotation = rotation;
    copy_referenced_four_floats(game, result, &local_4);
    put(game, frame.at(0u), position);
    copy_referenced_vector(game, address_of(result->vector), frame.at(0u));
    const s32 second_child = node->f6;
    if (second_child >= 0) {
        copy(pointer_cast<u32>(&local_2C), pointer_cast<u32>(rotation), 4u);
        copy(pointer_cast<u32>(&local_8), pointer_cast<u32>(position), 3u);
        compose_node_tree_transforms(game, object, static_cast<u32>(second_child), &local_2C, &local_8, output, locals);
    }
}

} // namespace gt::game
