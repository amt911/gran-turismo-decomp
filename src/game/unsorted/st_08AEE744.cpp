// Structured rewrites of functions from 08AEE744 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Opens the file `path`, retrying until it works or *stop turns non-zero. handle_out gets the handle (or the negative error, -1 to start),
// size_out gets the file size (0 to start).
GT_FUNCTION(0x08AEE744u, func_08AEE744, Void, (Game &game, u32 path, u32 handle_out, u32 size_out, u32 stop)) {
    Frame frame(game, 0x30u);
    const u32 state = 0x08D41AD0u;
    put(game, handle_out, 0xFFFFFFFFu);
    put(game, size_out, 0u);
    const u32 stopped = word(game, stop);
      // the address load in the delay slot of the stop test
    if (stopped != 0u) return;
    for (;;) {
        if (func_08AEE5A0(game, path) != 0u) {
            if (func_08AEE608(game) == 0u) return;
        }
        const u32 flags = word(game, state + 0x534u);
        const s32 handle = signed_of(call_address(game, 0x08C7A870u, {path, flags | 1u, 0u}).v0);
        s32 answer = handle;
        if (handle >= 0) {
            // Seek to the end for the size, then back to the start.
            const s32 size = signed_of(call_address(game, 0x08C7A880u, {static_cast<u32>(handle), 0u, 0u, 0u, 2u}).v0);
            put(game, size_out, static_cast<u32>(size));
            if (size < 0) {
                call_address(game, 0x08C7A840u, {static_cast<u32>(handle)});
                answer = s32_at(game, size_out);
            } else {
                const s32 position = signed_of(call_address(game, 0x08C7A880u, {static_cast<u32>(handle), 0u, 0u, 0u, 0u}).v0);
                if (position < 0) {
                    call_address(game, 0x08C7A840u, {static_cast<u32>(handle)});
                    answer = position;
                }
            }
        }
        put(game, handle_out, static_cast<u32>(answer));
        if (answer >= 0) return;
        if ((word(game, 0x08CDFB3Cu) & 1u) != 0u) {
            func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C91F50u, 0xBFEu, 0x08C924E4u, path);
        }
        func_08AEE6E0(game, stop);
        const u32 stop_now = word(game, stop);
        if (stop_now != 0u) return;
    }
}

// Updates `target` from `record`: when byte +0x14 of the record is set it builds a key in the stack frame and applies it in two steps,
// otherwise 0x08AF23C0 does the whole job.
GT_FUNCTION(0x08AF23FCu, func_08AF23FC, Word, (Game &game, u32 record, u32 target)) {
    Frame frame(game, 0x30u);
    func_08AF29B8(game, target, u8_at(game, record + 0x15u) ^ 1u);
    if (u8_at(game, record + 0x14u) == 0u) {
        return func_08AF23C0(game, record, target);
    }
    func_08AF2B70(game, frame.at(0u), target);
    const u32 field_8 = word(game, record + 8u);
    const u32 field_4 = word(game, record + 4u);
    put(game, frame.at(8u), field_8);
    put(game, frame.at(0xCu), field_4);
    put(game, frame.at(0x10u), 0u);
    put(game, frame.at(4u), 0u);
    func_08C3F42C(game, frame.at(0xCu), frame.at(4u), frame.at(0u));
    const u32 first_part = func_08AF296C(game, target);
    func_08AF1124(game, first_part);
    const u32 second_part = func_08AF296C(game, target);
    return func_08AF1068(game, second_part, target, u8_at(game, record + 0x15u));
}

// Sets up `self` from `source` and then moves its position (+0x14..+0x1C) back by `scale` times the vector at source +0x20,
// handing the result to 0x08AF430C.
GT_FUNCTION(0x08AF4478u, func_08AF4478, Void, (Game &game, u32 self, u32 source, float scale)) {
    float x, y, z;
    {
        Frame frame(game, 0x20u);
        func_08B507B8(game, source);
        func_08AF43B4(game, self, source + 0x30u);
        func_08AF43EC(game, self, source + 0x10u);
        x = float_at(game, self + 0x14u) - float_at(game, source + 0x20u) * scale;
        y = float_at(game, self + 0x18u) - scale * float_at(game, source + 0x24u);
        z = float_at(game, self + 0x1Cu) - scale * float_at(game, source + 0x28u);
    }
    func_08AF430C(game, self, x, y, z);
}

