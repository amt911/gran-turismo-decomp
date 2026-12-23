// Structured rewrites of functions from 08AEE744 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AEE744 {

using namespace gt::game::structured;

// Opens the file `path`, retrying until it works or *stop turns non-zero. handle_out gets the handle (or the negative error, -1 to start),
// size_out gets the file size (0 to start).
void func_08AEE744(Runtime &rt, AllegrexContext &ctx) {
    const u32 path = argument(ctx, 0);
    const u32 handle_out = argument(ctx, 1);
    const u32 size_out = argument(ctx, 2);
    const u32 stop = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 state = 0x08D41AD0u;
    put(rt, handle_out, 0xFFFFFFFFu);
    put(rt, size_out, 0u);
    const u32 stopped = word(rt, stop);
    give(ctx, 0x08D40000u);  // the address load in the delay slot of the stop test
    if (stopped != 0u) return;
    for (;;) {
        if (call(rt, ctx, 0x08AEE5A0u, {path}) != 0u) {
            if (call(rt, ctx, 0x08AEE608u) == 0u) return;
        }
        const u32 flags = word(rt, state + 0x534u);
        const s32 handle = signed_of(call(rt, ctx, 0x08C7A870u, {path, flags | 1u, 0u}));
        s32 answer = handle;
        if (handle >= 0) {
            // Seek to the end for the size, then back to the start.
            const s32 size = signed_of(call(rt, ctx, 0x08C7A880u, {static_cast<u32>(handle), 0u, 0u, 0u, 2u}));
            put(rt, size_out, static_cast<u32>(size));
            if (size < 0) {
                call(rt, ctx, 0x08C7A840u, {static_cast<u32>(handle)});
                answer = s32_at(rt, size_out);
            } else {
                const s32 position = signed_of(call(rt, ctx, 0x08C7A880u, {static_cast<u32>(handle), 0u, 0u, 0u, 0u}));
                if (position < 0) {
                    call(rt, ctx, 0x08C7A840u, {static_cast<u32>(handle)});
                    answer = position;
                }
            }
        }
        put(rt, handle_out, static_cast<u32>(answer));
        if (answer >= 0) return;
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91F50u, 0xBFEu, 0x08C924E4u, path});
        }
        call(rt, ctx, 0x08AEE6E0u, {stop});
        const u32 stop_now = word(rt, stop);
        give(ctx, stop_now);
        if (stop_now != 0u) return;
    }
}

// Reads `length` bytes at `offset` of the file in *handle_slot into `buffer`, retrying (and reopening the file `path` when the drive
// allows it) until all of it arrives or *stop turns non-zero.
void func_08AEE934(Runtime &rt, AllegrexContext &ctx) {
    const u32 path = argument(ctx, 0);
    const u32 handle_slot = argument(ctx, 1);
    const u32 offset = argument(ctx, 2);
    const u32 buffer = argument(ctx, 3);
    const u32 length = argument(ctx, 4);
    const u32 stop = argument(ctx, 5);
    GuestFrame frame(ctx, 0x40u);
    const u32 stopped = word(rt, stop);
    const bool has_data = signed_of(length) > 0;
    give(ctx, has_data ? 1u : 0u);
    if (stopped != 0u) return;
    for (;;) {
        if (call(rt, ctx, 0x08AEE5A0u, {path}) != 0u) {
            if (call(rt, ctx, 0x08AEE608u) == 0u) return;
        }
        const u32 handle = word(rt, handle_slot);
        u32 moved = call(rt, ctx, 0x08C7A880u, {handle, 0u, offset, static_cast<u32>(signed_of(offset) >> 31), 0u});
        if (signed_of(given_high(ctx)) >= 0) {
            if (!has_data) {
                moved = 0u;
                give(ctx, 0u);
            } else {
                u32 done = 0u;
                for (;;) {
                    const u32 got = call(rt, ctx, 0x08C7A830u, {handle, buffer + done, length - done});
                    done += got;
                    if (signed_of(got) < 0) {
                        moved = got;
                        break;
                    }
                    if (signed_of(done) >= signed_of(length)) {
                        moved = done;
                        give(ctx, length - done);
                        break;
                    }
                }
            }
        }
        if (moved == length) return;
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91F50u, 0xC28u, 0x08C92524u, path, moved});
        }
        bool reopened = false;
        if (signed_of(moved) < 0) {
            if (call(rt, ctx, 0x08AEE5C8u, {path}) != 0u) {
                call(rt, ctx, 0x08AEE8C0u, {path, word(rt, handle_slot), stop});
                call(rt, ctx, 0x08C7A988u, {10000u});
                const u32 old_handle = word(rt, handle_slot);
                put(rt, handle_slot, 0xFFFFFFFFu);
                call(rt, ctx, 0x08AEE744u, {path, handle_slot, frame.at(0u), stop});
                if ((word(rt, 0x08CDFB3Cu) & 4u) != 0u) {
                    call(rt, ctx, 0x08AD8464u, {0x08C92510u, old_handle, word(rt, handle_slot)});
                }
                reopened = true;
            }
        }
        if (!reopened) call(rt, ctx, 0x08AEE6E0u, {stop});
        const u32 stop_now = word(rt, stop);
        give(ctx, stop_now);
        if (stop_now != 0u) return;
    }
}

// Updates `target` from `record`: when byte +0x14 of the record is set it builds a key in the stack frame and applies it in two steps,
// otherwise 0x08AF23C0 does the whole job.
void func_08AF23FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08AF29B8u, {target, u8_at(rt, record + 0x15u) ^ 1u});
    if (u8_at(rt, record + 0x14u) == 0u) {
        give(ctx, 0u);
        call(rt, ctx, 0x08AF23C0u, {record, target});
        return;
    }
    call(rt, ctx, 0x08AF2B70u, {frame.at(0u), target});
    const u32 field_8 = word(rt, record + 8u);
    const u32 field_4 = word(rt, record + 4u);
    put(rt, frame.at(8u), field_8);
    put(rt, frame.at(0xCu), field_4);
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(4u), 0u);
    call(rt, ctx, 0x08C3F42Cu, {frame.at(0xCu), frame.at(4u), frame.at(0u)});
    const u32 first_part = call(rt, ctx, 0x08AF296Cu, {target});
    call(rt, ctx, 0x08AF1124u, {first_part});
    const u32 second_part = call(rt, ctx, 0x08AF296Cu, {target});
    call(rt, ctx, 0x08AF1068u, {second_part, target, u8_at(rt, record + 0x15u)});
}

// Sets up `self` from `source` and then moves its position (+0x14..+0x1C) back by `scale` times the vector at source +0x20,
// handing the result to 0x08AF430C.
void func_08AF4478(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const float scale = float_argument(ctx, 0);
    float x, y, z;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08B507B8u, {source}, {scale});
        call(rt, ctx, 0x08AF43B4u, {self, source + 0x30u});
        call(rt, ctx, 0x08AF43ECu, {self, source + 0x10u});
        x = float_at(rt, self + 0x14u) - float_at(rt, source + 0x20u) * scale;
        y = float_at(rt, self + 0x18u) - scale * float_at(rt, source + 0x24u);
        z = float_at(rt, self + 0x1Cu) - scale * float_at(rt, source + 0x28u);
    }
    call(rt, ctx, 0x08AF430Cu, {self}, {x, y, z});
}

// Walks node `index` of the tree (0x80-byte nodes at tree +0x9C): builds its 0x40-byte result in `work`, copies it to
// out[index] and recurses into the children at +8 (before) and +6 (after). `keys` has 24 bytes per node.
void func_08AF5A4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 tree = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 work = argument(ctx, 2);
    const u32 out = argument(ctx, 3);
    const u32 keys = argument(ctx, 4);
    GuestFrame frame(ctx, 0xB0u);
    const u32 node = word(rt, tree + 0x9Cu) + index * 128u;
    const s32 first_child = s16_at(rt, node + 8u);
    const u32 key = index * 24u + keys;
    if (first_child >= 0) {
        call(rt, ctx, 0x08B4E734u, {frame.at(0x40u), work});
        call(rt, ctx, 0x08AF5A4Cu, {tree, static_cast<u32>(first_child), frame.at(0x40u), out, keys});
    }
    call(rt, ctx, 0x08AF5830u, {work, key, node + 0x40u, key + 0xCu, u8_at(rt, node + 0xCu)});
    call(rt, ctx, guest::memmove, {out + index * 64u, work, 0x40u});
    const s32 second_child = s16_at(rt, node + 6u);
    if (second_child >= 0) {
        call(rt, ctx, 0x08B4E734u, {frame.at(0u), work});
        call(rt, ctx, 0x08AF5A4Cu, {tree, static_cast<u32>(second_child), frame.at(0u), out, keys});
    }
}