// Walks node `index` of the tree (0x80-byte nodes at tree +0x9C): builds its 0x40-byte result in `work`, copies it to
// out[index] and recurses into the children at +8 (before) and +6 (after). `keys` has 24 bytes per node.
GT_FUNCTION(0x08AF5A4Cu, func_08AF5A4C, Word, (Game &game, u32 tree, u32 index, u32 work, u32 out, u32 keys)) {
    u32 result = 0u;
    Frame frame(game, 0xB0u);
    const u32 node = word(game, tree + 0x9Cu) + index * 128u;
    const s32 first_child = s16_at(game, node + 8u);
    const u32 key = index * 24u + keys;
    if (first_child >= 0) {
        func_08B4E734(game, frame.at(0x40u), work);
        func_08AF5A4C(game, tree, static_cast<u32>(first_child), frame.at(0x40u), out, keys);
    }
    func_08AF5830(game, work, key, node + 0x40u, key + 0xCu, u8_at(game, node + 0xCu));
    result = gt_libc_memmove(game, out + index * 64u, work, 0x40u);
    const s32 second_child = s16_at(game, node + 6u);
    if (second_child >= 0) {
        func_08B4E734(game, frame.at(0u), work);
        return func_08AF5A4C(game, tree, static_cast<u32>(second_child), frame.at(0u), out, keys);
    }
    return result;
}

// Walks node `index` of the object's tree (0x80-byte nodes at +0x9C) with the matrix `matrix`: applies the node, recurses into the
// children at +8 and +6, and when +0xA names an output slot copies the matrix to that 0x48-byte entry of the array at +0x50.
GT_FUNCTION(0x08AF5BF0u, func_08AF5BF0, Void, (Game &game, u32 object, u32 index, u32 matrix)) {
    Frame frame(game, 0xA0u);
    const u32 node = word(game, object + 0x9Cu) + index * 128u;
    const s32 first_child = s16_at(game, node + 8u);
    if (first_child >= 0) {
        func_08B4E734(game, frame.at(0x40u), matrix);
        func_08AF5BF0(game, object, static_cast<u32>(first_child), frame.at(0x40u));
    }
    func_08AF5830(game, matrix, node + 0x50u, node + 0x40u, node + 0x5Cu, u8_at(game, node + 0xCu));
    const s32 second_child = s16_at(game, node + 6u);
    if (second_child >= 0) {
        func_08B4E734(game, frame.at(0u), matrix);
        func_08AF5BF0(game, object, static_cast<u32>(second_child), frame.at(0u));
    }
    const s32 slot = s16_at(game, node + 0xAu);
    if (slot < 0) {
        return;
    }
    func_08B507B8(game, matrix);
    const u32 slot_again = static_cast<u32>(s16_at(game, node + 0xAu));
    const u32 entry = word(game, object + 0x50u) + slot_again * 0x48u;
    gt_libc_memmove(game, entry, matrix, 0x40u);
}

// Walks node `index` of the object's tree (0x80-byte nodes at +0x9C) with a quaternion `rotation` (4 floats) and a `position` (3 floats):
// combines them with the node's 0x20-byte local entry, publishes the result to output[index] and recurses into the children at +8 and +6.
GT_FUNCTION(0x08AF5D60u, func_08AF5D60, Void, (Game &game, u32 object, u32 index, u32 rotation, u32 position, u32 output, u32 locals)) {
    Frame frame(game, 0x90u);
    // Copies `count` words, reading them all before the first store.
    const auto copy = [&game](u32 to, u32 from, u32 count) {
        u32 words[4];
        for (u32 i = 0u; i < count; ++i) words[i] = word(game, from + i * 4u);
        for (u32 i = 0u; i < count; ++i) put(game, to + i * 4u, words[i]);
    };
    const u32 node = word(game, object + 0x9Cu) + index * 128u;
    const s32 first_child = s16_at(game, node + 8u);
    if (first_child >= 0) {
        copy(frame.at(0x3Cu), rotation, 4u);
        copy(frame.at(0x14u), position, 3u);
        func_08AF5D60(game, object, static_cast<u32>(first_child), frame.at(0x3Cu), frame.at(0x14u), output, locals);
    }
    const u32 local = index * 32u + locals;
    if (u8_at(game, local + 0x1Cu) != 0u) {
        // The entry is already absolute.
        copy(rotation, local, 4u);
        copy(position, local + 0x10u, 3u);
    } else {
        copy(frame.at(0x4Cu), local, 4u);
        copy(frame.at(0x20u), local + 0x10u, 3u);
        func_08B4BAA8(game, rotation, frame.at(0x20u));
        func_08B4AA34(game, position, position, frame.at(0x20u));
        func_08B4B858(game, rotation, frame.at(0x4Cu));
    }
    const u32 result = index * 32u + output;
    put(game, frame.at(4u), rotation);
    func_08C3FBBC(game, result, frame.at(4u));
    put(game, frame.at(0u), position);
    func_08C3FB94(game, result + 0x10u, frame.at(0u));
    const s32 second_child = s16_at(game, node + 6u);
    if (second_child >= 0) {
        copy(frame.at(0x2Cu), rotation, 4u);
        copy(frame.at(8u), position, 3u);
        func_08AF5D60(game, object, static_cast<u32>(second_child), frame.at(0x2Cu), frame.at(8u), output, locals);
    }
}

} // namespace gt::game