// Walks node `index` of the object's tree (0x80-byte nodes at +0x9C) with the matrix `matrix`: applies the node, recurses into the
// children at +8 and +6, and when +0xA names an output slot copies the matrix to that 0x48-byte entry of the array at +0x50.
void func_08AF5BF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 matrix = argument(ctx, 2);
    GuestFrame frame(ctx, 0xA0u);
    const u32 node = word(rt, object + 0x9Cu) + index * 128u;
    const s32 first_child = s16_at(rt, node + 8u);
    if (first_child >= 0) {
        call(rt, ctx, 0x08B4E734u, {frame.at(0x40u), matrix});
        call(rt, ctx, 0x08AF5BF0u, {object, static_cast<u32>(first_child), frame.at(0x40u)});
    }
    call(rt, ctx, 0x08AF5830u, {matrix, node + 0x50u, node + 0x40u, node + 0x5Cu, u8_at(rt, node + 0xCu)});
    const s32 second_child = s16_at(rt, node + 6u);
    if (second_child >= 0) {
        call(rt, ctx, 0x08B4E734u, {frame.at(0u), matrix});
        call(rt, ctx, 0x08AF5BF0u, {object, static_cast<u32>(second_child), frame.at(0u)});
    }
    const s32 slot = s16_at(rt, node + 0xAu);
    if (slot < 0) {
        give(ctx, static_cast<u32>(slot));
        return;
    }
    call(rt, ctx, 0x08B507B8u, {matrix});
    const u32 slot_again = static_cast<u32>(s16_at(rt, node + 0xAu));
    const u32 entry = word(rt, object + 0x50u) + slot_again * 0x48u;
    call(rt, ctx, guest::memmove, {entry, matrix, 0x40u});
}

// Walks node `index` of the object's tree (0x80-byte nodes at +0x9C) with a quaternion `rotation` (4 floats) and a `position` (3 floats):
// combines them with the node's 0x20-byte local entry, publishes the result to output[index] and recurses into the children at +8 and +6.
void func_08AF5D60(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 rotation = argument(ctx, 2);
    const u32 position = argument(ctx, 3);
    const u32 output = argument(ctx, 4);
    const u32 locals = argument(ctx, 5);
    GuestFrame frame(ctx, 0x90u);
    // Copies `count` words, reading them all before the first store.
    const auto copy = [&rt](u32 to, u32 from, u32 count) {
        u32 words[4];
        for (u32 i = 0u; i < count; ++i) words[i] = word(rt, from + i * 4u);
        for (u32 i = 0u; i < count; ++i) put(rt, to + i * 4u, words[i]);
    };
    const u32 node = word(rt, object + 0x9Cu) + index * 128u;
    const s32 first_child = s16_at(rt, node + 8u);
    if (first_child >= 0) {
        copy(frame.at(0x3Cu), rotation, 4u);
        copy(frame.at(0x14u), position, 3u);
        call(rt, ctx, 0x08AF5D60u, {object, static_cast<u32>(first_child), frame.at(0x3Cu), frame.at(0x14u), output, locals});
    }
    const u32 local = index * 32u + locals;
    if (u8_at(rt, local + 0x1Cu) != 0u) {
        // The entry is already absolute.
        copy(rotation, local, 4u);
        copy(position, local + 0x10u, 3u);
        give(ctx, local + 0x10u);
    } else {
        copy(frame.at(0x4Cu), local, 4u);
        copy(frame.at(0x20u), local + 0x10u, 3u);
        call(rt, ctx, 0x08B4BAA8u, {rotation, frame.at(0x20u)});
        call(rt, ctx, 0x08B4AA34u, {position, position, frame.at(0x20u)});
        call(rt, ctx, 0x08B4B858u, {rotation, frame.at(0x4Cu)});
    }
    const u32 result = index * 32u + output;
    put(rt, frame.at(4u), rotation);
    call(rt, ctx, 0x08C3FBBCu, {result, frame.at(4u)});
    put(rt, frame.at(0u), position);
    call(rt, ctx, 0x08C3FB94u, {result + 0x10u, frame.at(0u)});
    const s32 second_child = s16_at(rt, node + 6u);
    if (second_child >= 0) {
        copy(frame.at(0x2Cu), rotation, 4u);
        copy(frame.at(8u), position, 3u);
        call(rt, ctx, 0x08AF5D60u, {object, static_cast<u32>(second_child), frame.at(0x2Cu), frame.at(8u), output, locals});
    }
}

// Fills out[i] (0x20 bytes: quaternion, position, flag) for the object's nodes: the `count` overrides (0x1C bytes: node, pose) first,
// then the node's own pose for every node not overridden. The override bitmap holds 256 nodes.
void func_08AF623C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 overrides = argument(ctx, 2);
    const u32 count = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    if (word(rt, object + 0x9Cu) == 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x08C3FBF0u, {frame.at(0x10u), 0u});
    if (overrides != 0u) {
        const u32 end = overrides + count * 28u;
        for (u32 entry = overrides; entry != end; entry += 0x1Cu) {
            const u32 id = word(rt, entry);
            const u32 mask_at = frame.at(0x10u) + static_cast<u32>(signed_of(id) >> 5) * 4u;
            const u32 nodes = word(rt, object + 0x9Cu);
            put(rt, mask_at, word(rt, mask_at) | 1u << (id & 31u));
            call(rt, ctx, 0x08AF5CE4u, {out + id * 32u, nodes + id * 128u, entry + 4u});
        }
    }
    const u32 size = u16_at(rt, object + 0x98u) * 128u;
    const u32 nodes = word(rt, object + 0x9Cu);
    const u32 end = nodes + size;
    give(ctx, size);
    u32 pose = out;
    s32 index = 0;
    for (u32 node = nodes; node != end; node += 0x80u, pose += 0x20u, ++index) {
        const u32 mask = word(rt, frame.at(0x10u) + static_cast<u32>(index >> 5) * 4u);
        if ((mask >> (index & 31) & 1u) != 0u) {
            give(ctx, 0u);
            continue;
        }
        give(ctx, 1u);
        call(rt, ctx, 0x08AF56D8u, {frame.at(0u), node + 0x40u, node + 0x5Cu, u8_at(rt, node + 0xCu)});
        const u32 x = word(rt, frame.at(0u)), y = word(rt, frame.at(4u)), z = word(rt, frame.at(8u)), w = word(rt, frame.at(0xCu));
        put(rt, pose, x);
        put(rt, pose + 4u, y);
        put(rt, pose + 8u, z);
        put(rt, pose + 0xCu, w);
        put(rt, pose + 0x10u, word(rt, node + 0x50u));
        put(rt, pose + 0x14u, word(rt, node + 0x54u));
        const u32 position_z = word(rt, node + 0x58u);
        put8(rt, pose + 0x1Cu, 0u);
        put(rt, pose + 0x18u, position_z);
    }
}

} // namespace st_08AEE744
} // namespace gt::game

GT_DECOMP(0x08AEE744u, gt::game::st_08AEE744::func_08AEE744, gt::ReturnKind::Word);
GT_DECOMP(0x08AEE934u, gt::game::st_08AEE744::func_08AEE934, gt::ReturnKind::Word);
GT_DECOMP(0x08AF23FCu, gt::game::st_08AEE744::func_08AF23FC, gt::ReturnKind::Word);
GT_DECOMP(0x08AF4478u, gt::game::st_08AEE744::func_08AF4478, gt::ReturnKind::Word);
GT_DECOMP(0x08AF5A4Cu, gt::game::st_08AEE744::func_08AF5A4C, gt::ReturnKind::Word);
GT_DECOMP(0x08AF5BF0u, gt::game::st_08AEE744::func_08AF5BF0, gt::ReturnKind::Word);
GT_DECOMP(0x08AF5D60u, gt::game::st_08AEE744::func_08AF5D60, gt::ReturnKind::Word);
GT_DECOMP(0x08AF623Cu, gt::game::st_08AEE744::func_08AF623C, gt::ReturnKind::Word);
